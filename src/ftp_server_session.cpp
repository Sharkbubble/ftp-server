/**
 * @file ftp_server_session.cpp
 * @author Vladislav Mazur, 658 453 550, N01, CSCI 460, VIU
 * @version 1.0.0
 * @date March 27, 2025
 *
 * This file contains functions for starting and stopping an FTP session with a client. 
 * It handles client connection setup, manages FTP request interpretation, 
 * and session termination with error handling and timeout management.
 *
 */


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

/**
 * @brief Starts an FTP session with a client.
 * 
 * This function sends a connection acknowledgment response to the client. 
 * The function then waits for FTP requests from the client. 
 * 
 * @param clientFtpSession The FTP session information for the client.
 */
void startClientFTPSession(ClientFtpSession& clientFtpSession)
{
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
                sendToClient(clientFtpSession.controlSocket, CONNECTION_RESET_BY_PEER, strlen(CONNECTION_RESET_BY_PEER));
                stopClientFTPSession(clientFtpSession);
                return;
            }
        } 
        else 
        {
            sendToClient(clientFtpSession.controlSocket, CONNECTION_RESET_BY_PEER, strlen(CONNECTION_RESET_BY_PEER));
            stopClientFTPSession(clientFtpSession);
            return;
        }
    }
}


/**
 * @brief Stops an FTP session with a client.
 * 
 * This function closes the control, data, and listener sockets associated with 
 * the FTP session. It also logs a message with the client's IP address and port number.
 * 
 * @param clientFtpSession The FTP session information for the client.
 */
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