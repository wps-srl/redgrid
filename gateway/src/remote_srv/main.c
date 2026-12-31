/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Copies to shared memory values read by other gateways.
 */
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <math.h>
#include <arpa/inet.h>
#define MAXBUF 2000


#include "iniparser.h"
#include "shmlib.h"

char idNode[16];
int debug,n_reads;
char buf[32];


typedef struct
{

    char uid[64];
    char c_read[64];
    char c_instant[64];     //last value read, with correction and offset applied
    char c_sum[64];         // sum of the values used to compute the average
    char c_avg[64];         // average of the values
    int  c_counter;        //counter of the samples read
    char c_store[64];     //value to be stored
    int error;



} shmdatastructread;


typedef struct    //DATA STRUCTURE OF THE SHARED MEMORY CONTENT
{
    int n_data;
    shmdatastructread data[256];

} shmstruct;


typedef struct
{
    char c_remote_node[16];       // id of the node to read
    int  c_remote_port;       //socket port on which the remote node is listening
    char c_remote_uids[512];      //list of remote uids to read separated by ;
    char c_shm_path[256];       //path of the shared memories folder
    shmstruct *shm_read;
    int c_n_remote_uids;
} read_item;

char key_string[512];

int reset=1;

static read_item read_items[32];



// the result stays valid until the next call
char* getIp(char* node)
{
    FILE *fp;
    int  index, index2=0;


    static __thread char ip[16];
    char *token;
    char line [ 254 ];
    char mac [ 18 ];

    if(strcmp(idNode,node)!=0)
    {
        for (index=0; index<=12; index++)
        {
            mac[index2]=node[index];
            if((index+1) % 2 ==0 && (index+1)<12)
            {
                index2++;
                mac[index2]=':';
            }
            index2++;
        }


        if(debug==1) printf("MAC address:%s\n",mac);

        if (strstr(mac,":")!=NULL)
        {
            fp = fopen("/proc/net/arp","r"); // read mode

            if( fp == NULL )
            {
                if(debug==1) printf("Error in the command reading the IP address");
            }

            while ( fgets ( line, sizeof line, fp ) != NULL ) /* read a line */
            {




                if(strstr(line,mac) != NULL)
                {

                    token = strtok(line, " ");

                    sprintf(ip,"%s", token);

                    fclose(fp);

                    return ip;

                }
            }
            //sprintf(ip,"error");


        }
        else
        {
            sprintf(ip,"error");

        }
    }
    else
        sprintf(ip,"127.0.0.1");


    return ip;
}

int connect_socket(char* address, int port_name)
{

    int client_socket,retcode;
    struct sockaddr_in server_addr;
    char buffer[MAXBUF];

    buffer[0]='\0';

    printf("%s,%d\n",address,port_name);

    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("Error in socket client()");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_name);
    server_addr.sin_addr.s_addr = inet_addr(address);
    if (debug==1)
        printf("Add: %s, Ind: %d",address, port_name);

    /* connect the socket to the server*/
    if ((connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))) == -1)
    {
        perror("Error in connect client()");
        return -1;
    }

    if (debug==1) printf("Client connected to %s\n", address);

    struct timeval tv;

    tv.tv_sec = 5;  /* 30 Secs Timeout */
    tv.tv_usec = 0;  // Not init'ing this can cause strange errors

    setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv,sizeof(struct timeval));

    if((retcode = recv(client_socket, buffer, MAXBUF-1, 0)) > 0)
    {
        buffer[retcode] = '\0'; /*buffer must be a string*/
        if (debug==1)
            printf("\n\n>> message received :\n%s\n", buffer);
        return client_socket;
    }
    else
    {
        return -1;
    }
}

// the result stays valid until the next call
char* send_socket(char* command, int socket)
{

    size_t msglen;
    int retcode;
    static __thread char buffer[MAXBUF];

    buffer[0]='\0';
    msglen = strlen(command)+1;
    //socket = getSocketNode(node);

    if(socket>0)
    {

        retcode = send(socket, command, msglen,MSG_NOSIGNAL);

        if(retcode==-1)
        {
            return "NR";
        }
        else
        {

            if (debug==1)
                printf("Sent %d (%u request) bytes on socket %d:%s\n", retcode, (unsigned) msglen, socket,command);

            if((retcode = recv(socket, buffer, MAXBUF-1, 0)) > 0)
            {
                buffer[retcode] = '\0'; /*buffer must be a string*/
                if (debug==1)
                printf("\n\n>> message received for command %s :%s\n", command, buffer);

                return buffer;

            }
            else
            {
                return "NR";
            };
        }
    }
    else return "NR";
}

