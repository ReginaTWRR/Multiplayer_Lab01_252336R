// TCPClient: A class to store and organise data and functions related to the client.
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef _WINSOCK_DEPRECATED_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#endif

#include <winsock2.h>
#include <stdio.h>

/// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN 1024
#define DEFAULT_PORT   9876

class TCPClient
{
public:
    TCPClient();
    ~TCPClient() = default;

    bool Init();
    void Run();
    void Exit();

private:
    WSADATA     wsaData{};                          // Variable to initialize Winsock
    SOCKET      ConnectSocket = INVALID_SOCKET;     // Socket to connect to server
    sockaddr_in ServerAddress{};                    // Socket address to connect to server
    char        MessageBuffer[DEFAULT_BUFLEN];      // Buffer to recv from socket
    int         BufferLen{};                        // Length of the message buffer
    int         Result{};                           // Return value for function result
    int         i{};

    bool isDebugging = false;
};
