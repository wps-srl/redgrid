/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/**
 * @file
 * @brief Receives JSON messages from the gateways and runs the matching command.
 */
#include <iostream>
#include <cstdio>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <fstream> //to create files
#include <sstream> //to convert ms to string
#include <sys/time.h> //for the timestamp


#include "document.h"	// rapidjson's DOM-style API
#include "writer.h"
#include "stringbuffer.h"

#include <cstdio>

#if defined WIN32
#include <winsock2.h>
#include <WS2tcpip.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#endif

//ERROR CODES -------------
#define SUCCESS             "1"
#define ERR_GENERIC        "0"
#define ERR_FILE           "-1"
#define ERR_DB_CONNECTION "-2"
#define ERR_QUERY_SELECT   "-3"
#define ERR_QUERY_INSERT   "-4"
//---------------------------

//#define SERVERPORT 3002
//#define SERVERADDRESS "127.0.0.1"//"192.0.2.10"
#define MAXBUF 4096


using namespace std;
using namespace rapidjson;

//Type storing the Server port and address
typedef struct ServerAddress{
  unsigned int SERVERPORT;
  string SERVERADDRESS;
}ServerAddress;

struct socketDesc{
 int connect_socket;
 char client_address[INET_ADDRSTRLEN];
};

//function prototypes ****************************************************************
   void windowsCompatibility(); //runs instructions for Windows compatibility
   ServerAddress readServerAddress();// reads the Server address from file
   string response(string source, string destination, string code);
//***********************************************************************************

// The command name becomes a program to run and the identifiers become its
// arguments: accept only known names and plain identifiers.
static bool isIdentifier(const Document &document, const char *name)
{
    if(!document.HasMember(name)) return true;
    if(!document[name].IsString()) return false;

    string value = document[name].GetString();
    return value.find_first_not_of("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz_.:") == string::npos;
}

static bool isSafe(const Document &document)
{
    static const char *commands[] = {"store", "transmit", "event", "port", "parent", "child",
                                     "deletePort", "action", "deleteAction"};

    if(!document.IsObject()) return false;
    if(!document.HasMember("command")) return true;    // answered with its own error
    if(!document["command"].IsString()) return false;
    if(!isIdentifier(document, "id") || !isIdentifier(document, "source")) return false;

    string command = document["command"].GetString();
    bool known = false;
    for(size_t i = 0; i < sizeof(commands) / sizeof(commands[0]); i++)
        if(command == commands[i]) known = true;
    if(!known) return false;

    if(command == "action") return document.HasMember("source");
    if(command == "deleteAction") return document.HasMember("id");
    return document.HasMember("data");
}

