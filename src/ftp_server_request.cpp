/**
 * @file ftp_server_request.cpp
 * @author Vladislav Mazur, 658 453 550, N01, CSCI 460, VIU
 * @version 1.0.0
 * @date April 6, 2025
 *
 * Handles FTP server requests and commands;
 * Including login, directory changes, and passive mode setup. 
 * It manages client connections and appropriate responses.
 *
 */


#include "ftp_server_request.h"
#include "ftp_server_net_util.h"
#include "ftp_server_session.h"
#include "ftp_server_connection.h"
#include "ftp_server_passive.h"
#include "ftp_server_nlist.h"
#include "ftp_server_retrieve.h"
#include "ftp_server_response.h"
#include <iostream>
#include <cstring>
#include <unistd.h>    
#include <limits.h>    
#include <string.h>    
#include <cstdio>

using namespace std;


/**
 * @brief Parses an FTP request into its name and argument components.
 * 
 * @param ftpRequest The full raw FTP request string received from the client.
 * @param requestName Output buffer where the parsed request command will be stored.
 * @param requestArgument Output buffer where the parsed argument will be stored, if any.
 */
void parseFtpRequest(const char* ftpRequest, char* requestName, char* requestArgument)
{
    char tempRequest[FTP_REQUEST_BUFFER_SIZE];
    strncpy(tempRequest, ftpRequest, FTP_REQUEST_BUFFER_SIZE - 1);
    
    char* part = strtok(tempRequest, FTP_REQUEST_DELIMITER);
    strncpy(requestName, part, FTP_REQUEST_CODE_CHARACTER_COUNT - 1);
        
    part = strtok(nullptr, FTP_REQUEST_DELIMITER);
    if (part != nullptr) 
    {
        strncpy(requestArgument, part, FTP_REQUEST_ARG_MAX_CHARACTER_COUNT - 1);
    } 
}

/**
 * @brief Parses and handles an FTP request.
 * 
 * Splits the FTP request into command and argument, then calls the appropriate
 * handler function. If the command is invalid, calls the unsupported request handler.
 * 
 * @param ftpRequest The raw FTP request string from the client.
 * @param clientFtpSession Reference to the client's FTP session.
 */
void interpretFtpRequest(const char* ftpRequest, ClientFtpSession& clientFtpSession)
{
    char requestName[FTP_REQUEST_CODE_CHARACTER_COUNT];
    char requestArgument[FTP_REQUEST_ARG_MAX_CHARACTER_COUNT];
    
    parseFtpRequest(ftpRequest, requestName, requestArgument);
    
    if (strcmp(requestName, FTP_REQUEST_USER) == 0) 
    {
        handleFtpRequestUSER(requestArgument, clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_PASSWORD) == 0) 
    {
        handleFtpRequestPASS(requestArgument, clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_PWD) == 0) 
    {
        handleFtpRequestPWD(clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_CWD) == 0) 
    {
        handleFtpRequestCWD(requestArgument, clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_CDUP) == 0) 
    {
        handleFtpRequestCDUP(clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_PASV) == 0) 
    {
        handleFtpRequestPASV(clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_NLST) == 0) 
    {
        handleFtpRequestNLST(clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_SIZE) == 0) 
    {
        handleFtpRequestSIZE(requestArgument, clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_RETR) == 0) 
    {
        handleFtpRequestRETR(requestArgument, clientFtpSession);
    } 
    else if (strcmp(requestName, FTP_REQUEST_QUIT) == 0) 
    {
        handleFtpRequestQUIT(clientFtpSession);
    } 
    else 
    {
        handleFtpRequestUnSupported(clientFtpSession);
    }
}

