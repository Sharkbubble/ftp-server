/**
 * @file ftp_server_retrieve.h
 * @author Humayun Kabir, Instructor, CSCI 460, VIU
 * @version 1.0.1
 * @date June 08, 2024
 * 
 */

#ifndef __FTP_SERVER_RETRIEVE_HEADER__
#define __FTP_SERVER_RETRIEVE_HEADER__


#define FILE_OPEN_MODE "r"

#define DATA_SOCKET_SEND_BUFFER_SIZE 65536 //64K


int getFileSize(const char* filename);
//Check whether the file with 'filename' is accessible or not by calling 
//access() system call.
//If file is accessible, get file stat by calling stat() system call and return
//file size from the stat.
//Otherwise, return -1.


int sendFile(const char* filename, int& dataSockDescriptor);
//Check whether the file with the 'filename' is accessible or not by calling
//access() system call.
//If file is accessible, get file stat by calling stat() system call and get
//file size from the stat.
//Open the file in FILE_OPEN_MODE by calling fopen() library function.
//Initialize a send-to-byte-count to the size of the file.
//Do the followings until send-to-byte-count is zero:
//	If send-to-byte-count is greater than or equal to DATA_SOCKET_SEND_BUFFER_SIZE
//		-Read DATA_SOCKET_SEND_BUFFER_SIZE bytes from the file in a buffer by caling
//       fread() library function.
//		-Send the buffer content to the client using data connection represented by 
//       'dataSockDescriptor' by calling sendToClient() function.
//		-Update send-to-byte-count.
//	If send-to-byte-count is less than DATA_SOCKET_SEND_BUFFER_SIZE
//		-Read send-to-byte-count bytes from the file in a buffer by calling
//       fread() library function.
//		-Send the buffer content to the client using data connection represented by 
//       'dataSockDescriptor' by calling sendToClient() function.
//		-Update send-to-byte-count.
//
//		
//Return the size of the file.
//If the file is not accessible or an error occurs, return -1.

#endif