void *connection_handler(void *socket_desc)
{

    ServerAddress address;
	int retcode;
	socketDesc *s = (socketDesc *)socket_desc;
    int connect_socket = s->connect_socket;
	// int connect_socket = *(int*)socket_desc;
	 //char * client_address = "192.0.2.10";
	//socklen_t client_addr_len;
	//struct sockaddr_in server_addr, client_addr;
	char buffer[MAXBUF];
	// used as the client address in string format
	string code;
    #if defined WIN32
    windowsCompatibility(); //procedures for Windows compatibility
	#endif


    address = readServerAddress(); //reads the address from file
                // receives the messages and prints them to output
            while ((retcode = recv(connect_socket, buffer, MAXBUF-1, 0)) > 0)
            {
                buffer[retcode] = '\0'; // buffer must be a string
                printf(">> message received from %s :\n%s\n", s->client_address, buffer);

                Document document;

                char *strtok_state = NULL;
                char *p = strtok_r(buffer, "\n", &strtok_state);

                while(p!=NULL){
                if (!document.ParseInsitu<0>(p).HasParseError()) // parsing json file ******************
                { //IF THERE ARE NO JSON SYNTAX ERRORS

                    if(!isSafe(document))
                    {
                        printf("\nMessage refused: unknown command or invalid identifier\n");
                        code = ERR_GENERIC;
                    }
                    else if(document.HasMember("command"))//IF THE COMMAND FIELD IS PRESENT
                    { string tmp = document["command"].GetString();

                        if(tmp != "action" && tmp != "deleteAction")
                        {

                            // Convert JSON document to string
                            StringBuffer strbuf;
                            Writer<StringBuffer> writer(strbuf);
                            document["data"].Accept(writer);

                            //file name preparation < data+timestamp+.json >
                            string fileName = "jsonData/data";
                                //compute milliseconds *********
                                struct timeval tv;
                                gettimeofday(&tv, NULL);
                                unsigned long long millisecondsSinceEpoch =(unsigned long long)(tv.tv_sec) * 1000 + (unsigned long long)(tv.tv_usec) / 1000;
                            /////convert long long in string
                            stringstream ss;
                            ss << millisecondsSinceEpoch;
                            string msString = ss.str();
                                //end of milliseconds computation ****
                                fileName.append(ss.str());
                                // two threads can get here in the same millisecond
                                stringstream thread_name;
                                thread_name << "_" << connect_socket;
                                fileName.append(thread_name.str());
                                fileName.append(".json");
                            //end of file name preparation < data+timestamp+.json >

                            ofstream f(fileName.c_str()); //creates the file if it does not exist, otherwise overwrites it!
                            if(!f)
                            {
                                cout << "\nError creating the file!\n";
                                code = ERR_GENERIC;
                                //return -1;
                            }
                            else
                            {
                                f << strbuf.GetString(); //anything can be written to the stream, strings

                                f.close(); //close the file
                                cout<<"\nWrite file " << fileName.c_str() << " succeeded!\n";

                                string command;

                                #if defined WIN32
                                command = "cmd\\";
                                command.append(document["command"].GetString());
                                command.append(".exe ");
                                command.append("\"");
                                command.append(fileName);
                                command.append("\"");
                                //cout << "command run: " << command<<endl;
                                #else
                                command = ".//cmd//";
                                command.append(document["command"].GetString());
                                command.append(" \"");
                                command.append(fileName);
                                command.append("\"");
                                #endif

                                FILE *in;
                                char bufferShell[MAXBUF];
                                //system(command.c_str());// runs the external command
                                if(!(in = popen(command.c_str(), "r")))
                                {
                                    cout<<"\nError in popen\n";
                                }
                                else
                                {
                                    while(fgets(bufferShell, sizeof(bufferShell), in)!=NULL){
                                    cout << bufferShell;
                                    }
                                }
                                pclose(in); cout <<"\n";

                                code=bufferShell;//store the error code

                                remove(fileName.c_str()); //removes the json file
                            }//closing else
                        }//end if the command is not action



                        // ACTION --------------------------------------------------------------------------------
                        else if(tmp == "action")
                             {

                                string command;

                                #if defined WIN32
                                command = "cmd\\";
                                command.append(document["command"].GetString());
                                command.append(".exe ");

                                command.append(document["id"].GetString());

                                //cout << "command run: " << command<<endl;
                                #else
                                command = ".//cmd//";
                                command.append(document["command"].GetString());
                                command.append(" ");
                                command.append(document["source"].GetString());
                                #endif


                                FILE *in;
                                char bufferShell[MAXBUF];
                                //system(command.c_str());// runs the external command
                                if(!(in = popen(command.c_str(), "r")))
                                {
                                    cout<<"\nError in popen\n";
                                }
                                else
                                {
                                    while(fgets(bufferShell, sizeof(bufferShell), in)!=NULL){
                                    cout << bufferShell;
                                    }
                                }
                                pclose(in); cout <<"\n";

                                code=bufferShell;//store the error code
                            }


                            // Delete Action ----------------------------------------------------------
                            else if(tmp == "deleteAction")
                                 {
                                     string command;

                                    #if defined WIN32
                                    command = "cmd\\";
                                    command.append(document["command"].GetString());
                                    command.append(".exe ");

                                    command.append(document["source"].GetString());

                                    //cout << "command run: " << command<<endl;
                                    #else
                                    command = ".//cmd//";
                                    command.append(document["command"].GetString());
                                    command.append(" ");
                                    command.append(document["id"].GetString());
                                    #endif

                                    FILE *in;
                                    char bufferShell[MAXBUF];
                                    //system(command.c_str());// runs the external command
                                    if(!(in = popen(command.c_str(), "r")))
                                    {
                                        cout<<"\nError in popen\n";
                                    }
                                    else
                                    {
                                        while(fgets(bufferShell, sizeof(bufferShell), in)!=NULL){
                                        cout << bufferShell;
                                    }
                                    }
                                    pclose(in); cout <<"\n";

                                    code=bufferShell;//store the error code
                                }

                    }// end if the json has no command parameter
                    else
                    {
                        printf("\nThe command parameter is missing from the json file!\n");
                        code = ERR_GENERIC;
                    }
                }//end if there is an error in the json
                else
                {
                    printf("\n\nSYNTAX ERROR IN THE JSON FILE!\n\n");
                    code = ERR_GENERIC;

                }
                p = strtok_r(NULL, "\n", &strtok_state);
            }

            // send the response to the client --------------------------------------------------------------------
             string msg="";
             int retcode;
             msg = response(address.SERVERADDRESS, s->client_address, code);
             size_t msglen = msg.length()+1;
             retcode = send(connect_socket, msg.c_str(), msglen, MSG_NOSIGNAL);
             printf("Sent %d (%u request) bytes on socket \n", retcode, (unsigned) msglen);
            //-----------------------------------------------------------------------------------------------

             printf("\n------------------------\n");

            }//end while (retcode....)

    // a gateway sends several messages on the same connection: close it only at the end
    close(connect_socket);
    delete s;
    return NULL;
}


