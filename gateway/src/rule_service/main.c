/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Evaluates rules on the readings, raises alarms and sends commands.
 */
/*socket*/
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#define MAXBUF 2000



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <errno.h>
#include <stdint.h>
#include <pthread.h>
#include <ctype.h>

#include <float.h>
#include <math.h>

#include "iniparser.h"
#include "sqlite3.h"

int portServer,thread_sleep, store;
char addressServer[64];
char ipServer[16];
char idNode[16];
char db_path[256],reads_ini_path[256];

int n_rules,debug,d;
int connectionsIndex = 0;
char buf[32], buf2[32];
int inx=0;

dictionary * reads_ini;

typedef struct
{
    int i_rule;
} timer_arg;

typedef struct
{
    char node[16];
    int  socket;
    char ip[16];
    int socket_port;
    char status[10];

}connection;

typedef struct
{
    char c_read_node[16];       // id read o vread
    char c_read_port[16];       //port alias (AN1,DO4,MBS23_1...). Translated by the port_mapping function
    char c_label_port[32];      //label of the port to add to the condition description string sent to the server
    char c_read_type[16];       //Reading type:
     int c_com_port;
     int c_val_write;
    char c_op[4];               // comparison operator
    double c_val;               // comparison value
    double c_toll;               // tolerance on the value
} read_item;



typedef struct
{
    char c_driver_node[16];     // id read o vread
    char c_driver_port[16];     //port alias (AN1,DO4,MBS23_1...). Translated by the port_mapping function
    char c_driver_type[16];     //Reading type:
    char c_driver_fun[6];       // write function
    int c_out_val;              // write value
    int c_out_zero_val;
     int c_com_port;
    int done;
} driver_item;

typedef struct
{
    int c_enabled;              // enabled yes/no
    int c_active;               // active yes/no
    char c_type[16];            //rule type: drive, alarmm, drivealarm
    int c_n_and_ops;            // no. of conditions in AND
    int c_n_out_ops;            // no. of actuations in AND
    int c_sec, c_sec_val;       // no. of seconds the condition(s) must hold, no. of seconds before going back to off
    double c_time,c_time_back, c_time_val;
    read_item c_rules[20];      // max 10 rules in AND
    driver_item c_driver[20];   // max 100 actuations
    char c_from_time[8];        // lower bound (hour:minutes) of the rule validity period
    char c_to_time[8];          // upper bound (hour:minutes) of the rule validity period
    char c_day_time[16];        // days on which a rule is valid (0=Sunday)
    char c_from_date[12];       // lower bound of the validity date
    char c_to_date[12];         // upper bound of the validity date
    int c_out_sec;              // no. of seconds the value is kept being sent to the driver
    char c_alarm_text[64];      // alarm text
    char c_alarm_back_text[64]; // alarm cleared text
    char c_alarm_back[4];       //(yes or no) whether to raise the alarm cleared notification
    int c_alarm_back_sec;       //how long to wait before an alarm can be considered cleared
    char c_alarm_type[8];       // alarm type: sms, email, app
    char c_alarm_ref[16];       // node the alarm refers to
    char c_alarm_state[4];      // current alarm state
    char c_to[128];             // recipient list
    char c_label[20];           // label
    char c_values_string[512];  //string holding the values read from the configured ports

    // parameters in run-time
    pthread_t c_thread;         // timer thread checking how long the condition holds
    timer_arg c_thread_arg;     // parameters for the timer thread
    int c_n_true;               // number of verified operators
    int c_n_thread;             //thread the rule belongs to; used to open the socket properly
    int c_cond_sec, c_drive_sec;// condition and actuation second counters
} rule;


static rule rules[90];
static connection connections[90];


void getServerIp (char *addr, char *ip)
{

    FILE *fp;
    char result[20];
    int i;
    char c;
    char command[128];



    sprintf(command,"ping -q -c 1 -t 1 -w 1 -W 1 %s | grep PING | sed -e \"s/).*//\" | sed -e \"s/.*(//\"",addr);

    fp = popen(command, "r");

    if(!fp)
    {
        fprintf(stderr, "Error opening file.\n");
    }

    i = 0;
    while((c = fgetc(fp)) != EOF)
    {
        result[i] = c;
        i++;
    }
    result[i-1] = '\0';

    sprintf(ip,"%s",result);

}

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
        for (index=0; index<12; index++)
        {
            mac[index2]=node[index];
            if((index+1) % 2 ==0 && (index+1)<12)
            {
                index2++;
                mac[index2]=':';
            }
            index2++;
        }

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


                }
            }
            sprintf(ip,"error");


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

