/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Reads and writes Modbus RTU devices on a serial line.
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

#include "modbus.h"
#include "iniparser.h"
#include "shmlib.h"
#include "../shmlib/format_value.h"
#include "utils.h"

//#define strchr(s, c) ((unsigned char const *)strchr((char const *)s, c))
//#define strstr(s, c) ((unsigned char const *)strstr((char const *)s, (char const *)c))

#define MAX_TCP_BUF 2048
#define MAX_SER_BUFFER 512



// global values
dictionary *ini = NULL;


static int debug = 1;    // 0 or 1
static int cycletime = 1000; // milliseconds
static int responsetimeout = 1000; // milliseconds
static int use_socket = 1;
static int n_poll_slave = 1;    // poll always
static int n_poll_reset = 1;    // poll always
static char uid[32];
static char read_logpath[128] = "/tmp/mb_rtu_srv.log";
static char shmpath_read[128] = "/tmp";
static char shmpath_write[128] = "/tmp";
static char meter_path[128] = "/tmp";
static int acquisition_time=0;
int num_cycles = 0;
int num_w_cycles = 0;
int num_r_cycles = 0;
int num_slaves=0;
static int n_poll_tries = 1;
static bool noloop;
static bool reset; //whether the shared memory to use is new or not, for loading the counters
// values for tty/
static char devicename[256] = "/dev/ttyS0";
static int baudrate = 9600;
static int bits = 8;
static int stopbits = 1;
static char parity = 0;
static int modbus_idletime = (4*1000)/96;

modbus_t *ctx;
int errno;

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

char key_string[512];
shmstruct_read *shm_read;
shmstruct_write *shm_write;

char log_path[128];
int log_level=0;
char logString[400];

typedef struct    // MODBUS READING DATA STRUCTURE, contains the fields for both RTU and TCP
{
    char c_uid[64];
    uint8_t c_slave;
    uint8_t c_function, c_n_reg;
    uint16_t c_start_adr;
    char c_type[5];
     char c_slave_label[32];
    double c_corr, c_offset;
    double c_data[32];   // last reading array
    uint8_t c_n_data;   // number of readings
    uint16_t c_value;   // value to write
    double c_meter;
    char c_store_type[10]; //type of value to be stored [sum,instant,avg]
    char c_corr_read[16];
    uint8_t c_negative;
} cycle_line;

typedef struct
{
   char m_slave_label[32];
   uint8_t m_slave;
   uint8_t m_function, m_n_reg;
   uint16_t m_start_adr,m_offset;
   uint16_t m_data[256];
   int slave_error;
   int m_zero_based;   // 1: the first register is number 1 in the configuration and 0 on the wire

} modbus_line;

cycle_line cycles[512];
cycle_line cycles_w[512];
modbus_line modbus_slaves[512];


const char type_bool[5] = "b";	// bool 8 bit
const char type_word[5] = "w";	// word 16 bit
const char type_int[5] = "i";		// come w
const char type_uword[5] = "uw";		// unsigned w
const char type_uint[5] = "ui";		// unsigned w
const char type_word_sb[5] = "wb";	// swap bytes
const char type_uword_sb[5] = "uwb";	// swap bytes
const char type_int_sb[5] = "ib";	// swap bytes
const char type_uint_sb[5] = "uib";	// swap bytes

const char type_ulong[5] = "ul";	// ulong 32 bit
const char type_ulong_sw[5] = "ulw";	// swap words
const char type_ulong_sb[5] = "ulb";	// swap bytes
const char type_ulong_sw_sb[5] = "ulwb";	// swap words, swap bytes

const char type_long[5] = "l";	// long 32 bit
const char type_long_sw[5] = "lw";	// swap words
const char type_long_sb[5] = "lb";	// swap bytes
const char type_long_sw_sb[5] = "lwb";	// swap words, swap bytes

const char type_float[5] = "f";		// float 32 bit
const char type_float_sw[5] = "fw";	// swap words
const char type_float_sb[5] = "fb";	// swap bytes
const char type_float_sw_sb[5] = "fwb";	// swap words, swap bytes

const char type_double[5] = "d";	// float 64 bit
const char type_double_sw[5] = "dw";	// swap words
const char type_double_sb[5] = "db";	// swap bytes
const char type_double_sw_sb[5] = "dwb";	// swap words, swap bytes

const char type_string[5] = "s";	// string type NOT HANDLED YET
const char type_string2double[5] = "sd";	// string type to convert to float


