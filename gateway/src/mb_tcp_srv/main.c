/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Reads and writes Modbus TCP devices.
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

static int n_poll_slave = 1;    // poll always
static char uid[32];
static char read_logpath[128] = "/tmp/mb_rtu_srv.log";
static char shmpath_read[128] = "/tmp";
static char shmpath_write[128] = "/tmp";

// values from rllib...
int num_cycles = 0;
int num_w_cycles = 0;
int num_r_cycles = 0;
static int n_poll_tries = 1;
static bool noloop;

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
    char c_ip_slave[16];
    uint16_t c_port_slave;
    uint8_t c_function, c_n_reg;
    uint16_t c_start_adr;
    char c_type[5];
    double c_corr, c_offset;
    double c_data[32];   // last reading array
    uint8_t c_n_data;   // number of readings
    uint16_t c_value;   // value to write
    int c_done;  // value written yes/no
    int c_bit_pos;
    char c_store_type[5]; //type of value to be stored [sum,instant,avg]
} cycle_line;

cycle_line *cycles;
cycle_line *cycles_w;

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

// --------------------------------------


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

int open_connection_tcp(char *ip, uint16_t port)
{
  ctx = NULL;
	ctx = modbus_new_tcp(ip, port);
	if (ctx == NULL)
	{
        writeLog("[open_connection_tcp()] Unable to create the libmodbus context",1);
		fprintf(stderr, "Unable to create the libmodbus context\n");
		return -1;
	}
	int r = modbus_connect(ctx);
	if (r == -1)
	{
        writeLog("[open_connection_tcp()] Connection modbus failed",1);
		fprintf(stderr, "Connection failed: %s\n", modbus_strerror(errno));
		//modbus_free(ctx);
		//ctx = NULL;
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
  n_poll_slave = iniparser_getint(ini, "GLOBAL:N_POLL_SLAVE", 3);
  n_poll_tries = iniparser_getint(ini, "GLOBAL:N_POLL_TRIES", 3);
  strcpy(uid, iniparser_getstring(ini, "GLOBAL:ID_NODE", "NULL"));
  strcpy(read_logpath, iniparser_getstring(ini, "GLOBAL:READ_LOG_PATH", "/tmp/mb_tcp_srv.log"));
  strcpy(shmpath_read, iniparser_getstring(ini, "GLOBAL:SHM_READ_PATH", "/tmp/mb.shm"));
  strcpy(shmpath_write, iniparser_getstring(ini, "GLOBAL:SHM_WRITE_PATH", "/tmp/mb.shm"));
  sprintf(log_path,"%s",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));
  log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);


  num_cycles = iniparser_getint(ini, "GLOBAL:N_CYCLES", 0);
  if(num_cycles <= 0)
  {
    if (debug) printf("num_cycles=%d <= 0\n", num_cycles);
    return -1;
  }
  if (debug) printf("num_cycles=%d\n", num_cycles);

  num_w_cycles = iniparser_getint(ini, "GLOBAL:N_W_CYCLES", 0);
  if (num_w_cycles <= 0)
  {
    if (debug) printf("num_w_cycles=%d <= 0\n", num_w_cycles);
    //return -1;
  }
  if (debug) printf("num_w_cycles=%d\n", num_w_cycles);


  num_r_cycles = iniparser_getint(ini, "GLOBAL:N_R_CYCLES", 0);
  if (debug) printf("num_r_cycles=%d\n", num_r_cycles);

  if (debug) printf("%s starting with debug=%d cycletime=%d  n_poll_slave=%d\n",
       av[0],            debug,   cycletime, n_poll_slave);


    //INITIALIZE THE SHARED MEMORY FOR READS
    if(num_r_cycles>0){
        sprintf(key_string,"%s", shmpath_read);
        shm_read = create_shm(key_string, sizeof(shmstruct_read));
        shm_read->n_data = num_r_cycles;
    }

    //INITIALIZE THE SHARED MEMORY FOR WRITES
    if(num_w_cycles>0){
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
    }

  cycles = malloc(sizeof(cycle_line) * num_r_cycles);
  cycles_w = malloc(sizeof(cycle_line) * num_w_cycles);
  int cIndex=0;
  int cwIndex=0;

  //cycle_line *c = NULL;

  int i;
  for (i = 0; i < num_cycles; i++)
  {
    sprintf(buf, "R%d", i+1);
    cycle_line *c = malloc(sizeof(cycle_line));

    // uid
    sprintf(tag, "%s:%s", buf, "PORT");
    strcpy(c->c_uid, iniparser_getstring(ini, tag, NULL));


    // n reg
    sprintf(tag, "%s:%s", buf, "N_REG");
    c->c_n_reg = iniparser_getint(ini, tag, 0);

    // function
    sprintf(tag, "%s:%s", buf, "FUN");
    c->c_function = iniparser_getint(ini, tag, 0);

    // slave
    sprintf(tag, "%s:%s", buf, "SLAVE_IP");
    strcpy(c->c_ip_slave, iniparser_getstring(ini, tag, "127.0.0.1"));

    sprintf(tag, "%s:%s", buf, "SLAVE");
    c->c_slave = iniparser_getint(ini, tag, 0);

    // port
    sprintf(tag, "%s:%s", buf, "SLAVE_PORT");
    c->c_port_slave = iniparser_getint(ini, tag, 502);

    // start adr
    sprintf(tag, "%s:%s", buf, "START_ADR");
    c->c_start_adr = iniparser_getint(ini, tag, 0);

    // type
    sprintf(tag, "%s:%s", buf, "DATA");
    strcpy(c->c_type, iniparser_getstring(ini, tag, "uw"));

    // corr
    sprintf(tag, "%s:%s", buf, "CORR");
    c->c_corr = iniparser_getdouble(ini, tag, 1.0);

    // offset
    sprintf(tag, "%s:%s", buf, "OFFSET");
    c->c_offset = iniparser_getdouble(ini, tag, 0.0);

    //store type
      sprintf(tag, "%s:%s", buf, "STORE");
      strcpy(c->c_store_type, iniparser_getstring(ini, tag, "instant"));

    //index of a bit to extract, if any
     sprintf(tag, "%s:%s", buf, "BIT_POS");
     c->c_bit_pos = iniparser_getint(ini, tag, -1);


    if (c->c_function==5 ||  c->c_function==6 || c->c_function==16)
    {
        cycles_w[cwIndex]=*c;
        sprintf(shm_write->data[cwIndex].uid,"%s",c->c_uid);
        cwIndex = cwIndex +1;
    }
    else
    {
        cycles[cIndex]=*c;
         shm_read->data[cIndex].error = 1;
        cIndex = cIndex +1;
    }
  }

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

