/**
 * @file ftp_server_net_util.cpp
 * @author Vladislav Mazur, 658 453 550, N01, CSCI 460, VIU
 * @version 1.0.0
 * @date March 27, 2025
 *
 * This file provides utility functions for handling socket operations,
 * including getting IPs and ports, closing sockets, and checking if sockets are ready.
 *
 */


#include "ftp_server_net_util.h"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>  
#include <netinet/in.h> 
#include <arpa/inet.h>  
#include <sys/select.h>  

using namespace std;


/**
 * @brief Closes a socket.
 * 
 * Closes a socket and resets its descriptor to -1 to be used again later.
 * 
 * @param sockDescriptor Reference to the socket descriptor to close.
 */
void closeSocket(int& sockDescriptor)
{
    //close socket, set it back to be used later
    close(sockDescriptor);
    sockDescriptor = -1;
}

/**
 * @brief Retrieves the port number associated with a socket descriptor.
 * 
 * @param sockDescriptor The socket descriptor.
 * @return The local port number, or 0 if retrieval fails.
 */
int getPortFromSocketDescriptor(const int sockDescriptor)
{
    struct sockaddr_in localAddr;
    socklen_t addrLen = sizeof(localAddr);

    getsockname(sockDescriptor, (struct sockaddr*)&localAddr, &addrLen);

    int portNum = ntohs(localAddr.sin_port);

    return portNum;
}

/**
 * @brief Retrieves the local IP address associated with a socket descriptor.
 * 
 * @param sockDescriptor The socket descriptor.
 * @return A dynamically allocated string containing the IP address.
 */
char* getIPAddressFromSocketDescriptor(const int sockDescriptor)
{
    struct sockaddr_in localAddr;
    socklen_t addrLen = sizeof(localAddr);

    getsockname(sockDescriptor, (struct sockaddr*)&localAddr, &addrLen);

    const char* ipAddress = inet_ntoa(localAddr.sin_addr);

    char* dynamicIP = (char*)malloc(strlen(ipAddress) + 1); 
    if (dynamicIP != NULL)
    {
        strcpy(dynamicIP, ipAddress);  
    }
    return dynamicIP;
}


/**
 * @brief Retrieves the remote port number from a connected socket descriptor.
 * 
 * @param sockDescriptor The socket descriptor.
 * @return The remote port number, or 0 if retrieval fails.
 */
int getRemotePortFromSocketDescriptor(const int sockDescriptor)
{
    struct sockaddr_in remoteAddr;
    socklen_t addrLen = sizeof(remoteAddr);

    getpeername(sockDescriptor, (struct sockaddr*)&remoteAddr, &addrLen);

    int remotePort = ntohs(remoteAddr.sin_port);
    return remotePort;

}


/**
 * @brief Retrieves the remote IP address from a connected socket descriptor.
 * 
 * @param sockDescriptor The socket descriptor.
 * @return A dynamically allocated string containing the IP address.
 */
char* getRemoteIPAddressFromSocketDescriptor(const int sockDescriptor)
{
    struct sockaddr_in remoteAddr;
    socklen_t addrLen = sizeof(remoteAddr);

    getpeername(sockDescriptor, (struct sockaddr*)&remoteAddr, &addrLen);

    const char* ipAddress = inet_ntoa(remoteAddr.sin_addr);

    char* dynamicIP = (char*)malloc(strlen(ipAddress) + 1); 
    if (dynamicIP != NULL)
    {
        strcpy(dynamicIP, ipAddress); 
    }
    return dynamicIP;
}

/**
 * @brief Checks whether a socket is ready to read using select().
 * 
 * @param sockDescriptor The socket descriptor to check.
 * @param timeoutSec     Timeout seconds.
 * @param timeoutUSec    Timeout microseconds.
 * @param isError        Set to true if an error occurred.
 * @param isTimedout     Set to true if the select timed out.
 * @return true if the socket is ready to read, false otherwise.
 */
bool isSocketReadyToRead(const int sockDescriptor, const int timeoutSec, const int timeoutUSec, bool& isError, bool& isTimedout)
{
    // set up fd set to use in select
    fd_set rfds;
    FD_ZERO(&rfds);
    FD_SET(sockDescriptor, &rfds);

    struct timeval tv;
    tv.tv_sec = timeoutSec;
    tv.tv_usec = timeoutUSec;

    int result = select(sockDescriptor + 1, &rfds, NULL, NULL, &tv);

    // if -1, there was an error
    if (result == -1)
    {
        isError = true;
        return false;
    }

    // if 0, it timed out
    if (result == 0)
    {
        isTimedout = true;
        return false;
    }

    return true;
}