void setError(){

    int c=0;

    for(c=0;c<num_r_cycles;c++){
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

void read_file_meter (i){

    FILE *fInt;
    char path_int[64];
    char line[64];

    sprintf(path_int,"%s/i_int%d.mtr",meter_path,i);
    fInt=fopen(path_int, "a+");

    if( fInt == NULL )
    {
         cycles[i].c_meter = 0;
    }else
    {
          fgets ( line, sizeof line, fInt );
          fputs ( line, stdout );
          if(strcmp(line,"nan")!=0)
            cycles[i].c_meter = atof(line);
          else
            cycles[i].c_meter = 0;
    }
}


void write_file_meter (i){

    FILE *fInt;
    char path_int[64];
//    char line[64];

    sprintf(path_int,"%s/i_int%d.mtr",meter_path,i);

    fInt=fopen(path_int, "w");

    fprintf(fInt,"%f",cycles[i].c_meter);

    fclose(fInt);


}

void calc_meter (i){

    double pow=0;
    double temp_fatt=0;
    double energy=0;

    temp_fatt=(double)acquisition_time/3600;
    pow=atof(shm_read->data[i].c_instant);
    energy = pow*temp_fatt;
    cycles[i].c_meter = cycles[i].c_meter + energy;

    sprintf(shm_read->data[i].c_instant,"%.4f",cycles[i].c_meter);
    sprintf(shm_read->data[i].c_store,"%.4f",cycles[i].c_meter);


    write_file_meter(i);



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


int open_connection_rtu()
{
   // struct timeval response_timeout;
	ctx = modbus_new_rtu(devicename, baudrate, parity, bits, stopbits);

    //response_timeout.tv_sec = responsetimeout;
   // response_timeout.tv_usec = 0;
    //modbus_set_response_timeout(ctx, &response_timeout);

   // modbus_set_byte_timeout(ctx, &response_timeout);

	if (ctx == NULL)
	{
		writeLog("[open_connection_rtu()] Unable to create the libmodbus context",1);
        fprintf(stderr, "Unable to create the libmodbus context\n");
		return -1;
	}
	int r = modbus_connect(ctx);

	//if (debug) printf("mode= %d\n", modbus_rtu_get_serial_mode(ctx));
	//struct timeval tout;
	//modbus_get_byte_timeout(ctx, &tout);
	//if (debug) printf("timeout= %l %l\n", tout.tv_sec, tout.tv_usec);

	if (r == -1)
	{
        writeLog("[open_connection_rtu()] Connection modbus failed",1);
		fprintf(stderr, "Connection failed: %s\n", modbus_strerror(errno));
		modbus_free(ctx);
		ctx = NULL;
		setError();
		return -1;
	}
	return 0;
}

void close_connection()
{
  if (ctx != NULL)
  {
    modbus_close(ctx);
    modbus_free(ctx);
    ctx = NULL;
  }
}

int flush_connection()
{
	return modbus_flush(ctx);
}

static int init(int ac, char **av)
{
  char buf[16];
  char tag[64];
  const char *text;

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
  responsetimeout = iniparser_getint(ini, "GLOBAL:RESPONSETIMEOUT", 1000);
  n_poll_slave = iniparser_getint(ini, "GLOBAL:N_POLL_SLAVE", 3);
  n_poll_tries = iniparser_getint(ini, "GLOBAL:N_POLL_TRIES", 3);
  n_poll_reset = iniparser_getint(ini, "GLOBAL:N_POLL_RESET", 3);
  strcpy(uid, iniparser_getstring(ini, "GLOBAL:ID_NODE", "NULL"));
  strcpy(read_logpath, iniparser_getstring(ini, "GLOBAL:READ_LOG_PATH", "/tmp/mb_rtu_srv.log"));
  strcpy(shmpath_read, iniparser_getstring(ini, "GLOBAL:SHM_READ_PATH", "/tmp/mb.shm"));
  strcpy(shmpath_write, iniparser_getstring(ini, "GLOBAL:SHM_WRITE_PATH", "/tmp/mb.shm"));
  sprintf(log_path,"%s",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));
  sprintf(meter_path,"%s",iniparser_getstring(ini, "GLOBAL:METER_PATH", NULL));
  acquisition_time = iniparser_getint(ini, "GLOBAL:ACQUISITION_TIME", 1);


   log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);

  // init tty variables
  if (strstr(iniparser_getstring(ini, "TTY:DEVICENAME", "/dev/ttyS0"), "/dev/tty") != NULL){
    strcpy(devicename, iniparser_getstring(ini, "TTY:DEVICENAME", "/dev/ttyS0"));
    printf ("Get device name in tty");
  }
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
    else {
            printf("Error in get devicename");
            return -1;
            };
  }

  baudrate = iniparser_getint(ini, "TTY:BAUDRATE", 9600);
  if (baudrate == 300) modbus_idletime = (4*1000)/3;
  if (baudrate == 600) modbus_idletime = (4*1000)/6;
  if (baudrate == 1200) modbus_idletime = (4*1000)/12;
  if (baudrate == 1800) modbus_idletime = (4*1000)/18;
  if (baudrate == 2400) modbus_idletime = (4*1000)/24;
  if (baudrate == 4800) modbus_idletime = (4*1000)/48;
  if (baudrate == 9600) modbus_idletime = (4*1000)/96;
  if (baudrate == 19200) modbus_idletime = (4*1000)/192;
  if (baudrate == 38400) modbus_idletime = (4*1000)/384;
  if (baudrate == 57600) modbus_idletime = (4*1000)/576;
  if (baudrate == 115200) modbus_idletime = (4*1000)/1152;

  text = iniparser_getstring(ini, "TTY:PARITY", "NONE");
  if (strcmp(text, "EVEN") == 0)  parity = 'E';
  else if(strcmp(text, "ODD")  == 0)  parity = 'O';
  else parity = 'N';

  bits = iniparser_getint(ini, "TTY:BITS", 1);

  stopbits = iniparser_getint(ini, "TTY:STOPBITS", 1);

  num_cycles = iniparser_getint(ini, "GLOBAL:N_CYCLES", 0);
  if(num_cycles <= 0)
  {
    if (debug) printf("num_cycles=%d <= 0\n", num_cycles);
    return -1;
  }
  if (debug) printf("num_cycles=%d\n", num_cycles);



  num_slaves = iniparser_getint(ini, "GLOBAL:N_SLAVES", 0);
  if(num_slaves <= 0)
  {
    if (debug) printf("num_slaves=%d <= 0\n", num_slaves);
    return -1;
  }
  if (debug) printf("num_slaves=%d\n", num_slaves);


  num_w_cycles = iniparser_getint(ini, "GLOBAL:N_W_CYCLES", 0);
  if (num_w_cycles <= 0)
  {
    if (debug) printf("num_w_cycles=%d <= 0\n", num_w_cycles);
    //return -1;
  }
  if (debug) printf("num_w_cycles=%d\n", num_w_cycles);


  num_r_cycles = iniparser_getint(ini, "GLOBAL:N_R_CYCLES", 0);
  if (num_r_cycles <= 0)
  {
    if (debug) printf("num_r_cycles=%d <= 0\n", num_r_cycles);
    //return -1;
  }
  if (debug) printf("num_r_cycles=%d\n", num_r_cycles);

  if (debug) printf("%s starting with debug=%d cycletime=%d use_socket=%d n_poll_slave=%d\n",
                    av[0],                debug,   cycletime,   use_socket, n_poll_slave);


    //INITIALIZE THE SHARED MEMORY FOR READS
    if( access( shmpath_read, F_OK ) != -1 ) {
            reset=false;
     } else {
            reset=true;
    }

    //printf("Size1:%d\n\n",sizeof(shmstruct_read));


     sprintf(key_string,"%s", shmpath_read);
     shm_read = create_shm(key_string, sizeof(shmstruct_read));
     shm_read->n_data = num_r_cycles;



    //INITIALIZE THE SHARED MEMORY FOR WRITES
     sprintf(key_string,"%s", shmpath_write);
     shm_write = create_shm(key_string, sizeof(shmstruct_write));
     // Mark every write as done when the memory is new (it would send commands
     // nobody asked for) or when the service starts in loop mode (it would send
     // old commands). In noloop mode pending writes are the ones to execute.
     if (!noloop || shm_write->n_data == 0)
     {
         int k;
         for (k = 0; k < 256; k++)
             shm_write->data[k].c_done = 1;
     }
     shm_write->n_data = num_w_cycles;


  int i, ir = 0, iw = 0;
  for (i = 0; i < num_cycles; i++)
  {
    sprintf(buf, "R%d", i+1);

    // function
    sprintf(tag, "%s:%s", buf, "FUN");
    uint8_t fn = (uint8_t)iniparser_getint(ini, tag, 0);

    if ((fn == 5) || (fn == 6))   // write?
    {
      // function
      cycles_w[iw].c_function = fn;

      // uid
      sprintf(tag, "%s:%s", buf, "PORT");
      strcpy(cycles_w[iw].c_uid, iniparser_getstring(ini, tag, "NULL"));

      // n reg
      sprintf(tag, "%s:%s", buf, "N_REG");
      cycles_w[iw].c_n_reg = (uint8_t)iniparser_getint(ini, tag, 0);


      // device address, used only when SLAVE_LABEL is missing
      sprintf(tag, "%s:%s", buf, "SLAVE");
      cycles_w[iw].c_slave = (uint8_t)iniparser_getint(ini, tag, 0);
      sprintf(tag, "%s:%s", buf, "SLAVE_LABEL");
      strcpy(cycles_w[iw].c_slave_label, iniparser_getstring(ini, tag, "NULL"));


      // start adr
      sprintf(tag, "%s:%s", buf, "START_ADR");
      cycles_w[iw].c_start_adr = (uint16_t)iniparser_getint(ini, tag, 0);
      // type
      sprintf(tag, "%s:%s", buf, "DATA");
      strcpy(cycles_w[iw].c_type, iniparser_getstring(ini, tag, "uw"));

      // corr
      sprintf(tag, "%s:%s", buf, "CORR");
      cycles_w[iw].c_corr = (double)iniparser_getdouble(ini, tag, 1.0);

      // offset
      sprintf(tag, "%s:%s", buf, "OFFSET");
      cycles_w[iw].c_offset = (double)iniparser_getdouble(ini, tag, 0.0);

      sprintf(tag, "%s:%s", buf, "VALUE");
      cycles_w[iw].c_value = (uint16_t)iniparser_getint(ini, tag, 1);

      cycles_w[iw].c_n_data = 0;
      int ic;
      for (ic = 0; ic < 32; ic++)
        cycles_w[iw].c_data[ic] = NAN;

      iw++;
    }
    else if ((fn >= 1) && (fn <= 4))  // read?
    {
      // function
      cycles[ir].c_function = fn;


      // uid
      sprintf(tag, "%s:%s", buf, "PORT");
      strcpy(cycles[ir].c_uid, iniparser_getstring(ini, tag, "NULL"));

      // n reg
      sprintf(tag, "%s:%s", buf, "N_REG");
      cycles[ir].c_n_reg = (uint8_t)iniparser_getint(ini, tag, 0);


      //sprintf(tag, "%s:%s", buf, "SLAVE");
      //cycles[ir].c_slave = (uint8_t)iniparser_getint(ini, tag, 0);

      sprintf(tag, "%s:%s", buf, "SLAVE_LABEL");
      strcpy(cycles[ir].c_slave_label, iniparser_getstring(ini, tag, "NULL"));

      // start adr
      sprintf(tag, "%s:%s", buf, "START_ADR");
      cycles[ir].c_start_adr = (uint16_t)iniparser_getint(ini, tag, 0);
      //cycles[ir].c_start_adr = cycles[ir].c_start_adr - 1;
      cycles[ir].c_start_adr = cycles[ir].c_start_adr;

      // type
      sprintf(tag, "%s:%s", buf, "DATA");
      strcpy(cycles[ir].c_type, iniparser_getstring(ini, tag, "uw"));

      // corr
      sprintf(tag, "%s:%s", buf, "CORR");
      cycles[ir].c_corr = (double)iniparser_getdouble(ini, tag, 1.0);

      // offset
      sprintf(tag, "%s:%s", buf, "OFFSET");
      cycles[ir].c_offset = (double)iniparser_getdouble(ini, tag, 0.0);

      //store type
      sprintf(tag, "%s:%s", buf, "STORE");
      strcpy(cycles[ir].c_store_type, iniparser_getstring(ini, tag, "instant"));

      //corr other read
      sprintf(tag, "%s:%s", buf, "CORR_READ");
      strcpy(cycles[ir].c_corr_read, iniparser_getstring(ini, tag, "none"));

      // negative values allowed?
      sprintf(tag, "%s:%s", buf, "NEGATIVE");
      cycles[ir].c_negative = (uint8_t)iniparser_getint(ini, tag, 0);

      cycles[ir].c_n_data = 0;

      if(strcmp(cycles[ir].c_store_type,"meter") == 0)
        read_file_meter(ir);

       //sprintf(cycles[ir].shmdata.uid, "%s", cycles[ir].c_uid);
        //     shm->data[ir] = cycles[ir].shmdata;


      int ic;
      for (ic = 0; ic < 32; ic++)
        cycles[ir].c_data[ic] = NAN;

      ir++;
    }

  }

   int m=0;
   for(m=0;m<num_slaves;m++){

      sprintf(buf, "SLAVE%d", m+1);

      sprintf(tag, "%s:%s", buf, "SLAVE_ADR");
      modbus_slaves[m].m_slave = (uint8_t)iniparser_getint(ini, tag, 0);

      sprintf(tag, "%s:%s", buf, "START_ADR");
      modbus_slaves[m].m_start_adr = (uint16_t)iniparser_getint(ini, tag, 0);
      modbus_slaves[m].m_offset =  modbus_slaves[m].m_start_adr;

      sprintf(tag, "%s:%s", buf, "TOT_REG");
      modbus_slaves[m].m_n_reg = (uint8_t)iniparser_getint(ini, tag, 0);

      sprintf(tag, "%s:%s", buf, "ZERO_BASED");
      if(strcmp(iniparser_getstring(ini, tag, "YES"),"YES")==0){
        modbus_slaves[m].m_start_adr = modbus_slaves[m].m_start_adr-1;
        modbus_slaves[m].m_zero_based = 1;
        //modbus_slaves[m].m_offset = modbus_slaves[m].m_offset -1;
      }

      modbus_slaves[m].slave_error=0;


      sprintf(tag, "%s:%s", buf, "FUN");
      modbus_slaves[m].m_function = (uint8_t)iniparser_getint(ini, tag, 0);

      sprintf(modbus_slaves[m].m_slave_label,"%s",buf);

      int d=0;
      for(d=0;d<256;d++){
        modbus_slaves[m].m_data[d]=NAN;
      }


   }

   open_connection_rtu();

  return 0;
}

