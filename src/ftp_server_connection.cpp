/**
 * @file ftp_server_connection.cpp
 * @author Vladislav Mazur, 658 453 550, N01, CSCI 460, VIU
 * @version 1.0.0
 * @date March 3, 2025
 *
 * This file handles sending and receiving data between the FTP server and client. 
 * 
 *
 */


#include "ftp_server_connection.h"
#include <sys/socket.h>  
#include <unistd.h>       
#include <iostream>
#include <cstring>

using namespace std;


/**
 * @brief Sends a message to the client through the specified socket.
 *
 * Uses the send() system call to transmit a message of a given length to the client.
 *
 * @param clientSocket  The socket descriptor connected to the client.
 * @param message       A pointer to the message buffer to be sent.
 * @param messageLength The number of bytes to send from the message buffer.
 * @return The actual number of bytes successfully sent, or -1 on error.
 */
int sendToClient(const int clientSocket, const char* message, const int messageLength)
{    
    int bytesSent = send(clientSocket, message, messageLength, 0);
    return bytesSent;
}


/**
 * @brief Receives a message from the client through the specified socket.
 *
 * Uses the recv() system call to read up to messageLength bytes into the provided buffer.
 *
 * @param clientSocket  The socket descriptor connected to the client.
 * @param message       A pointer to the buffer where the received data will be stored.
 * @param messageLength The maximum number of bytes to receive.
 * @return The actual number of bytes received, or -1 on error, or 0 if the connection is closed.
 */
int receiveFromClient(const int clientSocket, char* message, int messageLength)
{
    int bytesReceived = recv(clientSocket, message, messageLength, 0);
    return bytesReceived;
}