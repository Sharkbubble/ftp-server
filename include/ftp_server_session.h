/**
 * @file ftp_server_session.h
 * @author Humayun Kabir, Instructor, CSCI 460, VIU
 * @version 1.0.1
 * @date June 08, 2024
 * 
 */

#ifndef __FTP_SERVER_SESSION_HEADER__
#define __FTP_SERVER_SESSION_HEADER__


#define FTP_CLIENT_SESSION_TIMEOUT_SEC 600 //10 minutes

#define FTP_CLIENT_SESSION_TIMEOUT_USEC 0


struct ClientFtpSession {
	int controlSocket = -1;	//Socket descriptor that represents client's control connection
	int dataSocket = -1;	//Socket descriptor that represents client's data connection
	int dataListenerSocket = -1;		//Socket descriptor that represents client's data connection listener
	bool isUserAuthenticated = false;	//Represents the validity status of the username supplied by the user.
	bool isLoggedIn = false;	//Represents the validity status of the password supplied by the user.
	char* rootDir = 0;		//Represents the root directory of the user at the server.
};


void startClientFTPSession(ClientFtpSession& clientFtpSession);
//Send CONNECTED_RESPONSE to the client using 'clientFtpSession.controlSocket' by calling
//'sendToClient()' function.
//Determine the current working directory by calling getcwd() or get_current_dir_name() system call and assign it to
//'clientFtpSession.rootDir' field.
//Do the followings as long as the client is connected, i.e., clientFtpSession.controlSocket is not equal to -1.
//		Wait for client's FTP request for FTP_CLIENT_SESSION_TIMEOUT_SEC + 0.000001xFTP_CLIENT_SESSION_TIMEOUT_USEC time
//		by calling 'isSocketReadyToRead()' function.
//		If a request comes before the timeout, receive the request by calling receiveFromClient() function and
//		interpret the request, take appropriate action, and sends appropriate response to the client by calling
//		'interpretFtpRequest()' function.
//		If timeout or error happens before a FTP request comes, send CONNECTION_RESET_BY_PEER to the client by
//		calling sendToClient() function, stop client FTP session by calling 'stopClientFTPSession()' function and
//		return from this function.



void stopClientFTPSession(ClientFtpSession& clientFtpSession);
//Get client's IP address (e.g., 192.168.18.157) by calling getRemoteIPAddressFromSocketDescriptor() function with 
//clientFtpSession.controlSocket.
//Get client's port number (e.g., 47376) by calling getRemotePortFromSocketDescriptor() function with 
//clientFtpSession.controlSocket.
//Display a message as follows:
//	"FTP Server: Closing FTP Connection Client IP: 192.168.18.157, Port: 47376"
//
//Close controlSocket, dataSocket, and dataListenerSocket of clientFtpSession by calling closeSocket() function
//individually.
//Set false to both clientFtpSession.isUserAuthenticated and clientFtpSession.isLoggedIn.
//Set nullptr to clientFtpSession.rootDir.



#endif
