/**
 * @file ftp_server_string_util.cpp
 * @author Your Name, Student Number, Section, CSCI 460, VIU
 * @version 1.0.0
 * @date Date you have last modified your code in this file, e.g., August 05, 2021
 *
 * Describe the major functionalities that are performed by the code in this file.
 *
 */



//Include required library and custom header files.
#include "ftp_server_string_util.h"


#include <iostream>
#include <cstring>

using namespace std;

//Implement all the functions prototyped in the header file ftp_server_string_util.h

void replaceAll(char* str, char find, char replace)
{
    //Replace all the occurrences of 'find' character in 'str' with 'replace' character.
}

bool startsWith(const char* str, const char* prefix)
{
    //Return true if 'str' starts with 'prefix'.
    return true;
}

bool contains(const char* str, const char* substr)
{
    //Return true if 'str' contains 'substr'
    return true;
}

void toUpper(char* str)
{
    //Change all characters of 'str' to upper case.
}

void toLower(char* str)
{
    //Change all characters of 'str' to lower case.
}

void stripLeadingAndTrailingSpaces(char* str)
{
    //Remove all the spaces, if there is any, from the beginning and the ending of 'str'.
}

void stripNewlineAtEnd(char* str)
{
    //Remove new line character ('\n'), if there is any, from the end of 'str'.
}
