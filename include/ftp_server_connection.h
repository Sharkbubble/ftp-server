/**
 * @file ftp_server_connection.h
 * @author Humayun Kabir, Instructor, CSCI 460, VIU
 * @version 1.0.1
 * @date June 08, 2024
 * 
 */


#ifndef __FTP_SERVER_CONNECTION_HEADER__
#define __FTP_SERVER_CONNECTION_HEADER__


int sendToClient(const int clientSocket, const char* message, const int messageLength);
//Send the 'message' of length 'messageLength' bytes to the client by calling send() 
//system call with 'clientSocket'.
//Return the actual number of bytes sent by send() system call.


int receiveFromClient(const int clientSocket, char* message, int messageLength);
//Receive a maximum 'messageLength' of bytes into a buffer 'message' by caling
//recv() system call with 'clientSocket'.
//Return the actual number of bytes received by recv() system call.

#endif
