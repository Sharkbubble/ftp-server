/**
 * @file ftp_server_connection_listener.cpp
 * @author Your Name, Student Number, Section, CSCI 460, VIU
 * @version 1.0.0
 * @date Date you have last modified your code in this file, e.g., August 05, 2021
 *
 * Describe the major functionalities that are performed by the code in this file.
 *
 */



//Include required library and custom header files.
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

//Implement all the functions prototyped in the header file ftp_server_connection_listener.h


//Get the 'hostname' of the machine where this code is executing by calling gethostname() system call.
//Get the 'addrinfo' by calling getaddrinfo() system call with 'hostname', 'port' and an 'addrinfo' 
//hints of AF_INET, SOCK_STREAM, and AI_PASSIVE. 
//Open a socket by calling socket() system call with 'listenerSocket' and the address 
//family, the socket type, and the protocol of the above 'addrinfo'
//Set the socket option of 'listenerSocket' socket to re-use the port (SOL_SOCKET, SO_REUSEADDR) by 
//calling setsockopt() system call. 
//Bind  the IP address from 'addrinfo' to 'listenerSocket' by calling bind() system call.
//Make the 'listenerSocket' ready to listen connection request by calling listen() system call.
//Set true to 'succeded' once everything above is done successfully. False, otherwise.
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
        freeaddrinfo(result);
        return;
    }
    
    // Set the socket option to allow re-use of the port
    int yes = 1;
    int optStatus = setsockopt(listenerSocket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));
    if (optStatus == -1)
    {
        freeaddrinfo(result);
        succeded = false;
        return;
    }

    int bindStatus = bind(listenerSocket, result->ai_addr, result->ai_addrlen);
    if (bindStatus == -1)
    {
        freeaddrinfo(result);
        succeded = false;
        return;
    }

    int listenStatus = listen(listenerSocket, MAX_CLIENT_CONNECTIONS);
    if (listenStatus == -1)
    {
        freeaddrinfo(result);
        succeded = false;
        return;
    }
 
    freeaddrinfo(result);
    succeded = true;
}


//Call 'isSocketReadyToRead()' function to wait for a connection request until 'timeoutSec' + 'timeoutUsec' time.
//If no connection request has been received before the time out, set 'isTimedout' value to 'true'.
//If any error occurs, set 'isError' value to 'true'.
//Return true if there is any remote connection request waiting on 'listenerSocket'.
//Return false, otherwise.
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


//Accept a connection request on 'listenerSocket' by calling accept() system call.
//and assign the socket returned by accept() system call to 'clientSocket'.
//Retrieve IP address from client socket address 'sockaddr_in' by calling inet_ntoa() library function and
//assign the IP address to 'clientIP'.
//Retrieve the port number from client socket address 'sockaddr_in' by calling ntohs() library function and
//assign the port number to 'clientPort'.
void acceptClientConnection(const int listenerSocket, int& clientSocket, char*& clientIP, int& clientPort)
{
    struct sockaddr_in clientAddr;
    socklen_t addrLen = sizeof(clientAddr);

    clientSocket = accept(listenerSocket, (struct sockaddr*)&clientAddr, &addrLen);
    
    clientIP = inet_ntoa(clientAddr.sin_addr);
    clientPort = ntohs(clientAddr.sin_port);

}

void closeListenerSocket(int& listenerSocket)
{
    close(listenerSocket);
}
