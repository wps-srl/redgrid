/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Reads electricity meters with the IEC 62056-21 protocol.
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


#include "cSerial.h"
#include "cIEC62056.h"
#include "iniparser.h"
#include "shmlib.h"
#include "../shmlib/format_value.h"

//#include "utils.h"

//#define strchr(s, c) ((unsigned char const *)strchr((char const *)s, c))
//#define strstr(s, c) ((unsigned char const *)strstr((char const *)s, (char const *)c))

#define MAX_TCP_BUF 2048
#define MAX_SER_BUFFER 512

#define bool char
#define true 1
#define false 0

#define DATA_LEN 40960
#define ASCII_PROTOCOL 1
#define HDLC_PROTOCOL 2


// global values
dictionary *ini = NULL;


static int debug = 1;    // 0 or 1
static int cycletime = 1000; // milliseconds


static bool reset; //whether the shared memory to use is new or not, for loading the counters
static char uid[32];
static char read_logpath[128] = "/tmp/iec.log";
static char shmpath_read[128] = "/tmp";
char log_path[128];
int log_level=0;
char logString[400];

// values from rllib...
int num_cycles = 0;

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


char key_string[512];
shmstruct_read *shm_read;


static bool noloop;

// values for tty/
static char devicename[256] = "/dev/ttyS0";
static int baudrate = 9600;
static int bits = 8;
static int stopbits = 1;
static char parity = 0;
static char               rtscts                   = 0;
static int  timeout = 1000;
//static int              fTXContinueOnXoff           = 0;



int errno;

typedef struct
{
    char c_uid[16];
    char c_sn[16];    // meter serial number
    char c_obis_code[16];
    char c_data[128];
    int c_mode;
    double val, oldval;
    double c_corr, c_offset;
    char c_store_type[5]; //type of value to be stored [sum,instant,avg]

} cycle_line;


cycle_line cycles[512];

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


// --------------------------------------
int cp(const char *to, const char *from)
{
  int fd_to, fd_from;
  char buf[4096];
  ssize_t nread;
  int saved_errno;

  remove(to);   // DELETE PREVIOUS

  fd_from = open(from, O_RDONLY);
  if (fd_from < 0)
    return -1;

  fd_to = open(to, O_WRONLY | O_CREAT, 0744);
  if (fd_to < 0)
    goto out_error;

  while (nread = read(fd_from, buf, sizeof buf), nread > 0)
  {
    char *out_ptr = buf;
    ssize_t nwritten;

    do {
      nwritten = write(fd_to, out_ptr, nread);

      if (nwritten >= 0)
      {
        nread -= nwritten;
        out_ptr += nwritten;
      }
      else if (errno != EINTR)
      {
        goto out_error;
      }
    } while (nread > 0);
  }

  if (nread == 0)
  {
    if (close(fd_to) < 0)
    {
      fd_to = -1;
      goto out_error;
    }
    close(fd_from);

    /* Success! */
    return 0;
  }

  out_error:
  saved_errno = errno;

  close(fd_from);
  if (fd_to >= 0)
    close(fd_to);

  errno = saved_errno;
  return -1;
}


int open_connection()
{
    if (openDevice(devicename, baudrate, 1, rtscts, bits, stopbits, parity) < 0)
    {
        printf("ERROR: could not open serial=%s\n", devicename);
        printf("check if you have the necessary rights to open %s\n", devicename);
        sprintf(logString,"[open_connection()] Unable to open the serial port");
        writeLog(logString,1);
        return -1;
    }else
        printf("\n--->Connection to serial opened\n");
    return 0;
}

void close_connection()
{
    closeDevice();
}


