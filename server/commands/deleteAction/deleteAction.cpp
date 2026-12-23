/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Command deleteAction: removes an action already executed.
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

//function prototype ****
 MYSQL connectDB();
//***********************

int main(int argc, char * argv[])
{printf("\n-------------\nDELETE ACTION\n-------------\n");

    int errorCode = 1; //error code to return

    //DB connection **********
      MYSQL mysql = connectDB();
    //****************************

/*
    char * cstr = new char [children.length()+1];
    strcpy (cstr, children.c_str()); */
    char *pch;

    string query_delete;
    pch = strtok (argv[1],";");

    while (pch != NULL)
    {
        query_delete = "DELETE FROM `actions` WHERE id='";
        query_delete.append(sql_text(&mysql,pch));
        query_delete.append("'");

        cout<<query_delete<<endl;

        if(mysql_query(&mysql, query_delete.c_str())){
        printf("Error in insert query!\n");
        cout << query_delete <<endl;
        errorCode = -4;
        }
        pch = strtok (NULL,";");
    }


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
ifstream f("cmd\\dbParameters.txt"); //name of the file to open, a path is also allowed (e.g. C:\\file.txt)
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

