#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <WinSock2.h>
#include <stdio.h>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN    8192
#define BUFFSIZE 1024
#define MAX_SESSION_LIMIT 100

struct SessionInfo {
    SOCKET           Socket;               /// Socket Handle
    char             IPAddress[16];        /// IP Address, ‘xxx.xxx.xxx.xxx’
    char             MessageBuffer[DEFAULT_BUFLEN];  /// Message buffer
    int              MessageSize;          /// Message size in the buffer
    HANDLE           hThread;
    DWORD            dwThreadID;            // unsigned long
    CRITICAL_SECTION cs_SessionList;
    // more information, what you need for your server.
} g_SessionList[MAX_SESSION_LIMIT];

class MessageSender
{
public:
	MessageSender() = default;
	~MessageSender() = default;

	void SendInitiation(
        SessionInfo g_SessionList[], SOCKET ClientSocket
    );

private:
    void SendWelcomeMessage(SOCKET ClientSocket);
    void SendInfoMessage(
        SessionInfo g_SessionList[], SOCKET ClientSocket
    );
};
