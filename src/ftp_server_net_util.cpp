/**
 * @file ftp_server_net_util.cpp
 * @author Your Name, Student Number, Section, CSCI 460, VIU
 * @version 1.0.0
 * @date Date you have last modified your code in this file, e.g., August 05, 2021
 *
 * Describe the major functionalities that are performed by the code in this file.
 *
 */



//Include required library and custom header files.
#include "ftp_server_net_util.h"

#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>  
#include <netinet/in.h> 
#include <arpa/inet.h>  
#include <sys/select.h>  

using namespace std;

//Implement all the functions prototyped in the header file ftp_server_net_util.h

void closeSocket(int& sockDescriptor)
{
    //close socket, set it back to be used later
    close(sockDescriptor);
    sockDescriptor = -1;
}

int getPortFromSocketDescriptor(const int sockDescriptor)
{
    struct sockaddr_in localAddr;
    socklen_t addrLen = sizeof(localAddr);

    // Get the local socket address (sockaddr_in) from 'socketDescriptor' by calling 'getsockname()' system call.
    getsockname(sockDescriptor, (struct sockaddr*)&localAddr, &addrLen);

    int portNum = ntohs(localAddr.sin_port);

    // Retrieve the port number from the local socket address by calling ntohs() library function and return it.
    return portNum;
}

//Get the local socket address (sockaddr_in) from 'socketDescriptor' by calling 'getsockname()' system call.
//Retrieve the IP address from the local socket address by calling inet_ntoa() library function
//and return it.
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


//Get the remote socket address (sockaddr_in) from 'socketDescriptor' by calling 'getpeername()' system call.
//Retrieve the port number from the remote socket address by calling ntohs() library function
//and return it.
int getRemotePortFromSocketDescriptor(const int sockDescriptor)
{
    struct sockaddr_in remoteAddr;
    socklen_t addrLen = sizeof(remoteAddr);

    getpeername(sockDescriptor, (struct sockaddr*)&remoteAddr, &addrLen);

    int remotePort = ntohs(remoteAddr.sin_port);
    return remotePort;

}


//Get the remote socket address (sockaddr_in) from 'socketDescriptor' by calling 'getpeername()' system call.
//Retrieve the IP address from the remote socket address by calling inet_ntoa() library function
//and return it.
char* getRemoteIPAddressFromSocketDescriptor(const int sockDescriptor)
{
    struct sockaddr_in remoteAddr;
    socklen_t addrLen = sizeof(remoteAddr);

    getpeername(sockDescriptor, (struct sockaddr*)&remoteAddr, &addrLen);

    char* remoteIp = inet_ntoa(remoteAddr.sin_addr);
    return remoteIp;
}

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