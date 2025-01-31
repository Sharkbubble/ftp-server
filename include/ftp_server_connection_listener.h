/**
 * @file ftp_server_connection_listener.h
 * @author Humayun Kabir, Instructor, CSCI 460, VIU
 * @version 1.0.1
 * @date June 08, 2024
 * 
 */


#ifndef __FTP_SERVER_CONNECTION_LISTENER_HEADER__
#define __FTP_SERVER_CONNECTION_LISTENER_HEADER__


#define MAX_CLIENT_CONNECTIONS 10


void startListenerSocket(char* port, int& listenerSocket, bool& succeded);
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


bool isListenerSocketReady(const int listenerSocket, const int timeoutSec, const int timeoutUSec, bool& isError, bool&isTimedout);
//Call 'isSocketReadyToRead()' function to wait for a connection request until 'timeoutSec' + 'timeoutUsec' time.
//If no connection request has been received before the time out, set 'isTimedout' value to 'true'.
//If any error occurs, set 'isError' value to 'true'.
//Return true if there is any remote connection request waiting on 'listenerSocket'.
//Return false, otherwise.



void acceptClientConnection(const int listenerSocket, int& clientSocket, char*& clientIP, int& clientPort);
//Accept a connection request on 'listenerSocket' by calling accept() system call.
//and assign the socket returned by accept() system call to 'clientSocket'.
//Retrieve IP address from client socket address 'sockaddr_in' by calling inet_ntoa() library function and
//assign the IP address to 'clientIP'.
//Retrieve the port number from client socket address 'sockaddr_in' by calling ntohs() library function and
//assign the port number to 'clientPort'.


void closeListenerSocket(int& listenerSocket);
//Close 'listenerSocket' by calling closeSocket() function.

#endif