void conv_string_type_corr(uint16_t *data, char *type, double corr, double offs, char *svb, char *readval)
{
	uint16_t swap1, swap2, swap3, swap4;

	swap1 = data[0];
	swap2 = data[1];
	swap3 = data[2];
	swap4 = data[3];

	if (strcmp(type,type_uword)==0 || strcmp(type,type_uint)==0){
		format_value(svb, corr*swap1 + offs);
		format_value(readval, (double)swap1);
	}

	if (strcmp(type,type_word)==0 || strcmp(type,type_int)==0 || strcmp(type,type_bool)==0){
		format_value(svb, corr*(int16_t)swap1 + offs);
        format_value(readval, (double)swap1);
    }

	if (strcmp(type,type_float)==0){
		format_value(svb, corr*do_float(swap1, swap2, false, false) + offs);
        format_value(readval, (double)do_float(swap1, swap2, false, false));
	}

	if (strcmp(type,type_float_sw)==0){
		format_value(svb, corr*do_float(swap1, swap2, true, false) + offs);
        format_value(readval, (double)do_float(swap1, swap2, true, false));
	}

	if (strcmp(type,type_float_sb)==0){
		format_value(svb, corr*do_float(swap1, swap2, false, true) + offs);
		format_value(readval, (double)do_float(swap1, swap2, false, true));
	}

	if (strcmp(type,type_float_sw_sb)==0){
		format_value(svb, corr*do_float(swap1, swap2, true, true) + offs);
		format_value(readval, (double)do_float(swap1, swap2, true, true));
	}

	if (strcmp(type,type_long)==0){
		format_value(svb, corr*(long)do_long(swap1, swap2, false, false) + offs);
		format_value(readval, (double)do_long(swap1, swap2, false, false));
	}

	if (strcmp(type,type_long_sw)==0){
		format_value(svb, corr*(long)do_long(swap1, swap2, true, false) + offs);
		format_value(readval, (double)do_long(swap1, swap2, true, false));
	}

	if (strcmp(type,type_long_sb)==0){
		format_value(svb, corr*(long)do_long(swap1, swap2, false, true) + offs);
		format_value(readval, (double)do_long(swap1, swap2, false, true));
	}

	if (strcmp(type,type_long_sw_sb)==0){
		format_value(svb, corr*(long)do_long(swap1, swap2, true, true) + offs);
        format_value(readval, (double)do_long(swap1, swap2, true, true));
	}

	if (strcmp(type,type_ulong)==0){
		format_value(svb, corr*(unsigned long)do_ulong(swap1, swap2, false, false) + offs);
		format_value(readval, (double)(unsigned long)do_ulong(swap1, swap2, false, false));
	}

	if (strcmp(type,type_ulong_sw)==0){
		format_value(svb, corr*(unsigned long)do_ulong(swap1, swap2, true, false) + offs);
        format_value(readval, (double)(unsigned long)do_ulong(swap1, swap2, true, false));
	}

	if (strcmp(type,type_ulong_sb)==0){
		format_value(svb, corr*(unsigned long)do_ulong(swap1, swap2, false, true) + offs);
		format_value(readval, (double)(unsigned long)do_ulong(swap1, swap2, false, true));
	}

	if (strcmp(type,type_ulong_sw_sb)==0){
		format_value(svb, corr*(unsigned long)do_ulong(swap1, swap2, true, true) + offs);
		format_value(readval, (double)(unsigned long)do_ulong(swap1, swap2, true, true));
	}

	if (strcmp(type,type_double)==0){
		format_value(svb, corr*do_double(swap1, swap2, swap3, swap4, false, false) + offs);
		format_value(readval, (double)do_double(swap1, swap2, swap3, swap4, false, false));
	}

	if (strcmp(type,type_double_sw)==0){
		format_value(svb, corr*do_double(swap1, swap2, swap3, swap4, true, false) + offs);
		format_value(readval, (double)do_double(swap1, swap2, swap3, swap4, true, false));
	}

	if (strcmp(type,type_double_sb)==0){
		format_value(svb, corr*do_double(swap1, swap2, swap3, swap4, false, true) + offs);
		format_value(readval, (double)do_double(swap1, swap2, swap3, swap4, false, true));
	}

	if (strcmp(type,type_double_sw_sb)==0){
		format_value(svb, corr*do_double(swap1, swap2, swap3, swap4, true, true) + offs);
        format_value(readval, (double)do_double(swap1, swap2, swap3, swap4, true, true));
	}

}