void convert_string_to_unit16_array(uint16_t *tab_rp_registers,int n_reg,char *type, char* data){

    int index=0;

    if (strcmp(type,type_string)==0){

		for(index=0;index<n_reg;index++){
            tab_rp_registers[index]=data[index];
		}

	}

    if (strcmp(type,type_word)==0 || strcmp(type,type_int)==0 || strcmp(type,type_bool)==0){

        tab_rp_registers[0]=atoi(data);
    }


}



static int modbusCycle(cycle_line *cl, uint16_t *data)
{
	int ret = -1;
	uint8_t data2[256];

	if (debug) printf("modbus Request: slave=%s port=%d function=%d start_adr=%d num_register=%d\n", cl->c_ip_slave, cl->c_port_slave, cl->c_function, cl->c_start_adr, cl->c_n_reg);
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

	if (ret == -1){
        sprintf(logString,"[modbusCycle()] Modbus read request error on address %d: %s",cl->c_start_adr,modbus_strerror(errno));
        writeLog(logString,1);
		fprintf(stderr, "%s\n", modbus_strerror(errno));
	}

	if (debug) printf("modbus Response: ret=%d slave=%s port=%d function=%d data=%d %d %d %d\n", ret, cl->c_ip_slave, cl->c_port_slave, cl->c_function, data[0], data[1], data[2], data[3]);
	return ret;
}

