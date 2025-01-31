/**
 * @file ftp_server_test.cpp
 * @author Humayun Kabir, Instructor, CSCI 460, VIU
 * @version 1.0.2
 * @date January 23, 2025
 *
 */


#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE ftp_server_test
#include <boost/test/unit_test.hpp>


#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wait.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#include "ftp_server_net_util.h"
#include "ftp_server_connection.h"
#include "ftp_server_connection_listener.h"
#include "ftp_server_request.h"
#include "ftp_server_session.h"
#include "ftp_server_passive.h"
#include "ftp_server_response.h"

#include "ftp_client_test_command.h"
#include "ftp_server_test_net_util.h"

#define TEST_SERVER_PORT 3030
#define TEST_PORT_FIRST 4000

using namespace std;

/** 
 * ********************************* Test Code for Deliverable 1 ************************************* 
 */

class FtpServerTestFixture {
	
	public:
		string port_number;
		FtpServerTestFixture() {
			srand(time(0));
			set_new_port_number();
		}
		 void set_new_port_number() {
			port_number = "4";
			int random_number = rand()%1000 + 4000;
			port_number += to_string(random_number);
		 }
};

BOOST_FIXTURE_TEST_SUITE(ftp_server_deliverable1, FtpServerTestFixture)


BOOST_AUTO_TEST_CASE(ftp_server_net_util) {

	char* port = const_cast<char*>(port_number.data());	
	
	
	/*
	 * Test closeSocket() function.
	 */
	
	int listenerSocket = -1;

	struct sockaddr_in socketAddress;
	memset(&socketAddress, 0, sizeof(struct sockaddr_in));
	bool isListener = false;

	getTestListenerSocket(port, listenerSocket, &socketAddress, isListener);
	int listenerBeforeClose = listenerSocket;
	closeSocket(listenerSocket);
	BOOST_CHECK_MESSAGE(isListener == true &&
				listenerBeforeClose > 0 &&
				listenerSocket == -1,
				"TEST: closeSocket()");

	memset(&socketAddress, 0, sizeof(struct sockaddr_in));
	isListener = false;

	getTestListenerSocket(port, listenerSocket, &socketAddress, isListener);

	/*
	 * Testing getPortFromSocketDescriptor() function.
	 */
	int gotPort = getPortFromSocketDescriptor(listenerSocket);
	BOOST_CHECK_MESSAGE(gotPort == stoi(port_number), "TEST: getPortFromSocketDescriptor()");


	/*
	 * Testing getIPAddressFromSocketDescriptor() function.
	 */
	char* testHostIP = getTestHostIP();
	char* ip = getIPAddressFromSocketDescriptor(listenerSocket);
	BOOST_CHECK_MESSAGE(testHostIP != nullptr &&
						ip != nullptr &&
						strcmp(testHostIP, ip) == 0,
						"TEST: getIPAddressFromSocketDescriptor()");

	/*
	 *  End of testing getIPAddressFromSocketDescriptor() function
	 */
	
	pid_t childProcessID = fork();
	if(childProcessID == 0) {
		closeTestSocket(listenerSocket); // child does not need the listener socket
		listenerSocket = -1;
		int clientSocket;
		connectToTestRemoteAddress(&socketAddress, clientSocket);
		sleep(5);
		closeTestSocket(clientSocket);
	    clientSocket = -1;	
		exit(0);
	}
	else {
		sleep(1);
		int clientSocket = -1;
		struct sockaddr_in peerAddress;
		acceptTestRemoteConnection(listenerSocket, clientSocket, &peerAddress);
		
	/*
	 * Test getRemotePortFromSocketDescriptor() function
	 */
		int remotePort = -1;
		int testRemotePort = -1;
		remotePort = getRemotePortFromSocketDescriptor(clientSocket);
		getRemoteTestSocketPort(clientSocket, testRemotePort);
		BOOST_CHECK_MESSAGE(clientSocket != -1 &&
							remotePort != -1 &&
							testRemotePort != -1 &&
							remotePort == testRemotePort,
							"TEST: getRemotePortFromSocketDescriptor()");
	/*
	 * Testing getRemoteIPAddressFromSocketDescriptor() function.
	 */		
		char* testHostIP = getTestHostIP();
		char* ip = getRemoteIPAddressFromSocketDescriptor(clientSocket);
		BOOST_CHECK_MESSAGE(testHostIP != nullptr &&
						ip != nullptr &&
						strcmp(testHostIP, ip) == 0,
						"TEST: getRemoteIPAddressFromSocketDescriptor()");

		closeTestSocket(clientSocket);
	
	}

	
	/*
	 * Testing isSocketReadyToRead() function Timeout.
	 */
	struct timeval timeout;
	timeout.tv_sec = 2;
	timeout.tv_usec = 0;
	bool isError = false;
	bool isTimeout = false;
	bool isListenerReady = false;
		
	isListenerReady = isSocketReadyToRead(listenerSocket, timeout.tv_sec, timeout.tv_usec, isError, isTimeout);
	BOOST_CHECK_MESSAGE(isError == false &&
						isTimeout == true &&
						isListenerReady == false, "TEST: isSocketReadyToRead() - not ready");



	/*
	 * Testing isSocketReadyToRead() function Ready.
	 * A child process is created and a connect request is sent from the child
	 * process to the listener socket so that the listener socket in the main
	 * process becomes ready to read.
	 * isSocketReadyToRead() function is called on the ready socket.
	 */ 
	childProcessID = -1;
	childProcessID = fork();

	if(childProcessID == 0) {
		//child process

		closeTestSocket(listenerSocket); // child does not need the listener socket
		listenerSocket = -1;
		int clientSocket;
		connectToTestRemoteAddress(&socketAddress, clientSocket);

		sleep(5);
		closeTestSocket(clientSocket);
	       	clientSocket = -1;	
		exit(0);
	} 
	else { 
		//parent process;
		sleep(2);
				
		isError = false;
		isTimeout = false;
		isListenerReady = false;
		isListenerReady = isSocketReadyToRead(listenerSocket, timeout.tv_sec, timeout.tv_usec, isError, isTimeout);
		BOOST_CHECK_MESSAGE(isError == false &&
						isTimeout == false &&
						isListenerReady == true, "TEST: isSocketReadyToRead() - ready");
		
				
		/*
		 * Testing closeSocket() function.
		 */
		closeTestSocket(listenerSocket);
		
	}

}