void uint8_to_uint16(uint16_t *data16,uint8_t *data8)
{
  int i;
  for (i = 0; i < 256; i++)
    data16[i] = data8[i];
}

static void modbusReadSlaves()
{
	int ret = -1;
	uint8_t data2[256];
    int m=0;
    int dx=0;
	for(m=0;m<num_slaves;m++){
        int n=0;
        modbus_slaves[m].slave_error=0;
        for (n = 0; n < n_poll_tries; n++)
        {
            if (debug) printf("modbus Request: slave=%d function=%d start_adr=%d num_register=%d\n", modbus_slaves[m].m_slave , modbus_slaves[m].m_function , modbus_slaves[m].m_start_adr, modbus_slaves[m].m_n_reg);
            if (modbus_set_slave(ctx, modbus_slaves[m].m_slave) == -1)
            {
                sprintf(logString,"[modbusCycle()] Modbus set slave error on slave %d: %s",modbus_slaves[m].m_slave, modbus_strerror(errno));
                writeLog(logString,1);
                fprintf(stderr, "%s\n", modbus_strerror(errno));
                modbus_slaves[m].slave_error=1;
                int d=0;
                for(d=0;d<256;d++){
                    modbus_slaves[m].m_data[d]=NAN;
                }
            }



                switch (modbus_slaves[m].m_function)
                {
                    case 1:
                        ret =  modbus_read_bits(ctx, modbus_slaves[m].m_start_adr, 1, data2);
                        uint8_to_uint16(modbus_slaves[m].m_data, data2);
                        break;
                    case 2:
                        ret = modbus_read_input_bits(ctx, modbus_slaves[m].m_start_adr, 1, data2);
                        uint8_to_uint16(modbus_slaves[m].m_data, data2);
                        break;
                    case 3:
                        ret = modbus_read_registers(ctx, modbus_slaves[m].m_start_adr, modbus_slaves[m].m_n_reg, modbus_slaves[m].m_data);
                        break;
                    case 4:
                        ret = modbus_read_input_registers(ctx, modbus_slaves[m].m_start_adr, modbus_slaves[m].m_n_reg, modbus_slaves[m].m_data);
                        break;
                }
            if (ret > 0) break;
            else
            {
                if (debug) printf("modbusCycle returned error\n");
    			if (debug && n_poll_tries > 1) printf("trial nr.%d\n", n+1);
                if(n+1>1 && (n_poll_reset%(n+1))==0){
                    flush_connection();
                    close_connection();
                    sleep(2);
                    open_connection_rtu();
                }
            }
        }

        usleep(1000 * modbus_idletime);

        if (ret == -1){
            sprintf(logString,"[modbusCycle()] Modbus read request error on address %d: %s",modbus_slaves[m].m_start_adr,modbus_strerror(errno));
            writeLog(logString,1);
            fprintf(stderr, "%s\n", modbus_strerror(errno));
            modbus_slaves[m].slave_error=1;
            for(dx=0;dx<modbus_slaves[m].m_n_reg;dx++){
                modbus_slaves[m].m_data[dx]=NAN;
            }


        }else

        if (debug) {
            printf("modbus Response: ret=%d slave=%d function=%d data= ", ret, modbus_slaves[m].m_slave, modbus_slaves[m].m_function);
            int r=0;
            for (r=0; r<modbus_slaves[m].m_n_reg;r++)
                printf("%d ",modbus_slaves[m].m_data[r]);
            printf("\n");
        }

	}
}