//write
//write
static int modbusCycleW(int i)
{
	int ret = 0;
    uint16_t *tab_rp_registers = NULL;

     int n_reg = strlen(shm_write->data[i].c_val);
      tab_rp_registers = (uint16_t *) malloc(n_reg * sizeof(uint16_t));
        memset(tab_rp_registers, 0, n_reg * sizeof(uint16_t));

  if (debug) printf("modbus write Request: slave=%d function=%d start_adr=%d num_register=%d value=%s\n\n", cycles_w[i].c_slave, cycles_w[i].c_function, cycles_w[i].c_start_adr, cycles_w[i].c_n_reg, shm_write->data[i].c_val);
  if (modbus_set_slave(ctx, cycles_w[i].c_slave) == -1)
  {
    sprintf(logString,"[modbusCycleW()] Modbus set slave error on slave %d: %s",cycles_w[i].c_slave,modbus_strerror(errno));
    writeLog(logString,1);
    fprintf(stderr, "%s\n", modbus_strerror(errno));
    return -1;
  }

 if (shm_write->data[i].c_done == 0){

      switch (cycles_w[i].c_function)
      {
        case 5:
          ret = modbus_write_bit(ctx, cycles_w[i].c_start_adr, atoi(shm_write->data[i].c_val));
          shm_write->data[i].c_done = 1;

        break;
        case 6:
          ret = modbus_write_register(ctx, cycles_w[i].c_start_adr, atoi(shm_write->data[i].c_val));
          shm_write->data[i].c_done= 1;
          break;
        case 16:

            convert_string_to_unit16_array(tab_rp_registers,n_reg,cycles_w[i].c_type,shm_write->data[i].c_val);

            ret = modbus_write_registers(ctx, cycles_w[i].c_start_adr, n_reg, tab_rp_registers);
            if(ret=-1)
                ret=1;
            shm_write->data[i].c_done= 1;
            break;
      }

  }else{
      //shm_write->data[i].c_done= 1;
      ret = 1;
    }


  if (ret == -1){
    fprintf(stderr, "%s\n", modbus_strerror(errno));
    sprintf(logString,"[modbusCycleW()] Modbus write request error on address %d: %s",cycles_w[i].c_start_adr,modbus_strerror(errno));
    writeLog(logString,1);
  }

  return ret;
}

static int readModbus(int i)
{
	uint16_t data[256];
	int ret;
	char svb[64];
	char readval[64];
	char ser_buffer[64];
	double sum=0;
	int counter=0;
	double avg=0;

	ret = -1;

	cycle_line *cl = &cycles[i];

  cl->c_n_data = 0;
  int n;
	for (n = 0; n < n_poll_tries; n++)
	{
		memset(data, 0, 256);
		ret = modbusCycle(cl, data);
		if (ret > 0) break;
		else
		{
      if (debug) printf("modbusCycle returned error\n");
			flush_connection();
			close_connection();
			if (debug && n_poll_tries > 1) printf("trial nr.%d\n", n+2);
			sleep(2);
			open_connection_tcp(cl->c_ip_slave, cl->c_port_slave);


		}
	}

	if (ret <= 0)
	{
		if (debug) printf("modbusCycle returned error\n");
		shm_read->data[i].error = 1;
		return ret;
	}

  int j = 0, k;
	for (k = 0; k < cl->c_n_reg; ) // store all values
	{
        conv_string_type_corr(data, cl->c_type, cl->c_corr, cl->c_offset, svb,readval);
        if (debug) printf("read value %s\n", svb);
        cl->c_data[j] = atof(svb);

        if ((strstr(cl->c_type, "l") != NULL) || (strstr(cl->c_type, "f") != NULL)) k = k + 2;   // if the type is 32 bit, increment by 2
        else if (strstr(cl->c_type, "d") != NULL) k = k + 4;  //+4 if float
        else k = k + 1;    // otherwise + 1
        j++;
	}
	cl->c_n_data = j;



	format_value(ser_buffer, cl->c_data[0]);
    for (j = 1; j < cl->c_n_data; j++)
        snprintf(ser_buffer + strlen(ser_buffer), sizeof ser_buffer - strlen(ser_buffer), "%f", cl->c_data[j]);

    if(cl->c_bit_pos>=0)
    {
        int base=10;

        int num = (int)strtol(ser_buffer, NULL, base);
        int bitStatus = (num >> cl->c_bit_pos) & 1;
        char bit_value[4];
        sprintf(bit_value,"%d",bitStatus);
        sprintf(ser_buffer,"%s", bit_value);
    }


    //FILL THE MEMORY AREAS
    sprintf(shm_read->data[i].uid,"%s",cl->c_uid);

    sprintf(shm_read->data[i].c_read,"%s",readval);
    sprintf(shm_read->data[i].c_instant,"%s",ser_buffer);

    sum = atof(shm_read->data[i].c_sum);
    sum = sum + atof(ser_buffer);
    format_value(shm_read->data[i].c_sum, sum);

    counter = shm_read->data[i].c_counter;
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

    shm_read->data[i].error = 0;

   // printf("!--------->%d-%s:%s, %s, %d.\n\n",shm_read->n_data,shm_read->data[i].uid,shm_read->data[i].c_instant,shm_read->data[i].c_store, shm_read->data[i].error);

	cl->c_n_data = j;

	return 0;
}

