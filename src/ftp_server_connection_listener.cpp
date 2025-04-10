/**
 * @file ftp_server_connection_listener.cpp
 * @author Vladislav Mazur, 658 453 550, N01, CSCI 460, VIU
 * @version 1.0.0
 * @date March 3, 2025
 *
 * This file handles setting up and managing the FTP server's listener socket.
 * Checks whether a socket is ready, starts it, accepts connections, and closes them.
 * 
 */


#include "ftp_server_connection_listener.h"
#include "ftp_server_net_util.h"
#include <sys/socket.h> 
#include <netinet/in.h>  
#include <arpa/inet.h>   
#include <unistd.h>       
#include <netdb.h>        
#include <iostream>
#include <cstring>

using namespace std;


/**
 * @brief Starts a TCP listener socket on the specified port.
 *
 * Creates a socket, and sets it to listen for incoming connections.
 *
 * @param port           A null-terminated string specifying the port to bind.
 * @param listenerSocket Reference to an integer where the created listener socket will be stored.
 * @param succeded       Reference to a boolean that will be set to true on success, false on failure.
 */
void startListenerSocket(char* port, int& listenerSocket, bool& succeded)
{
    char hostname[MAX_IP_ADDRESS_LENGTH];
    
    int getName = gethostname(hostname, sizeof(hostname) - 1);
    if (getName == -1)
    {
        succeded = false;
        return;
    }

    struct addrinfo hints, *result;
    memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_INET;  
    hints.ai_socktype = SOCK_STREAM;  
    hints.ai_flags = AI_PASSIVE; 
    
    int status = getaddrinfo(hostname, port, &hints, &result);
    if (status != 0)
    {
        succeded = false;
        return;
    }

    listenerSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (listenerSocket == -1)
    {
        succeded = false;
        free(result);
        return;
    }
    
    // Set the socket option to allow re-use of the port
    int yes = 1;
    int optStatus = setsockopt(listenerSocket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));
    if (optStatus == -1)
    {
        free(result);
        succeded = false;
        return;
    }

    int bindStatus = bind(listenerSocket, result->ai_addr, result->ai_addrlen);
    if (bindStatus == -1)
    {
        free(result);
        succeded = false;
        return;
    }

    int listenStatus = listen(listenerSocket, MAX_CLIENT_CONNECTIONS);
    if (listenStatus == -1)
    {
        free(result);
        succeded = false;
        return;
    }
 
    free(result);
    succeded = true;
}


/**
 * @brief Checks if the listener socket is ready to accept a connection.
 *
 * Waits for a connection request on the given socket for the specified timeout duration.
 *
 * @param listenerSocket The socket descriptor to monitor for readability.
 * @param timeoutSec     Timeout duration in seconds.
 * @param timeoutUSec    Additional timeout duration in microseconds.
 * @param isError        Reference to a boolean that will be set to true if an error occurs.
 * @param isTimedout     Reference to a boolean that will be set to true if a timeout occurs.
 * @return true if a connection request is waiting, false otherwise.
 */
bool isListenerSocketReady(const int listenerSocket, const int timeoutSec, const int timeoutUSec, bool& isError, bool&isTimedout)
{
    bool success = isSocketReadyToRead(listenerSocket, timeoutSec, timeoutUSec, isError, isTimedout);
    
    if (success == false)
    {
        if (isTimedout)
        {
            return false;
        }

        if (isError)
        {
            return false;
        }
    }
    return true;
}


/**
 * @brief Accepts an incoming client connection on a listener socket.
 *
 * Accepts a connection and retrieves the client's IP address and port number.
 * The accepted socket descriptor is returned in clientSocket.
 *
 * @param listenerSocket The listener socket descriptor to accept the connection on.
 * @param clientSocket   Reference to an integer where the new client socket descriptor will be stored.
 * @param clientIP       Reference to a char pointer which will point to the client's IP address as a string.
 * @param clientPort     Reference to an integer where the client's port number will be stored.
 */
void acceptClientConnection(const int listenerSocket, int& clientSocket, char*& clientIP, int& clientPort)
{
    struct sockaddr_in clientAddr;
    socklen_t addrLen = sizeof(clientAddr);

    clientSocket = accept(listenerSocket, (struct sockaddr*)&clientAddr, &addrLen);
    
    clientIP = inet_ntoa(clientAddr.sin_addr);
    clientPort = ntohs(clientAddr.sin_port);
}

/**
 * @brief Closes a listener socket.
 *
 * Shuts down the listener socket and releases the associated system resources.
 *
 * @param listenerSocket Reference to the socket descriptor to be closed.
 */
void closeListenerSocket(int& listenerSocket)
{
    close(listenerSocket);
}
