// MultiplexingServer: A class to store and organise data and functions
// related to the server.
#pragma once

#include <string.h>

/// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#define BUFFSIZE 1024
#define PORT_NUMBER 7890

#include "Singleton.h"
#include "MessageBroadcaster.h"

class MultiplexingServer final : public Singleton<MultiplexingServer>
{
	friend class Singleton<MultiplexingServer>;
public:
	bool Init(int Port);
    void Run();
    void Exit();

    SOCKET FindSocketWithSessionID(char SessionID[]);

private:
	MultiplexingServer() = default;
	~MultiplexingServer() = default;

    void CloseConnection(SOCKET TargetSocket, const char* CloseMessage);

    int             Port = PORT_NUMBER;
    WSADATA         WsaData{};
    SOCKET          ServerSocket = INVALID_SOCKET;
    SOCKADDR_IN     ServerAddr{};

    unsigned int    Index{};
    int             ClientLen = sizeof(SOCKADDR_IN);
    SOCKET          ClientSocket = INVALID_SOCKET;
    SOCKADDR_IN     ClientAddr{};

    fd_set          ReadFds{}, TempFds{};
    TIMEVAL         Timeout{};  // struct timeval timeout

    char            Message[BUFFSIZE]{};
    int             Result{};   // Return value for function result

    MessageBroadcaster* msgBroadcaster{};
};
