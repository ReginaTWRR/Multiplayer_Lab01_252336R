// TCPServer: A class to organise and store data and functions related to the server.
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
# define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <stdio.h>

/// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN 1024
#define DEFAULT_PORT   9876

#include "Singleton.h"
#include "MessageSender.h"
#include "CommandManager.h"

const std::string welcomeMsg = "Welcome to the TCP Server. Type help to see a list of commands.";

class TCPServer final : public Singleton<TCPServer>
{
    friend class Singleton<TCPServer>;
public:
    bool Init();
    void Run();
    void Exit();

    WSADATA     wsaData{};                          // Variable to initialize Winsock
    SOCKET      ServerSocket = INVALID_SOCKET;      // Server socket for accept client
    SOCKET      ConnectedSocket = INVALID_SOCKET;   // Connected socket from client
    sockaddr_in ServerAddress{};                    // Server address
    sockaddr_in ClientAddress{};                    // Client address
    char        MessageBuffer[DEFAULT_BUFLEN];      // Message buffer to recv from socket
    int         ClientAddressLen{};                 // Length for client sockaddr_in.
    int         Result = 0;		                    // Return value for function result

private:
    TCPServer() = default;
    ~TCPServer() = default;

    bool StartServer();

    MessageSender* msgSender{};
    CommandManager* commandMan{};
};