void connectNode (char* node, int com_port){

    int i = 0;
    int find = 0;

    for (i=0;i<connectionsIndex;i++){
        if(strcmp(node,connections[i].node)==0){
            if(strcmp(connections[i].status,"offline")==0){
                  sprintf(connections[i].ip,getIp(connections[i].node));
                  connections[i].socket = connect_socket(connections[i].ip,connections[i].socket_port,connections[i].node);
                  if(connections[i].socket!=-1)
                    sprintf(connections[i].status,"online");
            }
            find=1;
        }
    }

    if(find==0){
        connectionsIndex=connectionsIndex+1;
        sprintf(connections[i].node,"%s",node);
        sprintf(connections[i].ip,getIp(connections[i].node));
        connections[i].socket_port = com_port;
        connections[i].socket = connect_socket(connections[i].ip,connections[i].socket_port,connections[i].node);
        if(connections[i].socket!=-1)
            sprintf(connections[i].status,"online");
        else
            sprintf(connections[i].status,"offline");
    }
}


int getSocketNode (char* node){

    int i = 0;

    for (i=0;i<connectionsIndex;i++){
        if(strcmp(node,connections[i].node)==0){
            if(strcmp(connections[i].status,"offline")==0){
                  sprintf(connections[i].ip,getIp(connections[i].node));
                  connections[i].socket = connect_socket(connections[i].ip,connections[i].socket_port,connections[i].node);
                  if(connections[i].socket>0)
                    sprintf(connections[i].status,"online");
                  return connections[i].socket;
            }else
                  return connections[i].socket;
        }
    }
    return -1;
}

void setNodeOffline (char* node){

    int i = 0;

    for (i=0;i<connectionsIndex;i++){
        if(strcmp(node,connections[i].node)==0){
            if(strcmp(connections[i].status,"online")==0){
                  sprintf(connections[i].status,"offline");
            }
        }
    }
}


/** Copies a text of the configuration, never longer than the field. */
static void read_text(dictionary *ini, char *key, char *dest, size_t size, char *otherwise)
{
    snprintf(dest, size, "%s", iniparser_getstring(ini, key, otherwise));
}

/** Accepts the operators in capital letters (GT, GE, LE...) and those of the web interface (gt, gq, lq...). */
static void read_operator(char *op)
{
    int k;
    for (k = 0; op[k] != '\0'; k++)
        op[k] = toupper((unsigned char)op[k]);
    if (strcmp(op, "GQ") == 0) strcpy(op, "GE");
    if (strcmp(op, "LQ") == 0) strcpy(op, "LE");
}

