/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Computes energy counters from other readings.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <string.h>    //strlen
#include <sys/socket.h>
#include <arpa/inet.h> //inet_addr
#include <unistd.h>    //write
#include <pthread.h> //for threading, link with lpthread
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>


#define MAX_TCP_BUF 2048
#define MAX_SER_BUFFER 512
#define MAX_SEND_BUF 32

#include "iniparser.h"
#include "shmlib.h"


dictionary *reads_ini = NULL;

static int debug = 1;    // 0 or 1
//static int cycletime = 1000; // milliseconds
static int num_cycles = 0;
static char id[18];
char reads_ini_path[128];


char shmfolder[128] = "shm";
char shmpath[128] = "shm";

char log_path[128];
int  log_level=0;
char logString[400];


char buffer_send[MAX_SEND_BUF];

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

  char key_string[512];
shmstruct* shmReadsArray[128];
shmstruct *shm_val;
int nShmRead=0;


typedef struct
{
    int i_meter;
} timer_arg;

typedef struct
{
    char p_read[8];
    //int pin_crt;

    double corr_read;
    double off_read;
    double iRead;
    double vRead;
    char id[16];
    timer_arg c_thread_arg;

 } reading;


static reading meters[10];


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


int init(int ac, char **av)
{
    int i=0;
    char buf2[64];
    char idNode[16];

    char port[8];
    shmstruct *shm_read;
    if (ac != 2)
    {
        printf("usage: %s inifile\n", av[0]);
        return -1;
    }
    dictionary *ini = NULL;
    ini = iniparser_load(av[1]);
    if (ini == NULL)
    {
        printf("could not open %s\n", av[1]);
        return -1;
    }


    // init global variables
    debug = iniparser_getint(ini, "GLOBAL:DEBUG", 0);
    num_cycles=iniparser_getint(ini, "GLOBAL:N_READS", 0);
    sprintf(shmfolder, "%s",iniparser_getstring(ini, "GLOBAL:SHM_READS_PATH", NULL));
    sprintf(shmpath, "%s",iniparser_getstring(ini, "GLOBAL:SHM_VAL_PATH", NULL));
    sprintf(log_path,"%s/im_srv.log",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));
    log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);

     sprintf(buf2, "GLOBAL:ID_NODE");
     strcpy(id, iniparser_getstring(ini, buf2, NULL));

    for (i=0; i < num_cycles; i++)
    {


        sprintf(buf2, "R%d:ID_READ", i+1);
        strcpy(idNode,iniparser_getstring(ini, buf2, NULL));

        sprintf(buf2, "R%d:PORT", i+1);
        strcpy(meters[i].p_read, iniparser_getstring(ini, buf2, NULL));

        meters[i].vRead=0;
        meters[i].iRead=0;

        sprintf(key_string,"%s", shmpath);
        sprintf(port,"IM%d", i+1);


         if( access( key_string, F_OK ) != -1 ) {
            shm_read = open_shm(key_string, sizeof(shmstruct));



            if(shm_read!=NULL){
                  printf("n_data:%d\n",shm_read->n_data);
                int x=0;
                    for(x=0;x<shm_read->n_data;x++){
                        if(debug) printf("Uid in %s: %s\n\n",key_string,shm_read->data[x].uid);
                        if(shm_read->data[x].error == 0 && strstr(shm_read->data[x].uid,port)!=NULL){
                            meters[x].iRead=atof(shm_read->data[x].c_sum);
                        }
                    }

            }
         }





    }



    //INITIALIZE THE SHARED MEMORY FOR READS

    sprintf(key_string,"%s", shmpath);
    printf("PATH:%s\n",key_string);

    if( access( key_string, F_OK ) != -1 ) {
        shm_val = open_shm(key_string, sizeof(shmstruct));
    } else {
         shm_val = create_shm(key_string, sizeof(shmstruct));
    }


      shm_val->n_data = num_cycles;




    return 0;
}

void openReadShm(){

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
            if(c_shm!=NULL){
                shmReadsArray[nShmRead]=c_shm;
                nShmRead = nShmRead+1;
            }
          }
        }
        closedir(d);
      }
}

// the result stays valid until the next call
char* get_val(char *port){


      shmstruct *c_shm;
      int s =0;
      static __thread char valreturn[64];

        for (s=0;s<nShmRead;s++)
        {

            c_shm = shmReadsArray[s];
            if(c_shm!=NULL){
                int i=0;
                for(i=0;i<c_shm->n_data;i++){

                    if(c_shm->data[i].error == 0 && strstr(c_shm->data[i].uid,port)!=NULL){

                        sprintf(valreturn,"%s",c_shm->data[i].c_instant);
                        return (valreturn);
                    }
                }
            }else{

                return "fail";
            }

        }


   return "fail";

}



void *meter_thread(void *arg)
{

    int i = (int)arg;//args->i_rule;
    time_t start,end;
    char val[12];
    double rInt=0;

    while (1)
	{

        start = time(NULL);

        sprintf(val,"%s",get_val(meters[i].p_read));

        if (strcmp(val,"fail")!=0)
            rInt = atof(val);
        else
        {
            rInt=0;
        }

        if (debug) printf("READING %d:%f ",i,rInt);
        if (debug) printf("---------------------------\n\n");

        meters[i].vRead=rInt;
        rInt=0;
        end = time(NULL);

        while (start==end)
        {
            usleep(500000);
            end = time(NULL);
        }

   }


}

void *energy_thread(void *arg)
{

int i = (int)arg;//args->i_rule;
double eInt=0,count=0;
time_t start,end;

    while (1){

          if (debug) printf("READING INTEGRAL %d:%f \n",i+1,meters[i].iRead);

        start = time(NULL);
        count=count+1;
        eInt  = (meters[i].vRead/1000)/3600;


        if (debug) printf("COMPUTED READING INTEGRAL %d:%f \n",i+1,eInt);


        if(eInt >= 0 && eInt <= 1000){
            meters[i].iRead= meters[i].iRead + eInt;
            if (debug) printf("NEW REACTIVE ENERGY %d:%f \n",i+1,meters[i].iRead);
        }


        if(count==60){

             sprintf(shm_val->data[i].uid,"IM%d",i+1);
             sprintf(shm_val->data[i].c_read,"%f",meters[i].iRead);
             sprintf(shm_val->data[i].c_instant,"%f",meters[i].iRead);
             sprintf(shm_val->data[i].c_sum,"%f",meters[i].iRead);
             shm_val->data[i].error = 0;
             if (debug) printf("WRITE TO MEMORY: %s = %f \n",shm_val->data[i].uid, meters[i].iRead);
            count=0;
        }


        if (debug) printf("---------------------------\n\n");

        end = time(NULL);

        while (start==end)
        {
            usleep(500000);
            end = time(NULL);
        }


    }


}

void start_meter()
{
     pthread_t threadsMeters[num_cycles];
     pthread_t threadsEnergy[num_cycles];

     int i;
     for (i=0; i < num_cycles; i++){

        meters[i].c_thread_arg.i_meter = i;
        pthread_create(&threadsMeters[i], NULL, meter_thread, (void *)meters[i].c_thread_arg.i_meter);
        pthread_create(&threadsEnergy[i], NULL, energy_thread, (void *)meters[i].c_thread_arg.i_meter);

    }

}



int main(int argc, char *argv[])
{
     if (init(argc, argv) != 0) return -1;
      openReadShm();

     start_meter();


    while(1){

        sleep(1000);
    }
   // return 0;
}
