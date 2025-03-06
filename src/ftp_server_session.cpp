/**
 * @file ftp_server_session.cpp
 * @author Your Name, Student Number, Section, CSCI 460, VIU
 * @version 1.0.0
 * @date Date you have last modified your code in this file, e.g., August 05, 2021
 *
 * Describe the major functionalities that are performed by the code in this file.
 *
 */



//Include required library and custom header files.
#include "ftp_server_session.h"
#include "ftp_server_net_util.h"
#include "ftp_server_connection.h"
#include "ftp_server_request.h"
#include "ftp_server_response.h"


#include <iostream>
#include <cstring>

using namespace std;

//Implement all the functions prototyped in the header file ftp_server_session.h

void startClientFTPSession(ClientFtpSession& clientFtpSession)
{
    //Send CONNECTED_RESPONSE to the client using 'clientFtpSession.controlSocket' by calling
    //'sendToClient()' function.
    //Determine the current working directory by calling getcwd() or get_current_dir_name() system call and assign it to
    //'clientFtpSession.rootDir' field.
    //Do the followings as long as the client is connected, i.e., clientFtpSession.controlSocket is not equal to -1.
    //		Wait for client's FTP request for FTP_CLIENT_SESSION_TIMEOUT_SEC + 0.000001xFTP_CLIENT_SESSION_TIMEOUT_USEC time
    //		by calling 'isSocketReadyToRead()' function.
    //		If a request comes before the timeout, receive the request by calling receiveFromClient() function and
    //		interpret the request, take appropriate action, and sends appropriate response to the client by calling
    //		'interpretFtpRequest()' function.
    //		If timeout or error happens before a FTP request comes, send CONNECTION_RESET_BY_PEER to the client by
    //		calling sendToClient() function, stop client FTP session by calling 'stopClientFTPSession()' function and
    //		return from this function.
}


void stopClientFTPSession(ClientFtpSession& clientFtpSession)
{
    //Get client's IP address (e.g., 192.168.18.157) by calling getRemoteIPAddressFromSocketDescriptor() function with 
    //clientFtpSession.controlSocket.
    //Get client's port number (e.g., 47376) by calling getRemotePortFromSocketDescriptor() function with 
    //clientFtpSession.controlSocket.
    //Display a message as follows:
    //	"FTP Server: Closing FTP Connection Client IP: 192.168.18.157, Port: 47376"
    //
    //Close controlSocket, dataSocket, and dataListenerSocket of clientFtpSession by calling closeSocket() function
    //individually.
    //Set false to both clientFtpSession.isUserAuthenticated and clientFtpSession.isLoggedIn.
    //Set nullptr to clientFtpSession.rootDir.
}