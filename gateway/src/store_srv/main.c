/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Stores the readings locally and sends them to the server, with a queue on disk.
 */
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <dirent.h>
#include <string.h>
#include <time.h>
#include "iniparser.h"
#include "sqlite3.h"
#include "shmlib.h"
#define MAXBUF 2000


typedef struct
{

    char uid[64];
    char c_read[64];        //value read, without correction and offset
    char c_instant[64];     //last value read, with correction and offset
    char c_sum[64];         // sum of the values used to compute the average
    char c_avg[64];         // average of the values
    int  c_counter;         //counter of the samples read
    char c_store[64];       //value to be stored
    int error;

} shmdatastruct;

typedef struct
{

    char sendstring[256];

} shmsendstruct;

typedef struct    //DATA STRUCTURE OF THE SHARED MEMORY CONTENT
{
    int n_data;
    shmdatastruct data[256];

} shmstruct;

char addressServer[64];
char ipServer[16];
int serversocket=-1;
int sendsocket=-1;
int portServer=-1;
char nodeid[64];


int debug,storetype;
char shmfolder[128] = "shm";
char shmsendfolder[128] = "shm";
char db_path[128];
char log_path[128];
int log_level=0;
char logString[512];
int sqliteStatus ;
sqlite3 *db;

//TYPE==
void writeLog(char* string, int type){


    FILE *fp;
    struct tm *timeinfo;
    time_t rawtime;
    char timestamp[64];
    time ( &rawtime );
    char stringToWrite[512];

    timeinfo = localtime(&rawtime);
    strftime(timestamp, 64, "%Y-%m-%d %H:%M:%S", timeinfo);


    if(log_level>=type){

        if(type==1)
            sprintf(stringToWrite,"[%s] [error] %s\n", timestamp,string);
        else
             sprintf(stringToWrite,"[%s] [warning] %s\n", timestamp, string);


        fp = fopen(log_path, "a");
        if (fp == NULL) return; // the log folder is missing
        fputs(stringToWrite, fp);
        fclose(fp);
    }


}

void writeCommandFile(char* command, char* filename){


    FILE *fp;
    fp = fopen(filename, "w");
    fprintf(fp, command);
    fclose(fp);
}


// the result stays valid until the next call
char* readCommandFile(char* filename){

    static __thread char command[512];
    FILE *fp;
    fp = fopen(filename, "r");
    fscanf(fp ,"%[^\n]", command);
    fclose(fp);
    return command;
}

// get the server ip from the dns name set in the global configuration file
int getServerIp ()
{

    FILE *fp;
    char result[20];
    int i;
    char c;
    char command[128];

    sprintf(command,"ping -q -c 1 -t 1 -w 1 -W 1 %s | grep PING | sed -e \"s/).*//\" | sed -e \"s/.*(//\"",addressServer);

    fp = popen(command, "r");

    if(!fp)
    {
        writeLog("[getServerIp()] Unable to run the ping command",1);
        return -1;
    }

    i = 0;
    while((c = fgetc(fp)) != EOF)
    {
        result[i] = c;
        i++;
    }
    result[i-1] = '\0';

    if (strstr(result, ".") == NULL) {
        sprintf(logString,"[getServerIp()] Host %s unreachable",addressServer);
        writeLog(logString,1);
        return -1;
    }


    sprintf(ipServer,"%s",result);

    pclose(fp);

    return 1;

}

//open the connection to the remote server
int connect_socket_server(char* address, int port_name)
{

    int client_socket;
    struct sockaddr_in server_addr;


    sprintf(logString,"[connect_socket_server()] Connecting to socket %s %d",address,port_name);
    writeLog(logString,2);


    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        writeLog("[connect_socket_server()] Error creating the socket",1);
        return -1;
    }



    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_name);
    server_addr.sin_addr.s_addr = inet_addr(address);

    struct timeval tv;
    int t = 1;

    tv.tv_sec = 10;  /* 30 Secs Timeout */
    tv.tv_usec = 0;  // Not init'ing this can cause strange errors

    setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv,sizeof(struct timeval));
    setsockopt(client_socket, SOL_SOCKET, SO_SNDTIMEO, (char *)&tv,sizeof(struct timeval));
    setsockopt(client_socket, SOL_SOCKET,SO_REUSEADDR,&t,sizeof(int));

    /* connect the socket to the server*/
    if ((connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))) == -1)
    {
        sprintf(logString,"[connect_socket_server()] Timeout connecting to socket %s %d",address,port_name);
        writeLog(logString,1);
        return -1;
    }

    sprintf(logString,"[connect_socket_server()] Socket %d connected to %s %d",client_socket, address,port_name);
    writeLog(logString,2);


    return client_socket;



}



