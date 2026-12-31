/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Answers requests for current and stored values over TCP.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>    //strlen
#include <sys/socket.h>
#include <arpa/inet.h> //inet_addr
#include <unistd.h>    //write
#include <pthread.h> //for threading, link with lpthread
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <math.h>
#include <errno.h>
#include <signal.h>
#include <dirent.h>

#include "iniparser.h"
#include "sqlite3.h"
#include "shmlib.h"

#define MAX_TCP_BUF 2048
#define MAX_SER_BUFFER 512

static int debug = 1;    // 0 or 1
static char uid[32];
static uint16_t tcp_port;
int socket_desc;

int storetype;
char shmfolder[128] = "shm";
char shmfolder_write[128] = "shm";
char db_path[128];
char log_path[128];
int log_level=0;
char logString[400];
int sqliteStatus ;
sqlite3 *db;
char nodeid[64];
char com_path[128];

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

typedef struct    //DATA STRUCTURE OF THE SHARED MEMORY CONTENT
{
    int n_data;
    shmdatastruct data[256];

} shmstruct;


typedef struct
{

    char uid[64];
    int c_done;
    char c_val[64];     //last value read, with correction and offset applied

} shmdatastructwrite;

typedef struct    //DATA STRUCTURE OF THE SHARED MEMORY CONTENT
{
    int n_data;
    shmdatastructwrite data[256];

} shmstruct_write;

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
    sprintf(shmfolder, "%s",iniparser_getstring(ini, "GLOBAL:SHM_READ_PATH", NULL));
    sprintf(shmfolder_write, "%s",iniparser_getstring(ini, "GLOBAL:SHM_WRITE_PATH", NULL));
    sprintf(nodeid,"%s",iniparser_getstring(ini, "GLOBAL:ID_NODE", NULL));
    storetype = iniparser_getint(ini, "GLOBAL:STORE", -1);
    sprintf(db_path,"%s",iniparser_getstring(ini, "GLOBAL:DB_PATH", NULL));
    sprintf(log_path,"%s/com_srv.log",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));
    log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);
    tcp_port = iniparser_getint(ini, "GLOBAL:COM_PORT", -1);
     sprintf(com_path,"%s",iniparser_getstring(ini, "GLOBAL:COM_PATH", NULL));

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

char* get_val(char *port){

      DIR           *d;
      struct dirent *dir;
      char filename[128];
      char c_key_string[512];
      shmstruct *c_shm;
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
                if(c_shm->data[i].error == 0 && strcmp(c_shm->data[i].uid,port)==0){
                        closedir(d);
                        return (c_shm->data[i].c_instant);
                }
            }
          }
        }

        closedir(d);
      }


    return "fail";

}


char* write_val(char *port, char* val){

      DIR           *d;
      struct dirent *dir;
      char filename[128];
      char c_key_string[512];
      shmstruct_write *c_shm;
      d = opendir(shmfolder_write);
      if (d)
      {
        while ((dir = readdir(d)) != NULL)
        {
          if(strlen(dir->d_name)>2){
            //for each shared memory read its content (one data structure per reading), build the json and send it to the server
            sprintf(filename,"%s/%s", shmfolder_write,dir->d_name);

            strcpy(c_key_string,filename);
            c_shm =  open_shm(c_key_string, sizeof(shmstruct_write));
            int i=0;

            for(i=0;i<c_shm->n_data;i++){
                if(strcmp(c_shm->data[i].uid,port)==0){
                        closedir(d);
                        sprintf(c_shm->data[i].c_val,"%s",val);
                        c_shm->data[i].c_done=0;
                        return "ok";
                }
            }
          }
        }

        closedir(d);
      }

    sprintf(logString,"[write_val()] No port found in the shared memories for uid %s",port);
    writeLog(logString,1);

    return "fail";

}

char* search_val(char* port, char* from, char* to, char* filename){


    FILE *fp;
    char stringToWrite[512];
    sqlite3_stmt *res;
    const char  *tail;
    char query[1024];

    struct timeval  tv;
    gettimeofday(&tv, NULL);
    long time_in_mill = (tv.tv_sec) * 1000 + (tv.tv_usec) / 1000 ;

    sprintf(filename,"%s/%lu.csv",com_path,time_in_mill);

    sprintf(query, "select * from tab_production where insdate<'%s' and insdate>'%s' and port='%s'",to,from,port);

    sqliteStatus = sqlite3_prepare_v2(db,query,1000,&res, &tail);
    if (sqliteStatus != SQLITE_OK)
        {
            sprintf(logString,"[search_val()] Unable to run query %s: %s",query,sqlite3_errmsg(db));
            writeLog(logString,1);
            return "fail";
        }

    fp = fopen(filename, "w");
    while (sqlite3_step(res) == SQLITE_ROW)
        {
            sprintf(stringToWrite,"%s;%s;%s\n", sqlite3_column_text(res, 1),sqlite3_column_text(res, 2),sqlite3_column_text(res, 3));
            fputs(stringToWrite, fp);
        }

    fclose(fp);
    return "1";


}

/*
 * This will handle connection for each client
 * */
