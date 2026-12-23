/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Command deletePort: removes a probe.
 */

#include <iostream>
#include <fstream>
//MySql library
#include <mysql.h>
#include "../sql_value.h"
//rapidjson library
#include "document.h"
#include "rapidjson.h"
#include "filereadstream.h"

using namespace std;
using namespace rapidjson;


#define MAXBUF 2048

//function prototype ***************
MYSQL connectDB(); //connects to the DB
//**********************************


int main(int argc, char * argv[])
{

    printf("\n-------------\nDELETE PORT\n-------------\n");
    printf("check");
    int errorCode = 1; //error code to return

    //Opening file json
    FILE* pFile = fopen(argv[1], "r");
    char buffer[MAXBUF];
    FileReadStream is(pFile, buffer, sizeof(buffer));
    Document document;
    document.ParseStream<0, UTF8<>, FileReadStream>(is);
    fclose(pFile);

        // Database connection ******
           MYSQL mysql = connectDB();
        //*******************************

        string idServer;



        string query_delete;

        string id = document["id"].GetString();
        string portKind = document["port_name"].GetString();
        string pin = document["pin"].GetString();
        string port_name;

        if(portKind=="analog"){
            port_name="AI"+pin;

            query_delete= "DELETE FROM probe where node_code='"+sql_text(&mysql,id)+"' and port_name='"+sql_text(&mysql,port_name)+"'";
            if(mysql_query(&mysql, query_delete.c_str())){
                printf("Error in delete query Probe\n");
                cout << query_delete <<endl;
                errorCode = -4;
            }
            port_name="AO"+pin;
            query_delete= "DELETE FROM probe where node_code='"+sql_text(&mysql,id)+"' and port_name='"+sql_text(&mysql,port_name)+"'";
            if(mysql_query(&mysql, query_delete.c_str())){
                printf("Error in delete query Probe\n");
                cout << query_delete <<endl;
                errorCode = -4;
            }


        }

        if(portKind=="digital"){
            port_name="DI"+pin;

            query_delete= "DELETE FROM probe where node_code='"+sql_text(&mysql,id)+"' and port_name='"+sql_text(&mysql,port_name)+"'";
            if(mysql_query(&mysql, query_delete.c_str())){
                printf("Error in delete query Probe\n");
                cout << query_delete <<endl;
                errorCode = -4;
            }
            port_name="DO"+pin;

            query_delete= "DELETE FROM probe where node_code='"+sql_text(&mysql,id)+"' and port_name='"+sql_text(&mysql,port_name)+"'";
            if(mysql_query(&mysql, query_delete.c_str())){
                printf("Error in delete query Probe\n");
                cout << query_delete <<endl;
                errorCode = -4;
            }


        }


   // closes le resources
   mysql_close (&mysql);
   printf("\n%d",errorCode);

 return 0;
}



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

