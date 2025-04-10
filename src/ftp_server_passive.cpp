/**
 * @file ftp_server_passive.cpp
 * @author Vladislav Mazur, 658 453 550, N01, CSCI 460, VIU
 * @version 1.0.0
 * @date April 6, 2025
 *
 * This file handles the setup and management of passive FTP mode.
 * It starts a passive listener socket, constructs the passive mode 
 * success response, and manages incoming data connections from clients.
 *
 */


#include "ftp_server_passive.h"
#include "ftp_server_connection_listener.h"
#include "ftp_server_connection.h"
#include "ftp_server_net_util.h"
#include "ftp_server_response.h"
#include <iostream>
#include <cstring>
#include <stdlib.h>
#include <sys/socket.h>  
#include <netinet/in.h> 
#include <arpa/inet.h>  
#include <sys/select.h>  

using namespace std;



/**
 * @brief Constructs the passive mode success response string.
 * 
 * The IP address is formatted with commas instead of dots, and the port is split into
 * two parts.
 * 
 * @param response The output string to store the passive mode response.
 * @param passiveListenerSockDescriptor The socket descriptor used to extract IP and port info.
 */
void createPassiveSuccessResponse(char* response, const int passiveListenerSockDescriptor)
{
    int port = getPortFromSocketDescriptor(passiveListenerSockDescriptor);

    char* ipAddress = getIPAddressFromSocketDescriptor(passiveListenerSockDescriptor);

    char ipWithCommas[32]; 
    strncpy(ipWithCommas, ipAddress, sizeof(ipWithCommas));
    ipWithCommas[sizeof(ipWithCommas) - 1] = '\0'; 

    for (int i = 0; ipWithCommas[i] != '\0'; i++) 
    {
        if (ipWithCommas[i] == '.')
        {
            ipWithCommas[i] = ',';
        }
    }

    int p1 = port / 256;
    int p2 = port % 256;

    sprintf(response, PASSIVE_SUCCESS_RESPONSE, ipWithCommas, p1, p2);
}

/**
 * @brief Starts the passive listener socket on the default port.
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 * @param succeded Reference to a boolean flag to indicate if the listener was started successfully.
 */
void startPassiveListener(ClientFtpSession& clientFtpSession, bool& succeded)
{
    char passivePort[] = PASSIVE_DEFAULT_PORT;
    startListenerSocket(passivePort, clientFtpSession.dataListenerSocket, succeded);
}

/**
 * @brief Stops the passive listener socket.
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void stopPassiveListener(ClientFtpSession& clientFtpSession)
{
    closeSocket(clientFtpSession.dataListenerSocket);
}

/**
 * @brief Handles the process of entering passive mode:
 *        - Starts the passive listener
 *        - Sends the passive success response
 *        - Waits for a client data connection
 *        - Accepts the incoming connection
 *        - Responds to the client based on success, failure, or timeout
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void enteringIntoPassive(ClientFtpSession& clientFtpSession)
{
    bool listenerStarted = false;
    startPassiveListener(clientFtpSession, listenerStarted);

    if (listenerStarted) 
    {
        char passiveResponse[FTP_RESPONSE_MAX_LENGTH];
        createPassiveSuccessResponse(passiveResponse, clientFtpSession.dataListenerSocket);

        sendToClient(clientFtpSession.controlSocket, passiveResponse, strlen(passiveResponse));

        bool isError = false;
        bool isTimedOut = false;

        if (isListenerSocketReady(clientFtpSession.dataListenerSocket, DATA_CONNECTION_TIME_OUT_SEC, DATA_CONNECTION_TIME_OUT_USEC, isError, isTimedOut)) 
        {
            if (!isTimedOut && !isError) 
            {
                char* clientIP = nullptr;
                int clientPort = 0;
                acceptClientConnection(clientFtpSession.dataListenerSocket, clientFtpSession.dataSocket, clientIP, clientPort);

                if (clientFtpSession.dataSocket != -1) 
                {
                    sendToClient(clientFtpSession.controlSocket, DATA_CONNECTION_SUCCESS_RESPONSE, strlen(DATA_CONNECTION_SUCCESS_RESPONSE));
                } 
                else 
                {
                    sendToClient(clientFtpSession.controlSocket, DATA_OPEN_CONNECTION_ERROR_RESPONSE, strlen(DATA_OPEN_CONNECTION_ERROR_RESPONSE));
                }
            } 
            else 
            {
                if (isTimedOut) 
                {
                    sendToClient(clientFtpSession.controlSocket, PASSIVE_ERROR_TIMEOUT_RESPONSE, strlen(PASSIVE_ERROR_TIMEOUT_RESPONSE));
                } 
                else if (isError) 
                {
                    sendToClient(clientFtpSession.controlSocket, PASSIVE_ERROR_RESPONSE, strlen(PASSIVE_ERROR_RESPONSE));
                }
            }
        }
        stopPassiveListener(clientFtpSession);
    }
}