BOOST_AUTO_TEST_CASE(ftp_server_connection) {

	char* port = const_cast<char*>(port_number.data());
	int listenerSocket = -1;
	struct sockaddr_in socketAddress;
	memset(&socketAddress, 0, sizeof(struct sockaddr_in));
	bool isListener = false;


	getTestListenerSocket(port, listenerSocket, &socketAddress, isListener);

	char* message = const_cast<char*>("Test Message to send and receive");
	char received[strlen(message)+1];

	pid_t childProcessID = fork();

	if(childProcessID == 0) {
		//child process

		closeTestSocket(listenerSocket); // child does not need the listener socket
		
		int clientSocket = -1;

		connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);

		sleep(1);
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isClientSocketReady = isTestSocketReadyToRead(clientSocket, &timeout, isError, isTimeout);
		BOOST_REQUIRE( clientSocket > 0 && isError == false && isTimeout == false && isClientSocketReady == true);

		/*
		 * Testing sendToClient() by receiving the sent message using
		 * sendToClient() function.
		 */
		memset(received, 0, sizeof(received));
		int receivedLength = sizeof(message);
		receiveFromTestRemote(clientSocket, received, receivedLength);
		BOOST_CHECK_MESSAGE(strcmp(message, received), "TEST: sendToClient()");
		sleep(1);

		sendToTestRemote(clientSocket, message, strlen(message));
		sleep(1);

		closeTestSocket(clientSocket); 
		exit(0);
	} 
	else { 
		//parent process;
		sleep(1);
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isListenerReady = isTestSocketReadyToRead(listenerSocket, &timeout, isError, isTimeout);
		BOOST_REQUIRE(isError == false && isTimeout == false && isListenerReady == true);

		int clientSockDescriptor = -1;
		struct sockaddr_in peerAddress;
		acceptTestRemoteConnection(listenerSocket, clientSockDescriptor, &peerAddress); 
		BOOST_REQUIRE(clientSockDescriptor > 0);
		sleep(1);
		closeTestSocket(listenerSocket);

		/*
		 * Send using sendToClient() function in order to test it
		 * by receiving the sent message on the other side.
		 */
		sendToClient(clientSockDescriptor, message, strlen(message));
		sleep(1);
		
		/*
		 * Testing receivedFromClient() function
		 */
		isError = false;
		isTimeout = false;
		bool isClientSocketReady = false;
		isClientSocketReady = isTestSocketReadyToRead(clientSockDescriptor, &timeout, isError, isTimeout);
		BOOST_REQUIRE( isError == false && isTimeout == false && isClientSocketReady == true);

		memset(received, 0, sizeof(received));

		receiveFromClient(clientSockDescriptor, received, sizeof(received));

		BOOST_CHECK_MESSAGE(strcmp(message, received) == 0, "TEST: receiveFromClient()");
		sleep(1);

		closeTestSocket(clientSockDescriptor);	
		
	}

}


BOOST_AUTO_TEST_CASE(ftp_server_connection_listener) {

	/*
	 * Testing startListenerSocket() function.
	 */
	char* port = const_cast<char*>(port_number.data());
	int listenerSocket = -1;
	bool isListener = false;
	startListenerSocket(port, listenerSocket, isListener);

	BOOST_REQUIRE(isListener == true && listenerSocket>0);	

	pid_t childProcessID = fork();

	if(childProcessID == 0) {
		//child process

		closeTestSocket(listenerSocket); // child does not need the listener socket
		
		int clientSocket = -1;
		
		connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);

		sleep(2);
		
		closeTestSocket(clientSocket);
	        clientSocket = -1;
		
		sleep(2);	
		
		connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);

		sleep(2);

		closeTestSocket(clientSocket);
		
		sleep(2);

		exit(0);
	} 
	else { 
		//parent process;
		sleep(2);
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isListenerReady = isTestSocketReadyToRead(listenerSocket, &timeout, isError, isTimeout);

		
		BOOST_REQUIRE(isError == false && isTimeout == false && isListenerReady == true);
		
		int clientSockDescriptor = -1;
		struct sockaddr_in peerAddress;
		acceptTestRemoteConnection(listenerSocket, clientSockDescriptor, &peerAddress); 
		BOOST_CHECK_MESSAGE(clientSockDescriptor > 0, "TEST: startListenerSocket()");
		closeTestSocket(clientSockDescriptor);
		
		sleep(2);

		/*
		 * Testing isListenerSocketReady() function.
		 */
		isError = false;
		isTimeout = false;
		isListenerReady = false;
		isListenerReady = isListenerSocketReady(listenerSocket, timeout.tv_sec, timeout.tv_usec, isError, isTimeout);
		BOOST_CHECK_MESSAGE(isError == false && 
							isTimeout == false &&
							isListenerReady, "TEST: isListenerSocketReady()");

		/*
		 * Testing acceptClientConnection() function.
		 */
		char* clientIP = 0;
		int clientPort = -1;
		acceptClientConnection(listenerSocket, clientSockDescriptor, clientIP, clientPort);
		BOOST_CHECK_MESSAGE(clientSockDescriptor > 0, "TEST: acceptClientConnection()");
		
		closeTestSocket(clientSockDescriptor);
	
		
		closeTestSocket(listenerSocket);
		
	
	}

}

BOOST_AUTO_TEST_SUITE_END()


/**
 * FTP Server Test Fixture
 * At the beginning of each test case, fixture's constructor is invloked
 * to start ftp server as a child process of the test program.
 * At the end of each test case, fixture's destructor is invoked to
 * stop the ftp server by terminating the child process.
 */
class FtpServerPIDTestFixture: public FtpServerTestFixture {
	private:
		pid_t serverPID; // Remembers ftpserver process ID
	public:
		FtpServerPIDTestFixture(): FtpServerTestFixture() {

			using namespace boost::unit_test;

			char* codeToRun = 0;
			
			BOOST_REQUIRE(framework::master_test_suite().argc == 2);
			codeToRun = framework::master_test_suite().argv[1];
			
			
			char *exec_args[] = {codeToRun, const_cast<char*>(port_number.data()), 0};
			char *exec_env[] = {0};


			serverPID = -1;
			serverPID = fork(); // Creates a child process
			
			if(serverPID == 0) {
				// Inside the child process.
				execve(codeToRun, exec_args, exec_env); // Child process is set to run ftpserver code
				exit(1);
			}	
			else { // Parent process continues
				if (serverPID == -1) {
					exit(1);
				}
				cout<<"FTP Server PID: "<<serverPID<<endl;
				sleep(3);
			}
			
		}	
		~FtpServerPIDTestFixture() {
			if (serverPID != -1) {
				// Valid FTP Server PID, needs to stop the server by
				// sending signals to the server process.
				cout<<"Stopping FTP Server (PID: "<<serverPID<<")"<<endl;
				kill(serverPID, SIGTERM); // Sends terminate signal to ftpserver process
				sleep(2);
				kill(serverPID, SIGKILL); // Sends kill signal to ftpserver process
			}
		}
};


	
/** 
 * ********************************* Test Code for Deliverable 2 ************************************* 
 */


BOOST_FIXTURE_TEST_SUITE(ftp_server_deliverable2, FtpServerTestFixture)


