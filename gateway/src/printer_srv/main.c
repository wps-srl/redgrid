/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Reads and commands printers with a text protocol over TCP.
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
#include <sys/socket.h>
#include <netinet/in.h>

#include "iniparser.h"
#include "shmlib.h"




#define MAXBUF 2048




// global values
dictionary *ini = NULL;

static int debug = 1;    // 0 or 1
static int cycletime = 1000; // milliseconds

static int n_poll_slave = 1;    // poll always
static char uid[32];
static char read_logpath[128] = "/tmp/printer_srv.log";
static char shmpath_read[128] = "/tmp";
static char shmpath_write[128] = "/tmp";

// values from rllib...
int num_cycles = 0;
int num_w_cycles = 0;
int num_r_cycles = 0;
static int n_poll_tries = 1;
static int noloop;
char server_ip[16];
int server_port=10000;
int v_socket;
static int connected=0;
char state[256];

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
    char c_val[512];     //last value read, with correction and offset applied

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
    int c_function;
    char c_cmd[512];//command to send on the socket
    char c_type[32];
    char c_data[32];   // last reading array
    int c_value;   // value to write
    int c_done;  // value written yes/no
    char c_store_type[10]; //type of value to be stored [sum,instant,avg]
    int c_index_risp;
    int c_index_val;
    int c_bit_pos;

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

int open_connection()
{

    int client_socket,retcode;
    struct sockaddr_in server_addr;
    char buffer[MAXBUF];

    buffer[0]='\0';

   // printf("%s,%d\n",server_ip,server_port);

    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("Error in socket client()");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    server_addr.sin_addr.s_addr = inet_addr(server_ip);
    if (debug==1)
        printf("Add: %s, Ind: %d",server_ip, server_port);

    /* connect the socket to the server*/
    if ((connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))) == -1)
    {
        perror("Error in connect client()");
        return -1;
    }

    if (debug==1) printf("Client connected to %s\n", server_ip);

    struct timeval tv;

    tv.tv_sec = 100;  /* 30 Secs Timeout */
    tv.tv_usec = 0;  // Not init'ing this can cause strange errors

    setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv,sizeof(struct timeval));

    //if((retcode = recv(client_socket, buffer, MAXBUF-1, 0)) > 0)
    //{
      //  buffer[retcode] = '\0'; /*buffer must be a string*/
       // if (debug==1)
        //    printf("\n\n>> message received :\n%s\n", buffer);
        connected=1;
        return client_socket;
    //}
   // else
    //{
     //   return -1;
    //}

}

