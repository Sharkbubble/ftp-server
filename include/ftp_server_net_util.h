/**
 * @file ftp_server_net_util.h
 * @author Humayun Kabir, Instructor, CSCI 460, VIU
 * @version 1.0.1
 * @date June 08, 2024
 * 
 */

#ifndef __FTP_SERVER_NET_UTIL_HEADER__
#define __FTP_SERVER_NET_UTIL_HEADER__

#include <netinet/in.h>     	//Header file that declares 'struct sockaddr_in'
    /*
     * struct sockaddr_in {
     *  sa_family_t 	sin_family; 	// address family: AF_INET
     *  in_port_t 	sin_port;	// port in network byte order
     *  struct in_addr	sin_addr; 	// internet address
     *  }
     *
     *  struct in_addr {
     *   uint32_t s_addr;		// address in network byte order
     *   }
     *
     *  struct sockaddr {
     *   sa_family_t 	sa_family;
     *   char		sa_data[14];
     *   }
     *
     *   Only purpose of struct sockaddr structure is to cast the structure
     *   pointer passed in address in many functions such as 
     *   bind(), getsockname() to avoid compiler warnings. Actual structure
     *   passed in those functions depends on the address family.
     *   For example, struct sockaddr_in is passed for address family AF_INET (IPv4)
     */
  

#define MAX_IP_ADDRESS_LENGTH 1024

void closeSocket(int& sockDescriptor);
//Close the socket nrepresented by 'sockDescriptor' by calling close() system call.
//Assign -1 to 'sockDescriptor'


int getPortFromSocketDescriptor(const int sockDescriptor);
//Get the local socket address (sockaddr_in) from 'socketDescriptor' by calling 'getsockname()' system call.
//Retrieve the port number from the local socket address by calling ntohs() library function
//and return it.


char* getIPAddressFromSocketDescriptor(const int sockDescriptor);
//Get the local socket address (sockaddr_in) from 'socketDescriptor' by calling 'getsockname()' system call.
//Retrieve the IP address from the local socket address by calling inet_ntoa() library function
//and return it.


int getRemotePortFromSocketDescriptor(const int sockDescriptor);
//Get the remote socket address (sockaddr_in) from 'socketDescriptor' by calling 'getpeername()' system call.
//Retrieve the port number from the remote socket address by calling ntohs() library function
//and return it.


char* getRemoteIPAddressFromSocketDescriptor(const int sockDescriptor);
//Get the remote socket address (sockaddr_in) from 'socketDescriptor' by calling 'getpeername()' system call.
//Retrieve the IP address from the remote socket address by calling inet_ntoa() library function
//and return it.


bool isSocketReadyToRead(const int sockDescriptor, const int timeoutSec, const int timeoutUSec, bool& isError, bool& isTimedout); 
//Call select() system call to determine whether there is something waiting on the socket represented 
//by 'sockDescriptor' or not.
//Set 'isError' to true and return false if select() system call returns -1.
//Set 'isTimeout' to true and return false if select() system call returns 0.
//Return true, otherwise.



#endif