BOOST_AUTO_TEST_CASE(ftp_server_session_stop) {

	/*
	 * Starting a control listener socket
	 */

	
	char* port_string_1 = const_cast<char*>(port_number.data());
	int port_number_1 = atoi(port_string_1);
	int listenerSocketControl = -1;
	struct sockaddr_in socketAddressControlListener;
	memset(&socketAddressControlListener, 0, sizeof(struct sockaddr_in));
	bool isControlListener = false;
	getTestListenerSocket(port_string_1, listenerSocketControl, &socketAddressControlListener, isControlListener);
	sleep(1);

	BOOST_REQUIRE(isControlListener == true && listenerSocketControl>0);	

	set_new_port_number();
	char* port_string_2 = const_cast<char*>(port_number.data());
	int port_number_2 = atoi(port_string_2);
	int listenerSocketData = -1;
	struct sockaddr_in socketAddressDataListener;
	memset(&socketAddressDataListener, 0, sizeof(struct sockaddr_in));
	bool isDataListener = false;
	getTestListenerSocket(port_string_2, listenerSocketData, &socketAddressDataListener, isDataListener);
	sleep(1);
	BOOST_REQUIRE(isDataListener == true && listenerSocketData>0);	


	pid_t childProcessID = fork();

	if(childProcessID == 0) {
		//child process

		closeTestSocket(listenerSocketControl); // child does not need the listener socket
		closeTestSocket(listenerSocketData);

		int clientControlSocket = -1;
		int clientDataSocket = -1;
		
		connectToTestRemote(getTestHostIP(), port_number_1, clientControlSocket);
		sleep(1);
		BOOST_REQUIRE(clientControlSocket > 0 );

		
		connectToTestRemote(getTestHostIP(), port_number_2, clientDataSocket);
		sleep(1);
		BOOST_REQUIRE(clientDataSocket > 0);

		
		sleep(5);
		closeTestSocket(clientControlSocket);
		closeTestSocket(clientDataSocket);
	    
		exit(0);
	} 
	else { 
		//parent process;
		sleep(2);
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isListenerReady = false;
		isListenerReady = isTestSocketReadyToRead(listenerSocketControl, &timeout, isError, isTimeout);
		cout<<boolalpha;
		
		BOOST_REQUIRE(isError == false && isTimeout == false && isListenerReady == true);
		
		int clientServerSideControlSocket = -1;
		struct sockaddr_in peerAddressControl;
		memset(&peerAddressControl, 0, sizeof(sockaddr_in));
		acceptTestRemoteConnection(listenerSocketControl, clientServerSideControlSocket, &peerAddressControl); 
		
		BOOST_REQUIRE(clientServerSideControlSocket > 0);


		isError = false;
		isTimeout = false;
		isListenerReady = false;
		isListenerReady = isTestSocketReadyToRead(listenerSocketData, &timeout, isError, isTimeout);
		cout<<boolalpha;
		
		BOOST_REQUIRE(isError == false && isTimeout == false && isListenerReady == true);
		
		int clientServerSideDataSocket = -1;
		struct sockaddr_in peerAddressData;
		memset(&peerAddressData, 0, sizeof(sockaddr_in));
		acceptTestRemoteConnection(listenerSocketData, clientServerSideDataSocket, &peerAddressData); 

		BOOST_REQUIRE(clientServerSideDataSocket > 0);
		
		/*
		 * Test stopClientFTPSession() function
		 */
		ClientFtpSession clientFtpSession;
		clientFtpSession.controlSocket = clientServerSideControlSocket;
		clientFtpSession.dataSocket = clientServerSideDataSocket;
		clientFtpSession.dataListenerSocket = listenerSocketData;
		clientFtpSession.isUserAuthenticated = true;
		clientFtpSession.isLoggedIn = true;
		clientFtpSession.rootDir = strdup("test root dir");
		
		stopClientFTPSession(clientFtpSession);
		BOOST_CHECK_MESSAGE(clientFtpSession.controlSocket == -1 &&
							clientFtpSession.dataSocket == -1 &&
							clientFtpSession.dataListenerSocket == -1 &&
							clientFtpSession.isUserAuthenticated == false &&
							clientFtpSession.isLoggedIn == false &&
							clientFtpSession.rootDir == nullptr,
							"TEST: stopClientFTPSession()");

		closeTestSocket(listenerSocketControl);
		closeTestSocket(listenerSocketData);
		closeTestSocket(clientServerSideControlSocket);
		closeTestSocket(clientServerSideDataSocket);
		sleep(1);
		
	}

}

BOOST_AUTO_TEST_CASE(ftp_server_request_quit) {
	int listenerSocket = -1;
	struct sockaddr_in socketAddress;
	memset(&socketAddress, 0, sizeof(struct sockaddr_in));
	bool isListener = false;

	getTestListenerSocket(const_cast<char*>(port_number.data()), listenerSocket, &socketAddress, isListener);

	pid_t childPID = fork();

	if(childPID == 0) {
		//child process
		closeTestSocket(listenerSocket);
		
		int clientSocket = -1;

		connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);
		
		BOOST_REQUIRE(clientSocket>0);
	
		/*
			* Test Receive QUIT Response
			*/
		char response[40];
		memset(response, 0, 40);
		int expectedLength = strlen(QUIT_RESPONSE);
		int responseLength = receiveFromTestRemote(clientSocket, response, expectedLength);
		BOOST_CHECK_MESSAGE(responseLength==expectedLength &&
							strncmp(response, QUIT_RESPONSE, responseLength-1)==0, 
							"TEST: handleFtpRequestQUIT() - response");

		sleep(3);
		closeTestSocket(clientSocket);
		exit(0);

	}
	else {
		//parent process
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isListenerReady = isTestSocketReadyToRead(listenerSocket, &timeout, isError, isTimeout);
		BOOST_REQUIRE(isListenerReady);

		int clientServerSideSocket = -1;
		struct sockaddr_in peerAddress;
		acceptTestRemoteConnection(listenerSocket, clientServerSideSocket, &peerAddress); 
		BOOST_REQUIRE(clientServerSideSocket > 0);

		closeTestSocket(listenerSocket);

		ClientFtpSession clientFtpSession;
		clientFtpSession.controlSocket = clientServerSideSocket;
		


		/*
			* Test handleFtpRequestQUIT() function.
			*/
		handleFtpRequestQUIT(clientFtpSession);

		BOOST_CHECK_MESSAGE(clientFtpSession.controlSocket == -1 &&
					clientFtpSession.dataSocket == -1 &&
					clientFtpSession.dataListenerSocket == -1 &&
					clientFtpSession.isUserAuthenticated == false &&
					clientFtpSession.isLoggedIn == false &&
					clientFtpSession.rootDir == nullptr,
					"TEST: handleFtpRequestQUIT() - stopped client ftp session");

		sleep(1);
		closeTestSocket(clientServerSideSocket);
	}

}



BOOST_AUTO_TEST_CASE(ftp_server_request_not_logged_in) {
	int listenerSocket = -1;
	struct sockaddr_in socketAddress;
	memset(&socketAddress, 0, sizeof(struct sockaddr_in));
	bool isListener = false;

	getTestListenerSocket(const_cast<char*>(port_number.data()), listenerSocket, &socketAddress, isListener);

	pid_t childPID = fork();

	if(childPID == 0) {
		//child process
		closeTestSocket(listenerSocket);
		
		int clientSocket = -1;

		connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);
		
		BOOST_REQUIRE(clientSocket>0);
	
		/*
			* Test Receive QUIT Response
			*/
		char response[40];
		memset(response, 0, 40);
		int expectedLength = strlen(NOT_LOGGED_IN_RESPONSE);
		int responseLength = receiveFromTestRemote(clientSocket, response, expectedLength);
		BOOST_CHECK_MESSAGE(responseLength==expectedLength &&
							strncmp(response, NOT_LOGGED_IN_RESPONSE, responseLength-1)==0, 
							"TEST: handleNotLoggedIn() - response");

		sleep(3);
		closeTestSocket(clientSocket);
		exit(0);

	}
	else {
		//parent process
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isListenerReady = isTestSocketReadyToRead(listenerSocket, &timeout, isError, isTimeout);
		BOOST_REQUIRE(isListenerReady);

		int clientServerSideSocket = -1;
		struct sockaddr_in peerAddress;
		acceptTestRemoteConnection(listenerSocket, clientServerSideSocket, &peerAddress); 
		BOOST_REQUIRE(clientServerSideSocket > 0);

		closeTestSocket(listenerSocket);

		ClientFtpSession clientFtpSession;
		clientFtpSession.controlSocket = clientServerSideSocket;
		


		/*
			* Test handleNotLoggedIn() function.
			*/
		handleNotLoggedIn(clientFtpSession);

		BOOST_CHECK_MESSAGE(clientFtpSession.controlSocket == -1 &&
					clientFtpSession.dataSocket == -1 &&
					clientFtpSession.dataListenerSocket == -1 &&
					clientFtpSession.isUserAuthenticated == false &&
					clientFtpSession.isLoggedIn == false &&
					clientFtpSession.rootDir == nullptr,
					"TEST: handleNotLoggedIn() - stopped client ftp session");

		sleep(1);
		closeTestSocket(clientServerSideSocket);
	}

}


