/**
 * @file ftp_server_nlist.cpp
 * @author Your Name, Student Number, Section, CSCI 460, VIU
 * @version 1.0.0
 * @date Date you have last modified your code in this file, e.g., August 05, 2021
 *
 * Describe the major functionalities that are performed by the code in this file.
 *
 */



//Include required library and custom header files.
#include "ftp_server_nlist.h"

#include <iostream>
#include <cstring>

using namespace std;

//Implement all the functions prototyped in the header file ftp_server_nlist.h

int listDirEntries(int dataSockDescriptor)
{
    //Get the absolute path name of current working directory by calling getcwd() or get_current_dir_name() system call.
    //Get the list of directory entries by calling scandir() system call with current directory path.
    //Loop through the list and do the following for each entry:
    //      -Get the stat of the entry by calling stat() system call.
    //      -Determine the 'entryType', name, and size from entry stat.
    //      -Write the 'entryType', name, and size on 'dataSocketDescritor' by calling
    //       dprintf() system call with DIRECTORY_LIST_ENTRY_FORMAT.
    //
    //Return the number of entries in entry list.

    return 0;
}