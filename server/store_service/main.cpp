/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Stores the live values received from the gateways.
 */
#include <iostream>
#include <dirent.h>
#include "mysql.h"
#include <time.h>
#include "rlthread.h"
#include <fstream>

#include "rldataacquisition.h"
#include "rldataacquisitionprovider.h"
#include "rlmailbox.h"

#define MAXBUF 2048
using namespace std;
static char db_host[32] = "localhost";
static char db_user[32] = "root";
static char db_pass[32] = "";
static char db_name[32] = "redgrid";
rlThread *acq_thread;
char* id_node;
char* port;
char uid_inc_val[32];
char uid_inc_count[32];
int granularity,inc_count,status;
rlDataAcquisition *sm_val;
rlDataAcquisitionProvider *sm_inc;
char path[64],memory_path[64],mailbox_path[64], val[512],inc_path[64], inc_val[16];
double inc_val_temp, media;

MYSQL connectDB(){

const char* host; // connection host
const char* database;  // connection database
const char* db_user; // connection user name
const char* db_pass; // unencrypted password*/

MYSQL mysql;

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


host = s[0].c_str(); // connection host
database = s[1].c_str();  // connection database
db_user = s[2].c_str(); // connection user name
db_pass = s[3].c_str(); // unencrypted password*/


        // returns NULL on failure
        if (! mysql_init(&mysql)) {
                printf ("\nMemory allocation error.");
                exit (EXIT_FAILURE);
        }
        mysql_options(&mysql, MYSQL_SET_CHARSET_NAME, "utf8mb4");
        if (! mysql_real_connect (&mysql, host, db_user, db_pass, "", 0, NULL, 0)) {
                printf ("\nConnection error.");
                exit (EXIT_FAILURE);
        }
        // returns zero on success
        if (mysql_select_db (&mysql, database)) {
                printf ("\nDatabase selection error.\n");
                exit (EXIT_FAILURE);
        }
        printf ("DB connection established.\n");


return mysql;
}