BOOST_AUTO_TEST_CASE(ftp_server_session_start) {

	/*
	 * Testing startListenerSocket() function.
	 */
	char* port = const_cast<char*>(port_number.data());
	int listenerSocket = -1;
	struct sockaddr_in socketAddress;
	memset(&socketAddress, 0, sizeof(struct sockaddr_in));
	bool isListener = false;
	getTestListenerSocket(port, listenerSocket, &socketAddress, isListener);


	BOOST_REQUIRE(isListener == true && listenerSocket>0);	

	pid_t childProcessID = fork();

	if(childProcessID == 0) {
		//child process

		closeTestSocket(listenerSocket); // child does not need the listener socket
		
		int clientSocket = -1;
		
		connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);

		sleep(1);

		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isSocketReady = isTestSocketReadyToRead(clientSocket, &timeout, isError, isTimeout);
		BOOST_REQUIRE(isError == false && isTimeout == false && isSocketReady == true);
		

		int receiveLength = strlen(CONNECTED_RESPONSE);
		char received[receiveLength];
		memset(received, 0, sizeof(received));
		receiveFromTestRemote(clientSocket, received, receiveLength);
		BOOST_CHECK_MESSAGE(strncmp(received, CONNECTED_RESPONSE, 18) == 0,
							"TEST: startClientFTPSession() - response connected");

		sendToTestRemote(clientSocket, "QUIT", strlen("QUIT"));
		
		isError = false;
		isTimeout = false;
		isSocketReady = false;
		isSocketReady = isTestSocketReadyToRead(clientSocket, &timeout, isError, isTimeout);
		BOOST_REQUIRE(isError == false && isTimeout == false && isSocketReady == true);
		
		int responseLength = strlen(QUIT_RESPONSE);
		char response[responseLength];
		memset(response, 0, responseLength);
		receiveFromTestRemote(clientSocket, response, responseLength);
		BOOST_CHECK_MESSAGE(strncmp(response, QUIT_RESPONSE, 18) == 0,
							"TEST: startClientFTPSession() - handled 'QUIT' request");

		sleep(2);
		closeTestSocket(clientSocket);
	    
		exit(0);
	} 
	else { 
		//parent process;
		sleep(2);
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isListenerReady = isTestSocketReadyToRead(listenerSocket, &timeout, isError, isTimeout);

		
		BOOST_REQUIRE(isError == false && isTimeout == false && isListenerReady == true);
		
		int clientServerSideSocket = -1;
		struct sockaddr_in peerAddress;
		acceptTestRemoteConnection(listenerSocket, clientServerSideSocket, &peerAddress); 
		closeTestSocket(listenerSocket);

		BOOST_REQUIRE(clientServerSideSocket > 0);
		
		
		ClientFtpSession clientFtpSession;
		
		/*
		 * Test startClientFTPSession() function
		 */
		clientFtpSession.controlSocket = clientServerSideSocket;
		startClientFTPSession(clientFtpSession);
		BOOST_CHECK_MESSAGE(clientFtpSession.controlSocket == -1 &&
							clientFtpSession.dataSocket == -1 &&
							clientFtpSession.dataListenerSocket == -1 &&
							clientFtpSession.isUserAuthenticated == false &&
							clientFtpSession.isLoggedIn == false &&
							clientFtpSession.rootDir == nullptr,
							"TEST: startClientFTPSession() - stopped client ftp session while handling 'QUIT' request");
		sleep(1);

		
		
	}

}


BOOST_AUTO_TEST_CASE(ftp_server_request_unsupported) {
		int listenerSocket = -1;
	 	struct sockaddr_in socketAddress;
		memset(&socketAddress, 0, sizeof(struct sockaddr_in));
		bool isListener = false;

		getTestListenerSocket(const_cast<char*>(port_number.data()), listenerSocket, &socketAddress, isListener);

		pid_t childPID = fork();

		if(childPID == 0) {
			//child process
			closeTestSocket(listenerSocket);
			
			int clientSocket = -1;

			connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);

			BOOST_REQUIRE(clientSocket > 0);

			/*
			 * Test Receive Unsupported Command Response.
			 */
			char response[40];
			memset(response, 0, 40);
			int responseLength = -1;
			int expectedLength = strlen(UNSUPPORTED_COMMAND_RESPONSE);
			responseLength = receiveFromTestRemote(clientSocket, response, expectedLength);
			BOOST_CHECK_MESSAGE(responseLength==expectedLength &&
								strncmp(response, UNSUPPORTED_COMMAND_RESPONSE, responseLength-1)==0, 
								"TEST: handleFtpRequestUnSupported() - unsupported command response");
			

			sleep(1);
			closeTestSocket(clientSocket);
			exit(0);
			
		}
		else {
			//parent process
			struct timeval timeout;
			timeout.tv_sec = 2;
			timeout.tv_usec = 0;
			bool isError = false;
			bool isTimeout = false;
			bool isListenerReady = isTestSocketReadyToRead(listenerSocket, &timeout, isError, isTimeout);
			BOOST_REQUIRE(isListenerReady);

			int clientServerSideSocket = -1;
			struct sockaddr_in peerAddress;
			acceptTestRemoteConnection(listenerSocket, clientServerSideSocket, &peerAddress); 
			BOOST_REQUIRE(clientServerSideSocket > 0);

			closeTestSocket(listenerSocket);

			ClientFtpSession clientFtpSession;
			clientFtpSession.controlSocket = clientServerSideSocket;


			/*
			 * Test handleFtpRequestUnsupported() function.
			 */
			handleFtpRequestUnSupported(clientFtpSession);
			sleep(1);

			closeTestSocket(clientServerSideSocket);

		}
}
	