static int modbusCycle(cycle_line *cl, uint16_t *data){


    //LOOK FOR THE SLAVE DATA STRUCTURE
    int m=0, index=-1;
    for(m=0;m<num_slaves;m++)
    {
        if(strcmp(modbus_slaves[m].m_slave_label,cl->c_slave_label) == 0){


            index=cl->c_start_adr-modbus_slaves[m].m_offset;
            if ((strstr(cl->c_type, "l") != NULL) || (strstr(cl->c_type, "f") != NULL  )) {
                if(modbus_slaves[m].m_data[index]==NAN || modbus_slaves[m].m_data[index+1]==NAN || modbus_slaves[m].slave_error==1 )
                    return -1;
                else {
                    data[0]=modbus_slaves[m].m_data[index];
                    data[1]=modbus_slaves[m].m_data[index+1];
                    return 1;
                }

            }else{
                if (strstr(cl->c_type, "d") != NULL) {
                    if(modbus_slaves[m].m_data[index]==NAN || modbus_slaves[m].m_data[index+1]==NAN || modbus_slaves[m].m_data[index+2]==NAN || modbus_slaves[m].m_data[index+3]==NAN || modbus_slaves[m].slave_error==1)
                        return -1;
                    else{
                        data[0]=modbus_slaves[m].m_data[index];
                        data[1]=modbus_slaves[m].m_data[index+1];
                        data[2]=modbus_slaves[m].m_data[index+2];
                        data[3]=modbus_slaves[m].m_data[index+3];
                        return 1;
                    }

                } else {
                    if(modbus_slaves[m].m_data[index]==NAN || modbus_slaves[m].slave_error==1)
                        return -1;
                    else {
                        data[0]=modbus_slaves[m].m_data[index];    // otherwise + 1
                        return 1;
                    }
                }
            }

            return -1;

        }
    }

    return -1;

}