static int writeModbus(int i)
{
	int  ret = -1;

	cycle_line *cl = &cycles_w[i];

  int n;
	for (n = 0; n < n_poll_tries; n++)
	{
		ret = modbusCycleW(i);
		if (ret == 1) break;
		else
		{
      if (debug) printf("modbusCycle returned error\n");

			flush_connection();
			close_connection();
			if (debug && n_poll_tries > 1) printf("trial nr.%d\n", n+2);
			sleep(2);
			open_connection_tcp(cl->c_ip_slave, cl->c_port_slave);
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

	return 0;
}

void mb_init()
{
  int start = 0;
  int w_index = 0;
  int r_index = 0;
  char curr_ip[16];   // ip of the current connection
  FILE *log;
  char logpath_tmp[128];
  char logpath_tmp_string[128];
  int ret;

  sprintf(logpath_tmp,"%s.0",read_logpath);
  sprintf(logpath_tmp_string,"Writing log to: %s.0",read_logpath);
  puts(logpath_tmp_string);
  strcpy(curr_ip, "0.0.0.0");
	while (true)
	{
    log = fopen(logpath_tmp, "w");

    if (num_w_cycles > num_r_cycles)
      start = num_w_cycles;
    else
      start = num_r_cycles;

    int i;
    for (i = 0; i < start; i++)
    {
      if (w_index < num_w_cycles)
      {
        if (strcmp(cycles_w[w_index].c_ip_slave, curr_ip) != 0)  // check whether to reconnect
        {
          close_connection();
          int ret = open_connection_tcp(cycles_w[w_index].c_ip_slave, cycles_w[w_index].c_port_slave);
          if (ret != 0) continue;
          strcpy(curr_ip, cycles_w[w_index].c_ip_slave);
        }

        if (shm_write->data[w_index].c_done == 0){
            ret = writeModbus(w_index);
            if ((ret >= 0) && (log != NULL))
            {
              int k;
              for (k = 0; k < cycles_w[w_index].c_n_data; k++)
                fprintf(log, "%s=%f\n", cycles_w[w_index].c_uid, cycles_w[w_index].c_data[k]);
            }
        }
        w_index = w_index + 1;
      }
      //else w_index = 0;

      if (r_index < num_r_cycles)
      {
        if (strcmp(cycles[r_index].c_ip_slave, curr_ip) != 0)  // check whether to reconnect
        {
          close_connection();
          int ret = open_connection_tcp(cycles[r_index].c_ip_slave, cycles[r_index].c_port_slave);
          if (ret != 0) continue;
          strcpy(curr_ip, cycles[r_index].c_ip_slave);
        }
        ret = readModbus(r_index);
        if ((ret >= 0) && (log != NULL))
        {
          int k;
          for (k = 0; k < cycles[r_index].c_n_data; k++)
            fprintf(log, "%s=%f\n", cycles[r_index].c_uid, cycles[r_index].c_data[k]);
        }
        r_index = r_index + 1;
      }
      //else r_index = 0;

      //if(debug) printf("\n");
    }

    /*for(int i=0; i<num_cycles; i++)
    {
        cycle_line *cl = &cycles[i];
        int fun = cl->c_function;
        if(fun==3 || fun == 4)
            readModbus(i);

        if (fun == 5 || fun == 6)
            writeModbus(i);

        if(debug) printf("\n");
    }*/

    w_index = 0;
    r_index = 0;

    fclose(log);
    cp(read_logpath, logpath_tmp);

        if (noloop) {
            //close_connection();
            //usleep(1000);
            //if(debug) printf("postloop\n");
            break;

        }	// if noloop is given on the command line, exit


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



void sigQuit()
{
  printf("quit!\n");
  exit(0);
}

int main(int argc, char *argv[])
{
  signal(SIGQUIT, sigQuit);

  if (init(argc, argv) != 0) return -1;

  // init mai thread

  sprintf(logString,"[main()] Modbus tcp start");
  writeLog(logString,2);

  mb_init();


  return 0;
}