//send the data to the remote server
// the result stays valid until the next call
char* send_socket_server(char* command)
{

    size_t msglen;
    int retcode;
    static __thread char buffer[MAXBUF];

    buffer[0]='\0';
    msglen = strlen(command)+1;


   if(serversocket>0)
    {

        retcode = send(serversocket, command, msglen,MSG_NOSIGNAL);

         if(retcode==-1)
        {
            sprintf(logString,"[send_socket_server()] Unable to send data to socket %d",serversocket);
            writeLog(logString,1);
            return "NR";//socket = connect_socket(address,port_name,mac);

        }
        else
        {

            command[strlen(command)-1]=0;
            sprintf(logString,"[send_socket_server()] Sent %d (of %u) bytes on socket %d: %s",retcode, (unsigned) msglen, serversocket, command);
            writeLog(logString,2);


            if((retcode = recv(serversocket, buffer, MAXBUF-1, 0)) > 0)
            {
                buffer[retcode] = '\0'; /*buffer must be a string*/
                sprintf(logString,"[send_socket_server()] Received %d bytes from socket %d: %s",retcode, serversocket, buffer);
                writeLog(logString,2);
                return buffer;
            }
            else
            {
                sprintf(logString,"[send_socket_server()] Error receiving data from socket %d", serversocket);
                writeLog(logString,1);
                return "NR";
            };

        }
        return "1";

    }
    else return "NR";

}

//read the global parameters needed to send the data
int init(int ac, char **av)
{
    if (ac != 2)
    {
        printf("usage: %s inifile\n", av[0]);
        return -1;
    }


    dictionary  *   ini ;
    ini=iniparser_load(av[1]);

    if (ini==NULL) return -1;

    debug = iniparser_getint(ini, "GLOBAL:DEBUG", -1);
    sprintf(addressServer,"%s",iniparser_getstring(ini, "GLOBAL:IP_SERVER", NULL));
    portServer = iniparser_getint(ini, "GLOBAL:PORT_SERVER", -1);
    sprintf(shmfolder, "%s",iniparser_getstring(ini, "GLOBAL:SHM_READ_PATH", NULL));
    sprintf(shmsendfolder, "%s",iniparser_getstring(ini, "GLOBAL:SHM_SEND_PATH", NULL));
    sprintf(nodeid,"%s",iniparser_getstring(ini, "GLOBAL:ID_NODE", NULL));
    storetype = iniparser_getint(ini, "GLOBAL:STORE", -1);
    sprintf(db_path,"%s",iniparser_getstring(ini, "GLOBAL:DB_PATH", NULL));
    sprintf(log_path,"%s/store_srv.log",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));
    log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);


    //get the server ip and open the socket
    if(storetype==2 || storetype==3){
        getServerIp();
        if (strstr(ipServer, ".") != NULL) {
            serversocket=connect_socket_server(ipServer,portServer);

        }
    }

    //open the db
    if(storetype==1 || storetype==3){
        sqliteStatus = sqlite3_open(db_path, &db);
        if (sqliteStatus != SQLITE_OK)
        {
            sprintf(logString,"[main()] Error opening the db %s",sqlite3_errmsg(db));
            writeLog(logString,1);
        }
    }

    return 0;

}


int store_local(char* value,char*port_name, char* timesql){

    int sqliteStatus;
    char query[1024];

    sprintf(query, "insert into tab_production(port,value,insdate,sentServer) select '%s','%s','%s','no'", port_name, value, timesql);
    sqliteStatus = sqlite3_exec(db,query,0,0,0);

    if (sqliteStatus != SQLITE_OK)
    {
        sprintf(logString,"[store_local()] Error in insert query %s", sqlite3_errmsg(db));
        writeLog(logString,1);
        return -1;
    }

    sprintf(logString,"[store_local()] Insert into the db succeeded");
    writeLog(logString,2);

    return 1;




}


