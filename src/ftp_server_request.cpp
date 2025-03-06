/**
 * @file ftp_server_request.cpp
 * @author Your Name, Student Number, Section, CSCI 460, VIU
 * @version 1.0.0
 * @date Date you have last modified your code in this file, e.g., August 05, 2021
 *
 * Describe the major functionalities that are performed by the code in this file.
 *
 */



//Include required library and custom header files.
#include "ftp_server_request.h"
#include "ftp_server_net_util.h"
#include "ftp_server_session.h"
#include "ftp_server_connection.h"
#include "ftp_server_passive.h"
#include "ftp_server_nlist.h"
#include "ftp_server_retrieve.h"
#include "ftp_server_response.h"


#include <iostream>
#include <cstring>

using namespace std;

//Implement all the functions prototyped in the header file ftp_server_request.h

void parseFtpRequest(const char* ftpRequest, char* requestName, char* requestArgument)
{
    //Break the 'ftpRequest' string into its parts, request name and request argument, by calling
    //strtok() or strsep() library function.
    //Copy the request name part to the memory pointed by 'requestName' and the request argument part 
    //to the memory pointed by 'requestArgument'. Call strcpy() or strncpy() to copy both name and argument.
    //Caller of this function will retrieve the request parts through these pointers.
}


void interpretFtpRequest(const char* ftpRequest, ClientFtpSession& clientFtpSession)
{
    //Separate the command and its argument by calling 'parseFtpRequest()' function. 
    //Make sure your 'requestName' and 'requestArgument' arguments passed to 'parseFtpRequest()' 
    //functionare valid pointers with appropriate size of memory allocated.
    //Determine, which valid FTP request has been sent, only the requests defined in 
    //this header file are valid for this FTP server.
    //Call appropriate 'handleFtpRequestXXXX()' function to handle a valid FTP request.
    //Call 'handleFtpRequestUnSupported()' if an invalid FTP request has been received.
}

void handleFtpRequestUnSupported(ClientFtpSession& clientFtpSession)
{
    //Send UNSUPPORTED_COMMAND_RESPONSE to the client by calling sendToClient() function
    //on clientFtpSession.controlSocket.
}

void handleFtpRequestQUIT(ClientFtpSession& clientFtpSession)
{
    //Send QUIT_RESPONSE to the client by calling sendToClient() function
    //on clientFtpSession.controlSocket.
    //Stop client ftp session by calling stopClientFTPSession() function.
}

void handleNotLoggedIn(ClientFtpSession& clientFtpSession)
{
    //Send NOT_LOGGED_IN_RESPONSE to the client by calling sendToClient() function
    //on clientFtpSession.controlSocket.
    //Stop client ftp session by calling stopClientFTPSession() function.
}

void handleFtpRequestUSER(const char* username, ClientFtpSession& clientFtpSession)
{
    //Handle USER command by comparing 'username' with the DEFAULT_USERNAME.
    //If the 'username' matches, set 'true' to 'clientFtpSession.isUserAuthenticated' and 
    //send USERNAME_OK_RESPONSE to the client by calling sendToClient() with clientFtpSession.controlSocket.
    //If the 'username' does not match, set 'false' to 'clientFtpSession.isUserAuthenticated',  
    //send INVALID_USERNAME_RESPONSE to the client, and stop client's ftp session by calling
    //stopClientFTPSession() function.
}

void handleFtpRequestPASS(const char* password, ClientFtpSession& clientFtpSession)
{
    //If 'clientFtpSession.isUserAuthenticated' is false or the 'password' does not match with
    //DEFAULT_PASSWORD, set clientFtpSession.isLoggedIn to false and call handleNotLoggedIn() 
    //to handle this unusual situation.
    //Otherwise, set clientFtpSession.isLoggedIn to true and send LOGIN_RESPONSE through
    //clientFtpSession.controlSocket by calling sendToClient() function.
}

void handleFtpRequestPWD(ClientFtpSession& clientFtpSession)
{
    //If 'clientFtpSession.isLoggedIn' is false, call handleNotLoggedIn() 
    //to handle this unusual situation.
    //If the client is logged in, determines the current working directory 
    //by calling getcwd() or get_current_dir_name() system call and send it to 
    //the client by calling 'sendToClient()' function.
}

int isValidPath(const char* path)
{
    //Return 1, if the path is valid, otherwise, 0.
    //A path is not valid, if any of the following is true
    //	    It starts with ".", "*", "/", "./" or "../"
    //	    It contains  "*", "/.", "/..", "./" or "../"

    return 0;
}

