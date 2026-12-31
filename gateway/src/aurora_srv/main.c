/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Reads Aurora solar inverters through an external program.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>    //strlen
#include <stdlib.h>    //strlen
#include <unistd.h>    //write
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <math.h>
#include <errno.h>
#include <signal.h>
#include <sys/shm.h>


#include "iniparser.h"
#include "utils.h"
#include "shmlib.h"

//#define strchr(s, c) ((unsigned char const *)strchr((char const *)s, c))
//#define strstr(s, c) ((unsigned char const *)strstr((char const *)s, (char const *)c))

#define MAX_TCP_BUF 2048
#define MAX_SER_BUFFER 512
#define N_REGS 52




// global values
dictionary *ini = NULL;

static int debug = 1;    // 0 or 1
static bool noloop;
static bool reset; //whether the shared memory to use is new or not, for loading the counters
static int cycletime = 1000; // milliseconds
static char uid[32];
static char device[128];
static char read_logpath[128] = "/tmp/aurora_srv.log";
static char shmpath_read[128] = "/tmp";

int num_cycles = 0;
static int n_slaves;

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

} shmstruct_read;


typedef struct _tmap_line   // mapping table labels -> memory index
{
    char c_reading_label[64];
} tmap_line;

tmap_line tab_map_string[N_REGS];  // 46 registers aurora string

tmap_line tab_map_central[N_REGS];  // 54 registers aurora central

char key_string[512];
shmstruct_read *shm_read;

char log_path[128];
char lib_path[128];
int log_level=0;
char logString[400];

typedef struct _cycle_line   // AURORA READING DATA STRUCTURE
{
    char c_uid[64];
    uint8_t c_slave;
    uint8_t c_address;
    char c_store_type[5]; //type of value to be stored [sum,instant,avg]

} cycle_line;

cycle_line cycles[512];

typedef struct _reading_item
{
    uint8_t c_slave;
    bool c_offline;         // true: no response
    float c_data[N_REGS];   // last reading
    char c_type[2];         //C=CENTRAL,S=STRING
} reading_item;

reading_item *readings;


//MARKS ALL READINGS AS FAILED IN CASE OF COMMUNICATION PROBLEMS
void setError(){

    int c=0;

    for(c=0;c<num_cycles;c++){
        shm_read->data[c].error=1;
    }


}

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

  if (ac < 2)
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
  strcpy(read_logpath, iniparser_getstring(ini, "GLOBAL:READ_LOG_PATH", "/tmp/au_srv.log"));
  strcpy(shmpath_read, iniparser_getstring(ini, "GLOBAL:SHM_READ_PATH", "/tmp/au.shm"));
  sprintf(log_path,"%s",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));
  log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);
  sprintf(lib_path,"%s",iniparser_getstring(ini, "GLOBAL:LIB_PATH", NULL));

  if (strstr(iniparser_getstring(ini, "TTY:DEVICE", "/dev/ttyUSB0"), "/dev/tty") != NULL)
    strcpy(device, iniparser_getstring(ini, "TTY:DEVICE", "/dev/ttyS0"));
  else
  {
    char tlink0[256] = {'\0'};
    char tlink1[256] = {'\0'};
    strcpy(tlink0, "/dev/serial/by-id/");
    strcat(tlink0, iniparser_getstring(ini, "TTY:DEVICE", "/dev/ttyS0"));
    if (readlink(tlink0, tlink1, sizeof(tlink1)) > 0)
    {
      char tlink2[256] = { '\0'};
      sscanf(tlink1, "../../%s", tlink2);
      strcpy(device, "/dev/");
      strcat(device, tlink2);
    }
    else return -1;
  }

   num_cycles = iniparser_getint(ini, "GLOBAL:N_CYCLES", 0);
  if(num_cycles <= 0)
  {
    if (debug) printf("num_cycles=%d <= 0\n", num_cycles);
    return -1;
  }
  if (debug) printf("num_cycles=%d\n", num_cycles);

  if (debug) printf("%s starting with debug=%d cycletime=%d\n",
       av[0],            debug,   cycletime);

        //INITIALIZE THE SHARED MEMORY FOR READS

        if( access( shmpath_read, F_OK ) != -1 ) {
            reset=false;
        } else {
            reset=true;
        }

     sprintf(key_string,"%s", shmpath_read);

    printf("Size:%d\n\n",sizeof(shmdatastructread));

     shm_read = create_shm(key_string, sizeof(shmstruct_read));

     shm_read->n_data = num_cycles;

