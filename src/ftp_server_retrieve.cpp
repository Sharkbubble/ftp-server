/**
 * @file ftp_server_retrieve.cpp
 * @author Your Name, Student Number, Section, CSCI 460, VIU
 * @version 1.0.0
 * @date Date you have last modified your code in this file, e.g., August 05, 2021
 *
 * Describe the major functionalities that are performed by the code in this file.
 *
 */



//Include required library and custom header files.
#include "ftp_server_retrieve.h"
#include "ftp_server_connection.h"
#include "ftp_server_response.h"


#include <iostream>
#include <cstring>

using namespace std;

//Implement all the functions prototyped in the header file ftp_server_retreive.h

int getFileSize(const char* filename)
{
    //Check whether the file with 'filename' is accessible or not by calling 
    //access() system call.
    //If file is accessible, get file stat by calling stat() system call and return
    //file size from the stat.
    //Otherwise, return -1.

    return 0;
}

int sendFile(const char* filename, int& dataSockDescriptor)
{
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

    return 0;
}