static int init(int ac, char **av)
{
  char buf[16];
  const char *text;

  if (ac == 1)
  {
    printf("usage: %s inifile\n", av[0]);
    return -1;
  }

  ini = iniparser_load(av[1]);
  if (ini == NULL)
  {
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
  strcpy(read_logpath, iniparser_getstring(ini, "GLOBAL:READ_LOG_PATH", "/tmp/iec_srv.log"));
  strcpy(shmpath_read, iniparser_getstring(ini, "GLOBAL:SHM_READ_PATH", "/tmp/iec.shm"));
  sprintf(log_path,"%s",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));
  log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);
  // init tty variables
  if (strstr(iniparser_getstring(ini, "TTY:DEVICENAME", "/dev/ttyS0"), "/dev/tty") != NULL)
    strcpy(devicename, iniparser_getstring(ini, "TTY:DEVICENAME", "/dev/ttyS0"));
  else
  {
    char tlink0[256] = {'\0'};
    char tlink1[256] = {'\0'};
    strcpy(tlink0, "/dev/serial/by-id/");
    strcat(tlink0, iniparser_getstring(ini, "TTY:DEVICENAME", "/dev/ttyS0"));
    if (readlink(tlink0, tlink1, sizeof(tlink1)) > 0)
    {
      char tlink2[256] = { '\0'};
      sscanf(tlink1, "../../%s", tlink2);
      strcpy(devicename, "/dev/");
      strcat(devicename, tlink2);
    }
    else return -1;
  }

  baudrate = iniparser_getint(ini, "TTY:BAUDRATE", 9600);


  text = iniparser_getstring(ini, "TTY:PARITY", "NONE");
  if (strcmp(text, "EVEN") == 0)  parity = 'E';
  else if(strcmp(text, "ODD")  == 0)  parity = 'O';
  else parity = 'N';

  bits = iniparser_getint(ini, "TTY:BITS", 1);

  stopbits = iniparser_getint(ini, "TTY:STOPBITS", 1);

  timeout = iniparser_getint(ini, "TTY:TIMEOUT", 1000);

  num_cycles = iniparser_getint(ini, "GLOBAL:N_CYCLES", 0);
  if(num_cycles <= 0)
  {
    if (debug) printf("num_cycles=%d <= 0\n", num_cycles);
    return -1;
  }
  if (debug) printf("num_cycles=%d\n", num_cycles);


     if( access( shmpath_read, F_OK ) != -1 ) {
            reset=false;
        } else {
            reset=true;
        }

     sprintf(key_string,"%s", shmpath_read);
     shm_read = create_shm(key_string, sizeof(shmstruct_read));
     shm_read->n_data = num_cycles;


  int i;
  for (i = 0; i < num_cycles; i++)
  {

        sprintf(buf, "R%d:ID", i+1);
        // uid
        strcpy(cycles[i].c_uid, iniparser_getstring(ini, buf, ""));

        sprintf(buf, "R%d:SN", i+1);
        // sn
        strcpy(cycles[i].c_sn, iniparser_getstring(ini, buf, ""));

        sprintf(buf, "R%d:OBIS_CODE", i+1);
        // obis code
        strcpy(cycles[i].c_obis_code, iniparser_getstring(ini, buf, ""));

         sprintf(buf, "R%d:MODE", i+1);
        // mode
        cycles[i].c_mode = iniparser_getint(ini, buf, 0);

        sprintf(buf, "R%d:CORR", i+1);
        // correction
        cycles[i].c_corr = iniparser_getdouble(ini, buf, 1);


        sprintf(buf, "R%d:OFFSET", i+1);
        // offset
        cycles[i].c_offset = iniparser_getdouble(ini, buf, 0);

        cycles[i].val=0;
        cycles[i].oldval=0;

        sprintf(buf, "R%d:STORE", i+1);
        strcpy(cycles[i].c_store_type, iniparser_getstring(ini, buf, "instant"));

  }

    if (debug) printf("%s starting with debug=%d cycletime=%d ok\n",
                    av[0],                debug,   cycletime );

  return 0;
}




static int meterCycle(cycle_line *cl, int index)
{
	int ret = -1;

	printf("---------------\n");

	if (debug) printf("meter Request: obis=%s sn=%s ", cl->c_obis_code, cl->c_sn);
	     ret =  meter_query(cl,index);

	usleep(1000);

	if (ret == -1){
        sprintf(logString,"[meterCycle()] Error reading obis code %s on meter %s",cl->c_obis_code, cl->c_sn);
        writeLog(logString,1);
	}


	if (debug) printf("meter Response: ret=%s obis=%s sn=%s \n", cl->c_data, cl->c_obis_code, cl->c_sn);

	printf("---------------\n");
	return ret;
}




