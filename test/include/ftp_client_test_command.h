/**
 *  @file ftp_client_test_command.h
 *  @author Humayun Kabir, Instructor, CSCI 460, VIU
 *  @version 1.0.1
 *  @date June 08, 2024
 */

#ifndef __FTP_CLIENT_COMMAND_HEADER__
#define __FTP_CLIENT_COMMAND_HEADER__


#include <string>
#include "ftp_server_session.h"
#include "ftp_server_response.h"


#define FTP_COMMAND_MAX_LENGTH 512


#define FILE_OPEN_MODE "a"
#define DATA_SOCKET_RECEIVE_BUFFER_SIZE 65536 //64K

using namespace std;


bool isLoggedIn(ClientFtpSession clientFtpSession);


char* handleFtpRequest(string ftpRequest, ClientFtpSession& clientFtpSession);


void handleCommandQuit(ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handleCommandUser(string username, ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handleCommandPassword(string password, ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handleCommandPrintDirectory(ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handleCommandChangeDirectory(string path, ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handleCommandChangeDirectoryUp(ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handleCommandDirectory(ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handleCommandGetFile(string filename, ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handlePassive(ClientFtpSession& clientFtpSession, ServerResponse& serverResponse );


void handleNLIST(ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void handleSize(string filename, ClientFtpSession& clientFtpSession, ServerResponse& serverResponse, int& size);


void handleRETR(string filename, const int size, ClientFtpSession& clientFtpSession, ServerResponse& serverResponse);


void getHostIPAndPortFromPassiveSuccessResponse(char* response, char* hostIP, int& hostPort);


#endif
