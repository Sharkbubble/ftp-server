/**
 * @file ftp_server_passive.h
 * @author Humayun Kabir, Instructor, CSCI 460, VIU
 * @version 1.0.1
 * @date June 08, 2024
 * 
 */

#ifndef __FTP_SERVER_PASSIVE_HEADER__
#define __FTP_SERVER_PASSIVE_HEADER__

#include "ftp_server_session.h"


#define PASSIVE_DEFAULT_PORT "0"

#define DATA_CONNECTION_TIME_OUT_SEC 20

#define DATA_CONNECTION_TIME_OUT_USEC 0


void createPassiveSuccessResponse(char* response, const int passiveListenerSockDescriptor);
//Determine the passive listener port number from 'passiveListenerSockDescriptor' by calling
//'getPortFromSocketDescriptor()' function.
//Determine the local IP address by calling 'getIPAddressFromSocketDescriptor()' function.
//Includes both the IP address and the port number into passive success response according to RFC959.
//In passive response message, dots(.) in dotted decimal IP address are replaced by commas(,) and
//the port number is represented by two comma separated integer numbers: port_number/256, port_number%256.
//For example, if host IP is 192.168.1.65 and port number is 51855, the successful response message will
//be "227 Entering Passive Mode (192,168,1,65,202,143).". Here, 51855/256 = 202 and 51855%256 = 143.
//You can call strchr(), strtok(), atoi() and sprintf() library function with the format specified by 
//PASSIVE_SUCCESS_RESPONSE.



void startPassiveListener(ClientFtpSession& clientFtpSession, bool& succeded);
//Start a passive listener socket that can listen connection requests from the client
//by calling 'startListenerSocket()' function with PASSIVE_DEFAULT_PORT and clientFtpSession.dataListenerSocket.



void stopPassiveListener(ClientFtpSession& clientFtpSession);
//Stop passive listener socket by calling closeSocket() with clientFtpSession.dataListenerSocket.



void enteringIntoPassive(ClientFtpSession& clientFtpSession);
//Start a passive connection listener by calling 'startPassiveListener()' function.
//If successful, create a passive success response calling 'createPassiveSuccessResponse()'
//function and send the passive success response to the client on the control connection 
//represented by 'controlSocket' of 'clientFtpSession'.
//Use 'sendToClient()' function to send the passive success response to the client.
//Wait for DATA_CONNECTION_TIME_OUT_SEC and DATA_CONNECTION_TIME_OUT_USEC time to get a data connection request 
//from the client on data listener socket by calling isListenerSocketReady() function.
//If there is a request, accept it and opens a data connection with the client by calling 
//'acceptClientConnetion() function with clientFtpSession.dataListenerSocket and clientFtpSession.dataSocket.
//If the data connection is opened successfully, send DATA_CONNECTION_SUCCESS_RESPONSE to the
//by calling sendToClient() function.
//Send DATA_OPEN_CONNECTION_ERROR_RESPONSE to the client, otherwise.
//If timed out happens while waiting send PASSIVE_ERROR_TIMEOUT_RESPONSE to the client.
//If error occurs while waiting send PASSIVE_ERROR_RESPONSE to the client.
//Close the connection listener by calling 'stopPassiveListener() function'.




#endif
