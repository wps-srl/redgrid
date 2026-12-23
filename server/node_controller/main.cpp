/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Checks which gateways are online and records the changes.
 */
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <float.h>
#include <pthread.h>
#include <unistd.h>
#include "mysql.h"
#include <time.h>

using namespace std;




int debug;
char buf[32];


static char db_host[32] = "127.0.0.1";
static char db_user[32] = "root";
static char db_pass[32] = "";
static char db_name[32] = "redgrid";




void connectDB(){

/*const char* host; // connection host
const char* database;  // connection database
const char* db_user; // connection user name
const char* db_pass; // unencrypted password*/

//MYSQL mysql;

//read the connection parameters from file (dbParameters.txt)
#if defined WIN32
ifstream f("cmd\\dbParameters"); //name of the file to open, a path is also allowed (e.g. C:\\file.txt)
#else
ifstream f("cmd//dbParameters");
#endif

string s[4] = {"","","",""}; //string array to store parameters
string str;
int i=0; //counter

if(!f) {
    cout<<"The file with the DB parameters does not exist!";

}
else
{
     while(getline(f,str) && i<4) //while there is something to read ..
    {
        //cout << str;

        /* i=0 : host
           i=1 : database
           i=2 : db_user
           i=3 : db_pass (a null value means no password)*/

        s[i] = str;
        i++;
  }
    if(s[3]=="null"){
        s[3]="";
    }
    f.close(); //closes the file
}

sprintf(db_host,"%s",s[0].c_str());
sprintf(db_name,"%s",s[1].c_str());
sprintf(db_user,"%s",s[2].c_str());
sprintf(db_pass,"%s",s[3].c_str());

}

void *offline_thread(void *arg)
{

    char id[24];

    int count_offline = 1;
    MYSQL *connection, mysql;
    MYSQL_RES *result;
    MYSQL_ROW row;
    char query[2048];
    char name[1024];
    char id_rule[16];
    char ip[20];
     snprintf(id, sizeof id, "%s", (char *)arg);
     free(arg);//args->i_rule;
    try
      {
          mysql_init(&mysql);
          mysql_options(&mysql, MYSQL_SET_CHARSET_NAME, "utf8mb4");
          connection = mysql_real_connect(&mysql, db_host, db_user, db_pass, db_name, 0, 0, 0);
          if (connection == NULL)
          {
              printf("%s\n", mysql_error(&mysql));

          }
      }
      catch (int ex)
      {
          printf("%s\n", mysql_error(&mysql));

      }


    while (count_offline>0 && count_offline<4){
         printf("-->Node offline\n");
      sleep(300);
      result = NULL;
      sprintf(query, "select ip_address, name, id_rule from nodes where node_id='%s'",id);
      mysql_query(connection, query);
      result = mysql_store_result(connection);

      if (result != NULL)
      {

          while((row = mysql_fetch_row(result)))
          {
             snprintf(ip, sizeof ip, "%s", row[0] ? row[0] : "-1");
             mysql_real_escape_string(connection, name, row[1], strlen(row[1]) > 500 ? 500 : strlen(row[1]));
             snprintf(id_rule, sizeof id_rule, "%s", row[2] ? row[2] : "NULL");
             if(strcmp(ip,"-1")==0){
                count_offline++;
             }else
                count_offline=0;
          }
      }
      mysql_free_result(result);
    }



    if(count_offline==4){

      sprintf(query, "insert into events(event_type,content,inserted_at,id_rule,state,sent) select 'alarm','Node %s offline',now(), %s,'on','no'", name, id_rule);
      mysql_query(connection, query);
      sprintf(query, "update nodes set status='offline' where node_id='%s'", id);
       mysql_query(connection, query);
      //has been offline for 15 min
   }
    mysql_close(connection);

    return NULL;
}

void check_ip(){

    MYSQL *connection, mysql;
    MYSQL_RES *result;
    MYSQL_ROW row;
    char query[2048];
    char ip[20];
     char status[8];

    try
      {
          mysql_init(&mysql);
          mysql_options(&mysql, MYSQL_SET_CHARSET_NAME, "utf8mb4");
          connection = mysql_real_connect(&mysql, db_host, db_user, db_pass, db_name, 0, 0, 0);
          if (connection == NULL)
          {
              printf("%s\n", mysql_error(&mysql));
              return;
          }
      }
      catch (int ex)
      {
          printf("%s\n", mysql_error(&mysql));
          return;
      }


      while (1){
      result = NULL;
      sprintf(query, "select * from nodes where kind<>'server'");
      mysql_query(connection, query);
      result = mysql_store_result(connection);

      if (result != NULL)
        {

            while((row = mysql_fetch_row(result)))
            {
               snprintf(ip, sizeof ip, "%s", row[5] ? row[5] : "-1"); // -1: address unknown
               snprintf(status, sizeof status, "%s", row[9] ? row[9] : "");
               if(strcmp(ip,"-1")==0 && strcmp(status,"online")==0){

                  sprintf(query, "update nodes set status='waiting' where node_id='%s'", row[0]);
                  mysql_query(connection, query);
                    pthread_t thread;
                    char *node = strdup(row[0]); // the row is freed before the thread ends
                    if (pthread_create(&thread, NULL, offline_thread, node) == 0)
                        pthread_detach(thread);
                    else
                        free(node);

               }else
               {

                  if(strcmp(ip,"-1")!=0 && strcmp(status,"offline")==0){

                    sprintf(query, "update nodes set status='online' where node_id='%s'", row[0]);
                     mysql_query(connection, query);
                    {
                    char name[1024];
                    mysql_real_escape_string(connection, name, row[1], strlen(row[1]) > 500 ? 500 : strlen(row[1]));
                    sprintf(query, "insert into events(event_type,content,inserted_at,id_rule,state,sent) select 'alarm','Node %s online',now(), %s,'off','no'", name, row[8] ? row[8] : "NULL");
                    }
                    mysql_query(connection, query);

                  }else{
                    if(strcmp(ip,"-1")!=0 && strcmp(status,"waiting")==0){

                        sprintf(query, "update nodes set status='online' where node_id='%s'", row[0]);
                         mysql_query(connection, query);
                    }

                  }

               }

            }
        }
      mysql_free_result(result);
      sleep(300);
      }
   mysql_close(connection);
}





int main(int argc, char *argv[])
{
    //if (init(argc, argv) != 0) return -1;
    connectDB();
    //check_msgs();
    check_ip();

    return 0;
}