int main(int argc, char * argv[])
{
    ServerAddress address;
    pthread_t thread_id;
	int server_socket, connect_socket, retcode;
	socklen_t client_addr_len;
	struct sockaddr_in server_addr, client_addr;
	char buffer[MAXBUF];
	char * client_address; // used as the client address in string format
	string code;
    #if defined WIN32
    windowsCompatibility(); //procedures for Windows compatibility
	#endif


    address = readServerAddress(); //reads the address from file

	// open the server socket
	if ((server_socket = socket(AF_INET,SOCK_STREAM,0)) == -1)
	{
		perror("\nError in server socket()\n");
		#if defined WIN32
		WSACleanup();
		#endif
		//exit(-1);
	}

        // prepare the local server address

        address = readServerAddress();

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(address.SERVERPORT);
        server_addr.sin_addr.s_addr = INADDR_ANY;

        // take the port again at once after a restart
        int reuse = 1;
        setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&reuse, sizeof(reuse));

        // socket bind
        if ((retcode = bind (server_socket, (struct sockaddr*)  &server_addr, sizeof(server_addr))) == -1)
        {
            perror("\nError in server socket bind()\n");
            #if defined WIN32
            WSACleanup();
            #endif
            return 1;
        }
            // socket listen
            if ((retcode = listen(server_socket, 32)) == -1)
            {
                perror("\nError in server socket listen()\n");
               	#if defined WIN32
                WSACleanup();
                #endif
                return 1;
            }

            client_addr_len = sizeof(client_addr);

	// loop waiting for connections
	while (1)
	{
	     printf("\n Server ready");
	    printf("\n Server ready %s on port %d (CTRL-C quits) \n", address.SERVERADDRESS.c_str(), address.SERVERPORT);
		// accept connections
		if ((connect_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) == -1)
		{
			perror("\nError in accept()\n");
			close(server_socket);
            #if defined WIN32
            WSACleanup();
            #endif
			//exit(-1);
		}
        else
        {
            // store the client address in string format
            client_address = inet_ntoa(client_addr.sin_addr);

            printf("\nClient @ %s connects on socket %d\n", client_address, connect_socket);
            // every thread needs its own copy: several gateways can connect together
             socketDesc *s = new socketDesc;
             s->connect_socket = connect_socket;
             snprintf(s->client_address, sizeof(s->client_address), "%s", client_address);

             // do not keep the connection of a gateway that disappeared
             struct timeval timeout;
             timeout.tv_sec = 60;
             timeout.tv_usec = 0;
             setsockopt(connect_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));

             if( pthread_create( &thread_id , NULL , connection_handler , (void*) s) != 0)
             {
                perror("could not create thread");
                close(connect_socket);
                delete s;
             }
             else pthread_detach(thread_id);


        }//end else

       	// FOR WINDOWS---------
        //WSACleanup();
		//------------------------------

    }//end of loop waiting for connections while (1)



}//end main()


