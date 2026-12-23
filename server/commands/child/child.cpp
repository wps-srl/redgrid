/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Command child: registers the nodes connected to a gateway.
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

    printf("\n-------------\nCHILD\n-------------\n");
    printf("check\n");
    int errorCode = 1; //error code to return
    int exist=0;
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
        MYSQL_RES *result;
        MYSQL_ROW row;


        //Select query to get the server id ------------------------------------------------------
        const char* query_select = "SELECT node_id FROM nodes WHERE kind='server'";
        if (mysql_query (&mysql, query_select)) {
                printf("Error in select query.\n");
                cout << query_select <<endl;
                errorCode = -3;
        }
        else
        {
            result = mysql_store_result(&mysql);
            if(result==NULL){
                printf("\nThe select returned no result");
				errorCode = -3;
            }
            else
            {
                row = mysql_fetch_row(result);
                idServer = row[0];
            }
        }

	if(errorCode!=-3)
	{


        string query_insert;

        string id = document["id"].GetString();
        string lat = document["lat"].GetString();
        string lon = document["long"].GetString();
		string kind = document["kind"].GetString();
        string children = document["children"].GetString();

        string query_select2 = "SELECT node_id FROM nodes WHERE node_id='"+id+"'";
        if (mysql_query (&mysql, query_select2.c_str())) {
                printf("Error in select query.\n");
                cout << query_select <<endl;
                errorCode = -3;
        }
        else
        {
            result = mysql_store_result(&mysql);

            if(mysql_num_rows(result)==0){
                printf("\nThe select returned no result");
				exist=0;

            }
            else
            {
                 exist=1;
            }
        }

        if(exist==0){

        if(!children.empty())
        {   // if it is a gateway ---------------------------------------------------------------
            //insert into events the information about the new gateway
            query_insert = "INSERT INTO events(event_type, content, inserted_at) VALUES ('info','Gateway : "+sql_text(&mysql,id)+" successfully recorded',now())";
            if(mysql_query(&mysql, query_insert.c_str())){
                printf("Error in insert query gateway Events\n");
                cout << query_insert <<endl;
                errorCode = -4;
            }
            //insert the parent json node in the database
            query_insert = "INSERT INTO nodes(node_id,name,is_new,latitude,longitude,ip_address,optimal_frequency,kind) VALUES ('"+sql_text(&mysql,id)+"', '"+sql_text(&mysql,id)+"', 1, '"+sql_text(&mysql,lat)+"', '"+sql_text(&mysql,lon)+"', "+" NULL, 10, '"+sql_text(&mysql,kind)+"')";
            if(mysql_query(&mysql, query_insert.c_str())){
                printf("Error in insert query gateway no.1.\n");
                cout << query_insert <<endl;
                errorCode = -4;
            }
            //query_insert.clear();
            query_insert = "INSERT INTO node_tree(parent_code,child_code) VALUES ('"+sql_text(&mysql,idServer)+"' ,'"+sql_text(&mysql,id)+"')";
            if(mysql_query(&mysql, query_insert.c_str())){
                printf("Error in insert query node_tree gateway no.1.\n");
                cout << query_insert <<endl;
                errorCode = -4;
            }

            //insert the gateway children
            string idChild;
            string latChild;
            string lonChild;
			string childKind;

            char * cstr = new char [children.length()+1];
            strcpy (cstr, children.c_str());
            char *pch;
            //printf ("Splitting string \"%s\" into tokens\n", cstr);

            pch = strtok (cstr,"#;");


            while (pch != NULL)
            {
                idChild = pch;
                latChild = pch = strtok (NULL,"#;");
                lonChild = pch = strtok (NULL,"#;");
				childKind = pch = strtok (NULL, "#;");

                query_insert = "INSERT INTO nodes(node_id,name,is_new,latitude,longitude,ip_address,optimal_frequency,kind) VALUES ('"+sql_text(&mysql,idChild)+"', '"+sql_text(&mysql,idChild)+"', 1, '"+sql_text(&mysql,latChild)+"', '"+sql_text(&mysql,lonChild)+"', "+" NULL, 10, '"+sql_text(&mysql,childKind)+"')";
                printf("%s\n",query_insert.c_str());
                if(mysql_query(&mysql, query_insert.c_str())){
                    printf("Error in insert query n-th gateway.\n");
                    cout << query_insert <<endl;
                    errorCode = -4;
                }
                query_insert = "INSERT INTO node_tree(parent_code,child_code) VALUES ('"+sql_text(&mysql,id)+"' , '"+sql_text(&mysql,idChild)+"')";
                if(mysql_query(&mysql, query_insert.c_str())){
                    printf("Error in insert query node_tree n-th gateway\n");
                    cout << query_insert <<endl;
                    errorCode = -4;
                }
                pch = strtok(NULL,"#;");
            }

        }
        else
        {   query_insert = "INSERT INTO events(event_type, content, inserted_at) VALUES ('info','"+sql_text(&mysql,kind)+" : "+sql_text(&mysql,id)+" successfully recorded',now())";

            if(mysql_query(&mysql, query_insert.c_str())){
                printf("Error in insert query Node Events\n");
                cout << query_insert <<endl;
                errorCode = -4;
            }

            query_insert = "INSERT INTO nodes(node_id,name,is_new,latitude,longitude,ip_address,optimal_frequency,kind) VALUES ('"+sql_text(&mysql,id)+"', '"+sql_text(&mysql,id)+"', 1, '"+sql_text(&mysql,lat)+"', '"+sql_text(&mysql,lon)+"', "+" NULL, 10, '"+sql_text(&mysql,kind)+"')";
            printf("%s\n",query_insert.c_str());
            if(mysql_query(&mysql, query_insert.c_str())){
                    printf("Error in insert query node.\n");
                    cout << query_insert <<endl;
                    errorCode = -4;
            }
            query_insert = "INSERT INTO node_tree(parent_code,child_code) VALUES ('"+sql_text(&mysql,idServer)+"' ,'"+sql_text(&mysql,id)+"')";
            if(mysql_query(&mysql, query_insert.c_str())){
                printf("Error in insert query node_tree gateway no.1.\n");
                cout << query_insert <<endl;
                errorCode = -4;
            }
        }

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