/*static int modbusCycle(cycle_line *cl, uint16_t *data)
{
	int ret = -1;
	uint8_t data2[256];

	if (debug) printf("modbus Request: slave=%d function=%d start_adr=%d num_register=%d\n", cl->c_slave, cl->c_function, cl->c_start_adr, cl->c_n_reg);
	if (modbus_set_slave(ctx, cl->c_slave) == -1)
	{
        sprintf(logString,"[modbusCycle()] Modbus set slave error on slave %d: %s",cl->c_slave,modbus_strerror(errno));
        writeLog(logString,1);
		fprintf(stderr, "%s\n", modbus_strerror(errno));
		return -1;
	}

	switch (cl->c_function)
	{
    case 1:
      ret =  modbus_read_bits(ctx, cl->c_start_adr, 1, data2);
      uint8_to_uint16(data, data2);
      break;
    case 2:
      ret = modbus_read_input_bits(ctx, cl->c_start_adr, 1, data2);
      uint8_to_uint16(data, data2);
      break;
		case 3:
			ret = modbus_read_registers(ctx, cl->c_start_adr, cl->c_n_reg, data);
		break;
		case 4:
			ret = modbus_read_input_registers(ctx, cl->c_start_adr, cl->c_n_reg, data);
		break;
	}
	usleep(1000 * modbus_idletime);

	if (ret == -1){
	    sprintf(logString,"[modbusCycle()] Modbus read request error on address %d: %s",cl->c_start_adr,modbus_strerror(errno));
        writeLog(logString,1);
		fprintf(stderr, "%s\n", modbus_strerror(errno));
	}

	if (debug) printf("modbus Response: ret=%d slave=%d function=%d data=%d %d %d %d\n", ret, cl->c_slave, cl->c_function, data[0], data[1], data[2], data[3]);
	return ret;
}*/

