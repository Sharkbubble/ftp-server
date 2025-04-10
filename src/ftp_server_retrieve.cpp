/**
 * @file ftp_server_retrieve.cpp
 * @author Vladislav Mazur, 658 453 550, N01, CSCI 460, VIU
 * @version 1.0.0
 * @date April 6, 2025
 *
 * This file implements functions for retrieving file information and transferring files to clients. 
 * It checks file accessibility, retrieves file size, and handles file data transmission over a connection.
 *
 */


#include "ftp_server_retrieve.h"
#include "ftp_server_connection.h"
#include "ftp_server_response.h"
#include <iostream>
#include <cstring>
#include <unistd.h> 
#include <sys/stat.h> 

using namespace std;

/**
 * @brief Retrieves the size of a file.
 * 
 * This function checks if the file is accessible with read permissions. 
 * If the file is accessible, it retrieves the file's metadata using the stat() system call. 
 * 
 * @param filename The name of the file to check.
 * @return The size of the file in bytes, or -1 if the file is not accessible or an error occurs.
 */
int getFileSize(const char* filename)
{
    if (access(filename, R_OK) != 0) 
    {
        return -1;
    }

    struct stat fileStat;
    if (stat(filename, &fileStat) != 0) 
    {
        return -1;
    }
    return fileStat.st_size;
}

/**
 * @brief Sends a file to the client over the data connection.
 * 
 * The file is opened using the fopen() function. 
 * It reads the file in chunks, sends the data to the client, 
 * and repeats until the entire file is transmitted.
 * 
 * @param filename The name of the file to send.
 * @param dataSockDescriptor The socket descriptor used for the data connection to the client.
 * @return The size of the file sent in bytes, or -1 if an error occurs or the file is not accessible.
 */
int sendFile(const char* filename, int& dataSockDescriptor)
{
    if (access(filename, R_OK) != 0)
    {
        return -1;
    }

    struct stat fileStat;
    if (stat(filename, &fileStat) != 0)
    {
        return -1;
    }

    int fileSize = fileStat.st_size;

    FILE* file = fopen(filename, FILE_OPEN_MODE);
    if (file == NULL)
    {
        return -1;
    }

    int remainingBytes = fileSize;
    char buffer[DATA_SOCKET_SEND_BUFFER_SIZE];

    while (remainingBytes > 0)
    {
        int bytesToRead;
        if (remainingBytes >= DATA_SOCKET_SEND_BUFFER_SIZE)
        {
            bytesToRead = DATA_SOCKET_SEND_BUFFER_SIZE;
        }
        else
        {
            bytesToRead = remainingBytes;
        }

        size_t bytesRead = fread(buffer, 1, bytesToRead, file);
        if (bytesRead <= 0)
        {
            fclose(file);
            return -1;
        }

        if (sendToClient(dataSockDescriptor, buffer, bytesRead) == -1)
        {
            fclose(file);
            return -1;
        }
        remainingBytes -= bytesRead;
    }
    fclose(file);
    return fileSize;
}