BOOST_AUTO_TEST_CASE(ftp_server_request_interpret) {


		/*
		 * Test parseFtpRequest() function
		 */
		char requestName[FTP_REQUEST_CODE_CHARACTER_COUNT+1];
		char requestArgument[FTP_REQUEST_ARG_MAX_CHARACTER_COUNT+1];
		memset(requestName, 0, FTP_REQUEST_CODE_CHARACTER_COUNT+1);
		memset(requestArgument, 0, FTP_REQUEST_ARG_MAX_CHARACTER_COUNT+1);
		const char* ftpRequestUser = "USER csci460";
		parseFtpRequest(ftpRequestUser, requestName, requestArgument);
		BOOST_CHECK_MESSAGE(strcmp(requestName, "USER") == 0 &&
							strcmp(requestArgument, "csci460") == 0,
							"TEST: parseFtpRequest() - user and username");
		


		memset(requestName, 0, FTP_REQUEST_CODE_CHARACTER_COUNT+1);
		memset(requestArgument, 0, FTP_REQUEST_ARG_MAX_CHARACTER_COUNT+1);
		const char* ftpRequestPwd = "PWD";
		parseFtpRequest(ftpRequestPwd, requestName, requestArgument);
		BOOST_CHECK_MESSAGE(strcmp(requestName, "PWD") == 0 &&
							strcmp(requestArgument, "") == 0,
							"TEST: parseFtpRequest() - pwd");
		

		int listenerSocket = -1;
	 	struct sockaddr_in socketAddress;
		memset(&socketAddress, 0, sizeof(struct sockaddr_in));
		bool isListener = false;

		getTestListenerSocket(const_cast<char*>(port_number.data()), listenerSocket, &socketAddress, isListener);

		pid_t childPID = fork();

		if(childPID == 0) {
			//child process
			closeTestSocket(listenerSocket);
			
			int clientSocket = -1;

			connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);

			BOOST_REQUIRE(clientSocket>0);
		
		
			/*
			 * Test Receive Unsupported Command Response.
			 */
			char response[40];
			memset(response, 0, 40);
			int responseLength = -1;
			int expectedLength = strlen(UNSUPPORTED_COMMAND_RESPONSE);
			responseLength = receiveFromTestRemote(clientSocket, response, expectedLength);
			BOOST_CHECK_MESSAGE(responseLength==expectedLength &&
								strncmp(response, UNSUPPORTED_COMMAND_RESPONSE, responseLength-1)==0, 
								"TEST: interpretFtpRequest() - unsupported command response");
			


			/*
			 * Test Receive QUIT Response
			 */
			memset(response, 0, 40);
			responseLength = -1;
			expectedLength = strlen(QUIT_RESPONSE);
			responseLength = receiveFromTestRemote(clientSocket, response, expectedLength);
			BOOST_CHECK_MESSAGE(responseLength==expectedLength &&
								strncmp(response, QUIT_RESPONSE, responseLength-1)==0, 
								"TEST: interpretFtpRequest() -  quit response");

			sleep(3);
			closeTestSocket(clientSocket);
			exit(0);

		}
		else {
			//parent process
			struct timeval timeout;
			timeout.tv_sec = 2;
			timeout.tv_usec = 0;
			bool isError = false;
			bool isTimeout = false;
			bool isListenerReady = isTestSocketReadyToRead(listenerSocket, &timeout, isError, isTimeout);
			BOOST_REQUIRE(isListenerReady);

			int clientServerSideSocket = -1;
			struct sockaddr_in peerAddress;
			acceptTestRemoteConnection(listenerSocket, clientServerSideSocket, &peerAddress); 
			BOOST_REQUIRE(clientServerSideSocket > 0);

			closeTestSocket(listenerSocket);

			ClientFtpSession clientFtpSession;
			clientFtpSession.controlSocket = clientServerSideSocket;
			


			/*
			 * Test interpretFtpRequest() function.
			 */
			interpretFtpRequest("Unsupported", clientFtpSession);

			sleep(1);

			interpretFtpRequest("QUIT", clientFtpSession);

			sleep(1);
			closeTestSocket(clientServerSideSocket);

		}
}


BOOST_FIXTURE_TEST_CASE(ftp_server_request, FtpServerPIDTestFixture) {

	/*
	 * Test handleFtpRequestUSER() function with invalid user.
	 */
	int clientSocket;
	connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);
	sleep(1);
	BOOST_REQUIRE(clientSocket > 0);
	const int RESPONSE_SIZE = 50;
	char response[RESPONSE_SIZE];
	
	memset(response, 0, RESPONSE_SIZE);
    int responseLength = -1;
	int expectedLength = strlen(CONNECTED_RESPONSE);
    responseLength = receiveFromTestRemote(clientSocket, response, expectedLength);
	BOOST_CHECK_MESSAGE(responseLength == expectedLength &&
						strncmp(response, CONNECTED_RESPONSE, responseLength-1)==0, 
						"received connected response");

	ClientFtpSession clientFtpSession;
	clientFtpSession.controlSocket = clientSocket;
	ServerResponse serverResponse;
	serverResponse.count = 0;
	sleep(1);
	handleCommandUser(string("none"), clientFtpSession, serverResponse);

	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && 
						strncmp(serverResponse.responses[0].c_str(), INVALID_USERNAME_RESPONSE, 21) == 0, 
						"TEST: handleFtpRequestUSER() - invalid username response");

	
	/*
	 * Test handleFtpRequestUSER() function with valid user.
	 */

	clientSocket = -1;
	connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);
	sleep(1);
	BOOST_REQUIRE(clientSocket > 0);
	
	memset(response, 0, RESPONSE_SIZE);
    responseLength = -1;
	expectedLength = strlen(CONNECTED_RESPONSE);
    responseLength = receiveFromTestRemote(clientSocket, response, expectedLength);
	BOOST_CHECK_MESSAGE(responseLength == expectedLength &&
						strncmp(response, CONNECTED_RESPONSE, responseLength-1)==0, 
						"received connected response");

	sleep(1);
	clientFtpSession.controlSocket = clientSocket;
	serverResponse.count = 0;
	handleCommandUser(string("csci460"), clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && 
						strcmp(serverResponse.responses[0].c_str(), USERNAME_OK_RESPONSE) == 0, 
						"TEST: handleFtpRequestUSER() - username okey response");

	/*
	 * Test handleFtpRequestPASS() function with invalid password.
	 */
	sleep(1);
	serverResponse.count = 0;
	handleCommandPassword(string("csci460"), clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strncmp(serverResponse.responses[0].c_str(), NOT_LOGGED_IN_RESPONSE, 15) == 0, 
						"TEST: handleFtpRequestPASS() - not logged in response");


	/*
	 * Test handleFtpRequestPASS() function with valid password.
	 */
	clientSocket = -1;
	connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);
	sleep(1);
	BOOST_REQUIRE(clientSocket > 0);
	
	memset(response, 0, RESPONSE_SIZE);
    responseLength = -1;
	expectedLength = strlen(CONNECTED_RESPONSE);
    responseLength = receiveFromTestRemote(clientSocket, response, expectedLength);
	BOOST_CHECK_MESSAGE(responseLength == expectedLength &&
						strncmp(response, CONNECTED_RESPONSE, responseLength-1)==0, 
						"received connected response");

	sleep(1);
	clientFtpSession.controlSocket = clientSocket;
	serverResponse.count = 0;
	handleCommandUser(string("csci460"), clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && 
						strcmp(serverResponse.responses[0].c_str(), USERNAME_OK_RESPONSE) == 0, 
						"username okey response");

	sleep(1);
	serverResponse.count = 0;
	handleCommandPassword(string("460pass"), clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(), LOGIN_RESPONSE) == 0, 
						"TEST: handleFtpRequestPASS() - logged in response");


	/*
	 * Test handleFtpRequestPWD().
	 */
	serverResponse.count = 0;
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	char currentDir[1024];
	memset(currentDir, 0, 1024);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD()");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	
	

	/*
	 * Test handleFtpRequestCDUP() function, while CDUP is not permitted.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectoryUp(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(),CDUP_FAIL_RESPONSE) == 0,
						"TEST: handleFtpRequestCDUP() - cdup fail");



	/*
	 * Test PWD after unsuccessful CDUP
	 */
	serverResponse.count = 0;
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	memset(currentDir, 0, 1024);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after failed cdup");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	

	/*
	 * Test isValidPath() function
	 */
	BOOST_CHECK_MESSAGE(isValidPath("resource") == 1 &&
						isValidPath("*resource") == 0 &&
						isValidPath("resource*") == 0 &&
						isValidPath("res*urce") == 0 &&
						isValidPath("/user") == 0 &&
						isValidPath(".vscode") == 0 &&
						isValidPath("./resource") == 0 &&
						isValidPath("../project1") == 0 &&
						isValidPath("resource/.") == 0 &&
						isValidPath("resource/..") == 0 &&
						isValidPath("resource/./duck.jpeg") == 0 &&
						isValidPath("resource/../README") == 0 , 
						"TEST: isValidPath()");

	/*
	 * Test handleFtpRequestCWD() function with invalid path.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectory("nodir", clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(),CWD_FAIL_RESPONSE) == 0,
						"TEST: handleFtpRequestCWD() - cwd fail");

	/*
	 * Test PWD after unsuccessful CWD
	 */
	serverResponse.count = 0;
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	memset(currentDir, 0, 1024);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after failed cwd");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	


	/*
	 * Test handleFtpRequestCWD() function with invalid path.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectory("./", clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(), INVALID_PATH_RESPONSE) == 0,
			"TEST: handleFtpRequestCWD() - invalid path");

	/*
	 * Test PWD after unsuccessful CWD
	 */
	serverResponse.count = 0;
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	memset(currentDir, 0, 1024);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after failed cwd");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	


	/*
	 * Test handleFtpRequestCWD() function with invalid path.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectory("../", clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(), INVALID_PATH_RESPONSE) == 0,
			"TEST: handleFtpRequestCWD() - invalid path");


	/*
	 * Test PWD after unsuccessful CWD
	 */
	serverResponse.count = 0;
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	memset(currentDir, 0, 1024);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after failed cwd");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	


	/*
	 * Test handleCommandChangeDirectory() function with invalid path.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectory("resource/../..", clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(), INVALID_PATH_RESPONSE) == 0,
						"TEST: handleFtpRequestCWD() - invalid path");

	/*
	 * Test PWD after unsuccessful CWD
	 */
	serverResponse.count = 0;
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	memset(currentDir, 0, 1024);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after failed cwd");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	


	/*
	 * Test handleFtpRequestCWD() function with a valid path.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectory("resource", clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(),CHANGE_DIRECTORY_RESPONSE) == 0,
						"TEST: handleFtpRequestCWD() - change directory");

	/*
	 * Test PWD after successful CWD
	 */
	serverResponse.count = 0;
	memset(currentDir, 0, 1024);
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after successful cwd");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	


	/*
	 * Test handleFtpRequestCDUP() function, while CDUP is permitted.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectoryUp(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(),CHANGE_TO_PARENT_DIRECTORY_RESPONSE) == 0,
						"TEST: handleFtpRequestCDUP() - change to parent directory");


	/*
	 * Test PWD after CDUP
	 */
	serverResponse.count = 0;
	memset(currentDir, 0, 1024);
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after successful cdup");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	


	/*
	 * Test handleCommandQuit() function.
	 */
	serverResponse.count = 0;
	handleCommandQuit(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strncmp(serverResponse.responses[0].c_str(), QUIT_RESPONSE, 23) == 0 &&
						clientFtpSession.controlSocket  == -1 &&
						clientFtpSession.dataSocket  == -1 &&
						clientFtpSession.isUserAuthenticated  == false &&
						clientFtpSession.isLoggedIn  == false,
						"TEST: handleCommandQuit() - quit");
}