/**
 * @brief Handles unsupported FTP requests.
 * 
 * Sends an error response to the client indicating the command is not supported.
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestUnSupported(ClientFtpSession& clientFtpSession)
{
    sendToClient(clientFtpSession.controlSocket, UNSUPPORTED_COMMAND_RESPONSE, strlen(UNSUPPORTED_COMMAND_RESPONSE));
}

/**
 * @brief Handles the FTP QUIT request.
 * 
 * Sends a quit response to the client and terminates the FTP session.
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestQUIT(ClientFtpSession& clientFtpSession)
{
    sendToClient(clientFtpSession.controlSocket, QUIT_RESPONSE, strlen(QUIT_RESPONSE));
    stopClientFTPSession(clientFtpSession);
}

/**
 * @brief Handles the case where the client is not logged in.
 * 
 * Sends a "not logged in" response to the client and terminates the FTP session.
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleNotLoggedIn(ClientFtpSession& clientFtpSession)
{
    sendToClient(clientFtpSession.controlSocket, NOT_LOGGED_IN_RESPONSE, strlen(NOT_LOGGED_IN_RESPONSE));
    stopClientFTPSession(clientFtpSession);
}


/**
 * @brief Handles the USER command to authenticate the username.
 * 
 * Compares the provided 'username' with the default username.
 * If the username does not match sends an error response, and terminates the FTP session.
 * 
 * @param username The username provided by the client.
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestUSER(const char* username, ClientFtpSession& clientFtpSession)
{   
    if (strcmp(username, DEFAULT_USERNAME) == 0) 
    {
        clientFtpSession.isUserAuthenticated = true;
        sendToClient(clientFtpSession.controlSocket, USERNAME_OK_RESPONSE, strlen(USERNAME_OK_RESPONSE));
    } 
    else 
    {
        clientFtpSession.isUserAuthenticated = false;
        sendToClient(clientFtpSession.controlSocket, INVALID_USERNAME_RESPONSE, strlen(INVALID_USERNAME_RESPONSE));
        stopClientFTPSession(clientFtpSession);
    }
}


/**
 * @brief Handles the PASS command to authenticate the user and login.
 * 
 * Checks the provided password matches the default password.
 * 
 * @param password The password provided by the client.
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestPASS(const char* password, ClientFtpSession& clientFtpSession)
{
    if (!clientFtpSession.isUserAuthenticated || strcmp(password, DEFAULT_PASSWORD) != 0) 
    {
        clientFtpSession.isLoggedIn = false;
        handleNotLoggedIn(clientFtpSession);
        return;
    }
    clientFtpSession.isLoggedIn = true;
    sendToClient(clientFtpSession.controlSocket, LOGIN_RESPONSE, strlen(LOGIN_RESPONSE));
}


/**
 * @brief Handles the PWD (Print Working Directory) command.
 * 
 * Retrieves the current working directory using getcwd(), and sends the directory path to the client.
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestPWD(ClientFtpSession& clientFtpSession)
{
    if (!clientFtpSession.isLoggedIn) 
    {
        handleNotLoggedIn(clientFtpSession);
        return;
    }

    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) != nullptr) 
    {
        sendToClient(clientFtpSession.controlSocket, cwd, strlen(cwd));
    } 
}

/**
 * @brief Validates the provided path.
 * 
 * @param path The path to be validated.
 * 
 * @return Returns 1 if the path is valid, otherwise 0.
 */
int isValidPath(const char* path)
{
    // invalid start char
    if (path[0] == '.' || path[0] == '*' || path[0] == '/' || (path[0] == '.' && path[1] == '/') || (path[0] == '.' && path[1] == '.' && path[2] == '/'))
    {
        return 0;
    }

    // invalid chars in middle
    if (strstr(path, "*") != NULL || strstr(path, "/.") != NULL || strstr(path, "/..") != NULL || strstr(path, "./") != NULL || strstr(path, "../") != NULL)
    {
        return 0;
    }
    return 1;
}

