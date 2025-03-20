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
#include <climits>
#include <sys/types.h>
#include <unistd.h>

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


    sendToClient(clientFtpSession.controlSocket, CONNECTED_RESPONSE, strlen(CONNECTED_RESPONSE));

    char currentDir[PATH_MAX];
    if (getcwd(currentDir, sizeof(currentDir)) != nullptr) 
    {
        clientFtpSession.rootDir = strdup(currentDir);
    } 
    else 
    {
        return;
    }

    while (clientFtpSession.controlSocket != -1) 
    {
        bool isError = false;
        bool isTimedout = false;
        if (isSocketReadyToRead(clientFtpSession.controlSocket, FTP_CLIENT_SESSION_TIMEOUT_SEC, FTP_CLIENT_SESSION_TIMEOUT_USEC, isError, isTimedout)) 
        {
            char requestBuffer[1024];
            ssize_t bytesReceived = receiveFromClient(clientFtpSession.controlSocket, requestBuffer, sizeof(requestBuffer) - 1);

            if (bytesReceived > 0) 
            {
                requestBuffer[bytesReceived] = '\0';
                interpretFtpRequest(requestBuffer, clientFtpSession);
            } 
            else 
            {
                // Connection lost or error occurred
                sendToClient(clientFtpSession.controlSocket, CONNECTION_RESET_BY_PEER, strlen(CONNECTION_RESET_BY_PEER));
                stopClientFTPSession(clientFtpSession);
                return;
            }
        } 
        else 
        {
            // Timeout or error occurred
            sendToClient(clientFtpSession.controlSocket, CONNECTION_RESET_BY_PEER, strlen(CONNECTION_RESET_BY_PEER));
            stopClientFTPSession(clientFtpSession);
            return;
        }
    }

}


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
void stopClientFTPSession(ClientFtpSession& clientFtpSession)
{
    string clientIP = getRemoteIPAddressFromSocketDescriptor(clientFtpSession.controlSocket);
    int clientPort = getRemotePortFromSocketDescriptor(clientFtpSession.controlSocket);

    cout << "FTP Server: Closing FTP Connection Client IP: " << clientIP << ", Port: " << clientPort << endl;

    closeSocket(clientFtpSession.controlSocket);
    closeSocket(clientFtpSession.dataSocket);
    closeSocket(clientFtpSession.dataListenerSocket);

    clientFtpSession.isUserAuthenticated = false;
    clientFtpSession.isLoggedIn = false;
    clientFtpSession.rootDir = nullptr;

}