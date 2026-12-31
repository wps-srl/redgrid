/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Computes virtual readings from real ones.
 */

#include <stdio.h>
#include <string.h>    //strlen
#include <stdlib.h>    //strlen
#include <unistd.h>    //write
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <math.h>
#include <errno.h>
#include <signal.h>
#include <dirent.h>

#define bool char
#define true 1
#define false 0

#include "iniparser.h"
#include "shmlib.h"
#include "../shmlib/format_value.h"


// global values
dictionary *ini = NULL;


static int debug = 1;    // 0 or 1
static int cycletime = 1000; // milliseconds
static char uid[32];
static char read_logpath[128] = "/tmp/virtual_srv.log";
static char shmpath_read[128] = "/tmp";
int num_cycles = 0;
static bool noloop;
int errno;
char shmfolder[128] = "shm";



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



} shmdatastruct;

typedef struct    //DATA STRUCTURE OF THE SHARED MEMORY CONTENT
{
    int n_data;
    shmdatastruct data[256];

} shmstruct;

char key_string[512];
shmstruct *shm_read;

char log_path[128];
int log_level=0;
char logString[400];

typedef struct    // MODBUS READING DATA STRUCTURE, contains the fields for both RTU and TCP
{
    char c_read_port[64];
    char c_read_id[64];
    double c_read_corr, c_read_offset;
    double c_read_data;   // last reading array

} cycle;


typedef struct    // MODBUS READING DATA STRUCTURE, contains the fields for both RTU and TCP
{
    char c_uid[64];
    char c_port[64];
    int c_n_reads;
    cycle reads[64];
    char c_function[8];
    double c_corr, c_offset;
    double c_data;   // last reading array
    char c_store_type[10]; //type of value to be stored [sum,instant,avg]

} cycle_line;

cycle_line cycles[512];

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

static int init(int ac, char **av)
{
  char buf[16];
  char tag[64];

  if (ac == 1)
  {
    printf("usage: %s inifile\n", av[0]);

    return -1;
  }

  ini = iniparser_load(av[1]);

  if (ini == NULL)
  {
    writeLog("[init()] could not open ini file",1);
    printf("could not open %s\n", av[1]);
    return -1;
  }


 if (av[2] != NULL)
  {
    if (strcasecmp(av[2], "noloop")==0) noloop = true;
    else noloop = false;
  }
  else noloop = false;

  // init global variables
  debug = iniparser_getint(ini, "GLOBAL:DEBUG", 0);
  cycletime = iniparser_getint(ini, "GLOBAL:CYCLETIME", 1000);
  strcpy(uid, iniparser_getstring(ini, "GLOBAL:ID_NODE", "NULL"));
  strcpy(read_logpath, iniparser_getstring(ini, "GLOBAL:READ_LOG_PATH", "/tmp/mb_rtu_srv.log"));
  strcpy(shmpath_read, iniparser_getstring(ini, "GLOBAL:SHM_READ_PATH", "/tmp/mb.shm"));
 strcpy(shmfolder, iniparser_getstring(ini, "GLOBAL:SHM_FOLDER", "/tmp/"));
  sprintf(log_path,"%s",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));

   log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);


  num_cycles = iniparser_getint(ini, "GLOBAL:N_CYCLES", 0);
  if(num_cycles <= 0)
  {
    if (debug) printf("num_cycles=%d <= 0\n", num_cycles);
    return -1;
  }
  if (debug) printf("num_cycles=%d\n", num_cycles);



  if (debug) printf("starting with debug=%d\n",debug);


    //INITIALIZE THE SHARED MEMORY FOR READS


     sprintf(key_string,"%s", shmpath_read);
     shm_read = create_shm(key_string, sizeof(shmstruct));
     shm_read->n_data = num_cycles;




  int i,c;
  for (i = 0; i < num_cycles; i++)
  {
    sprintf(buf, "R%d", i+1);

      sprintf(tag, "%s:%s", buf, "ID");
      strcpy(cycles[i].c_uid, iniparser_getstring(ini, tag, "NULL"));

      // uid
      sprintf(tag, "%s:%s", buf, "PORT");
      strcpy(cycles[i].c_port, iniparser_getstring(ini, tag, "NULL"));

      // n reg
      sprintf(tag, "%s:%s", buf, "N_READS");
      cycles[i].c_n_reads = iniparser_getint(ini, tag, 0);

      for (c=1;c<=cycles[i].c_n_reads;c++){



        sprintf(tag, "%s:%s%d", buf, "READ_PORT",c);
        strcpy(cycles[i].reads[c-1].c_read_port, iniparser_getstring(ini, tag, "NULL"));

        if(debug)printf("C_READ:%s\n",cycles[i].reads[c-1].c_read_port);

        sprintf(tag, "%s:%s%d", buf, "READ_ID",c);
        strcpy(cycles[i].reads[c-1].c_read_id, iniparser_getstring(ini, tag, "NULL"));

        sprintf(tag, "%s:%s%d", buf, "READ_CORR",c);
        cycles[i].reads[c-1].c_read_corr = iniparser_getint(ini, tag, 0);

        sprintf(tag, "%s:%s%d", buf, "READ_OFFSET",c);
        cycles[i].reads[c-1].c_read_offset = iniparser_getint(ini, tag, 0);

        cycles[i].reads[c-1].c_read_data = 0;

      }

      // type
      sprintf(tag, "%s:%s", buf, "FUN");
      strcpy(cycles[i].c_function , iniparser_getstring(ini, tag, "sum"));

      // corr
      sprintf(tag, "%s:%s", buf, "CORR");
      cycles[i].c_corr = (double)iniparser_getdouble(ini, tag, 1.0);

      // offset
      sprintf(tag, "%s:%s", buf, "OFFSET");
      cycles[i].c_offset = (double)iniparser_getdouble(ini, tag, 0.0);

      //store type
      sprintf(tag, "%s:%s", buf, "STORE");
      strcpy(cycles[i].c_store_type, iniparser_getstring(ini, tag, "instant"));

       cycles[i].c_data=0;




  }



  return 0;
}