/**
 * @brief Handles the CWD (Change Working Directory) command.
 * 
 * If the directory is valid, attempts to change the current working directory using the `chdir()` system call. 
 * 
 * @param directory The directory to change to.
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestCWD(const char* directory, ClientFtpSession& clientFtpSession)
{
    if (!clientFtpSession.isLoggedIn)
    {
        handleNotLoggedIn(clientFtpSession);
    }

    else if (!isValidPath(directory))
    {
        sendToClient(clientFtpSession.controlSocket, INVALID_PATH_RESPONSE, strlen(INVALID_PATH_RESPONSE));
    }

    else if (chdir(directory) == 0) 
    {
        sendToClient(clientFtpSession.controlSocket, CHANGE_DIRECTORY_RESPONSE, strlen(CHANGE_DIRECTORY_RESPONSE));
    }
    else
    {
        sendToClient(clientFtpSession.controlSocket, CWD_FAIL_RESPONSE, strlen(CWD_FAIL_RESPONSE));
    }
}


/**
 * @brief Handles the CDUP (Change to Parent Directory) command.
 * 
 * Attempts to change the current working directory to the parent directory using the chdir("..") system call.
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestCDUP(ClientFtpSession& clientFtpSession)
{
    if (!clientFtpSession.isLoggedIn)
    {
        handleNotLoggedIn(clientFtpSession);
        return;
    }

    char currentDir[PATH_MAX];
    if (getcwd(currentDir, sizeof(currentDir)) == nullptr)
    {
        sendToClient(clientFtpSession.controlSocket, CDUP_FAIL_RESPONSE, strlen(CDUP_FAIL_RESPONSE));
        return;
    }

    if(strcmp(currentDir, clientFtpSession.rootDir) == 0)
    {
        sendToClient(clientFtpSession.controlSocket, CDUP_FAIL_RESPONSE, strlen(CDUP_FAIL_RESPONSE));
        return;
    }

    if (chdir("..") == 0)
    {
        sendToClient(clientFtpSession.controlSocket, CHANGE_TO_PARENT_DIRECTORY_RESPONSE, strlen(CHANGE_TO_PARENT_DIRECTORY_RESPONSE));
    }
    else
    {
        sendToClient(clientFtpSession.controlSocket, CDUP_FAIL_RESPONSE, strlen(CDUP_FAIL_RESPONSE));
    }

}

/**
 * @brief Handles the PASV (Passive Mode) command.
 * 
 * Enters passive mode by calling the enteringIntoPassive() function.
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestPASV(ClientFtpSession& clientFtpSession)
{
    if (!clientFtpSession.isLoggedIn) 
    {
        handleNotLoggedIn(clientFtpSession);
    } 
    else 
    {
        enteringIntoPassive(clientFtpSession);
    }
}

/**
 * @brief Handles the NLST (Name List) command.
 * 
 * Attempts to list the directory entries using listDirEntries(). 
 * 
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestNLST(ClientFtpSession& clientFtpSession)
{
    if (!clientFtpSession.isLoggedIn) 
    {
        handleNotLoggedIn(clientFtpSession);
        return;
    }

    if (clientFtpSession.dataSocket == -1) 
    {
        sendToClient(clientFtpSession.controlSocket, DATA_LOCAL_ERROR_RESPONSE, strlen(DATA_LOCAL_ERROR_RESPONSE));
        return;
    }

    bool listSuccess = listDirEntries(clientFtpSession.dataSocket);

    if (listSuccess) 
    {
        sendToClient(clientFtpSession.controlSocket, NLST_CONNECTION_CLOSE_RESPONSE, strlen(NLST_CONNECTION_CLOSE_RESPONSE));
    } 
    else 
    {
        sendToClient(clientFtpSession.controlSocket, DATA_LOCAL_ERROR_RESPONSE, strlen(DATA_LOCAL_ERROR_RESPONSE));
    }

    closeSocket(clientFtpSession.dataSocket);
}

/**
 * @brief Handles the SIZE command to retrieve the size of a file.
 * 
 * Calls getFileSize() to determine the file's size. 
 * 
 * @param file The path of the file whose size is to be retrieved.
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestSIZE(const char* file, ClientFtpSession& clientFtpSession)
{
    if (!clientFtpSession.isLoggedIn) 
    {
        handleNotLoggedIn(clientFtpSession);
        return;
    }

    if (!isValidPath(file)) 
    {
        sendToClient(clientFtpSession.controlSocket, INVALID_PATH_RESPONSE, strlen(INVALID_PATH_RESPONSE));
        return;
    }

    int fileSize = getFileSize(file);

    if (fileSize > 0) 
    {
        char response[FTP_RESPONSE_MAX_LENGTH];
        sprintf(response, FILE_SIZE_RESPONSE, fileSize);
        sendToClient(clientFtpSession.controlSocket, response, strlen(response));
    }
    else 
    {
        sendToClient(clientFtpSession.controlSocket, RETR_UNAVAILABLE_ERROR_RESPONSE, strlen(RETR_UNAVAILABLE_ERROR_RESPONSE));
    }
}

/**
 * @brief Handles the RETR (Retrieve File) command to send a file to the client.
 * 
 * Attempts to send the file using sendFile() through the dataSocket. 
 * 
 * @param file The file to be retrieved and sent to the client.
 * @param clientFtpSession Reference to the client's FTP session.
 */
void handleFtpRequestRETR(const char* file, ClientFtpSession& clientFtpSession)
{
    if (!clientFtpSession.isLoggedIn) 
    {
        handleNotLoggedIn(clientFtpSession);
        return;
    }
    if (clientFtpSession.dataSocket == -1) 
    {
        sendToClient(clientFtpSession.controlSocket, DATA_LOCAL_ERROR_RESPONSE, strlen(DATA_LOCAL_ERROR_RESPONSE));
        return;
    }
    if (!isValidPath(file)) 
    {
        sendToClient(clientFtpSession.controlSocket, INVALID_PATH_RESPONSE, strlen(INVALID_PATH_RESPONSE));
        return;
    }

    int result = sendFile(file, clientFtpSession.dataSocket);

    if (result >= 0) 
    {
        sendToClient(clientFtpSession.controlSocket, RETR_CONNECTION_CLOSE_RESPONSE, strlen(RETR_CONNECTION_CLOSE_RESPONSE));
    } 
    else 
    {
        sendToClient(clientFtpSession.controlSocket, RETR_UNAVAILABLE_ERROR_RESPONSE, strlen(RETR_UNAVAILABLE_ERROR_RESPONSE));
    }
    closeSocket(clientFtpSession.dataSocket);
}