//  cycles = malloc(sizeof(cycle_line) * num_cycles);

  int i;
  for (i = 0; i < num_cycles; i++)
  {
    sprintf(buf, "R%d", i+1);

    // uid
    sprintf(tag, "%s:ID", buf);
    strcpy(cycles[i].c_uid, iniparser_getstring(ini, tag, "R0"));

    printf ("C_UID READ:%s \n",cycles[i].c_uid );

    // slave
    sprintf(tag, "%s:%s", buf, "SLAVE");
    cycles[i].c_slave = iniparser_getint(ini, tag, 0);

    // address
    sprintf(tag, "%s:%s", buf, "ADDRESS");
    cycles[i].c_address = iniparser_getint(ini, tag, 0);

    //store type
    sprintf(tag, "%s:%s", buf, "STORE");
    strcpy(cycles[i].c_store_type, iniparser_getstring(ini, tag, "instant"));



  }



  // init tab_map_string
  strcpy(tab_map_string[0].c_reading_label, "Global State");
  strcpy(tab_map_string[1].c_reading_label, "Inverter State");
  strcpy(tab_map_string[2].c_reading_label, "Channel 1 Dc/Dc State");
  strcpy(tab_map_string[3].c_reading_label, "Channel 2 Dc/Dc State");
  strcpy(tab_map_string[4].c_reading_label, "Alarm State");
  strcpy(tab_map_string[5].c_reading_label, "Part Number");
  strcpy(tab_map_string[6].c_reading_label, "Serial Number");
  strcpy(tab_map_string[7].c_reading_label, "Input 1 Voltage");
  strcpy(tab_map_string[8].c_reading_label, "Input 1 Current");
  strcpy(tab_map_string[9].c_reading_label, "Input 1 Power");
  strcpy(tab_map_string[10].c_reading_label, "Input 2 Voltage");
  strcpy(tab_map_string[11].c_reading_label, "Input 2 Current");
  strcpy(tab_map_string[12].c_reading_label, "Input 2 Power");
  strcpy(tab_map_string[13].c_reading_label, "Grid Voltage Reading");
  strcpy(tab_map_string[14].c_reading_label, "Grid Current Reading");
  strcpy(tab_map_string[15].c_reading_label, "Grid Power Reading");
  strcpy(tab_map_string[16].c_reading_label, "Frequency Reading");
  strcpy(tab_map_string[17].c_reading_label, "DC/AC Conversion Efficiency");
  strcpy(tab_map_string[18].c_reading_label, "Inverter Temperature");
  strcpy(tab_map_string[19].c_reading_label, "Booster Temperature");
  strcpy(tab_map_string[20].c_reading_label, "Daily Energy");
  strcpy(tab_map_string[21].c_reading_label, "Weekly Energy");
  strcpy(tab_map_string[22].c_reading_label, "Monthly Energy");
  strcpy(tab_map_string[23].c_reading_label, "Yearly Energy");
  strcpy(tab_map_string[24].c_reading_label, "Total Energy");
  strcpy(tab_map_string[25].c_reading_label, "Partial Energy");
  strcpy(tab_map_string[26].c_reading_label, "Vbulk");
  strcpy(tab_map_string[27].c_reading_label, "Isolation Resistance (Riso)");
  strcpy(tab_map_string[28].c_reading_label, "Power Peak Today");
  strcpy(tab_map_string[29].c_reading_label, "Pin 1");
  strcpy(tab_map_string[30].c_reading_label, "Pin 2");
  strcpy(tab_map_string[31].c_reading_label, "Vbulk Mid");
  strcpy(tab_map_string[32].c_reading_label, "Vbulk (Dc/Dc)");
  strcpy(tab_map_string[33].c_reading_label, "Ileak (Dc/Dc) Reading");
  strcpy(tab_map_string[34].c_reading_label, "Ileak (Inverter) Reading");
  strcpy(tab_map_string[35].c_reading_label, "Grid Voltage (Dc/Dc)");
  strcpy(tab_map_string[36].c_reading_label, "Grid Voltage Average (VgridAvg)");
  strcpy(tab_map_string[37].c_reading_label, "Grid Voltage neutral");
  strcpy(tab_map_string[38].c_reading_label, "Grid Frequency (Dc/Dc)");
  strcpy(tab_map_string[39].c_reading_label, "Power Peak");
  strcpy(tab_map_string[40].c_reading_label, "Wind Generator Frequency");
  strcpy(tab_map_string[41].c_reading_label, "Grid Voltage neutral-phase");
  strcpy(tab_map_string[42].c_reading_label, "Grid Voltage phase r");
  strcpy(tab_map_string[43].c_reading_label, "Grid Voltage phase s");
  strcpy(tab_map_string[44].c_reading_label, "Grid Voltage phase t");
  strcpy(tab_map_string[45].c_reading_label, "Grid Current phase r");
  strcpy(tab_map_string[46].c_reading_label, "Grid Current phase s");
  strcpy(tab_map_string[47].c_reading_label, "Grid Current phase t");
  strcpy(tab_map_string[48].c_reading_label, "Frequency phase r");
  strcpy(tab_map_string[49].c_reading_label, "Frequency phase s");
  strcpy(tab_map_string[50].c_reading_label, "Frequency phase t");
  strcpy(tab_map_string[51].c_reading_label, "NOT USED");

  //tab mappin central
  strcpy(tab_map_central[0].c_reading_label, "Global State");
  strcpy(tab_map_central[1].c_reading_label, "Inverter State");
  strcpy(tab_map_central[2].c_reading_label, "Channel 1 Dc/Dc State");
  strcpy(tab_map_central[3].c_reading_label, "Channel 2 Dc/Dc State");
  strcpy(tab_map_central[4].c_reading_label, "Alarm State");
  strcpy(tab_map_central[5].c_reading_label, "Input 1 Voltage");
  strcpy(tab_map_central[6].c_reading_label, "Input 1 Current");
  strcpy(tab_map_central[7].c_reading_label, "Input 1 Power");
  strcpy(tab_map_central[8].c_reading_label, "Grid Voltage Reading");
  strcpy(tab_map_central[9].c_reading_label, "Grid Current Reading");
  strcpy(tab_map_central[10].c_reading_label, "Grid Power Reading");
  strcpy(tab_map_central[11].c_reading_label, "Frequency Reading");
  strcpy(tab_map_central[12].c_reading_label, "DC/AC Conversion Efficiency");
  strcpy(tab_map_central[13].c_reading_label, "Inverter Temperature");
  strcpy(tab_map_central[14].c_reading_label, "Booster Temperature");
  strcpy(tab_map_central[15].c_reading_label, "Vbulk");
  strcpy(tab_map_central[16].c_reading_label, "Isolation Resistance (Riso)");
  strcpy(tab_map_central[17].c_reading_label, "Power Peak Today");
  strcpy(tab_map_central[18].c_reading_label, "Pin 1");
  strcpy(tab_map_central[19].c_reading_label, "Vbulk +");
  strcpy(tab_map_central[20].c_reading_label, "Vbulk -");
  strcpy(tab_map_central[21].c_reading_label, "Supervisor Temperature");
  strcpy(tab_map_central[22].c_reading_label, "Alim Temperature");
  strcpy(tab_map_central[23].c_reading_label, "Heak Sink Temperature");
  strcpy(tab_map_central[24].c_reading_label, "Temperature 1 ");
  strcpy(tab_map_central[25].c_reading_label, "Temperature 2");
  strcpy(tab_map_central[26].c_reading_label, "Temperature 3");
  strcpy(tab_map_central[27].c_reading_label, "Fan 1 Speed");
  strcpy(tab_map_central[28].c_reading_label, "Fan 2 Speed");
  strcpy(tab_map_central[29].c_reading_label, "Fan 3 Speed");
  strcpy(tab_map_central[30].c_reading_label, "Fan 4 Speed");
  strcpy(tab_map_central[31].c_reading_label, "Fan 5 Speed");
  strcpy(tab_map_central[32].c_reading_label, "Power Saturation limit (Der.)");
  strcpy(tab_map_central[33].c_reading_label, "Reference Ring Bulk");
  strcpy(tab_map_central[34].c_reading_label, "Vpanel micro");
  strcpy(tab_map_central[35].c_reading_label, "Grid Voltage neutral-phase");
  strcpy(tab_map_central[36].c_reading_label, "Grid Voltage phase r");
  strcpy(tab_map_central[37].c_reading_label, "Grid Voltage phase s");
  strcpy(tab_map_central[38].c_reading_label, "Grid Voltage phase t");
  strcpy(tab_map_central[39].c_reading_label, "Grid Current phase r");
  strcpy(tab_map_central[40].c_reading_label, "Grid Current phase s");
  strcpy(tab_map_central[41].c_reading_label, "Grid Current phase t");
  strcpy(tab_map_central[42].c_reading_label, "Frequency phase r");
  strcpy(tab_map_central[43].c_reading_label, "Frequency phase s");
  strcpy(tab_map_central[44].c_reading_label, "Frequency phase t");
  strcpy(tab_map_central[45].c_reading_label, "Daily Energy");
  strcpy(tab_map_central[46].c_reading_label, "Weekly Energy");
  strcpy(tab_map_central[47].c_reading_label, "Monthly Energy");
  strcpy(tab_map_central[48].c_reading_label, "Yearly Energy");
  strcpy(tab_map_central[49].c_reading_label, "366 Days Energy");
  strcpy(tab_map_central[50].c_reading_label, "Total Energy");
  strcpy(tab_map_central[51].c_reading_label, "Partial Energy");

  // init readings
  n_slaves = 1;
  strcpy(tag, iniparser_getstring(ini, "GLOBAL:SLAVES", "1"));
  i = 0;
  while (tag[i] != '\0')
  {
    if (tag[i] == ',') n_slaves++;
    i++;
  }
  readings = calloc(n_slaves, sizeof(reading_item));
  char *end_str;
  char *pch = strtok_r(tag, ",\r\n",&end_str);
  i = 0;
  while (pch != NULL)
  {

    char *end_token;
    char *token2 = strtok_r(pch, ":", &end_token);
    readings[i].c_slave = atoi(token2);
    token2 = strtok_r(NULL, ":", &end_token);
    strcpy(readings[i].c_type,token2);
    readings[i].c_offline = false;
    pch = strtok_r (NULL, ",\r\n",&end_str);
    i++;
  }

  return 0;
}