// What to do with a message, given the answer of the server.
// 1: finished (stored, or refused by the database: sending it again would not help)
// 0: not delivered, it must be sent again
static int isFinished(char* answer)
{
    if(strstr(answer,"success")!=NULL) return 1;

    if(strstr(answer,"\"code\":\"-4\"")!=NULL){
        writeLog("[store_remote()] Value refused by the server database, message dropped",1);
        return 1;
    }

    return 0;
}

int store_remote(char* value,char*port, char* timesql, char* timefile){


//    shmsendstruct *c_shm_send, *c_shm_to_send;
    char filename_send[128];
//    char c_key_string_send[512];
    char command[512];
    char send_risp[MAXBUF] = "NR";
    char filename[128];
//    char c_key_string[512];


    sprintf(command,"{\"id\":\"1\",\"command\":\"store\",\"source\":\"%s\",\"destination\":\"%s\",\"data\":{\"sensor id\":\"%s\",\"probe port\":\"%s\",\"value\":\"%s\",\"insdate\":\"%s\"}}\n", nodeid,ipServer,nodeid,port,value,timesql);
    printf("--->%s",command);
     if(serversocket>0)
        sprintf(send_risp,"%s",send_socket_server(command));


    if(!isFinished(send_risp)){
        sprintf(logString,"[store_remote()] Sending to the server failed, writing to file");
        writeLog(logString,1);
        sprintf(filename_send,"%s/%s_%s.shm", shmsendfolder,port,timefile);
        /*sprintf(c_key_string_send,"%s",filename_send);
        c_shm_send = create_shm(c_key_string_send, sizeof(shmsendstruct));
        sprintf(c_shm_send->sendstring,"%s",command);*/
        writeCommandFile(command,filename_send);
    }

    DIR           *send_dir;
    struct dirent *dir;
    send_dir = opendir(shmsendfolder);

    if (send_dir)
    {
        while ((dir = readdir(send_dir)) != NULL)
        {
          if(strlen(dir->d_name)>2){

            sprintf(filename,"%s/%s", shmsendfolder,dir->d_name);
            //printf("---->%s",filename);
            //strcpy(c_key_string,filename);
            //c_shm_to_send =  open_shm(c_key_string, sizeof(shmsendstruct));
            sprintf(command,"%s", readCommandFile(filename));
            sprintf(send_risp,"NR");
            if(serversocket>0)
                sprintf(send_risp,"%s",send_socket_server(command));
            if(isFinished(send_risp)){
                remove(filename);
            }
          }
        }
    }



    return 0;
}



int main(int argc, char *argv[])
{
    char filename[128];
    shmstruct *c_shm;
    char c_key_string[512];
    struct tm *timeinfo;
    time_t rawtime;
    char timesql[24];
    char timefile[24];

    if (init(argc, argv) != 0) return -1;


      //read every shared memory in the repository
      DIR           *d;
      struct dirent *dir;
      d = opendir(shmfolder);
      if (d)
      {
        while ((dir = readdir(d)) != NULL)
        {
          if(strlen(dir->d_name)>2){
            //for each shared memory read its content (one data structure per reading), build the json and send it to the server
            sprintf(filename,"%s/%s", shmfolder,dir->d_name);
            strcpy(c_key_string,filename);
            c_shm =  open_shm(c_key_string, sizeof(shmstruct));
            int i=0;

            for(i=0;i<c_shm->n_data;i++){

                time ( &rawtime );
                timeinfo = localtime(&rawtime);
                strftime(timesql, 64, "%Y-%m-%d %H:%M:%S", timeinfo);
                strftime(timefile, 64, "%Y_%m_%d_%H_%M_%S", timeinfo);
                //printf("----->%d, %s,%s,%s\n", c_shm->data[i].error,c_shm->data[i].c_store,c_shm->data[i].uid,timesql);
                if(c_shm->data[i].error == 0){

                    if(storetype==1 || storetype==3){

                        store_local(c_shm->data[i].c_store,c_shm->data[i].uid,timesql);

                    }


                    if(storetype==2 || storetype==3) {
                        store_remote(c_shm->data[i].c_store,c_shm->data[i].uid,timesql,timefile);
                    }
                }
            }
          }
        }

        closedir(d);
        close(serversocket);
        sqlite3_close(db);
      }



    return 0;
}
