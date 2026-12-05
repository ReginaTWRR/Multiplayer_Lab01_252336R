// A class to manage the sending of messages from the server to clients.
#pragma once

#include <WinSock2.h>
#include <stdio.h>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include "SessionInfo.h"

class MessageSender final
{
public:
	MessageSender() = default;
	~MessageSender() = default;

	int SendInitiationMessages(SessionInfo SessionList[], SOCKET ClientSocket);
    bool SendWhisper(
        SessionInfo SessionList[],
        const char* MessageBuffer, size_t MessageBufferLength,
        int SenderSessionID
    );

private:
    int SendWelcomeMessage(SOCKET ClientSocket);
    int SendInfoNoticeMessages(SessionInfo SessionList[], SOCKET ClientSocket);

    int SendAMessage(
        char Buffer[], const char* Message,
        SOCKET TargetSocket, SOCKET OtherSocket
    );

    int ParseMessage(
        char Buffer[], int BufferLength, int StartIndex, char Delimiter
    );
};