BOOST_AUTO_TEST_SUITE_END()



/** 
 * ********************************* Test Code for Deliverable 3 ************************************* 
 */

BOOST_FIXTURE_TEST_SUITE(ftp_server_deliverable3, FtpServerTestFixture)

BOOST_AUTO_TEST_CASE(ftp_server_passive_response) {

	//Get a test listener socket to use in function createPassiveSuccessResponse()
	int listenerSocket = -1;
        struct sockaddr_in socketAddress;
	memset(&socketAddress, 0, sizeof(struct sockaddr_in));	
	bool isListener = false;
	getTestListenerSocket(const_cast<char*>(port_number.data()), listenerSocket, &socketAddress, isListener);

	//Create test success response from the listener socket
	char testResponse[FTP_RESPONSE_MAX_LENGTH];
	testPassiveSuccessResponse(testResponse, listenerSocket);

	//Create a the success response calling createPassiveSuccessResponse() function
	char response[FTP_RESPONSE_MAX_LENGTH];
	createPassiveSuccessResponse(response, listenerSocket);

	//Compare the test response with the created response
	BOOST_CHECK_MESSAGE(strcmp(testResponse, response) == 0, "TEST: createPassiveSuccessResponse()");
	
}	

BOOST_AUTO_TEST_CASE(ftp_server_passive_start) {
	
	/*
	 * Testing startPassiveListener()
	 */
	ClientFtpSession clientFtpSession;

	bool isSuccess = false;
	startPassiveListener(clientFtpSession, isSuccess);
	BOOST_CHECK_MESSAGE(isSuccess == true && 
						clientFtpSession.dataListenerSocket != -1, 
						"TEST: startPassiveListener() - data socket listener");


	const char* message = "Message to test passive listener send and receive";
	char received[strlen(message)+1];

	pid_t childProcessID = fork();

	if(childProcessID == 0) {
		//child process
		
		int clientSocket = -1;
		
		int listenerPort = -1;
		getTestSocketPort(clientFtpSession.dataListenerSocket, listenerPort);
		
		closeTestSocket(clientFtpSession.dataListenerSocket); //child does not need the listener socket any more
		
		connectToTestRemote(getTestHostIP(), listenerPort, clientSocket);

		BOOST_CHECK_MESSAGE(clientSocket > 0, "data socket connected");
		sleep(1);

		sendToTestRemote(clientSocket, message, strlen(message));
		sleep(1);

		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isClientReady = isTestSocketReadyToRead(clientSocket, &timeout, isError, isTimeout);
		BOOST_CHECK_MESSAGE(isClientReady, "client data socket ready to read");

		int len = sizeof(received);
		memset(received, 0, len);

		receiveFromTestRemote(clientSocket, received, len);

		BOOST_CHECK_MESSAGE(strcmp(message, received) == 0, "client received on data socket");
		
		sleep(2);
		closeTestSocket(clientSocket); 
		exit(0);
	} 
	else { 
		//parent process;
		sleep(2);
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isListenerReady = isTestSocketReadyToRead(clientFtpSession.dataListenerSocket, &timeout, isError, isTimeout);
		BOOST_REQUIRE(isListenerReady == true);


		int clientSockDescriptor = -1;
		struct sockaddr_in peerAddress;
		acceptTestRemoteConnection(clientFtpSession.dataListenerSocket, clientSockDescriptor, &peerAddress);
		BOOST_CHECK_MESSAGE(clientSockDescriptor > 0, "data socket connection accepted on data socket listener");
		sleep(1);

		closeTestSocket(clientFtpSession.dataListenerSocket);

		isError = false;
		isTimeout = false;
		bool isClientSocketReady = isTestSocketReadyToRead(clientSockDescriptor, &timeout, isError, isTimeout);
		BOOST_CHECK_MESSAGE(isClientSocketReady, "server data socket ready to read");

		memset(received, 0, sizeof(received));
		int len = sizeof(received);
		receiveFromTestRemote(clientSockDescriptor, received, len);
		BOOST_CHECK_MESSAGE(strcmp(message, received) == 0, "server received on data socket");
		sleep(1);

		sendToTestRemote(clientSockDescriptor, message, strlen(message));

		sleep(3);

		closeTestSocket(clientSockDescriptor);	
		
	}
	
}

