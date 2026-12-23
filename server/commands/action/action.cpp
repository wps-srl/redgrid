/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Command action: returns the pending actions of a node.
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


int main(int argc, char * argv[]){
    printf("\n-------------\nACTION\n-------------\n");

    int errorCode = 1; //error code to return

     MYSQL_RES *result;
     MYSQL_ROW row;

        // Database connection ******
           MYSQL mysql = connectDB();
        //*******************************

    string msgJson = "\"data\":{";


    //Select query to get the server id ------------------------------------------------------
        string query_select = "SELECT type,string,id,name,alarm,alarmCleared,sec,out_sec FROM actions WHERE nodeId='";

        query_select.append(sql_text(&mysql,argv[1]));
        query_select.append("'");

        if (mysql_query (&mysql, query_select.c_str())) {
                printf("Error in select query.\n");
                cout << query_select <<endl;
                errorCode = -3;
                cout << errorCode;
        }
        else
        {
            result = mysql_store_result(&mysql);
            if(result==NULL)
            {
                printf("\nThe select returned no result");
				errorCode = -3;
				cout << errorCode;
            }
            else
            {
                /*row = mysql_fetch_row(result);
                idServer = row[0];*/
                 unsigned int num_fields;
                 unsigned int i;
                  unsigned int count=1;


                 num_fields = mysql_num_fields(result);
              if(mysql_num_rows(result) > 0)
              {

                 while ((row = mysql_fetch_row(result)) && count <4)
                 {
                    if (count>1){

                        msgJson.append(",{");
                       // msgJson.append("\":[{");
                        }
                    else{

                        msgJson.append("\"actions\":[{");
                       // msgJson.append();
                    }


                    unsigned long *lengths;
                    lengths = mysql_fetch_lengths(result);
                    for(i = 0; i < num_fields; i++)
                    {
                        if(i==0){
                        msgJson.append("\"type\":\"");
                        msgJson.append(row[i]);
                        msgJson.append("\",");
                        }
                        else if(i==1){
                        msgJson.append("\"string\":\"");
                        msgJson.append(row[i]);
                        msgJson.append("\",");
                        }
                        else if(i==2){
                        msgJson.append("\"id\":\"");
                        msgJson.append(row[i]);
                        msgJson.append("\",");
                        }
                        else if(i==3) {
                        msgJson.append("\"label\":\"");
                        if(row[i] == NULL)
                            msgJson.append("");
                        else
                            msgJson.append(row[i]);
                        msgJson.append("\",");
                        }
                        else if(i==4) {
                        msgJson.append("\"alarm\":\"");
                        if(row[i] == NULL)
                            msgJson.append("");
                        else
                            msgJson.append(row[i]);
                        msgJson.append("\",");
                        }
                        else if(i==5)  {
                        msgJson.append("\"alarm_back\":\"");
                        if(row[i] == NULL)
                            msgJson.append("");
                        else
                            msgJson.append(row[i]);
                        msgJson.append("\",");
                        }else if(i==6)  {
                        msgJson.append("\"sec\":\"");
                        if(row[i] == NULL)
                            msgJson.append("");
                        else
                            msgJson.append(row[i]);
                        msgJson.append("\",");
                        } else if(i==7)  {
                        msgJson.append("\"out_sec\":\"");
                        if(row[i] == NULL)
                            msgJson.append("");
                        else
                            msgJson.append(row[i]);
                            msgJson.append("\"");
                        }


                    }
                        msgJson.append("}");
                        count=count+1;
                 }
                    // msgJson.erase(msgJson.length()-1);
                     msgJson.append("]}");

                     cout << msgJson;
              }
              else
              {   //if there are no commands do not print the date field.
                   msgJson.append("\"type\":\"noAction\"}");
                   cout << msgJson;
              }
            }
        }
 mysql_close (&mysql);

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