int read_aurora(uint8_t slave)
{
  char cmd[256], fname[64], um[8], id[64];
  float val;
  FILE *out;
  int i, j, k;
    float sum=0;
    int counter=0;
    float avg=0;
    int c,index2;
        float sz;

  // find index slave
  for (j = 0; j < n_slaves; j++)
    if (readings[j].c_slave == slave) break;



   // process
  sprintf(fname, "%s_%d", read_logpath,slave);

    if( access( lib_path, F_OK ) == -1 ) {
        sprintf(logString,"[read_aurora()] The aurora library does not exist at path %s",lib_path);
        writeLog(logString,1);
        return -1;
    }

  // run command
  if(strstr(readings[j].c_type,"S")!=NULL)//IF STRING
    sprintf(cmd, "%s -a %d -d 0 -D -3 -e -Y 6 -s %s > %s", lib_path, slave, device, fname);
  else
    sprintf(cmd, "%s -a %d -d 0 -D -3 -E 366 -Y 6 -N 1 -s %s > %s", lib_path, slave, device, fname);


    system(cmd);

    out = fopen(fname, "r");

    fseek(out, 0L, SEEK_END);
    sz = ftell(out);
    fseek(out, 0L, SEEK_SET);
    if (sz == 0) {

        sprintf(logString,"[read_aurora()] Aurora node %d offline",slave);
        writeLog(logString,1);
        return -1;

    }

  if (out == NULL) return -2;
  while (!feof(out))
  {

    memset(cmd, 0, 72);
    memset(id, 0, 64);
    fgets(cmd, 72, out);



    if ((strstr(cmd, "No response") != NULL) || (strstr(cmd, "ERROR:") != NULL))
    {
      sprintf(logString,"[read_aurora()] Aurora node %d offline",slave);
      writeLog(logString,1);
      readings[j].c_offline = true;
      return -1;
    }
    else
      readings[j].c_offline = false;

    if (strstr(cmd, "=") == NULL) continue;
    i = 0;
    while (cmd[i] != '=')
    {
      id[i] = cmd[i];
      i++;
    }
    sscanf(cmd+i, "= %f %s", &val, um);
    i = get_id_index(id, readings[j].c_type);
    if (i != -1)
    {

        readings[j].c_data[i] = val;

    }
  }
  fclose(out);
  if (debug)
  {
    if (readings[j].c_offline){
      printf("Slave %d is offline\n", slave);
      return -1;
    }
    else
    {

      for (k = 0; k < N_REGS; k++)
        printf("%d\t%f\n", k, readings[j].c_data[k]);
    }
  }

  //FILL THE MEMORIES WITH THE CONFIGURED CYCLES

  for(c=0;c<num_cycles;c++){

        index2=cycles[c].c_address;

        //FILL THE MEMORY AREAS
        sprintf(shm_read->data[c].uid,"%s",cycles[c].c_uid);

        sprintf(shm_read->data[c].c_read,"%f",readings[j].c_data[index2]);
        sprintf(shm_read->data[c].c_instant,"%f",readings[j].c_data[index2]);

        if(reset){
            sum=0;
            counter=0;
        }
        else{
            sum = atof(shm_read->data[c].c_sum);
            counter = shm_read->data[c].c_counter;
        }

        sum = sum + readings[j].c_data[index2];
        sprintf(shm_read->data[c].c_sum,"%f",sum);

        counter = counter + 1;
        shm_read->data[c].c_counter =  counter;

        avg = sum/counter;
        sprintf(shm_read->data[c].c_avg,"%f",avg);

        if(strcmp(cycles[c].c_store_type,"avg") == 0)
            sprintf(shm_read->data[c].c_store,"%s",shm_read->data[c].c_avg);

        if(strcmp(cycles[c].c_store_type,"instant") == 0)
            sprintf(shm_read->data[c].c_store,"%s",shm_read->data[c].c_instant);

        if(strcmp(cycles[c].c_store_type,"sum") == 0)
            sprintf(shm_read->data[c].c_store,"%s",shm_read->data[c].c_sum);

        shm_read->data[c].error=0;


  }

  return 1;

}


