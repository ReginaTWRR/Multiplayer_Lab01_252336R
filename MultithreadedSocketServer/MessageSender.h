#pragma once

#include <WinSock2.h>
#include <stdio.h>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN    8192
#define BUFFSIZE 1024
#define MAX_SESSION_LIMIT 100

#include "SessionInfo.h"

class MessageSender
{
public:
	MessageSender() = default;
	~MessageSender() = default;

	void SendInitiationMessages(
        SessionInfo g_SessionList[], SOCKET ClientSocket
    );

private:
    void SendWelcomeMessage(SOCKET ClientSocket);
    void SendInfoMessage(
        SessionInfo g_SessionList[], SOCKET ClientSocket
    );
};
