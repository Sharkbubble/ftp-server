/**
 * @file ftp_server_connection.cpp
 * @author Your Name, Student Number, Section, CSCI 460, VIU
 * @version 1.0.0
 * @date Date you have last modified your code in this file, e.g., August 05, 2021
 *
 * Describe the major functionalities that are performed by the code in this file.
 *
 */



//Include required library and custom header files.
#include "ftp_server_connection.h"
#include <sys/socket.h>  
#include <unistd.h>       
#include <iostream>
#include <cstring>

using namespace std;

//Implement all the functions prototyped in the header file ftp_server_connection.h


//Send the 'message' of length 'messageLength' bytes to the client by calling send() 
//system call with 'clientSocket'.
//Return the actual number of bytes sent by send() system call.
int sendToClient(const int clientSocket, const char* message, const int messageLength)
{    
    int bytesSent = send(clientSocket, message, messageLength, 0);
    return bytesSent;
}


//Receive a maximum 'messageLength' of bytes into a buffer 'message' by caling
//recv() system call with 'clientSocket'.
//Return the actual number of bytes received by recv() system call.
int receiveFromClient(const int clientSocket, char* message, int messageLength)
{
    int bytesReceived = recv(clientSocket, message, messageLength, 0);
    return bytesReceived;
}