void *acquire_data(void *arg)
{
    char query[1024];
    char timefile[64];
    time_t rawtime;
    struct tm *timeinfo;
    char path[256];
    int timeToStore;
    MYSQL *connection, mysql;
    double value2;

   /* FILE* pathFile = fopen("cmd/shmParameters", "r");
    char buffer1[MAXBUF];
    fscanf(pathFile,"%[^\n]",buffer1);
    fclose(pathFile);*/

    //read the connection parameters from file (dbParameters.txt)
    #if defined WIN32
        ifstream f("cmd\\shmParameters"); //name of the file to open, a path is also allowed (e.g. C:\\file.txt)
    #else
        ifstream f("cmd//shmParameters");
    #endif

    string str;
    getline(f,str);

     #if defined WIN32
    sprintf(inc_path,"shm\\inc"); //name of the file to open, a path is also allowed (e.g. C:\\file.txt)
    #else
    sprintf(inc_path,"%sinc",str.c_str());
    #endif

    #if defined WIN32
    sprintf(memory_path,"shm\\"); //name of the file to open, a path is also allowed (e.g. C:\\file.txt)
    #else
    sprintf(memory_path,"%s",str.c_str());
    #endif

    ifstream tm("cmd//storeParameters");

    string str2;
    getline(tm,str2);
    timeToStore = atoi(str2.c_str());

    printf("%d",timeToStore);

    sm_inc = new rlDataAcquisitionProvider(30, inc_path, 65536);
    sm_inc->setAllowAddValues(1, 30);
    sm_inc->setWriteErrorCount(0);
    sm_inc->setReadErrorCount(0);
    sm_inc->setLifeCounter(0);

         char v[16];
           char tempVal[512];

            DIR *dir;
            struct dirent *ent;

    while (true)
    {
        //rlsleep(ob_time * 1000);        // attendi
        rlsleep(5000);
        printf("SEARCH DATA...\n\n");
        value2=0;
          if ((dir = opendir (memory_path)) != NULL) {
            /* print all the files and directories within directory */
            while ((ent = readdir (dir)) != NULL) {
               if (strstr(ent->d_name, "_") != NULL) {
                    sprintf(uid_inc_val,"%s", ent->d_name);
                    sprintf(path,"%s%s",memory_path, ent->d_name);
                    id_node = strtok(ent->d_name, "_");
                    port = strtok(NULL, " ");
                    //sprintf(path,"shm\\%s", ent->d_name);
                    sprintf(mailbox_path,"%smailbox", memory_path);
                    sm_val= new rlDataAcquisition(mailbox_path, path, 65536);
                    sprintf(val,"%s",sm_val->stringValue("data"));
                    granularity =0;

                    for(int i =0; i < strlen(val); i++)
                        if(val[i]== 'x') granularity++;

                    if(granularity>0){
                    char *token2;
                    strcpy(tempVal,val);
                    token2= strtok(tempVal, "x");
                    value2=0;

                    while( token2 != NULL )
                    {
                             if(strcmp(token2,"")!=0)
                                value2=value2+atof(token2);

                             token2 = strtok(NULL, "x");
                         }

                    sprintf(val,"%f",value2/granularity);
                    }

                    granularity=0;


                    if(granularity==0){
                                sprintf(inc_val,"%s",sm_inc->stringValue(uid_inc_val));

                                if(((strstr(inc_val, "NR") != NULL) || (strstr(inc_val, "nan") != NULL)  || (strstr(inc_val, "DAQ_ERROR") != NULL)))
                                {

                                    sprintf(v,val);
                                    sprintf(uid_inc_count,"%s_inc",uid_inc_val);
                                    printf("-> WRITE %s=%s TO SHARED MEMORY\n",uid_inc_val,inc_val);

                                    sm_inc->setStringValue(uid_inc_val,v);
                                    sm_inc->setIntValue(uid_inc_count,1);
                                }else
                                {
                                    sprintf(uid_inc_count,"%s_inc",uid_inc_val);
                                    inc_count=1 + sm_inc->intValue(uid_inc_count);
                                    if(inc_count==timeToStore){
                                        try
                                        {
                                        inc_val_temp = atof(inc_val);
                                        if((strstr(ent->d_name, "EA") != NULL) || (strstr(ent->d_name, "EP") != NULL) || (strstr(ent->d_name, "ER") != NULL) )
                                            media=inc_val_temp;
                                        else
                                            media = inc_val_temp/timeToStore;

                                         MYSQL mysql = connectDB();

                                         //   mysql_init(&mysql);
                                         //   connection = mysql_real_connect(&mysql, db_host, db_user, db_pass, db_name, 0, 0, 0);
                                            if (&mysql == NULL)
                                            {
                                               printf("%s\n", mysql_error(&mysql));
                                            }else{
                                                printf("-> STORE %s=%f INTO DB\n",id_node,media);
                                                sprintf(query, "insert into signals(node_code,measurement,inserted_at,port) values ('%s','%f','%s','%s')", id_node, media, timefile,port);

                                                status = mysql_query(&mysql, query);
                                                if (status != 0)
                                                    printf("%s\n", mysql_error(&mysql));

                                                mysql_close(&mysql);
                                            }
               //
                                        }
                                        catch (int ex)
                                        {
                                            printf("%s\n", mysql_error(&mysql));
                                        }

                                        sm_inc->setStringValue(uid_inc_val,"0");
                                        sm_inc->setIntValue(uid_inc_count,1);
                                    }else{
                                        printf("--->%s",val);
                                        if((strstr(ent->d_name, "EA") != NULL) || (strstr(ent->d_name, "EP") != NULL) || (strstr(ent->d_name, "ER") != NULL) )
                                            inc_val_temp = atof(val);
                                        else
                                            inc_val_temp = atof(val) + atof(inc_val);
                                        sprintf(inc_val,"%f",inc_val_temp);
                                        printf("-> WRITE %s=%s TO SHARED MEMORY\n",uid_inc_val,inc_val);
                                        sm_inc->setStringValue(uid_inc_val,inc_val);
                                        sm_inc->setIntValue(uid_inc_count,inc_count);
                                    }

                                }


                    }

               }
            }
            closedir (dir);
            } else {
            /* could not open directory */
            perror ("");

            }


        //compute the actual timestamp, valid for all measurements
       time(&rawtime);
        timeinfo = localtime(&rawtime);
        strftime(timefile, 64, "%Y-%m-%d-%H-%M-%S", timeinfo);

      /*  for (int i=0; i < n_reads; i++)
        {
			for (int k=0; k<10; k++)    // try to read the memory up to 10 times
			{
			    strcpy(val, sm_val->stringValue(reads[i].c_uid));
			    if ((strcmp(val, "NR") != 0) && (strstr(val, "DAQ_ERROR") == NULL)) break;
			    rlsleep(500);
			}

			if ((strcmp(val, "NR") == 0) || (strstr(val, "DAQ_ERROR") != NULL)) continue;


                sprintf(query, "select id from tab_reading where uid='%s'", reads[i].c_uid);
                if (debug) printf("QUERY: %s\n", query);
				mysql_query(connection, query);
				result = mysql_store_result(connection);
				if (result != NULL)
				{
                    row = mysql_fetch_row(result);
                    if (row != NULL) strcpy(id_mapping, row[0]);
                    else strcpy(id_mapping, "");
                    mysql_free_result(result);

                    if (strcmp(id_mapping, "")!= 0)
                    {
                        sprintf(query, "insert into tab_production(id_reading,value,insdate) values (%s,'%s','%s')", id_mapping, val, timefile);
                        if (debug) printf("QUERY: %s\n", query);
                        state = mysql_query(connection, query);

                        if (state !=0)
                            printf("%s\n", mysql_error(connection));
                    }
				}

        }*/







    }
}



int main()
{



     acq_thread = new rlThread;
    acq_thread->create(acquire_data, NULL);
     while (true)
    {

            rlsleep(1000);

    }
    return 0;
}
