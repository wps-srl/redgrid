/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief OPC UA client: reads and writes variables of a server.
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

#include <open62541/client_config_default.h>
#include <open62541/client_highlevel.h>
#include <open62541/client_subscriptions.h>
#include <open62541/plugin/log_stdout.h>

#include "iniparser.h"
#include "shmlib.h"
#include "../shmlib/format_value.h"




#define MAX_TCP_BUF 2048
#define MAX_SER_BUFFER 512



// global values
dictionary *ini = NULL;

static int debug = 1;    // 0 or 1
static int cycletime = 1000; // milliseconds

static int n_poll_slave = 1;    // poll always
static char uid[32];
static char read_logpath[128] = "/tmp/opcua_srv.log";
static char shmpath_read[128] = "/tmp";
static char shmpath_write[128] = "/tmp";

// values from rllib...
int num_cycles = 0;
int num_w_cycles = 0;
int num_r_cycles = 0;
static int n_poll_tries = 1;
static bool noloop;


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
    char c_address[256];
    uint8_t c_function, c_nspace;
    char c_identifier[128];
    char c_type[5]; //hex= hexadecimal dec=decimal --> needed when extracting bits
    double c_corr, c_offset;
    char c_data[32];   // last reading array
    uint64_t c_value;   // value to write
    double c_real;      // value to write, with decimals
    bool c_done;  // value written yes/no
    char c_store_type[10]; //type of value to be stored [sum,instant,avg]
    UA_Client *c_client;
    bool c_connect;
    int c_bit_pos; //position of the bit to extract, zero based; -1=no bit to extract

} cycle_line;

cycle_line *cycles;
cycle_line *cycles_w;


// --------------------------------------