// Find the device and the register on the wire of a write.
// SLAVE_LABEL refers to a [SLAVEn] section, as for the reads; without it the
// device address is taken from SLAVE and registers are numbered from 1.
static int findWriteTarget(cycle_line *cl, int *slave, int *address)
{
  int m;

  for (m = 0; m < num_slaves; m++)
  {
    if (strcmp(modbus_slaves[m].m_slave_label, cl->c_slave_label) == 0)
    {
      *slave = modbus_slaves[m].m_slave;
      *address = cl->c_start_adr - (modbus_slaves[m].m_zero_based ? 1 : 0);
      break;
    }
  }

  if (m == num_slaves)
  {
    if (strcmp(cl->c_slave_label, "NULL") != 0) return -1;   // unknown label
    *slave = cl->c_slave;
    *address = cl->c_start_adr - 1;
  }

  // address 0 is broadcast: every device on the line would execute the command
  if (*slave < 1 || *slave > 247 || *address < 0) return -1;

  return 0;
}

//write
// returns 1: written, 0: command refused (nothing was sent), -1: communication error
static int modbusCycleW(int i)
{
  int ret = -1;
  int slave = 0, address = 0;
  long value;
  char *end;
  cycle_line *cl = &cycles_w[i];

  if (findWriteTarget(cl, &slave, &address) != 0)
  {
    snprintf(logString, sizeof(logString), "[modbusCycleW()] No valid device for %s", cl->c_uid);
    writeLog(logString,1);
    return 0;
  }

  value = strtol(shm_write->data[i].c_val, &end, 10);
  if (end == shm_write->data[i].c_val || value < -32768 || value > 65535)
  {
    snprintf(logString, sizeof(logString), "[modbusCycleW()] Invalid value for %s", cl->c_uid);
    writeLog(logString,1);
    return 0;
  }

  if (debug) printf("modbus write Request: slave=%d function=%d address=%d value=%ld\n\n", slave, cl->c_function, address, value);

  if (modbus_set_slave(ctx, slave) != -1)
  {
    if (cl->c_function == 5)
      ret = modbus_write_bit(ctx, address, value != 0);
    else
      ret = modbus_write_register(ctx, address, (uint16_t)value);
  }

  if (ret == -1)
  {
    fprintf(stderr, "%s\n", modbus_strerror(errno));
    snprintf(logString, sizeof(logString), "[modbusCycleW()] Write error on %s: %s", cl->c_uid, modbus_strerror(errno));
    writeLog(logString,1);
  }

  usleep(1000 * modbus_idletime);

  return ret;
}

