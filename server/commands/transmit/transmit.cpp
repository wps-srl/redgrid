/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Command transmit: updates a live value in shared memory.
 */
#include <iostream>
#include <fstream>
#include <time.h>
//#include <mysql.h>
//librerie rapidjson
#include "document.h"
#include "rapidjson.h"
#include "filereadstream.h"
#include "rldataacquisitionprovider.h"

using namespace std;
using namespace rapidjson;
rlDataAcquisitionProvider *sm_data; //memory of the virtual readings
char memory_path[128], val[512];

#define MAXBUF 2048

//function prototype ****
 //MYSQL connectDB();
//***********************

int main(int argc, char * argv[])
{
    printf("\n-------------\nTRANSMIT\n-------------\n");


    int errorCode = 1; //error code to return



    //Opening file json
    FILE* pFile = fopen(argv[1], "r");
    char buffer[MAXBUF];
    FileReadStream is(pFile, buffer, sizeof(buffer));
    Document document;
    document.ParseStream<0, UTF8<>, FileReadStream>(is);
    fclose(pFile);

    FILE* pathFile = fopen("cmd/shmParameters", "r");
    char buffer1[MAXBUF];
    char data[64];
    fscanf(pathFile,"%[^\n]",buffer1);
    fclose(pathFile);

    //DB connection **********
     // MYSQL mysql = connectDB();
    //****************************

    string sensorId = document["sensor id"].GetString();
    string probePort = document["probe port"].GetString();
    string value = document["value"].GetString();

    #if defined WIN32
    sprintf(memory_path,"cmd\\%s_%s.shm",sensorId.c_str(),probePort.c_str()); //name of the file to open, a path is also allowed (e.g. C:\\file.txt)
    #else
    sprintf(memory_path,"%s%s_%s",buffer1,sensorId.c_str(),probePort.c_str());
    #endif

    //create the shared memory
    sm_data = new rlDataAcquisitionProvider(512, memory_path, 65536);
    sm_data->setAllowAddValues(1, 512);
    sm_data->setWriteErrorCount(0);
    sm_data->setReadErrorCount(0);
    sm_data->setLifeCounter(0);

    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
sprintf(data,"%s",ctime(&rawtime));
    sprintf(val,"%s",value.c_str());
    sm_data->setStringValue("data", val);
    sm_data->setStringValue("time", data);

    char command[512];




    /*sprintf(command,"echo %s-%s:%s >> transmitLog",sensorId.c_str(),probePort.c_str(),val);
    system("date >> transmitLog");
    system(command);
    system("echo >> transmitLog");*/

   /* string query_insert = "INSERT INTO signals (node_code,port,measurement,inserted_at) VALUES ('"+sensorId+"','"+probePort+"','"+value+"',now())";

    if(mysql_query(&mysql, query_insert.c_str())){
        printf("Error in insert query!\n");
        cout << query_insert <<endl;
        errorCode = -4;
    }*/

printf("\n%d",errorCode);
return 0;
}


/*
MYSQL connectDB(){

const char* host; // connection host
const char* database;  // connection database
const char* db_user; // connection user name
const char* db_pass; // unencrypted password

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

         i=0 : host
           i=1 : database
           i=2 : db_user
           i=3 : db_pass (a null value means no password)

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
db_pass = s[3].c_str(); // unencrypted password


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
}*/