int init(int ac, char **av)
{


    if (ac != 3)
    {
        printf("usage: %s inifile\n", av[0]);
        return -1;
    }

    dictionary  *   ini ;
    ini=iniparser_load(av[1]);

    dictionary  *   iniConfig ;
    iniConfig=iniparser_load(av[2]);

    if (ini==NULL) return -1;
    if (iniConfig==NULL) return -1;

    debug = iniparser_getint(ini, "GLOBAL:DEBUG", -1);
    thread_sleep = iniparser_getint(ini, "GLOBAL:THREAD_SLEEP", -1);
    sprintf(addressServer,"%s",iniparser_getstring(iniConfig, "GLOBAL:IP_SERVER", NULL));
    getServerIp(addressServer,ipServer);

    portServer = iniparser_getint(iniConfig, "GLOBAL:PORT_SERVER", -1);
    sprintf(idNode,"%s", iniparser_getstring(iniConfig, "GLOBAL:ID_NODE", NULL));
    sprintf(db_path,"%s", iniparser_getstring(iniConfig, "GLOBAL:DB_PATH", NULL));
    store = iniparser_getint(iniConfig, "GLOBAL:STORE", -1);

    int com_port = iniparser_getint(iniConfig, "GLOBAL:COM_PORT", 4000);  // port of com_srv, when the rule does not tell another one

    n_rules = iniparser_getint(ini, "GLOBAL:N_RULES", -1);
    if (n_rules > 90) n_rules = 90;

    if (debug==1) printf("condition=%d\n", n_rules);

    int i;

    for (i=0; i < n_rules; i++)
    {

        sprintf(buf, "RULE%d:TYPE", i+1);
        read_text(ini, buf, rules[i].c_type, sizeof rules[i].c_type, "");

        sprintf(buf, "RULE%d:AND_OPS", i+1);
        rules[i].c_n_and_ops = iniparser_getint(ini, buf, -1);

        sprintf(buf, "RULE%d:OUT_OPS", i+1);
        rules[i].c_n_out_ops = iniparser_getint(ini, buf, -1);

        sprintf(buf, "RULE%d:SEC", i+1);
        rules[i].c_sec = iniparser_getint(ini, buf, -1);

        sprintf(buf, "RULE%d:SEC_VAL", i+1);
        rules[i].c_sec_val = iniparser_getint(ini, buf, -1);

        for (d=0; d < rules[i].c_n_out_ops; d++)
        {
            sprintf(buf, "RULE%d:DRIVER_NODE%d", i+1,d+1);
            read_text(ini, buf, rules[i].c_driver[d].c_driver_node, sizeof rules[i].c_driver[d].c_driver_node, "");

            sprintf(buf, "RULE%d:COM_PORT_DRIVER%d", i+1,d+1);
            rules[i].c_driver[d].c_com_port = iniparser_getint(ini, buf, com_port);

            connectNode(rules[i].c_driver[d].c_driver_node, rules[i].c_driver[d].c_com_port);

            sprintf(buf, "RULE%d:DRIVER_PORT%d", i+1,d+1);
            read_text(ini, buf, rules[i].c_driver[d].c_driver_port, sizeof rules[i].c_driver[d].c_driver_port, "");

            sprintf(buf, "RULE%d:FUN_DRIVER%d", i+1,d+1);
            read_text(ini, buf, rules[i].c_driver[d].c_driver_fun, sizeof rules[i].c_driver[d].c_driver_fun, "");

            sprintf(buf, "RULE%d:OUT_VAL%d", i+1,d+1);
            rules[i].c_driver[d].c_out_val = iniparser_getint(ini, buf, -1);

            sprintf(buf, "RULE%d:OUT_ZERO_VAL", i+1);
            rules[i].c_driver[d].c_out_zero_val = iniparser_getint(ini, buf, -1);

            rules[i].c_driver[d].done=0;
        }

        sprintf(buf, "RULE%d:OUT_SEC", i+1);
        rules[i].c_out_sec = iniparser_getint(ini, buf, -1);

        sprintf(buf, "RULE%d:ALARM_TEXT", i+1);
        read_text(ini, buf, rules[i].c_alarm_text, sizeof rules[i].c_alarm_text, "");

        sprintf(buf, "RULE%d:ALARM_BACK", i+1);
        read_text(ini, buf, rules[i].c_alarm_back, sizeof rules[i].c_alarm_back, "yes");

        sprintf(buf, "RULE%d:ALARM_BACK_TIME", i+1);
        rules[i].c_alarm_back_sec = iniparser_getint(ini, buf, 0);

        sprintf(buf, "RULE%d:ALARM_BACK_TEXT", i+1);
        read_text(ini, buf, rules[i].c_alarm_back_text, sizeof rules[i].c_alarm_back_text, "");

        sprintf(rules[i].c_alarm_state,"%s","OFF");

        sprintf(buf, "RULE%d:ID_RULE", i+1);
        read_text(ini, buf, rules[i].c_alarm_ref, sizeof rules[i].c_alarm_ref, "");

        sprintf(buf, "RULE%d:FROMTIME", i+1);
        read_text(ini, buf, rules[i].c_from_time, sizeof rules[i].c_from_time, "00:00");

        sprintf(buf, "RULE%d:TOTIME", i+1);
        read_text(ini, buf, rules[i].c_to_time, sizeof rules[i].c_to_time, "23:59");

        sprintf(buf, "RULE%d:DAY", i+1);
        read_text(ini, buf, rules[i].c_day_time, sizeof rules[i].c_day_time, "0,1,2,3,4,5,6");

        sprintf(buf, "RULE%d:FROMDATE", i+1);
        read_text(ini, buf, rules[i].c_from_date, sizeof rules[i].c_from_date, "01/01");

        sprintf(buf, "RULE%d:TODATE", i+1);
        read_text(ini, buf, rules[i].c_to_date, sizeof rules[i].c_to_date, "12/31");

        sprintf(buf, "RULE%d:TO", i+1);
        read_text(ini, buf, rules[i].c_to, sizeof rules[i].c_to, "");

        sprintf(buf, "RULE%d:ID_RULE", i+1);
        read_text(ini, buf, rules[i].c_label, sizeof rules[i].c_label, "");

        int j;

        for (j=0; j < rules[i].c_n_and_ops; j++)
        {

            sprintf(buf2, "RULE%d:NODE%d", i+1,j+1);
            read_text(ini, buf2, rules[i].c_rules[j].c_read_node, sizeof rules[i].c_rules[j].c_read_node, "");

            sprintf(buf, "RULE%d:COM_PORT%d", i+1,j+1);
            rules[i].c_rules[j].c_com_port = iniparser_getint(ini, buf, com_port);

            connectNode(rules[i].c_rules[j].c_read_node,  rules[i].c_rules[j].c_com_port);

            sprintf(buf2, "RULE%d:PORT%d", i+1,j+1);
            read_text(ini, buf2, rules[i].c_rules[j].c_read_port, sizeof rules[i].c_rules[j].c_read_port, "");

            sprintf(buf2, "RULE%d:PORT_LABEL%d", i+1,j+1);
            read_text(ini, buf2, rules[i].c_rules[j].c_label_port, sizeof rules[i].c_rules[j].c_label_port, "");

            sprintf(buf2, "RULE%d:VAL_WRITE%d", i+1,j+1);
            rules[i].c_rules[j].c_val_write = iniparser_getint(ini, buf2, 0);

            sprintf(buf2, "RULE%d:OP%d", i+1, j+1);
            read_text(ini, buf2, rules[i].c_rules[j].c_op, sizeof rules[i].c_rules[j].c_op, "");
            read_operator(rules[i].c_rules[j].c_op);

            sprintf(buf2, "RULE%d:VAL%d", i+1, j+1);
            rules[i].c_rules[j].c_val = iniparser_getdouble(ini, buf2, -1);

            sprintf(buf2, "RULE%d:TOLL%d", i+1, j+1);
            rules[i].c_rules[j].c_toll = iniparser_getdouble(ini, buf2, 0);

        }

        rules[i].c_n_true = 0;    // reset the condition counter
        rules[i].c_time = 0;
        rules[i].c_time_back = 0;
        rules[i].c_enabled = 1;   // enabled
        rules[i].c_active = 0;    // disables
        rules[i].c_thread = NULL;
    }

    return 0;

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

void close_socket(client_socket)
{

    close(client_socket);

}

// the result stays valid until the next call
char* send_socket(char* command, char* node)
{

    size_t msglen;
    int retcode,socket;
    static __thread char buffer[MAXBUF];

    buffer[0]='\0';
    msglen = strlen(command)+1;
    socket = getSocketNode(node);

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

// the result stays valid until the next call
char* call_remote_socket(char* remoteCommand)
{

    size_t msglen;
    int retcode;
    static __thread char buffer[MAXBUF];
    int remote_socket;
    struct sockaddr_in server_addr;

    if ((remote_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("Error in socket server()");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(portServer);
    server_addr.sin_addr.s_addr = inet_addr(ipServer);

    /* connect the socket to the server*/
    if ((connect(remote_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))) == -1)
    {
        perror("Error in connect server()");

    }

    if (debug==1) printf("Client connected to %s\n", ipServer);


    msglen = strlen(remoteCommand)+1;

    retcode = send(remote_socket, remoteCommand, msglen,MSG_NOSIGNAL);

    if(retcode==-1)
    {

        if (debug==1) printf("Failed to connect to remote server\n\n");
    }
    else
    {

        if (debug==1) printf("Sent %d (%u request) bytes on socket %d\n", retcode, (unsigned) msglen, remote_socket);

        if((retcode = recv(remote_socket, buffer, MAXBUF-1, 0)) > 0)
        {
            buffer[retcode] = '\0'; /*buffer must be a string*/
            if (debug==1) printf("\n\n>> message received :\n%s\n", buffer);
        }

    }

    close(remote_socket);

    return buffer;

}

void write_alarm(char *label, char *uid_list, char *descr, char *state, char *alarm_type, char *to, char* ref, char* values)	// uid: reading uid, descr: message, state: state
{
    char query[1024];
	char valueToSend[512];
    char command[1024];
    char timefile[64];
    char nowTime[8];
    char nowDay[2];
    char timesql[64];
    time_t rawtime;
    struct tm *timeinfo;
    int sqliteStatus;
    sqlite3 *db;

    //compute the actual timestamp, valid for all measurements
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(timefile, 64, "%Y-%m-%d-%H-%M-%S", timeinfo);
    strftime(timesql, 64, "%Y-%m-%d %H:%M:%S", timeinfo);
    strftime(timesql, 64, "%Y-%m-%d %H:%M:%S", timeinfo);
    strftime(nowTime, 8, "%H:%M:%S", timeinfo);
    strftime(nowDay, 2, "%w", timeinfo);
    // check whether the record exists
   // sprintf(query, "select state from tab_event where label='%s' order by id desc", label);
   // if (debug==1)
   //     printf("QUERY: %s\n", query);

    //sqliteStatus = sqlite3_prepare_v2(db,query,1000,&res, &tail);

   // if (sqliteStatus == SQLITE_OK)
   // {
   //     if (sqlite3_step(res) == SQLITE_ROW)
   //         sprintf(st,"%s", sqlite3_column_text(res, 0));
   //     else sprintf(st,"%s","null");

   //     if (strcmp(st, state) != 0 || strcmp(state, "on") == 0)	// current state different from the previous one, or on?
   //     {

    if(store==1 || store==3){
        sqliteStatus = sqlite3_open(db_path, &db);
        if (sqliteStatus != SQLITE_OK)
        {
            if (debug==1)
                printf("%s\n", sqlite3_errmsg(db));
            return;
        }
        sprintf(query, "insert into tab_event(label,uid_list,type,description,insdate,notify,state,sendto,sent) select '%s','%s','%s',replace('%s','\"',''),'%s','%s','%s',replace('%s','\"',''),'%s'", label, uid_list, "a", descr, timesql, alarm_type, state, to, "no");
        sqliteStatus = sqlite3_exec(db,query,0,0,0);
        if (sqliteStatus != SQLITE_OK)
            if (debug==1) printf("%s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
    }

    if(store==2 || store==3){

		if(strcmp(values,"")==0){
			sprintf(valueToSend,"");
		}else{
			sprintf(valueToSend,"(%s)",values);
		}

        sprintf(command,"{\"id\":\"1\",\"command\":\"event\",\"source\":\"%s\",\"destination\":\"%s\",\"data\":{\"kind\":\"alarm\",\"content\":\"%s%s\",\"data\":\"%s\",\"values\":\"%s\",\"id_rule\":\"%s\", \"state\":\"%s\"}}\n",idNode,ipServer,descr,valueToSend,timesql,values,ref,state);
        printf("%s",command);
        call_remote_socket(command);
    }
    //    }
   // }


}


void check_conditions(int i, char *uid_list)
{
    double v=0;
    char val[64];
    int tries = 0;
    char command[64];


    rules[i].c_n_true = 0;  // reset the counter at each loop

    int j;
    sprintf(rules[i].c_values_string,"");
    for (j=0; j < rules[i].c_n_and_ops; j++)
    {
        usleep(10000);
        if(rules[i].c_n_true>=0)
        {
            tries=0;
            strcpy(val, "NR");
            sprintf(command, "read %s %s\r\n",rules[i].c_rules[j].c_read_node,rules[i].c_rules[j].c_read_port);
            sprintf(val,"%s",send_socket(command,rules[i].c_rules[j].c_read_node));//sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_val);        // set the output value
            tries = tries+1;

            if(isdigit(*val) || (*val=='-' && isdigit(val[1])))
            {
                v = atof(val);  // read
                /*else
                {
                	strcat(uid_list, "*");
                	strcat(uid_list, rules[i].c_rules[j].c_read_alias_port);
                }*/

                //op. <
                if (strcmp(rules[i].c_rules[j].c_op, "LT")==0)
                    if (v < rules[i].c_rules[j].c_val)
                        //if (v < rules[i].c_rules[j].c_val)
                        rules[i].c_n_true++;   // one condition met

                //op. <=
                if (strcmp(rules[i].c_rules[j].c_op, "LE")==0)
                    if (v<= rules[i].c_rules[j].c_val)
                        //if (v <= rules[i].c_rules[j].c_val)
                        rules[i].c_n_true++;   // one condition met

                //op. =
                if (strcmp(rules[i].c_rules[j].c_op, "EQ")==0)
                    if (fabs(v - rules[i].c_rules[j].c_val) < 0.00001)
                        //if (v == rules[i].c_rules[j].c_val)
                        rules[i].c_n_true++;   // one condition met

                //op. !=
                if (strcmp(rules[i].c_rules[j].c_op, "NE")==0)
                    if (fabs(v - rules[i].c_rules[j].c_val) > rules[i].c_rules[j].c_toll)    // different, with tolerance
                        //if (v != rules[i].c_rules[j].c_val)    // different, with tolerance
                        rules[i].c_n_true++;   // one condition met

                //op. >=
                if (strcmp(rules[i].c_rules[j].c_op, "GE")==0)
                    if (v >= rules[i].c_rules[j].c_val)
                        //if (v >= rules[i].c_rules[j].c_val)
                        rules[i].c_n_true++;   // one condition met

                //op. >
                if (strcmp(rules[i].c_rules[j].c_op, "GT")==0)
                    if (v > rules[i].c_rules[j].c_val)
                        //if (v > rules[i].c_rules[j].c_val)
                        rules[i].c_n_true++;   // one condition met
            }
            else{
                rules[i].c_n_true=-1;
                setNodeOffline(rules[i].c_rules[j].c_read_node);
            }
        }

//        float v1=v;

         if(rules[i].c_rules[j].c_val_write==1)
            sprintf(rules[i].c_values_string,"%s%s=%.2f ",rules[i].c_values_string,rules[i].c_rules[j].c_label_port,v);
        else
            sprintf(rules[i].c_values_string,"");

        //sprintf(rules[i].c_values_string,"%s%s=%f;",rules[i].c_values_string,rules[i].c_rules[j].c_label_port,v1);
    }
    if (debug==1)
        printf("check_cond: rule %d, cond_true=%d\n\n", i+1, rules[i].c_n_true);


}

void *rule_thread(void *arg)     // thread handling rule i
{

    //int i_start = (int)arg;//args->i_rule;
    int i;
    char uid_list[128];
    int br1,d;
    char command[64];
    char nowTime[8];
    char resultWrite[8];
    char nowDay[2];
    char nowDate[12];
    time_t rawtime, s0, s1,s2;
    struct tm *timeinfo;

    while (1)
    {
        usleep(thread_sleep);
        for(i=0; i<n_rules; i++)
        {
            if (i<n_rules && rules[i].c_enabled)
            {

                check_conditions(i, uid_list);		// check the conditions, returns c_n_true
                br1 = 1;
                time(&rawtime);
                timeinfo = localtime(&rawtime);
                strftime(nowTime, 8, "%H:%M", timeinfo);
                strftime(nowDay, 2, "%w", timeinfo);
                // the dates of a rule are month/day, or year/month/day when they come from the web interface
                strftime(nowDate, sizeof nowDate, strlen(rules[i].c_from_date) == 10 ? "%Y/%m/%d" : "%m/%d", timeinfo);
                if (rules[i].c_n_true>=0 && strcmp(nowTime,rules[i].c_to_time)<=0 && strcmp(nowTime,rules[i].c_from_time)>=0 && strstr(rules[i].c_day_time,nowDay) != NULL && strcmp(nowDate,rules[i].c_to_date)<=0 && strcmp(nowDate,rules[i].c_from_date)>=0 )
                {
                    if (rules[i].c_n_true == rules[i].c_n_and_ops)     // all conditions true?
                    {
                        rules[i].c_time_back=0;
                        if(rules[i].c_time==0)
                        {
                            s0 = time(NULL);
                            rules[i].c_time=s0;
                        }

                        s0 = time(NULL);
                        if((s0-rules[i].c_time)>rules[i].c_sec)
                        {
                            br1 = 0;
                            //rules[i].c_time=0;
                        }//else
                        //br1=1;

                        //rules[i].c_cond_sec = rules[i].c_sec;     // wait for the conditions to hold
                        //while (rules[i].c_cond_sec > 0)     // decremented by main()
                        //{
                        //check_conditions(i, uid_list);
                        // check the conditions, returns c_n_true

                        double sub = (double)(s0-rules[i].c_time);

                        //if (debug)
                        printf("rule %d, cond_sec=%f, n_true=%d, n_and=%d\n", i+1, sub, rules[i].c_n_true, rules[i].c_n_and_ops );

                        //if (rules[i].c_n_true != rules[i].c_n_and_ops)     // all conditions still true?
                        //{
                        //br1 = 1;
                        //break;
                        //}
                        //}

                        if (!br1 && rules[i].c_n_true>=0)     // all conditions still true? activate the rule (set driver or alarm)
                        {
                            if (strcmp(rules[i].c_type, "drive") == 0 || strcmp(rules[i].c_type, "drivealarm") == 0)
                            {
                                for (d=0; d < rules[i].c_n_out_ops; d++)
                                {
                                    if(strcmp(rules[i].c_driver[d].c_driver_fun,"DOT")!=0 && strcmp(rules[i].c_driver[d].c_driver_fun,"FADT")!=0 && strcmp(rules[i].c_driver[d].c_driver_fun,"PWMT")!=0)
                                        sprintf(command, "write %s %s %d\r\n",rules[i].c_driver[d].c_driver_node,rules[i].c_driver[d].c_driver_port,rules[i].c_driver[d].c_out_val);
                                    else
                                        sprintf(command, "write %s %s %d %d\r\n",rules[i].c_driver[d].c_driver_node,rules[i].c_driver[d].c_driver_port,rules[i].c_driver[d].c_out_val, rules[i].c_out_sec);

                                    if(rules[i].c_driver[d].done==0)
                                    {
                                        sprintf(resultWrite,"%s",send_socket(command,rules[i].c_driver[d].c_driver_node));//sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_val);        // set the output value

                                        printf("-->COMMAND %s RESULT:%s\n\n",command,resultWrite);
                                        if(strstr(resultWrite,"OK")==NULL)
                                        {
                                            rules[i].c_driver[d].done=-1;
                                        }
                                        else
                                            rules[i].c_driver[d].done=1;
                                    }
                                    if (debug==1) printf("OUT: PORT=%s VAL=%d\n\n", rules[i].c_driver[d].c_driver_port, rules[i].c_driver[d].c_out_val);
                                }
                                // rules[i].c_driver[d].c_drive_sec = rules[i].c_out_sec;     // wait for the action to be kept
                                /* while (rules[i].c_drive_sec > 0)
                                 {
                                     check_conditions(i, uid_list);		// check the conditions, returns c_n_true
                                     if (rules[i].c_n_true == rules[i].c_n_and_ops)     // all conditions still true?
                                         rules[i].c_drive_sec = rules[i].c_out_sec;     // restart counting
                                     sleep(1);
                                 }*/

                                ////check_conditions(i, uid_list);		// check the conditions, returns c_n_true
                                ////if (rules[i].c_n_true == rules[i].c_n_and_ops)     // all conditions still true? activate the rule (set driver or alarm)
                                ////{}//continue;
                                /*else
                                {

                                if(strcmp(rules[i].c_driver_fun,"DOT")!=0)
                                    sprintf(command, "write %s %d %d\r\n",rules[i].c_driver_type,rules[i].c_driver_port,rules[i].c_out_zero_val);
                                else
                                    sprintf(command, "write %s %d %d %d\r\n",rules[i].c_driver_type,rules[i].c_driver_port,rules[i].c_out_zero_val, rules[i].c_out_sec);

                                if(strstr(rules[i].c_driver_alias_port,"MBS") != NULL){
                                    send_socket(command,rules[i].c_driver_ip,modbussocket,rules[i].c_driver_mac);//sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_val);        // set the output value
                                }else
                                    send_socket(command,rules[i].c_driver_ip,anadigsocketPort,rules[i].c_driver_mac);
                                //send_socket(command);//sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_val);        // set the output value
                                    ;//sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_zero_val);        // set the output value to zero
                                    if (debug==1) printf("OUT: PORT=%s VAL=%f\n\n", rules[i].c_driver_alias_port, rules[i].c_out_zero_val);
                                }*/
                            }
                            if (strcmp(rules[i].c_type, "alarm") == 0 || strcmp(rules[i].c_type, "drivealarm") == 0)
                            {
                                s2 = time(NULL);

                                if((s2-rules[i].c_time_val)>rules[i].c_sec_val){
                                    rules[i].c_time_val=0;
                                    if(rules[i].c_sec_val>0){
                                        sprintf(rules[i].c_alarm_state,"%s","OFF");
                                    }
                                }

                                if(strcmp(rules[i].c_alarm_state,"OFF")==0 && (s2-rules[i].c_time_val)>rules[i].c_sec_val){ //IF THE ALARM IS OFF AND THE RULE DISABLING TIME HAS ELAPSED

                                    write_alarm(rules[i].c_label, uid_list, rules[i].c_alarm_text, "on", rules[i].c_alarm_type, rules[i].c_to,rules[i].c_alarm_ref,rules[i].c_values_string);
                                    sprintf(rules[i].c_alarm_state,"%s","ON");
                                    rules[i].c_time_val=s2;

                                }
                            }

                        }
                        /*else
                        {
                            if (strcmp(rules[i].c_type, "drive") == 0 || strcmp(rules[i].c_type, "drivealarm") == 0)
                            {
                                if(strcmp(rules[i].c_driver_fun,"DOT")!=0)
                                    sprintf(command, "write %s %d %d\r\n",rules[i].c_driver_type,rules[i].c_driver_port,rules[i].c_out_zero_val);
                                else
                                    sprintf(command, "write %s %d %d %d\r\n",rules[i].c_driver_type,rules[i].c_driver_port,rules[i].c_out_zero_val, rules[i].c_out_sec);

                                if(strstr(rules[i].c_driver_alias_port,"MBS") != NULL){
                                    send_socket(command,rules[i].c_driver_ip,modbussocket,rules[i].c_driver_mac);//sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_val);        // set the output value
                                }else
                                    send_socket(command,rules[i].c_driver_ip,anadigsocketPort,rules[i].c_driver_mac);

                                //send_socket(command);//sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_zero_val);        // set the output value to zero
                                if (debug==1) printf("OUT: PORT=%s VAL=%f\n\n", rules[i].c_driver_alias_port, rules[i].c_out_zero_val);
                            }
                             if (strcmp(rules[i].c_type, "alarm") == 0 || strcmp(rules[i].c_type, "drivealarm") == 0)
                            {
                                write_alarm(rules[i].c_label, uid_list, rules[i].c_alarm_back_text, "OFF", rules[i].c_alarm_type, rules[i].c_to);	// alarm cleared text
                            }
                        }*/
                        /*if(br1 && rules[i].c_n_true>=0){
                            if(strcmp(rules[i].c_alarm_state,"ON")==0){//IF THE CONDITIONS ARE NO LONGER MET AND THE ALARM IS ON, SET IT TO OFF
                                printf("ENTERS HERE , br:%d\n\n",br1);
                                write_alarm(rules[i].c_label, uid_list, rules[i].c_alarm_back_text, "off", rules[i].c_alarm_type, rules[i].c_to,rules[i].c_alarm_ref);	// alarm cleared text
                                sprintf(rules[i].c_alarm_state,"%s","OFF");
                            }
                            for (d=0; d < rules[i].c_n_out_ops; d++)//if the conditions are no longer true reset the writes
                            {
                                rules[i].c_driver[d].done=0;
                            }
                         }*/
                    }
                    else
                    {
                         rules[i].c_time=0;
                        if(strcmp(rules[i].c_alarm_back,"yes")==0){ //is the alarm cleared notification required??

                            if(rules[i].c_time_back==0)
                            {
                                s1 = time(NULL);
                                rules[i].c_time_back=s1;
                            }

                            s1 = time(NULL);
                            if((s1-rules[i].c_time_back)>rules[i].c_alarm_back_sec)
                            {

                                if(strcmp(rules[i].c_alarm_state,"ON")==0) //IF THE CONDITIONS ARE NO LONGER MET AND THE ALARM IS ON, SET IT TO OFF
                                {

                                    write_alarm(rules[i].c_label, uid_list, rules[i].c_alarm_back_text, "off", rules[i].c_alarm_type, rules[i].c_to,rules[i].c_alarm_ref,rules[i].c_values_string);	// alarm cleared text
                                    //double diff2 = s1-rules[i].c_time_back;
                                    // printf("-->alarm off after %f:%s\n",diff2,rules[i].c_values_string);
                                    sprintf(rules[i].c_alarm_state,"%s","OFF");
                                }

                                for (d=0; d < rules[i].c_n_out_ops; d++)//if the conditions are no longer true reset the writes
                                {
                                    rules[i].c_driver[d].done=0;
                                }



                            }

                        }
                    }
                }



                // else rlsleep(500);

                /*else
                {
                    if (strcmp(rules[i].c_type, "drive") == 0 || strcmp(rules[i].c_type, "drivealarm") == 0)
                    {
                        if(strcmp(rules[i].c_driver_fun,"DOT")!=0)
                                sprintf(command, "write %s %d %d\r\n",rules[i].c_driver_type,rules[i].c_driver_port,rules[i].c_out_zero_val);
                            else
                               sprintf(command, "write %s %d %f %d\r\n",rules[i].c_driver_type,rules[i].c_driver_port,rules[i].c_out_zero_val, rules[i].c_out_sec);

                            if(strstr(rules[i].c_driver_alias_port,"MBS") != NULL){
                                send_socket(command,rules[i].c_driver_ip,modbussocket,rules[i].c_driver_mac);//sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_val);        // set the output value
                            }else
                                send_socket(command,rules[i].c_driver_ip,anadigsocketPort,rules[i].c_driver_mac);

                            //send_socket(command);
                        //sm_rule_prov->setFloatValue(rules[i].c_driver_uid, rules[i].c_out_zero_val);        // set the output value to zero
                        if (debug==1) printf("OUT: PORT=%s VAL=%f\n\n", rules[i].c_driver_alias_port, rules[i].c_out_zero_val);
                        //sleep(1);
                    }
                     if (strcmp(rules[i].c_type, "alarm") == 0 || strcmp(rules[i].c_type, "drivealarm") == 0)
                    {
                    //	write_alarm(uid_list, rules[i].c_alarm_back_text, "OFF", rules[i].c_alarm_type, rules[i].c_to);	// alarm cleared text
                    //	rlsleep(10*thread_sleep);	// attendi...
                    write_alarm(rules[i].c_label, uid_list, rules[i].c_alarm_back_text, "OFF", rules[i].c_alarm_type, rules[i].c_to);
                    }
                }*/

            }
        }
        //sleep(thread_sleep);
        //printf ("--->end thread rule %d\n\n",i+1);
    }
}

/*void *socket_thread(void *arg)
{

    int i,j,d ;
    int thread = (int)arg;
    while (1)
    {
        for (i=0; i < n_rules; i++)
        {
            for (d=0; d < rules[i].c_n_out_ops; d++)
            {
                if(rules[i].c_driver[d].c_driver_socket<0)
                {
                    if(strcmp(rules[i].c_driver[d].c_driver_ip,"127.0.0.1")!=0)
                        sprintf(rules[i].c_driver[d].c_driver_ip,"%s",getIp(rules[i].c_driver[d].c_driver_mac));

                    rules[i].c_driver[d].c_driver_socket = connect_socket(rules[i].c_driver[d].c_driver_ip,rules[i].c_driver[d].c_driver_socket_port,rules[i].c_driver[d].c_driver_mac,i,thread);
                    //printf("-->NODE %s DRIVER connected to socket: %d\n\n",rules[i].c_driver_node,rules[i].c_driver_socket);

                }
                else  printf("-->NODE %s connected to socket: %d\n\n",rules[i].c_driver[d].c_driver_node,rules[i].c_driver[d].c_driver_socket);
            }
            for (j=0; j < rules[i].c_n_and_ops; j++)
            {

                if(rules[i].c_rules[j].c_read_socket<0)
                {
                    if(strcmp(rules[i].c_rules[j].c_read_ip,"127.0.0.1")!=0)
                        sprintf(rules[i].c_rules[j].c_read_ip,"%s",getIp(rules[i].c_rules[j].c_read_mac));
                    rules[i].c_rules[j].c_read_socket = connect_socket(rules[i].c_rules[j].c_read_ip,rules[i].c_rules[j].c_read_socket_port,rules[i].c_rules[j].c_read_mac,i,thread);

                }
                else if (debug==1)printf("-->READING %s %d-%d connected to socket: %d\n\n",rules[i].c_rules[j].c_read_node,i,j,rules[i].c_rules[j].c_read_socket);


            }
        }

        sleep(5);
    }


}*/

void start_rules()
{
    pthread_t ruleThreads;
    //pthread_t threadsSocket[max_thread];
    int app=0;


    pthread_create(&ruleThreads, NULL, rule_thread, (void *)app);
    /*while (inx < max_thread)
    {

        inx=inx+1;

        app = i;

        i=i+n_rule_thread;


        pthread_create(&threadsSocket[inx], NULL, socket_thread, (void *)inx);

        printf("index:%d su %d - %d\n\n",inx,max_thread,i);

        for(index=app; index<app+n_rule_thread; index++)
        {
            if (index<n_rules)
            {
                rules[index].c_n_thread=inx;
            }
        }



    }*/


}

void update_timers()
{
    int i;
    for (i=0; i < n_rules; i++)
    {
        if (rules[i].c_cond_sec > 0) rules[i].c_cond_sec = rules[i].c_cond_sec - 1;
        if (rules[i].c_drive_sec > 0) rules[i].c_drive_sec = rules[i].c_drive_sec - 1;
    }
}




int main(int argc, char *argv[])
{
    if (init(argc, argv) != 0) return -1;




    start_rules();
    //call_socket("127.0.0.1",3002,"hello");
    time_t s0, s;
    while (1)
    {
        s0 = time(NULL);
        update_timers();
        s = time(NULL);
        while (s == s0)     // wait 1 sec (or rather what is left of it)
        {
            sleep(1);
            s = time(NULL);
        }
    }

    return 0;
}