void writeLog(char* string, int type)
{


    FILE *fp;
    struct tm *timeinfo;
    time_t rawtime;
    char timestamp[64];
    time ( &rawtime );
    char stringToWrite[512];

    timeinfo = localtime(&rawtime);
    strftime(timestamp, 64, "%Y-%m-%d %H:%M:%S", timeinfo);


    if(log_level>=type)
    {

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

        do
        {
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
        }
        while (nread > 0);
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

// open62541 1.2 reports channel, session and connection status separately
static bool is_disconnected(UA_Client *client)
{
    UA_SecureChannelState channelState = UA_SECURECHANNELSTATE_CLOSED;

    UA_Client_getState(client, &channelState, NULL, NULL);

    return channelState == UA_SECURECHANNELSTATE_CLOSED || channelState == UA_SECURECHANNELSTATE_FRESH;
}

int open_connection(cycle_line* c)
{
    UA_StatusCode retval;

    UA_ClientConfig *config = UA_Client_getConfig(c->c_client);
	UA_String securityPolicyUri = UA_STRING_NULL;
    UA_MessageSecurityMode securityMode = UA_MESSAGESECURITYMODE_INVALID; /* allow everything */
	securityPolicyUri = UA_STRING("http://opcfoundation.org/UA/SecurityPolicy#None");

     UA_ClientConfig_setDefault(config);

    config->securityMode = securityMode;

    config->securityPolicyUri = securityPolicyUri;
    // userTokenPolicy is left empty: the client uses the one announced by the server





    retval = UA_Client_connect(c->c_client, c->c_address);
    if(retval != UA_STATUSCODE_GOOD)
    {
        // the client is used again at the next attempt, so it must not be deleted
        if(!is_disconnected(c->c_client))
            UA_Client_disconnect(c->c_client);
        c->c_connect=false;

        return -1;
    }
    else{
         c->c_connect=true;
        return 0;
    }
}

void close_connection(cycle_line* c)
{
    c->c_connect=false;
    if(!is_disconnected(c->c_client)){
    //    UA_Client_delete(c->c_client);
   // }
   // else{
        UA_Client_disconnect(c->c_client);
        //UA_Client_delete(c->c_client);
    }
}



static int init(int ac, char **av)
{
    char buf[16];
    char tag[64];
    char ip_server[16];
    char port_server[16];
    char endpoint_server[128];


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
    if(num_r_cycles <= 0)
    {
        if (debug) printf("num_r_cycles=%d <= 0\n", num_r_cycles);
        //return -1;
    }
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
        // Mark every write as done when the memory is new (it would send zeros)
        // or when the service starts in loop mode (it would send old commands).
        // In noloop mode pending writes are kept: they are the ones to execute.
        if (!noloop || shm_write->n_data == 0)
        {
            for (int k = 0; k < 256; k++)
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

        // function
        sprintf(tag, "%s:%s", buf, "FUN");
        c->c_function = iniparser_getint(ini, tag, 0);

        // ip_server
        sprintf(tag, "%s:%s", buf, "IP_SERVER");
        strcpy(ip_server, iniparser_getstring(ini, tag, "127.0.0.1"));

        // port_server
        sprintf(tag, "%s:%s", buf, "PORT_SERVER");
        strcpy(port_server, iniparser_getstring(ini, tag, "50300"));


        // port_server
        sprintf(tag, "%s:%s", buf, "ENDPOINT");
        strcpy(endpoint_server, iniparser_getstring(ini, tag, "/"));

        //build address
        sprintf(c->c_address, "opc.tcp://%s:%s/%s", ip_server, port_server, endpoint_server);


        // identifier
        sprintf(tag, "%s:%s", buf, "UID");
        strcpy(c->c_identifier, iniparser_getstring(ini, tag, "id"));


        // function
        sprintf(tag, "%s:%s", buf, "NAMESPACE");
        c->c_nspace = iniparser_getint(ini, tag, 0);

        // type
        sprintf(tag, "%s:%s", buf, "DATA");
        strcpy(c->c_type, iniparser_getstring(ini, tag, "s"));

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

        c->c_connect=false;

        c->c_client = UA_Client_new();


        if (c->c_function==2)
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


static int conv_type(UA_Variant *val, cycle_line *cl ){

    int ret=-1;
    char bit_value[4];



    if(val->type == &UA_TYPES[UA_TYPES_INT16])
    {
        sprintf(cl->c_data,"%i", *(UA_Int16*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_INT32])
    {
        sprintf(cl->c_data,"%i", *(UA_Int32*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_INT64])
    {
        sprintf(cl->c_data,"%lld", (long long)*(UA_Int64*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_DOUBLE])
    {
        format_value(cl->c_data, *(UA_Double*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_FLOAT])
    {
        format_value(cl->c_data, *(UA_Float*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_UINT16])
    {
        sprintf(cl->c_data,"%i", *(UA_UInt16*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_UINT32])
    {
        sprintf(cl->c_data,"%u", *(UA_UInt32*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_UINT64])
    {
        sprintf(cl->c_data,"%llu", (unsigned long long)*(UA_UInt64*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_BOOLEAN])
    {
        sprintf(cl->c_data,"%i", *(UA_Boolean*)val->data);
        ret=1;
    }

    if(val->type == &UA_TYPES[UA_TYPES_STRING])
    {
   UA_String *ss=(UA_String*)val->data;

        // UA_String has a length and no terminator
        snprintf(cl->c_data, sizeof(cl->c_data), "%.*s", (int)ss->length, (char*)ss->data);

        ret=1;
    }

    if(cl->c_bit_pos>=0)
    {
        int base=10;
        if(strcmp(cl->c_type,"hex") == 0)
            base=16;
        else
            base=10;

        int num = (int)strtol(cl->c_data, NULL, base);
        int bitStatus = (num >> cl->c_bit_pos) & 1;
        sprintf(bit_value,"%d",bitStatus);
        sprintf(cl->c_data,"%s", bit_value);
        ret=1;

    }



    return ret;



}


static int readCycle(cycle_line *cl)
{
    int ret = -1;
    UA_StatusCode retval;
    printf("\nReading the value of node (%d, %s):\n", cl->c_nspace, cl->c_identifier);
    UA_Variant *val = UA_Variant_new();
    retval = UA_Client_readValueAttribute(cl->c_client, UA_NODEID_STRING(cl->c_nspace, cl->c_identifier), val);
    if(retval == UA_STATUSCODE_GOOD && UA_Variant_isScalar(val))
    {
        conv_type(val, cl);
        ret=1;
    }
    else
        ret=-1;

    if (debug) printf("opc Response: ret=%d namespace=%d identifier=%s data=%s type=%s\n", ret, cl->c_nspace, cl->c_identifier, cl->c_data, val->type ? val->type->typeName : "none");


    UA_Variant_delete(val);

   // if (noloop)
    //    close_connection(cl);


    //if (debug) printf("opc Response: ret=%d namespace=%d identifier=%s data=%s\n", ret, cl->c_nspace, cl->c_identifier, cl->c_data);
    return ret;
}



static int writeCycle(cycle_line *cl)
{

    int ret = -1;
    int type;
    int retval;
    //UA_Int64 value = 0;

    UA_NodeId *val = UA_NodeId_new();
    retval = UA_Client_readDataTypeAttribute(cl->c_client, UA_NODEID_STRING(cl->c_nspace, cl->c_identifier), val);
    if(retval == UA_STATUSCODE_GOOD)
    {
        type=(int)val->identifier.numeric;

    }


    UA_Variant *myVariant = UA_Variant_new();

    if(type==10){
       float value = (float)cl->c_real;
       UA_Variant_setScalarCopy(myVariant, &value, &UA_TYPES[type-1]);
    }else{
        if(type==11){
            double value = cl->c_real;
            UA_Variant_setScalarCopy(myVariant, &value, &UA_TYPES[type-1]);
        }else{
            if(type==27){
            UA_Int64 value = (UA_Int64)cl->c_value;

            UA_Variant_setScalarCopy(myVariant, &value, &UA_TYPES[7]);
            } else{
                UA_DataType *value = cl->c_value;
                UA_Variant_setScalarCopy(myVariant, &value, &UA_TYPES[type-1]);
            }
        }
    }


   // UA_Variant_setScalarCopy(myVariant, &value, &UA_TYPES[type-1]);
    retval=UA_Client_writeValueAttribute(cl->c_client, UA_NODEID_STRING(cl->c_nspace,cl->c_identifier), myVariant);
     printf("-------->retval=%i",retval);
    if(retval == UA_STATUSCODE_GOOD)
    {
        ret = 1;
        UA_Variant_delete(myVariant);

    }else
        ret = 0;




 /*   UA_WriteRequest wReq;
    UA_WriteRequest_init(&wReq);
    wReq.nodesToWrite = UA_WriteValue_new();
    wReq.nodesToWriteSize = 1;
    wReq.nodesToWrite[0].nodeId = UA_NODEID_STRING_ALLOC(cl->c_nspace, cl->c_identifier);
    wReq.nodesToWrite[0].attributeId = UA_ATTRIBUTEID_VALUE;
    wReq.nodesToWrite[0].value.hasValue = true;
    wReq.nodesToWrite[0].value.value.type = &UA_TYPES[type];
    wReq.nodesToWrite[0].value.value.storageType = UA_VARIANT_DATA_NODELETE;
    wReq.nodesToWrite[0].value.value.data = value;//cl->c_value;
    UA_WriteResponse wResp = UA_Client_Service_write(cl->c_client, wReq);
    if(wResp.responseHeader.serviceResult == UA_STATUSCODE_GOOD){
            ret=1;

    }
    else
            ret=0;
    UA_WriteRequest_clear(&wReq);
    UA_WriteResponse_clear(&wResp);*/

    //if (noloop)
    //    close_connection(cl);

    return ret;

}

static int readValue(int i)
{


    int ret;
    double sum=0;
    int counter=0;
    double avg=0;

    ret = -1;

    cycle_line *cl = &cycles[i];

    int n;
    for (n = 0; n < n_poll_tries; n++)
    {
        if(is_disconnected(cl->c_client)){
            ret=-1;
        }else
            ret = readCycle(cl);

        if (ret > 0) break;
        else
        {
        	close_connection(cl);
        	if (debug && n_poll_tries > 1) printf("trial nr.%d\n", n+2);
        	sleep(2);
        	open_connection(cl);
        }
    }

    if (ret <= 0)
    {
    	if (debug) printf("opcua read returned error\n\n");
    	shm_read->data[i].error = 1;
    	return ret;
    }



    //FILL THE MEMORY AREAS
    shm_read->data[i].error = 0;
    sprintf(shm_read->data[i].uid,"%s",cl->c_uid);

    sprintf(shm_read->data[i].c_read,"%s",cl->c_data);
    sprintf(shm_read->data[i].c_instant,"%s",cl->c_data);

    sum = atof(shm_read->data[i].c_sum);
    sum = sum + atof(cl->c_data);
    format_value(shm_read->data[i].c_sum, sum);

    counter = shm_read->data[i].c_counter;
    counter = counter + 1;
    shm_read->data[i].c_counter =  counter;

    avg = sum/counter;
    format_value(shm_read->data[i].c_avg, avg);

    if(strcmp(cl->c_store_type,"avg") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_avg);

    if(strcmp(cl->c_store_type,"instant") == 0){
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_instant);

    }

    if(strcmp(cl->c_store_type,"sum") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_sum);


    return 0;
}

static int writeValue(int i)
{

    int ret;
    ret = -1;

    cycle_line *cl = &cycles_w[i];

    int n;
    for (n = 0; n < n_poll_tries; n++)
    {
        if(is_disconnected(cl->c_client)){
            ret=-1;
        }else
            ret = writeCycle(cl);


        if (ret > 0) break;
        else
        {
            if (debug) printf("opcua write returned error\n\n");
            close_connection(cl);
        	if (debug && n_poll_tries > 1) {
                printf("trial nr.%d\n", n+2);
                sleep(2);
                open_connection(cl);
        	}
        }
    }

    if (ret <= 0)
    {
        if (debug) printf("opcua returned error\n\n");
        return ret;
    }

    if (ret == 1)
    {
        if (debug) printf("opcua write success\n\n");

        return ret;
    }

    return 0;
}


void opcua_init()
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

        if (num_w_cycles >= num_r_cycles)
            start = num_w_cycles;
        else
            start = num_r_cycles;

        int i;
        //for (i = 0; i < start; i++)
        //{
           // if (w_index < num_w_cycles)
           for (w_index = 0; w_index < num_w_cycles; w_index++)
            {

                //shm_write = open_shm(key_string, sizeof(shmstruct_write));
                //sprintf(shm_write->data[i].uid,"%s",cycles_w[w_index].c_uid);

                if (shm_write->data[w_index].c_done == 0)
                {

                    if (!cycles_w[w_index].c_connect)  // check whether to reconnect
                    {

                        int ret = open_connection(&cycles_w[w_index]);
                        if (ret != 0) continue;

                    }

                    cycles_w[w_index].c_value = atoll(shm_write->data[w_index].c_val);
                    cycles_w[w_index].c_real = atof(shm_write->data[w_index].c_val);
                    ret = writeValue(w_index);
                    if ((ret >= 0) && (log != NULL))
                    {
                        //fprintf(log, "%s=%s\n", cycles_w[w_index].c_uid, cycles_w[w_index].c_data);
                        shm_write->data[w_index].c_done = 1;
                    }


                }
                //w_index = w_index + 1;
            }
            //else w_index = 0;
            for (r_index = 0; r_index < num_r_cycles; r_index++)
            //if (r_index < num_r_cycles)
            {
                if (!cycles[r_index].c_connect)  // check whether to reconnect
                {

                    int ret = open_connection(&cycles[r_index]);
                    if (ret != 0) continue;

                }
                ret = readValue(r_index);
                if ((ret >= 0) && (log != NULL))
                {
                    // fprintf(log, "%s=%s\n", cycles[r_index].c_uid, cycles[r_index].c_data);
                    printf("%s=%s\n", cycles[r_index].c_uid, cycles[r_index].c_data);
                }
                //r_index = r_index + 1;
            }
            //else r_index = 0;

            //if(debug) printf("\n");
        //}
        //w_index = 0;
        //r_index = 0;


        fclose(log);
        cp(read_logpath, logpath_tmp);
        if (noloop) {
             for (r_index = 0; r_index < num_r_cycles; r_index++){
                close_connection(&cycles[r_index]);
             }
             break;	// if noloop is given on the command line, exit
        }
        usleep(cycletime * 1000);
    }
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

    sprintf(logString,"[main()] Opcua client start");
    writeLog(logString,2);
    opcua_init();


    return 0;
}