void handleFtpRequestCWD(const char* directory, ClientFtpSession& clientFtpSession)
{
    //If 'clientFtpSession.isLoggedIn' is false, call handleNotLoggedIn() 
    //to handle this unusual situation.
    //Determine whether 'directory' is valid or not by calling isValidPath() function.
    //If the 'directory' is not a valid directory, send INVALID_PATH_RESPONSE to the client
    //by calling sendToClient() function and return from this function.
    //Change current working directory to 'directory' by calling chdir() system call.
    //If change is successful, send CHANGE_DIRECTORY_RESPONSE to the client by calling 
    //sendToClient() function.
    //Otherwise, send CWD_FAIL_RESPONSE to the client by calling sendToClient() function.
}


void handleFtpRequestCDUP(ClientFtpSession& clientFtpSession)
{
    //If 'clientFtpSession.isLoggedIn' is false, call handleNotLoggedIn() 
    //to handle this unusual situation.
    //If the parent directory is beyond 'clientFtpSession.rootDir, send
    //CDUP_FAIL_RESPONSE to the client by calling sendToClient() function
    //and return from this function;
    //If the parent directory is not beyond 'clientFtpSession.rootDir, change current
    //working directory to the parent directory by calling chdir() system call.
    //If change is successful, send CHANGE_TO_PARENT_DIRECTORY_RESPONSE to the client by calling 
    //sendToClient() function.
    //Otherwise, send CDUP_FAIL_RESPONSE to the client by calling sendToClient() function.
}


void handleFtpRequestPASV(ClientFtpSession& clientFtpSession)
{
    //If 'clientFtpSession.isLoggedIn' is false, call handleNotLoggedIn() 
    //to handle this unusual situation.
    //If the client is logged in, enter into passive mode by calling 'enteringIntoPassive()' function'
    //'enteringIntoPassive()' function. 
}


void handleFtpRequestNLST(ClientFtpSession& clientFtpSession)
{
    //If 'clientFtpSession.isLoggedIn' is false, call handleNotLoggedIn() 
    //to handle this unusual situation.
    //If clientFtpSession.dataSocket is equal to -1, send DATA_LOCAL_ERROR_RESPONSE to the client
    //by calling sendToClient() function with clientFtpSession.controlSocket and return from this function.
    //If clientFtpSession.dataSocket is not equal to -1, call listDirEntries() with 
    //clientFtpSession.dataSocket in order to send the list of directory entries to the client.
    //If successful, send NLST_CONNECTION_CLOSE_RESPONSE to the client, send DATA_LOCAL_ERROR_RESPONSE
    //otherwise.
    //Close clientFtpSession.dataSocket by calling closeSocket() function.
}


void handleFtpRequestSIZE(const char* file, ClientFtpSession& clientFtpSession)
{
    //If 'clientFtpSession.isLoggedIn' is false, call handleNotLoggedIn() 
    //to handle this unusual situation.
    //Determine whether 'file' is valid or not by calling isValidPath() function.
    //If the 'file' is not valid, send INVALID_PATH_RESPONSE to the client
    //by calling sendToClient() function on clientFtpSession.controlSocket and 
    //return from this function.
    //If 'file' is valid, call getFileSize() in order to determine the size of the file.
    //If file size is greater than zero, send FILE_SIZE_RESPONSE with size value to the
    //client by calling sendToClient() function. You can call sprintf() library function
    //in order to format FILE_SIZE_RESPONSE with size value.
    //If file size is less than or equal to zero, send RETR_UNAVAILABLE_ERROR_RESPONSE to the client.
}


void handleFtpRequestRETR(const char* file, ClientFtpSession& clientFtpSession)
{
    //If 'clientFtpSession.isLoggedIn' is false, call handleNotLoggedIn() 
    //to handle this unusual situation.
    //If clientFtpSession.dataSocket is equal to -1, send DATA_LOCAL_ERROR_RESPONSE to the client
    //by calling sendToClient() function with clientFtpSession.controlSocket and return from this function.
    //Determine whether 'file' is valid or not by calling isValidPath() function.
    //If the 'file' is not valid, send INVALID_PATH_RESPONSE to the client by calling sendToClient() 
    //function on clientFtpSession.controlSocket.
    //If the file is valid, call sendFile() function on clientFtpSession.dataSocket.
    //If successful, send RETR_CONNECTION_CLOSE_RESPONSE to the client, send RETR_UNAVAILABLE_ERROR_RESPONSE
    //otherwise.
    //Close clientFtpSession.dataSocket by calling closeSocket() function.
}