BOOST_AUTO_TEST_CASE(ftp_server_passive_enter) {

	/*
	 * Get a test listener that a client child process will use to get a control connection
	 * with server process.
	 */
	int testListenerSocket = -1;
	bool isTestListener = false;
	struct sockaddr_in testListenerSocketAddress;
	getTestListenerSocket(const_cast<char*>(port_number.data()), testListenerSocket, &testListenerSocketAddress, isTestListener); 

	BOOST_CHECK_MESSAGE(isTestListener == true  && 
				  testListenerSocket > 0  && 
				  testListenerSocketAddress.sin_family == AF_INET &&
				  ntohs(testListenerSocketAddress.sin_port) == stoi(port_number),
				  "data listener");

	char* data = strdup("data test message");
	int dataLength = strlen(data)+1 ;

	pid_t childProcessID2 = fork();

	if(childProcessID2 == 0) {
		//Child Process
		closeTestSocket(testListenerSocket); //child process does not need listener socket, close it

		//Get the control connection with the server
		int clientControlSocket = -1;
		connectToTestRemoteAddress(&testListenerSocketAddress, clientControlSocket);
		sleep(1);
		BOOST_REQUIRE(clientControlSocket>0);
		sleep(1);

		//Receiving Passive Success Response from the server on the control connection
		int responseLength = FTP_RESPONSE_MAX_LENGTH;
		char passiveResponse[responseLength];
		memset(passiveResponse,0, responseLength);
		receiveFromTestRemote(clientControlSocket, passiveResponse, responseLength);

		//Retrieving Server IP and Port from Passive Success response
		char passiveHost[IP_ADDRESS_LENGTH];
		memset(passiveHost, 0, IP_ADDRESS_LENGTH);
		int passivePort = -1;
		getHostIPAndPortFromTestPassiveSuccessResponse(passiveResponse, passiveHost, passivePort);

		//Making a data connection to the server through passive listener
		struct sockaddr_in passiveSockAddress;
		passiveSockAddress.sin_family = AF_INET;
		passiveSockAddress.sin_port = htons(passivePort);

		struct in_addr sin_addr;
		sin_addr.s_addr = inet_addr(passiveHost);
		passiveSockAddress.sin_addr = sin_addr;
		
		int dataSocket = -1;
		
		connectToTestRemoteAddress(&passiveSockAddress, dataSocket);
		
		sleep(1);

		BOOST_CHECK_MESSAGE(dataSocket > 0, "TEST: enteringIntoPassive() - client data connection");
		
		//Recieving data connection success response from the server on the control connection
		responseLength = FTP_RESPONSE_MAX_LENGTH;
		char dataResponse[responseLength];
		memset(dataResponse, 0, responseLength);
		receiveFromTestRemote(clientControlSocket, dataResponse, responseLength);
		BOOST_CHECK_MESSAGE(strcmp(dataResponse, DATA_CONNECTION_SUCCESS_RESPONSE) == 0, 
				"TEST: enteringIntoPassive() - data connection cuccess response");

		sleep(1);

		int receiveLength = strlen(data) + 1;
		char receivedData[receiveLength];
		memset(receivedData, 0, receiveLength);
		receiveFromTestRemote(dataSocket, receivedData, receiveLength);
		
		//Receiving data from the server on the data connection
		BOOST_CHECK_MESSAGE(strcmp(data, receivedData) == 0, "TEST: enteringIntoPassive() - receive through data connection");

		sleep(1);

		free(data);

		closeTestSocket(dataSocket);	
		closeTestSocket(clientControlSocket);

		exit(0);
	}
	else {
		//parent process;
		sleep(2);
		struct timeval timeout;
		timeout.tv_sec = 2;
		timeout.tv_usec = 0;
		bool isError = false;
		bool isTimeout = false;
		bool isTestListenerReady = isTestSocketReadyToRead(testListenerSocket, &timeout, isError, isTimeout);

		BOOST_REQUIRE(isTestListenerReady == true);

		int serverControlSocket = -1;
		char* clientIP = 0;
		int clientPort = -1;
		acceptClientConnection(testListenerSocket, serverControlSocket, clientIP, clientPort);
		BOOST_REQUIRE(serverControlSocket > 0);
		sleep(1);
	

		ClientFtpSession clientFtpSession2;
		clientFtpSession2.controlSocket = serverControlSocket;
		

		enteringIntoPassive(clientFtpSession2);
		sleep(1);

		BOOST_CHECK_MESSAGE(clientFtpSession2.dataSocket > 0, "TEST: enteringIntoPassive() - server data connection");
		
		int sendCount = sendToTestRemote(clientFtpSession2.dataSocket, data, dataLength);

		BOOST_CHECK_MESSAGE(sendCount > 0, "TEST: enteringIntoPassive() - server send through data connection");

		sleep(1);
		
		free(data);
   		stopClientFTPSession(clientFtpSession2) ;
		

	}	
}


