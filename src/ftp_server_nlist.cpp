/**
 * @file ftp_server_nlist.cpp
 * @author Vladislav Mazur, 658 453 550, N01, CSCI 460, VIU
 * @version 1.0.0
 * @date April 6, 2025
 *
 * This file lists files and directories in the current working directory along with other info.
 *
 */


#include "ftp_server_nlist.h"
#include <iostream>
#include <cstring>
#include <unistd.h>      
#include <dirent.h>      
#include <sys/stat.h>   
#include <stdio.h>       
#include <stdlib.h>  
#include <string.h>      

using namespace std;

/**
 * @brief Lists all files and directories in the current working directory,
 *        sending each entry's type, name, and size through the provided data socket.
 * 
 * The entry type is:
 * - 'F' for regular files
 * - 'D' for directories
 * - 'U' for unknown types
 * 
 * @param dataSockDescriptor The socket descriptor to send the directory listing to.
 * @return The number of entries listed, or -1 if an error occurred.
 */
int listDirEntries(int dataSockDescriptor)
{
    char* cwd = getcwd(NULL, 0);
    if (cwd == NULL)
    {
        return -1;
    }

    struct dirent** namelist;
    int n = scandir(cwd, &namelist, NULL, alphasort);
    if (n < 0)
    {
        free(cwd);
        return -1;
    }

    int count = 0;
    for (int i = 0; i < n; i++)
    {
        struct stat entryStat;
        if (stat(namelist[i]->d_name, &entryStat) == -1)
        {
            free(namelist[i]);
            continue;
        }

        char entryType;
        if (S_ISREG(entryStat.st_mode))
        {
            entryType = 'F';
        }
        else if (S_ISDIR(entryStat.st_mode))
        {
            entryType = 'D';
        }
        else
        {
            entryType = 'U';
        }

        dprintf(dataSockDescriptor, DIRECTORY_LIST_ENTRY_FORMAT, entryType, namelist[i]->d_name, entryStat.st_size);

        free(namelist[i]);
        count++;
    }
    free(namelist);
    free(cwd);
    return count;
}