void *connection_handler(void *socket_desc)
{
  //Get the socket descriptor
  int sock = *(int*)socket_desc;
  int read_size;
  char client_message[MAX_TCP_BUF];
  int cm_received;  // message received from socket? 0: no, 1: yes
  char *pc;
  int l = 0;
  char ser_buffer[MAX_SER_BUFFER];  // serial buffer
  char id[32] = {0};
  char port[32] = {0};
  char from[28] = {0};
  char to[28] = {0};
  char fromdate[28] = {0};
  char todate[28] = {0};
  char fromtime[28] = {0};
  char totime[28] = {0};
  char value[32] = {0};
 char filename[128];
  //Send some messages to the client
  sprintf(client_message, "rgNode ID = %s\n", nodeid);
  write(sock, client_message, strlen(client_message));

int inc=0;

  while (1)
  {
    //clear the message buffer
    memset(client_message, 0, MAX_TCP_BUF);
    memset(ser_buffer, 0, MAX_SER_BUFFER);
    //Receive a message from client
    l = 0;
    cm_received = 0;
    while ((read_size = recv(sock, client_message, MAX_TCP_BUF, 0)) > 0)
    {
      if (l == 0)
        strncpy(ser_buffer, client_message, read_size);
      else
        strncat(ser_buffer, client_message, read_size);
      l = l + read_size;
      pc = strchr(ser_buffer, '\n');
      if (pc != NULL)
      {
        pc[1] = '\0';
        cm_received = 1;
        break;
      }
    }

    if (read_size <= 0)
    {
      puts("Client disconnected");
      fflush(stdout);
      close(sock);
      printf("connection %d closed\n", sock);
      pthread_exit(NULL);
      break;
    }

    if (l < 0)
    {
      printf("recv failed");

      break;
    }

    if (cm_received == 1)
    {
      if (debug) printf("read_size = %d\n", l);
      if (debug) puts(ser_buffer);


      //READ COMMAND: SEARCHES THE SHARED MEMORIES AND RETURNS THE INSTANT VALUE OF THE GIVEN PORT
      if (strstr(ser_buffer, "read") != NULL)  // read mb ID_reading
      {
        sscanf(ser_buffer, "read %31s %31s\r\n", id,port);
        memset(ser_buffer, 0, MAX_SER_BUFFER);
        sprintf(ser_buffer,"%s\r\n", get_val(port));
        //inc = inc +1;
        //sprintf(ser_buffer,"%d\r\n", inc);
      }

      //WRITE COMMAND: SEARCHES THE SHARED MEMORIES AND WRITES THE VALUE OF THE GIVEN PORT
      if (strstr(ser_buffer, "write") != NULL)  // read mb ID_reading
      {

        sscanf(ser_buffer, "write %31s %31s %31s\r\n", id,port,value);
        memset(ser_buffer, 0, MAX_SER_BUFFER);
        sprintf(ser_buffer,"%s\r\n", write_val(port,value));

      }

      //QUERY COMMAND: CREATES A FILE WITH THE HISTORICAL VALUES OF THE GIVEN PORT
      if (strstr(ser_buffer, "query") != NULL)  // read mb ID_reading
      {

        sscanf(ser_buffer, "query %31s %31s %27s %27s %27s %27s\r\n", id,port,fromdate, fromtime, todate, totime);
        memset(ser_buffer, 0, MAX_SER_BUFFER);
        sprintf(from,"%s %s", fromdate, fromtime);
        sprintf(to,"%s %s", todate, totime);
        search_val(port,from,to,filename);
        sprintf(ser_buffer,"%s\r\n", filename);
      }


        //if (found==0) sprintf(ser_buffer, "ERROR\n");
        if (debug) puts(ser_buffer);
        write(sock, ser_buffer, strlen(ser_buffer));


    }
    usleep(250000);
  }

  //close(sock);

  printf("connection %d closed\n", sock);
  pthread_exit(NULL);
  //return 0;
}

int main(int argc, char *argv[])
{

    int client_sock, c;
    struct sockaddr_in server, client;
    pthread_t thread_id;

    if (init(argc, argv) != 0) return -1;


   // write_val("MR4", "1");

    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1)
        {
            printf("Could not create socket");

        }
    puts("Socket created");

  //Prepare the sockaddr_in structure
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(tcp_port);

  // set SO_REUSEADDR on a socket to true (1):
  int optval = 1;
  setsockopt(socket_desc, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof optval);

  //Bind
  if (bind(socket_desc,(struct sockaddr *)&server, sizeof(server)) < 0)
  {
      //print the error message
      perror("bind failed. Error");
      return 1;
  }
  puts("bind done");

  //Listen
  listen(socket_desc, 3);

  //Accept and incoming connection
  puts("Waiting for incoming connections...");
  c = sizeof(struct sockaddr_in);

    while ( (client_sock = accept(socket_desc, (struct sockaddr *)&client, (socklen_t*)&c)) )
      {

        printf("Connection %d accepted from %s\n", client_sock,inet_ntoa(client.sin_addr));

        sprintf(logString,"[main()] Connection accepted %d from %s",client_sock,inet_ntoa(client.sin_addr));
        writeLog(logString,2);

        if ( pthread_create( &thread_id, NULL, connection_handler, (void*) &client_sock) < 0)
        {

          perror("could not create thread");
          sprintf(logString,"[main()] Unable to create the thread for connection %d",client_sock);
          writeLog(logString,1);
          return 1;
        }

        //Now join the thread, so that we dont terminate before the thread
        //pthread_join( thread_id, NULL);
        sprintf(logString,"[main()] Connection %d listening",client_sock);
        writeLog(logString,2);
      }
    return 0;
}