BOOST_FIXTURE_TEST_CASE(ftp_server_request, FtpServerPIDTestFixture) {
	const int RESPONSE_SIZE = 50;
	char response[RESPONSE_SIZE];

	/*
	 * Test connectToServerControl() function.
	 */
	int clientSocket = -1;
	connectToTestRemote(getTestHostIP(), stoi(port_number), clientSocket);
	sleep(2);
	BOOST_REQUIRE(clientSocket > 0);
	
	/*
	 * Test receiveOnControl() function.
	 */
	memset(response, 0, RESPONSE_SIZE);
	int expectedResponse = RESPONSE_SIZE;
	int responseLength = -1;
	responseLength = receiveFromTestRemote(clientSocket, response, expectedResponse);
	BOOST_CHECK_MESSAGE(responseLength == 19 &&
						strncmp(response, CONNECTED_RESPONSE, responseLength-1)==0, 
						"connected response");

	ClientFtpSession clientFtpSession;
	ServerResponse serverResponse;
	clientFtpSession.controlSocket = clientSocket;
	serverResponse.count = 0;
	handleCommandUser(string("csci460"), clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && 
						strcmp(serverResponse.responses[0].c_str(), USERNAME_OK_RESPONSE) == 0, 
						"username okey response");

	serverResponse.count = 0;
	handleCommandPassword(string("460pass"), clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(), LOGIN_RESPONSE) == 0, 
						"logged in response");


	/*
	 * Test handleFtpRequestPWD() after logged in.
	 */
	serverResponse.count = 0;
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	char currentDir[1024];
	memset(currentDir, 0, 1024);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after logged in");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	
	
	
	/*
	 * Test handleFtpRequestPASV() after logged in.
	 */
	serverResponse.count = 0;
	handlePassive(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 2 &&
						strncmp(serverResponse.responses[0].c_str(), PASSIVE_SUCCESS_RESPONSE, 25) == 0 &&
						strncmp(serverResponse.responses[1].c_str(), DATA_CONNECTION_SUCCESS_RESPONSE, 
													strlen(DATA_CONNECTION_SUCCESS_RESPONSE)) == 0 && 
						clientFtpSession.dataSocket > 0,
						"TEST: handleFtpRequestPASV() - data connection open");


    /*
	 * Test handleFtpRequestNLIST() function
	 */
	serverResponse.count = 0;
	handleNLIST(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 2 &&
						strncmp(serverResponse.responses[0].c_str(), NLST_CONNECTION_CLOSE_RESPONSE,21) == 0,
						"TEST: handleFtpRequestNLST() - data connection close");
	BOOST_CHECK_MESSAGE(serverResponse.responses[1].empty() == false, 
						serverResponse.responses[1].insert(0, "TEST: handleFtpRequestNLST() - Directory List\n"));
	

	/*
	 * Test handleCommandChangeDirectory() function with a valid path.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectory("resource", clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				 strncmp(serverResponse.responses[0].c_str(),CHANGE_DIRECTORY_RESPONSE, strlen(CHANGE_DIRECTORY_RESPONSE)) == 0, 
				 "TEST - handleFtpRequestCWD() - 'resource'");

	serverResponse.count = 0;
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	memset(currentDir, 0, 1024);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after cwd 'resource'");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	
	

	/*
	 * Test SIZE with invalid file name.
	 */
	serverResponse.count = 0;
	int fileSize = -1;
	handleSize("nofile", clientFtpSession, serverResponse, fileSize);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && fileSize == -1 && 
						strncmp(serverResponse.responses[0].c_str(), RETR_UNAVAILABLE_ERROR_RESPONSE, 
						strlen(RETR_UNAVAILABLE_ERROR_RESPONSE))==0,
						"TEST: handleFtpRequestSIZE() - file unavailable response");


	/*
	 * Test SIZE with invalid file path.
	 */
	serverResponse.count = 0;
	fileSize = -1;
	handleSize("./README", clientFtpSession, serverResponse, fileSize);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && fileSize == -1 && 
						strncmp(serverResponse.responses[0].c_str(), INVALID_PATH_RESPONSE, 
						strlen(INVALID_PATH_RESPONSE))==0,
						"TEST: handleFtpRequestSIZE() - invalid response");


	
	/*
	 * Test SIZE with valid filename.
	 */
	serverResponse.count = 0;
	fileSize = -1;
	handleSize("duck.jpeg", clientFtpSession, serverResponse, fileSize);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && fileSize == 5594 && 
						strncmp(serverResponse.responses[0].c_str(), FILE_SIZE_RESPONSE, 13)==0,
						"TEST: handleFtpRequestSize() - file size response");

	/*
	 * Open data connection.
	 */
	serverResponse.count = 0;
	handlePassive(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 2 &&
						strncmp(serverResponse.responses[0].c_str(), PASSIVE_SUCCESS_RESPONSE, 25) == 0 &&
						strncmp(serverResponse.responses[1].c_str(), DATA_CONNECTION_SUCCESS_RESPONSE, 
													strlen(DATA_CONNECTION_SUCCESS_RESPONSE)) == 0 && 
						clientFtpSession.dataSocket > 0,
						"TEST: handleFtpRequestPASV() - data connection opened");

	
	/*
	 * Test handleFtpRequest() function with invalid filename.
	 */
	serverResponse.count = 0;
	handleRETR("nofile", 1024, clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && 
						strncmp(serverResponse.responses[0].c_str(), RETR_UNAVAILABLE_ERROR_RESPONSE, 
						strlen(RETR_UNAVAILABLE_ERROR_RESPONSE))==0,
						"TEST: handleFtpRequestRETR() - file unavailable");

	/*
	 * Open data connection.
	 */
	serverResponse.count = 0;
	handlePassive(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 2 &&
						strncmp(serverResponse.responses[0].c_str(), PASSIVE_SUCCESS_RESPONSE, 25) == 0 &&
						strncmp(serverResponse.responses[1].c_str(), DATA_CONNECTION_SUCCESS_RESPONSE, 
													strlen(DATA_CONNECTION_SUCCESS_RESPONSE)) == 0 && 
						clientFtpSession.dataSocket > 0,
						"TEST: handleFtpRequestPASV() - data connection opened");

	/*
	 * Test handleFtpRequest() function with invalid filename.
	 */
	serverResponse.count = 0;
	handleRETR("../README", 1024, clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && 
						strncmp(serverResponse.responses[0].c_str(), INVALID_PATH_RESPONSE, 
						strlen(INVALID_PATH_RESPONSE))==0,
						"TEST: handleFtpRequestRETR() - invalid path");


	/*
	 * Open data connection.
	 */
	serverResponse.count = 0;
	handlePassive(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 2 &&
						strncmp(serverResponse.responses[0].c_str(), PASSIVE_SUCCESS_RESPONSE, 25) == 0 &&
						strncmp(serverResponse.responses[1].c_str(), DATA_CONNECTION_SUCCESS_RESPONSE, 
													strlen(DATA_CONNECTION_SUCCESS_RESPONSE)) == 0 && 
						clientFtpSession.dataSocket > 0,
						"TEST: handleFtpRequestPASV() - data connection opened");

	serverResponse.count = 0;
	const char* fname = "duck.jpeg";
	remove(fname);
	handleRETR(fname, fileSize, clientFtpSession, serverResponse);
	struct stat statbuf;
	stat(fname, &statbuf);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 && access(fname, F_OK) == 0 && statbuf.st_size == 5594 && 
						strncmp(serverResponse.responses[0].c_str(), RETR_CONNECTION_CLOSE_RESPONSE, 
						strlen(RETR_CONNECTION_CLOSE_RESPONSE))==0,
						"TEST: handleFtpRequestRETR() - file");
	remove(fname);

	

	/*
	 * Test PWD before CWD
	 */
	serverResponse.count = 0;
	memset(currentDir, 0, 1024);
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - before cdup");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	

	/*
	 * Test handleFtpRequestCDUP() function, while CDUP is permitted.
	 */
	serverResponse.count = 0;
	handleCommandChangeDirectoryUp(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strcmp(serverResponse.responses[0].c_str(),CHANGE_TO_PARENT_DIRECTORY_RESPONSE) == 0,
						"TEST: handleFtpRequestCDUP() - change to parent directory");


	/*
	 * Test PWD after CDUP
	 */
	serverResponse.count = 0;
	memset(currentDir, 0, 1024);
	handleCommandPrintDirectory(clientFtpSession, serverResponse);
	if(getcwd(currentDir, 1024) != nullptr) {
		BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
				strncmp(serverResponse.responses[0].c_str(), currentDir, strlen(currentDir))==0,
				"TEST: handleFtpRequestPWD() - after successful cdup");
		BOOST_TEST_MESSAGE(serverResponse.responses[0].insert(0, "TEST: Current Directory: "));
	}	


	/*
	 * Test handleCommandQuit() function.
	 */
	serverResponse.count = 0;
	handleCommandQuit(clientFtpSession, serverResponse);
	BOOST_CHECK_MESSAGE(serverResponse.count == 1 &&
						strncmp(serverResponse.responses[0].c_str(), QUIT_RESPONSE, 23) == 0 &&
						clientFtpSession.controlSocket  == -1 &&
						clientFtpSession.dataSocket  == -1 &&
						clientFtpSession.isUserAuthenticated  == false &&
						clientFtpSession.isLoggedIn  == false,
						"TEST: handleCommandQuit() - quit");

	
}


BOOST_AUTO_TEST_SUITE_END()