static int readModbus(int i)
{
	uint16_t data[256];
	char ser_buffer[64];
	double sum=0;
	int counter=0;
	double avg=0;
	int ret, ret_corr;
	char svb[64];
	char readval[64];
	double corr_read=0;

	ret = -1;

	cycle_line *cl = &cycles[i];

    cl->c_n_data = 0;

		//memset(data, 0, 256);
//  int n;
    ret = modbusCycle(cl, data);



	/*for (n = 0; n < n_poll_tries; n++)
	{
		ret = modbusCycle(cl, data);
		if (ret > 0) break;
		else
		{
            if (debug) printf("modbusCycle returned error\n");

			if (debug && n_poll_tries > 1) printf("trial nr.%d\n", n+1);

			if(n+1>1 && (n_poll_reset%(n+1))==0){
                flush_connection();
                close_connection();
                sleep(2);
                open_connection_rtu();
            }
		}
	}*/


	if (ret <= 0)
	{
		if (debug) printf("modbusCycle returned error\n");
        if (debug) printf("read value %f\n", NAN);
        cl->c_data[0] = NAN;
        cl->c_n_data = 1;
        shm_read->data[i].error=1;
        if (debug) printf("data error %d\n", shm_read->data[i].error=1);
		return ret;
	}

  int j = 0, k,x;
//  cycle_line *cl_corr;
	for (k = 0; k < cl->c_n_reg; ) // store all values
	{
        if(strcmp(cl->c_corr_read,"none") == 0){
            corr_read=1;
        }else{
            for(x=0; x<num_r_cycles;x++){
             //cl_corr = &cycles[x];
                if(strcmp(cycles[x].c_uid,cl->c_corr_read)==0){
                    ret_corr = readModbus(x);
                    if(ret_corr==0)
                        corr_read=atof(shm_read->data[x].c_instant);
                    else
                        corr_read=1;
                }
            }
        }



        conv_string_type_corr(data, cl->c_type, cl->c_corr*corr_read, cl->c_offset, svb, readval);
        if (debug) printf("read value for %s: %s\n", cl->c_uid, svb);

        cl->c_data[j] = atof(svb);
        //cl->c_shm->c_instant = atof(svb);

        if ((strstr(cl->c_type, "l") != NULL) || (strstr(cl->c_type, "f") != NULL)) k = k + 2;   // if the type is 32 bit, increment by 2
        else if (strstr(cl->c_type, "d") != NULL) k = k + 4;  //+4 if float
        else k = k + 1;    // otherwise + 1
        j++;
	}

	cl->c_n_data = j;


	format_value(ser_buffer, cl->c_data[0]);
    for (j = 1; j < cycles[k].c_n_data; j++)
        snprintf(ser_buffer + strlen(ser_buffer), sizeof ser_buffer - strlen(ser_buffer), "%f", cl->c_data[j]);

    //FILL THE MEMORY AREAS
    sprintf(shm_read->data[i].uid,"%s",cl->c_uid);

    if(atof(ser_buffer)<0 && cl->c_negative==0){
        sprintf(ser_buffer,"0");
    }

    sprintf(shm_read->data[i].c_read,"%s",readval);
    sprintf(shm_read->data[i].c_instant,"%s",ser_buffer);

    if(reset){
            sum=0;
            counter=0;
    }
        else{
            sum = atof(shm_read->data[i].c_sum);
            counter = shm_read->data[i].c_counter;
    }


    sum = sum + atof(ser_buffer);
    format_value(shm_read->data[i].c_sum, sum);


    counter = counter + 1;
    shm_read->data[i].c_counter =  counter;

    avg = sum/counter;
    format_value(shm_read->data[i].c_avg, avg);

    if(strcmp(cl->c_store_type,"avg") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_avg);

    if(strcmp(cl->c_store_type,"instant") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_instant);

    if(strcmp(cl->c_store_type,"sum") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_sum);

    if(strcmp(cl->c_store_type,"meter") == 0)
        calc_meter(i);


     shm_read->data[i].error=0;




	return 0;
}

static int writeModbus(int i)
{
	int n, ret = -1;
	for (n = 0; n < n_poll_tries; n++)
	{
		ret = modbusCycleW(i);
		if (ret >= 0)   // written, or refused: trying again would not help
        break;
		else
		{
      if (debug) printf("modbusCycle returned error\n");

			flush_connection();
			close_connection();
			if (debug && n_poll_tries > 1) printf("trial nr.%d\n", n+2);
			sleep(2);
			open_connection_rtu();
		}
	}

	if (ret <= 0)
	{
		if (debug) printf("modbusCycle returned error\n\n");
		return ret;
	}

  if (ret == 1)
	{
		if (debug) printf("modbusCycle write success\n\n");
		return ret;
	}

	return 1;
}

// Execute the pending writes. A command is tried N_POLL_TRIES times and then
// dropped with an error in the log, so it is not executed much later.
static void writePending()
{
  int jv, ret;

  for (jv = 0; jv < num_w_cycles; jv++)
  {
    sprintf(shm_write->data[jv].uid,"%s",cycles_w[jv].c_uid);
    if (shm_write->data[jv].c_done == 0)
    {
      ret = writeModbus(jv);
      shm_write->data[jv].c_done = 1;
      if (debug) printf("return = %d\n", ret);
    }
  }
}

void mb_init()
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
    writePending();   // before the reads, and also when there is nothing to read
    modbusReadSlaves();
    for (i = 0; i < num_r_cycles; i++)
    {

        writePending();

      ret = readModbus(i);

      if ((ret >= 0) && (log != NULL))
      {
        int k;
        for (k = 0; k < cycles[i].c_n_data; k++)
          fprintf(log, "%s=%f\n", cycles[i].c_uid, cycles[i].c_data[k]);
      }
    }
    usleep(cycletime * 1000);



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
    sprintf(logString,"[main()] Modbus segmentation fault");
    writeLog(logString,1);
    exit(0);
}

void sigKill()
{
    sprintf(logString,"[main()] Modbus killed");
    writeLog(logString,1);
    exit(0);
}

void sigStop()
{
    sprintf(logString,"[main()] Modbus stopped by user");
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
    sprintf(logString,"[main()] Modbus rtu start");
    writeLog(logString,2);
    mb_init();


    return 0;
}
