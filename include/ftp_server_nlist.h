/**
 * @file ftp_server_nlist.h
 * @author Humayun Kabir, Instructor, CSCI 460, VIU
 * @version 1.0.1
 * @date June 08, 2024
 * 
 */

#ifndef __FTP_SERVER_NLIST_HEADER__
#define __FTP_SERVER_NLIST_HEADER__

/*
 * String format to print each directory entry. The first character in the format is
 * entry type (D, F, U), next string is entry name, and the last long integer is the
 * size of entry in bytes. For examples
 * 
 * 	    F	Makefile            	9135
 *	    F	README              	1178
 *	    D	bin                 	4096
 *	    D	build               	4096
 *
 */
#define DIRECTORY_LIST_ENTRY_FORMAT "\t%c\t%-20s\t%ld\n"



int listDirEntries(int dataSockDescriptor);
//Get the absolute path name of current working directory by calling getcwd() or get_current_dir_name() system call.
//Get the list of directory entries by calling scandir() system call with current directory path.
//Loop through the list and do the following for each entry:
//      -Get the stat of the entry by calling stat() system call.
//      -Determine the 'entryType', name, and size from entry stat.
//      -Write the 'entryType', name, and size on 'dataSocketDescritor' by calling
//       dprintf() system call with DIRECTORY_LIST_ENTRY_FORMAT.
//
//Return the number of entries in entry list.

#endif