int meter_query(cycle_line *cl, int index)
{
	char data[DATA_LEN] = {0};
	char dataRisp[DATA_LEN] = {0};
	int wb = 0, rb = 0;
	char ack[6] = {0x6,0x30,0x35,0x30,0xD,0xA};
	char req[32];
	int bytes_read = 0;
	int k=0;
    bool data_read=false;
    char read[128];
    double sum=0;
    int counter=0;
    double avg=0;

    strcpy(req, "/?");
    if (strcmp(cl->c_sn, "0") != 0) strcat(req, cl->c_sn);
    strcat(req, "!\r\n\0");
    printf("\n-->sending request %s to %s...\n", req, cl->c_sn);

	switch (cl->c_mode)
	{
		case 0:

			wb = send_serial(req);
			if (wb > 0)
			{
				printf("-->OK\n<--receiving response...\n");
				rb = read_serial(data, DATA_LEN, timeout);

				if (rb > 0)
				{
					printf("<--OK - response size: %d\n", rb);
					data_read=true;
					usleep(200);
					printf("-->sending ACK...\n");
					wb = send_serial(ack);
					if (wb > 0)
					{
						printf("-->OK\n");
						read_serial(dataRisp, DATA_LEN,timeout) ;
					}
				}else printf ("<--alert: no response\n");
			}
			break;

		case 1:
             printf("Mode 1\n");
			for (k=0; k<8; k++)
			{
				send_serial("\0");
				usleep(50);
			}
			usleep(1600);
			wb = send_serial(req);
			usleep(1600);
			if (wb > 0)
			{
				printf("OK\nreceiving response... ");
				rb = read_serial(data, DATA_LEN, timeout);
				if (rb > 0)
				{
					printf("OK\nresponse: %s\n", data);
					data_read=true;
					//Sleep(100);
					printf("\nsending ACK... ");
					wb = send_serial(ack);
					if (wb > 0)
					{
						printf("OK\n");
                        rb = read_serial(data, DATA_LEN, timeout);
					}
				}
			}
			break;

		case 2:		// actaris
             printf("Mode 2\n");
			wb = send_serial(req);
			//rlsleep(200);
			if (wb > 0)
			{
				printf("OK\nreceiving response... ");
				rb = read_serial(data, DATA_LEN, timeout);
				if (rb > 0)
				{
					printf("OK\nresponse: %s\n", data);
					data_read=true;
					for (k = 0; k < 64; k++) data[k] = 0;
					printf("\nsending ACK... ");
					usleep(200);
					wb = send_serial("ACK060\r\n");
					//wb = cs->send(ack);
					if (wb > 0)
					{
						printf("OK\n");
						rb = read_serial(data, DATA_LEN, timeout);
					}
					printf("resp: %s\n", data);

				}
			}
			break;

			case 3:     // variable speed
                 printf("Mode 3\n");
                wb = send_serial(req);
                if (wb > 0)
                {
                    printf("OK\nreceiving response... ");
                    rb = read_serial(data, DATA_LEN, timeout);
                    if (rb > 0)
                    {
                        printf("OK\nresponse: %s\n", data);
                        //Sleep(100);
                        ack[2] = data[4];
                        printf("\nsending ACK... ");
                        wb = send_serial(ack);
                        if (wb > 0)
                        {
                            usleep(1000);
                            switch (data[4])
                            {
                                case '0':
                                    set_baudrate(CBR_300);
                                break;
                                case '1':
                                    set_baudrate(CBR_600);
                                break;
                                case '2':
                                    set_baudrate(CBR_1200);
                                break;
                                case '3':
                                    set_baudrate(CBR_2400);
                                break;
                                case '4':
                                    set_baudrate(CBR_4800);
                                break;
                                case '5':
                                    set_baudrate(CBR_9600);
                                break;
                                case '6':
                                    set_baudrate(CBR_19200);
                                break;
                                default:
                                    set_baudrate(CBR_9600);
                                break;
                            }
                            if (data[0] == '/')
                            {
                                printf("OK. Reading data...\n");
                                rb = read_serial(data, DATA_LEN, timeout);
                            }
                            else rb = -1;

                            if (rb > 0)
                            {
                                data_read = true;
                                bytes_read = rb;
                            }
                            else
                            {
                                data_read = false;
                                bytes_read = 0;
                            }
                            //reset_baudrate();
                        }
                    }
                }
			break;
	}


    if(data_read){
        get_obis_value(data,cl->c_obis_code,cl->c_data);


        if(isdigit(*cl->c_data)){
            sprintf(read,"%s",cl->c_data);
            cl->val=(atof(cl->c_data)*cl->c_corr)+cl->c_offset;
            if(cl->oldval!=0 && abs(cl->val-cl->oldval)>500){
                format_value(cl->c_data, cl->oldval);
            }else{
                format_value(cl->c_data, cl->val);
                cl->oldval=cl->val;
            }
        }else{
            if(debug)printf("NODIGIT-->%f %f \n",cl->oldval, cl->val);
            sprintf(logString,"[meter_query()] The obis code %s read from meter %s is not a number",cl->c_obis_code, cl->c_sn);
            writeLog(logString,1);
            format_value(cl->c_data, cl->oldval);

        }

        if(debug)printf("RESULT-->%f %f %s\n",cl->oldval, cl->val, cl->c_data);

        //FILL THE MEMORY AREAS
        sprintf(shm_read->data[index].uid,"%s",cycles[index].c_uid);

        sprintf(shm_read->data[index].c_read,"%s",read);
        sprintf(shm_read->data[index].c_instant,"%s",cl->c_data);

        if(reset){
            sum=0;
            counter=0;
        }
        else{
            sum = atof(shm_read->data[index].c_sum);
            counter = shm_read->data[index].c_counter;
        }

        sum = sum + cl->val;
        format_value(shm_read->data[index].c_sum, sum);

        counter = counter + 1;
        shm_read->data[index].c_counter =  counter;

        avg = sum/counter;
        format_value(shm_read->data[index].c_avg, avg);

        if(strcmp(cycles[index].c_store_type,"avg") == 0)
            sprintf(shm_read->data[index].c_store,"%s",shm_read->data[index].c_avg);

        if(strcmp(cycles[index].c_store_type,"instant") == 0)
            sprintf(shm_read->data[index].c_store,"%s",shm_read->data[index].c_instant);

        if(strcmp(cycles[index].c_store_type,"sum") == 0)
            sprintf(shm_read->data[index].c_store,"%s",shm_read->data[index].c_sum);

        shm_read->data[index].error=0;


    }else
        return -1;

	return bytes_read;
}


void meter_init()
{

  FILE *log;
  char logpath_tmp[128];
  char logpath_tmp_string[128];
  int ret, i;
  sprintf(logpath_tmp,"%s.0",read_logpath);
  sprintf(logpath_tmp_string,"Writing log to: %s.0",read_logpath);
  puts(logpath_tmp_string);
	while (true)
	{
    log = fopen(logpath_tmp, "w");
    for (i = 0; i < num_cycles; i++)
    {
      usleep(cycletime * 1000);


      ret = meterCycle(&cycles[i], i);
      if ((ret >= 0) && (log != NULL))
      {
        fprintf(log, "%s=%s\n", cycles[i].c_uid, cycles[i].c_data);
      }
    }

    fclose(log);
    cp(read_logpath, logpath_tmp);
    if (noloop) break;	// if noloop is given on the command line, exit
    usleep(cycletime * 1000);
	}
}


int get_id_index(char *id, cycle_line *c, int nc)
{
  int i;
  for (i = 0; i < nc; i++)
    if (strcmp(id, c[i].c_uid) == 0) return i;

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

void sigQuit()
{
  printf("quit!\n");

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
  open_connection();

  meter_init();


  return 0;
}