void au_init()
{
  FILE *log;
  int ret;
   int i;


	while (true)
	{

    log = fopen(read_logpath, "w");

    for (i = 0; i < n_slaves; i++)
    {


       usleep(cycletime * 1000);


      ret = read_aurora(readings[i].c_slave);

      if ((ret >= 0) && (log != NULL))
      {
        fprintf(log, "%s=%f\n", cycles[i].c_uid, readings[i].c_data);

      }

      if(ret<0)
        setError();




    }

    fclose(log);
    if (noloop) break;	// if noloop is given on the command line, exit
    usleep(cycletime * 10000);
	}
}



int get_id_index(char *id, char* type)
{
  int i;
  if(strstr(type,"S")!=NULL){
    for (i = 0; i < N_REGS; i++)
        if (strstr(id, tab_map_string[i].c_reading_label) != NULL) return i;
  }

  if(strstr(type,"C")!=NULL){
    for (i = 0; i < N_REGS; i++)
        if (strstr(id, tab_map_central[i].c_reading_label) != NULL) return i;
   }

  return -1;
}



void sigSegFault()
{
    sprintf(logString,"[main()] Aurora client  segmentation fault");
    writeLog(logString,1);
    exit(0);
}

void sigKill()
{
    sprintf(logString,"[main()] Aurora client  killed");
    writeLog(logString,1);
    exit(0);
}

void sigStop()
{
    sprintf(logString,"[main()] Aurora client stopped by user");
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



   sprintf(logString,"[main()] Aurora client start");
    writeLog(logString,2);



  // init mai thread
  au_init();


  return 0;
}
