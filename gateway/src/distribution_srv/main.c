/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Computes the distribution of values read by other gateways.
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
#include "../shmlib/format_value.h"

char idNode[16];
int debug,n_reads;
char buf[32];
char shm_path[256];       //path of the shared memories folder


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

shmstruct *shm_read;

typedef struct
{
    char c_remote_node[16];       // id of the node to read
    int  c_remote_port;       //socket port on which the remote node is listening
    char c_remote_uid[8];      //uid to read
    int c_n_remote_uids;
    char c_type[8];   //type: dvs if divisor, dvd if dividend
    double val_read;
    double val_corr;
    char c_port[8];
    char c_id[16];

} read_item;



char key_string[512];

int reset=1;
int nTries=1;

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


    if(strstr(idNode, node) == NULL)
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
        {
            return "127.0.0.1";
        //)printf(ip,"127.0.0.1");
        }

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
    sprintf(shm_path,"%s", iniparser_getstring(ini, "GLOBAL:SHM_PATH", NULL));
    nTries = iniparser_getint(ini, "GLOBAL:N_TRIES", -1);


    if (debug==1) printf("reads=%d\n", n_reads);

    int i;

    for (i=0; i < n_reads; i++)
    {

        sprintf(buf, "R%d:ID", i+1);
        strcpy(read_items[i].c_id, iniparser_getstring(ini, buf, NULL));

        sprintf(buf, "R%d:PORT", i+1);
        strcpy(read_items[i].c_port, iniparser_getstring(ini, buf, NULL));

        sprintf(buf, "R%d:READ_NODE", i+1);
        strcpy(read_items[i].c_remote_node, iniparser_getstring(ini, buf, NULL));

        sprintf(buf, "R%d:NODE_SOCKET_PORT", i+1);
        read_items[i].c_remote_port = iniparser_getint(ini, buf, 1);

        sprintf(buf, "R%d:NODE_UID", i+1);
        strcpy(read_items[i].c_remote_uid, iniparser_getstring(ini, buf, NULL));

        sprintf(buf, "R%d:TYPE", i+1);
        strcpy(read_items[i].c_type, iniparser_getstring(ini, buf, NULL));

    }


    if( access( shm_path, F_OK ) != -1 ) {
        reset=0;
    } else {
        reset=1;
    }

        sprintf(key_string,"%s", shm_path);
        strcpy(c_key_string,key_string);
        shm_read = create_shm(c_key_string, sizeof(shmstruct));
        shm_read->n_data = n_reads;

    return 0;

}



void read_cycle (){


    char ip[16];
    int i;
    int socket=-1;
    char command[32];
    char readval[32];
    double sum=0;
	int counter=0;
	double avg=0;
	double val=0;
    int index=0;
    double sum_dvd=0;
    double sum_dvr=0;
    double factor=0;
    int isError=0;
    int countTries=0;
    int flag=0;

    for (i=0; i < n_reads; i++)
    {

        countTries=0;
        flag=0;
        sprintf(ip,"%s", getIp(read_items[i].c_remote_node));
        if(debug)printf ("IP FOUND FOR %s: %s\n",read_items[i].c_remote_node,ip);
        //INITIALIZE THE SHARED MEMORY FOR READS

        while (countTries<nTries && flag==0){

            socket=connect_socket(ip,read_items[i].c_remote_port);
            if(debug)printf ("Tries n° %d...\n",countTries);
            sprintf(command,"read %s %s\n",read_items[i].c_remote_node,read_items[i].c_remote_uid);

            sprintf(readval,"%s",send_socket(command,socket));
            if (socket>0 && strstr(readval, "NR") == NULL){
                flag=1;
                if(debug)printf ("value for %s: %s\n",read_items[i].c_port,readval);

                sprintf(shm_read->data[index].uid,"%s",read_items[i].c_port);


                readval[strlen(readval)-1]='\0';
                val = atof(readval);
                read_items[i].val_read = val;

                if (strstr(read_items[i].c_type, "DVD") != NULL){
                        sum_dvd = sum_dvd + val;
                        read_items[i].val_corr = val;
                }

                if (strstr(read_items[i].c_type, "DVR") != NULL){
                        sum_dvr = sum_dvr + val;
                }



            }else{

                countTries++;
                sleep(1);

            }


        }

        if(countTries>=nTries){
            isError=1;
        }

         index=index+1;


    }


    if(isError==0){
        if(sum_dvr>0)
            factor = sum_dvd / sum_dvr;
        else
            factor = 1;

         if(debug)printf ("sum dvd %f, sum dvr %f, factor %f\n",sum_dvd , sum_dvr , factor);

         index=0;

        for (i=0; i < n_reads; i++)
        {

            if (strstr(read_items[i].c_type, "DVR") != NULL){
                read_items[i].val_corr = read_items[i].val_read * factor;
            }

            //FILL THE MEMORY AREAS
            format_value(shm_read->data[index].c_read, read_items[i].val_corr);
            format_value(shm_read->data[index].c_instant, read_items[i].val_corr);

             if(debug)printf ("%s read value: %f - correct value: %f\n",read_items[i].c_port , read_items[i].val_read ,read_items[i].val_corr);

            if(reset==1){
                sum=0;
                counter=0;
            }
            else{
                sum = atof(shm_read->data[index].c_sum);
                counter = shm_read->data[index].c_counter;
            }


            sum = sum + read_items[i].val_corr;
            format_value(shm_read->data[index].c_sum, sum);

            counter = counter + 1;
            shm_read->data[index].c_counter =  counter;

            avg = sum/counter;
            format_value(shm_read->data[index].c_avg, avg);

            sprintf(shm_read->data[index].c_store,"%f",read_items[i].val_corr);

            shm_read->data[index].error=0;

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