char* get_val(char *port, char* id){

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

            if(strcmp(filename,shmpath_read)==0 || strstr(filename, id) == NULL){
            }
            else{
                strcpy(c_key_string,filename);
                c_shm =  open_shm(c_key_string, sizeof(shmstruct));
                int i=0;
                for(i=0;i<c_shm->n_data;i++){

                    if(c_shm->data[i].error == 0 && strstr(c_shm->data[i].uid,port)!=NULL){

                            closedir(d);
                            return (c_shm->data[i].c_instant);
                    }
                }
            }
          }
        }

        closedir(d);
      }


    return "fail";

}


void virtual_init(){

char val[64];
double valFloat=0;
double totVal=0;
double sum=0;
int counter=0;
double avg=0;

  while (true)
  {


    int i=0;
    for (i = 0; i < num_cycles; i++)
    {
        int cy=0;
        totVal=0;
        valFloat=0;
        for(cy=0;cy<cycles[i].c_n_reads;cy++){

            sprintf(val,"%s",get_val(cycles[i].reads[cy].c_read_port,cycles[i].reads[cy].c_read_id));

            valFloat=atof(val);
            valFloat = valFloat * cycles[i].reads[cy].c_read_corr + cycles[i].reads[cy].c_read_offset;
             if(debug) printf("Computed value: %f\n", valFloat);
            if(strcmp(cycles[i].c_function,"sum") == 0)
               totVal=totVal+valFloat;
            if(strcmp(cycles[i].c_function,"sub") == 0){
               if(totVal==0)
                totVal=valFloat;
            else
                totVal=totVal-valFloat;

            }



            if(strcmp(cycles[i].c_function,"mul") == 0){
               if(totVal==0)
                totVal=valFloat;
            else
                totVal=totVal*valFloat;

            }
            if(strcmp(cycles[i].c_function,"div") == 0){
               if(totVal==0 || valFloat==0)
                totVal=valFloat;
            else
                totVal=totVal/valFloat;

            }

        }


         sprintf(shm_read->data[i].uid,"%s",cycles[i].c_port);

        format_value(shm_read->data[i].c_read, totVal);
        if(debug) printf("Total value: %f\n", totVal);
        totVal = totVal * cycles[i].c_corr + cycles[i].c_offset;
        format_value(shm_read->data[i].c_instant, totVal);

        if(debug) printf("Value: %f\n", totVal);

        sum = sum + totVal;
        format_value(shm_read->data[i].c_sum, sum);

        counter = counter + 1;
        shm_read->data[i].c_counter =  counter;

        avg = sum/counter;
        format_value(shm_read->data[i].c_avg, avg);

        if(strcmp(cycles[i].c_store_type,"avg") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_avg);

        if(strcmp(cycles[i].c_store_type,"instant") == 0)
            sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_instant);

        if(strcmp(cycles[i].c_store_type,"sum") == 0)
            sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_sum);


    }


    if (noloop) break;	// if noloop is given on the command line, exit
    usleep(cycletime * 1000);


  }

}



void sigSegFault()
{
    sprintf(logString,"[main()] Virtual segmentation fault");
    writeLog(logString,1);
    exit(0);
}

void sigKill()
{
    sprintf(logString,"[main()] Virtual killed");
    writeLog(logString,1);
    exit(0);
}

void sigStop()
{
    sprintf(logString,"[main()] Virtual stopped by user");
    writeLog(logString,2);
    exit(0);
}


int main(int argc, char *argv[])
{

    signal(SIGSEGV, sigSegFault);
    signal(SIGTERM, sigKill);
    signal(SIGINT, sigStop);
    signal(SIGQUIT, sigStop);


  if (init(argc, argv) != 0) return -1;

  // init mai thread
    sprintf(logString,"[main()] Virtual srv start");
    writeLog(logString,2);
    virtual_init();


    return 0;
}
