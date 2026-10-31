// TCPServer: A class to store and organise data and functions related to the server.
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
# define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <stdio.h>

/// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_PORT   9876

#include "Singleton.h"
#include "ConnectionManager.h"

class TCPServer final : public Singleton<TCPServer>
{
    friend class Singleton<TCPServer>;
public:
    bool Init();
    void Run();
    void Exit();

private:
    TCPServer() = default;
    ~TCPServer() = default;

    bool StartServer();

    WSADATA     wsaData{};                          // Variable to initialize Winsock
    SOCKET      ServerSocket = INVALID_SOCKET;      // Server socket for accept client
    sockaddr_in ServerAddress{};                    // Server address
    int         Result = 0;		                    // Return value for function result

    ConnectionManager* connectionMan{};
};