void close_connection()
{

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
        if (strcasecmp(av[2], "noloop")==0) noloop = 1;
        else noloop = 0;
    }
    else noloop = 0;

    // init global variables
    debug = iniparser_getint(ini, "GLOBAL:DEBUG", 0);
    cycletime = iniparser_getint(ini, "GLOBAL:CYCLETIME", 1000);
    strcpy(uid, iniparser_getstring(ini, "GLOBAL:ID_NODE", "NULL"));
    strcpy(read_logpath, iniparser_getstring(ini, "GLOBAL:READ_LOG_PATH", "/tmp/mb_tcp_srv.log"));
    strcpy(shmpath_read, iniparser_getstring(ini, "GLOBAL:SHM_READ_PATH", "/tmp/mb.shm"));
    strcpy(shmpath_write, iniparser_getstring(ini, "GLOBAL:SHM_WRITE_PATH", "/tmp/mb.shm"));
    sprintf(log_path,"%s",iniparser_getstring(ini, "GLOBAL:LOG_PATH", NULL));
    log_level = iniparser_getint(ini, "GLOBAL:LOG", -1);

    strcpy(server_ip, iniparser_getstring(ini, "TCP:IP", "NULL"));
    server_port=iniparser_getint(ini, "TCP:PORT", 10000);

    v_socket = open_connection();





    num_cycles = iniparser_getint(ini, "GLOBAL:N_CYCLES", 0);
    if(num_cycles <= 0)
    {
        if (debug) printf("num_cycles=%d <= 0\n", num_cycles);
        return -1;
    }
    if (debug) printf("num_cycles=%d\n", num_cycles);

    num_w_cycles = iniparser_getint(ini, "GLOBAL:N_W_CYCLES", 0);
    if (num_w_cycles > 0)
    {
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
    }
    if (debug) printf("num_w_cycles=%d\n", num_w_cycles);


    num_r_cycles = iniparser_getint(ini, "GLOBAL:N_R_CYCLES", 0);
    if(num_r_cycles > 0)
    {
            //INITIALIZE THE SHARED MEMORY FOR READS
            sprintf(key_string,"%s", shmpath_read);
            shm_read = create_shm(key_string, sizeof(shmstruct_read));
            shm_read->n_data = num_r_cycles;
    }
    if (debug) printf("num_r_cycles=%d\n", num_r_cycles);

    if (debug) printf("%s starting with debug=%d cycletime=%d  n_poll_slave=%d\n",
                          av[0],            debug,   cycletime, n_poll_slave);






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

         // type
        sprintf(tag, "%s:%s", buf, "TYPE");
        strcpy(c->c_type, iniparser_getstring(ini, tag, "read"));


        // cmd
        sprintf(tag, "%s:%s", buf, "CMD");
        strcpy(c->c_cmd, iniparser_getstring(ini, tag, "cmd"));
        //strcat(c->c_cmd, "\r");
        //sprintf(c->c_cmd, "%s\n", c->c_cmd);

        //index of the value inside the response
        sprintf(tag, "%s:%s", buf, "INDEX_RISP");
        c->c_index_risp = iniparser_getint(ini, tag, 0);

        //index of the value inside the RISP substring
        sprintf(tag, "%s:%s", buf, "INDEX_VAL");
        c->c_index_val = iniparser_getint(ini, tag, 0);


        //index of a bit to extract, if any
        sprintf(tag, "%s:%s", buf, "BIT_POS");
        c->c_bit_pos = iniparser_getint(ini, tag, 0);

        //store type
        sprintf(tag, "%s:%s", buf, "STORE");
        strcpy(c->c_store_type, iniparser_getstring(ini, tag, "instant"));

        if (c->c_function==2)
        {
            cycles_w[cwIndex]=*c;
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



void send_socket(char* command, int socket, char* risp)
{

    size_t msglen;
    int retcode;
    char buffer[MAXBUF];
    char command_to_send[512];
    buffer[0]='\0';
    sprintf(command_to_send, "%s\n", command);
    msglen = strlen(command_to_send);
    //socket = getSocketNode(node);

    if(socket>0)
    {

        retcode = send(socket, command_to_send, msglen,MSG_NOSIGNAL);

        if(retcode==-1)
        {
            return "NR";
        }
        else
        {

            if (debug==1)
                printf("Sent %d (%u request) bytes on socket %d:%s\n", retcode, (unsigned) msglen, socket,command_to_send);


            if((retcode = recv(socket, buffer, MAXBUF-1, 0)) > 0)
            {
                buffer[retcode-1] = '\0'; /*buffer must be a string*/
                if (debug==1)
                printf("\n\n>> message received for command %s :%s\n", command_to_send, buffer);

                sprintf(risp,"%s", buffer);

            }
            else
            {
                sprintf(risp,"NR");
            };
        }
    }
    else printf(risp,"NR");
}

int check_error(char* risp){

    char temp[MAXBUF];
    char bit_value[4];
    sprintf(temp,"%s",risp);
    char *end_str;
    char *token = strtok_r(temp, "|", &end_str);
    if (token != NULL)
    {
        if(strcmp(token,"ER")==0)
            return 1;
        else
            return 0;
    }

}

// the result stays valid until the next call
char* extract_risp (int index_val, char* risp, int bit_pos){


    // it calls itself on a part of the result: every level needs its own copy
    static __thread char temps[4][MAXBUF];
    static __thread int level = 0;
    char *temp = temps[level++ % 4];
    static __thread char bit_value[4];
    sprintf(temp,"%s",risp);
    char *end_str;
    char separator[2];
    int count_risp=0;
    int count_data=0;
    if(strchr(risp,',')!= NULL){
        sprintf(separator,",");
    }
    else{
        sprintf(separator,"=");
    }

    char *token = strtok_r(temp, separator, &end_str);


    while (token != NULL)
    {

            if(count_risp==index_val){


                    if(bit_pos==-1)
                        if(strchr(separator, '=') != NULL)
                            return token;
                        else
                            return extract_risp(1, token, -1);
                    else{
                        int num = (int)strtol(risp, NULL, 16);
                        int bitStatus = (num >> bit_pos) & 1;
                        sprintf(bit_value,"%d",bitStatus);
                        return bit_value;
                    }




        }
        count_risp++;
        token = strtok_r(NULL, separator, &end_str);
    }

    return "NR";
}

// the result stays valid until the next call
char* extract_value (int index_risp, char* risp, int bit_pos, int index_val){


    static __thread char temp[MAXBUF];
    static __thread char bit_value[4];
    sprintf(temp,"%s",risp);
    char *end_str;
    char *token = strtok_r(temp, "|", &end_str);
    int count_risp=0;
    int count_data=0;
    char *val=malloc(sizeof(char)*64);



    while (token != NULL)
    {


        if(count_risp==index_risp){

                    if(bit_pos==-1)
                        if(index_val==-1){
                            token[strlen(token)-1]='\0';
                            return token;

                        }else{
                            sprintf(val, "%s", extract_risp(index_val, token, -1));
                            val[strlen(val)-1]='\0';
                            return val;
                        }

                    else{
                        int num = (int)strtol(risp, NULL, 16);
                        int bitStatus = (num >> bit_pos) & 1;
                        sprintf(bit_value,"%d",bitStatus);
                        return bit_value;
                    }




        }
        count_risp++;
        token = strtok_r(NULL, "|", &end_str);
    }

    return "NR";
}



static int readCycle(cycle_line *cl)
{
    char retval[MAXBUF] = "NR";
    //printf("--------->%s", send_socket(cl->c_cmd, v_socket));
    char toSend[512];
    sprintf(toSend,"%s\r",cl->c_cmd);
    //strcat(cl->c_cmd, "\r");
    send_socket(toSend, v_socket,retval);
    char risp[64];
    if(strcmp(retval,"NR") == 0)
    {
        return -1;
    }
    else{

      if(check_error(retval)==0){
        sprintf(risp, "%s", extract_value(cl->c_index_risp, retval, cl->c_bit_pos, cl->c_index_val));
        sprintf(cl->c_data, "%s", extract_value(cl->c_index_risp, retval, cl->c_bit_pos, cl->c_index_val));
      }
      else
        return -1;

    }

    if (debug) printf("socket Response: ret=%s data=%s\n", retval, cl->c_data);
    return 1;
}



static int writeCycle(cycle_line *cl)
{

    char retval[MAXBUF] = "NR";
//    sprintf(retval,"%s", send_socket(cl->c_cmd, v_socket));
    send_socket(cl->c_cmd, v_socket,retval);
    if(strcmp(retval,"NR") == 0)
    {
        return -1;
    }
    else{

      if(check_error(retval)==1)
        return -1;

    }





    if (debug) printf("socket Response: ret=%s data=%s\n", retval, cl->c_data);

    return 1;


}

static int readValue(int i)
{


    int ret;
    float sum=0;
    int counter=0;
    float avg=0;

    ret = -1;

    cycle_line *cl = &cycles[i];

    int n;
    for (n = 0; n < n_poll_tries; n++)
    {
        ret = readCycle(cl);
        /*if (ret > 0) break;
        else
        {
        	close_connection();
        	sleep(2);
        	w_socket=open_connection();
        }*/
    }

    if (ret <= 0)
    {
    	if (debug) printf("socket read returned error\n\n");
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
    sprintf(shm_read->data[i].c_sum,"%f",sum);

    counter = shm_read->data[i].c_counter;
    counter = counter + 1;
    shm_read->data[i].c_counter =  counter;

    avg = sum/counter;
    sprintf(shm_read->data[i].c_avg,"%f",avg);

    if(strcmp(cl->c_store_type,"avg") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_avg);

    if(strcmp(cl->c_store_type,"instant") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_instant);

    if(strcmp(cl->c_store_type,"sum") == 0)
        sprintf(shm_read->data[i].c_store,"%s",shm_read->data[i].c_sum);

     //if (debug) printf("port:%s, instant:%s, store:%s\n", cl->c_uid, cl->c_data, shm_read->data[i].c_store);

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
        ret = writeCycle(cl);
        if (ret > 0) break;
        else
        {
            if (debug) printf("socket write returned error\n\n");
            close_connection();
        	sleep(2);
        	v_socket=open_connection();
        }
    }

    if (ret <= 0)
    {
        if (debug) printf("socket returned error\n\n");
        return ret;
    }

    if (ret == 1)
    {
        if (debug) printf("socket write success\n\n");

        return ret;
    }

    return 0;
}


void printer_init()
{
    int start = 0;
    int w_index = 0;
    int r_index = 0;

    FILE *log;
    char logpath_tmp[128];
    char logpath_tmp_string[128];
    char write_cmd_temp[512];
    int ret;
    char retval[MAXBUF] = "NR";

    sprintf(logpath_tmp,"%s.0",read_logpath);
    sprintf(logpath_tmp_string,"Writing log to: %s.0",read_logpath);
    puts(logpath_tmp_string);

   /* if (connected==0)  // check whether to reconnect
    {
        v_socket = open_connection();
    }

    send_socket("login|Administrator|", v_socket,retval);
    */

    while (1)
    {
        log = fopen(logpath_tmp, "w");

        if (num_w_cycles > num_r_cycles)
            start = num_w_cycles;
        else
            start = num_r_cycles;

        int i;
        //for (i = 0; i < start; i++)
        //{
            for (w_index = 0; w_index < num_w_cycles; w_index++)
            //if (w_index < num_w_cycles)
            {

                //shm_write = open_shm(key_string, sizeof(shmstruct_write));
                sprintf(shm_write->data[w_index].uid,"%s",cycles_w[w_index].c_uid);
                if (shm_write->data[w_index].c_done == 0)
                {

                    if (connected==0)  // check whether to reconnect
                    {

                        v_socket = open_connection();
                        if (v_socket <= 0) continue;

                    }

                    //cycles_w[w_index].c_value = atoi(shm_write->data[w_index].c_val);

                    sprintf(write_cmd_temp,"%s", cycles_w[w_index].c_cmd);
                    strcat(cycles_w[w_index].c_cmd, shm_write->data[w_index].c_val);
                    strcat(cycles_w[w_index].c_cmd, "\r");
                    ret = writeValue(w_index);





                    sprintf(cycles_w[w_index].c_cmd,"%s", write_cmd_temp);
                    if ((ret >= 0) && (log != NULL))
                    {
                        //printf("%s\n",shm_write->data[w_index].c_val);
                         if(strstr(shm_write->data[w_index].c_val,"select"))
                         {
                            const char *ptr = strchr(shm_write->data[w_index].c_val,'|');
                            if(ptr){
                                int index = ptr-shm_write->data[w_index].c_val;
                                char device[64];
                                strncpy(device,&shm_write->data[w_index].c_val,index);
                                device[index]='\0';
                                strcat(cycles_w[w_index].c_cmd, device);
                                strcat(cycles_w[w_index].c_cmd, "|StartProduction\r");
                                ret = writeValue(w_index);
                            }



                         }

                        //fprintf(log, "%s=%s\n", cycles_w[w_index].c_uid, cycles_w[w_index].c_data);
                        shm_write->data[w_index].c_done = 1;
                    }

                }
            }
            //else w_index = 0;
            for (r_index = 0; r_index < num_r_cycles; r_index++)
            //if (r_index < num_r_cycles)
            {
               if (connected==0)  // check whether to reconnect
                {

                    v_socket = open_connection();
                    if (v_socket <= 0) continue;

                }
                ret = readValue(r_index);
                if ((ret >= 0) && (log != NULL))
                {
                    fprintf(log, "%s=%s\n", cycles[r_index].c_uid, cycles[r_index].c_data);
                    //printf("%s=%s\n", cycles[r_index].c_uid, cycles[r_index].c_data);
                }
            }
            //else r_index = 0;

            //if(debug) printf("\n");
       // }



        fclose(log);
        cp(read_logpath, logpath_tmp);
        if (noloop) break;	// if noloop is given on the command line, exit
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

    sprintf(logString,"[main()] printer client start");
    writeLog(logString,2);
    printer_init();


    return 0;
}