string response(string source, string destination, string code){

string msg="";

if(code.length() < 3)
{
    msg = "{\"source:\""; msg.append(source); msg.append("\",\"destination\":\""); msg.append(destination); msg.append("\",\"data\":{\"code\":\"");
    msg.append(code); msg.append("\",\"message\":");

    if(code == "1")
        msg.append("\"success\"");
    else
        if(code == "0")
            msg.append("\"generic error\"");
        else
            if(code == "-1")
                msg.append("\"file handling error\"");
            else
                if(code == "-2")
                    msg.append("\"DB connection error\"");
                else
                    if(code == "-3")
                        msg.append("\"error in select query\"");
                    else
                        if(code == "-4")
                            msg.append("\"error in insert query\"");
                        else
                            msg.append("\"default error\"");

    msg.append("}");
}
else
{
    msg = "{\"id\":\"1\",\"command\":\"action\",\"source\":\"";
    msg.append(source);
    msg.append("\",\"destination\":\"");
    msg.append(destination);
    msg.append("\",");
    msg.append(code);
    msg.append("}");
}

return msg;
}


ServerAddress readServerAddress(){

ifstream f("serverAddress.txt"); //name of the file to open, a path is also allowed (e.g. C:\\file.txt)
ServerAddress address;
string ind;

    if(!f)
    {
        cout<<"The file with the DB parameters does not exist!";
    }
    else
    {
        if(f.good()) //while there is something to read ..
        {
            getline(f, ind); //reads the whole line from the file and stores it in the variable
            stringstream convert(ind);
            if ( !(convert >> address.SERVERPORT) )//give the value to Result using the characters in the string
            address.SERVERPORT = 0;//if that fails set Result to 0
        }
        if(f.good()) //while there is something to read ..
        {
            getline(f, address.SERVERADDRESS); //reads the whole line from the file and stores it in the variable
        }
        f.close(); //closes the file
    }


return address;
}













#if defined WIN32
void windowsCompatibility()
{

// FOR WINDOWS ************************************************************************************************************************
    WORD wVersionRequested;
    WSADATA wsaData;
    int err;

/* Use the MAKEWORD(lowbyte, highbyte) macro declared in Windef.h */
    wVersionRequested = MAKEWORD(2, 2);

    err = WSAStartup(wVersionRequested, &wsaData);
    if (err != 0) {
        /* Tell the user that we could not find a usable */
        /* Winsock DLL.                                  */
        printf("WSAStartup failed with error: %d\n", err);
        //return 1;
    }

/* Confirm that the WinSock DLL supports 2.2.*/
/* Note that if the DLL supports versions greater    */
/* than 2.2 in addition to 2.2, it will still return */
/* 2.2 in wVersion since that is the version we      */
/* requested.                                        */

    if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2) {
        /* Tell the user that we could not find a usable */
        /* WinSock DLL.                                  */
        printf("\nCould not find a usable version of Winsock.dll\n");
        WSACleanup();
        //return 1;
    }
    else
        printf("\nThe Winsock 2.2 dll was found okay\n");
	//*********************************************************************************************************************************************
}
#endif