int init(int ac, char **av)
{

    char c_key_string[512];

    if (ac != 2)
    {
        printf("usage: %s inifile\n", av[0]);
        return -1;
    }

    dictionary  *   ini ;
    ini=iniparser_load(av[1]);

    if (ini==NULL) return -1;

    debug = iniparser_getint(ini, "GLOBAL:DEBUG", -1);
    sprintf(idNode,"%s", iniparser_getstring(ini, "GLOBAL:ID_NODE", NULL));
    n_reads = iniparser_getint(ini, "GLOBAL:N_READS", -1);


    if (debug==1) printf("reads=%d\n", n_reads);

    int i;

    for (i=0; i < n_reads; i++)
    {

        sprintf(buf, "R%d:READ_NODE", i+1);
        strcpy(read_items[i].c_remote_node, iniparser_getstring(ini, buf, NULL));

        sprintf(buf, "R%d:NODE_SOCKET_PORT", i+1);
        read_items[i].c_remote_port = iniparser_getint(ini, buf, 1);

        sprintf(buf, "R%d:NODE_UIDS", i+1);
        strcpy(read_items[i].c_remote_uids, iniparser_getstring(ini, buf, NULL));

        sprintf(buf, "R%d:SHM_PATH", i+1);
        strcpy(read_items[i].c_shm_path, iniparser_getstring(ini, buf, NULL));

        sprintf(buf, "R%d:N_NODE_UIDS", i+1);
        read_items[i].c_n_remote_uids = iniparser_getint(ini, buf, -1);

        if( access( read_items[i].c_shm_path, F_OK ) != -1 ) {
            reset=0;
        } else {
            reset=1;
        }

        sprintf(key_string,"%s", read_items[i].c_shm_path);
        strcpy(c_key_string,key_string);
        read_items[i].shm_read = create_shm(c_key_string, sizeof(shmstruct));



        read_items[i].shm_read->n_data = read_items[i].c_n_remote_uids;

    }


    return 0;

}



void read_cycle (){

    char str[512];
    char * pch;
    char ip[16];
    int i;
    int socket=-1;
    char* rest;
    char command[32];
    char readval[32];
    double sum=0;
	int counter=0;
	double avg=0;
	double val=0;
    int index=0;


    for (i=0; i < n_reads; i++)
    {
        sprintf (str,"%s",read_items[i].c_remote_uids);
        rest = str;
        sprintf(ip,"%s", getIp(read_items[i].c_remote_node));



        //INITIALIZE THE SHARED MEMORY FOR READS

        socket=connect_socket(ip,read_items[i].c_remote_port);


        while ((pch = strtok_r(rest, ",", &rest)))
        {
            sprintf(command,"read %s %s\n",read_items[i].c_remote_node,pch);
            sprintf(readval,"%s",send_socket(command,socket));
            if(debug)printf ("value for %s: %s\n",pch,readval);

            sprintf(read_items[i].shm_read->data[index].uid,"%s",pch);

            if (strstr(readval, "NR") == NULL){
                readval[strlen(readval)-1]='\0';
                val = atof(readval);

                //FILL THE MEMORY AREAS
                sprintf(read_items[i].shm_read->data[index].c_read,"%s",readval);
                sprintf(read_items[i].shm_read->data[index].c_instant,"%s",readval);

                if(reset==1){
                    sum=0;
                    counter=0;
                }
                else{
                    sum = atof(read_items[i].shm_read->data[index].c_sum);
                    counter = read_items[i].shm_read->data[index].c_counter;
                }


                sum = sum + atof(readval);
                sprintf(read_items[i].shm_read->data[index].c_sum,"%f",sum);

                counter = counter + 1;
                read_items[i].shm_read->data[index].c_counter =  counter;

                avg = sum/counter;
                sprintf(read_items[i].shm_read->data[index].c_avg,"%f",avg);

                sprintf(read_items[i].shm_read->data[index].c_store,"%f",val);

                read_items[i].shm_read->data[index].error=0;

            }else {

                read_items[i].shm_read->data[index].error=1;
                sprintf(read_items[i].shm_read->data[index].c_read,"%s","0");
                sprintf(read_items[i].shm_read->data[index].c_instant,"%s","0");
            }


            index=index+1;


        }

    }



}

int main(int argc, char *argv[])
{
    if (init(argc, argv) != 0) return -1;

    read_cycle();




    return 0;
}



