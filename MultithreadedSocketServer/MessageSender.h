// A class to manage the sending of messages from the server to clients.
#pragma once

#include <WinSock2.h>
#include <stdio.h>
#include <string>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include "SessionInfo.h"

using std::string;
using std::to_string;

struct MessageContext
{
    const SessionInfo* SessionList{ nullptr };
    const char* MessageBuffer{ nullptr };
    size_t MessageBufferLength{};
    int SenderSessionID;

    MessageContext(
        const SessionInfo* SessionList,
        const char* MessageBuffer, size_t MessageBufferLength,
        int SenderSessionID
    )
        : SessionList{ SessionList }
        , MessageBuffer{ MessageBuffer }, MessageBufferLength{ MessageBufferLength }
        , SenderSessionID{ SenderSessionID }
    {
    }
};

struct WhisperParts
{
    SOCKET TargetSocket{ INVALID_SOCKET };
    string Message{};
};

class MessageSender final
{
public:
	MessageSender() = default;
	~MessageSender() = default;

	int SendInitiationMessages(SessionInfo SessionList[], SOCKET ClientSocket);

    bool SendBroadcast(MessageContext* Ctx);
    bool SendWhisper(MessageContext* Ctx);

    bool IsSocketConnected(const SessionInfo SessionList[], SOCKET Socket);

private:
    int SendWelcomeMessage(SOCKET ClientSocket);
    int SendInfoNoticeMessages(SessionInfo SessionList[], SOCKET ClientSocket);

    bool ParseWhisperCommand(const string& Buffer, WhisperParts& Parts);

    int SendAMessage(SOCKET TargetSocket, const string& Message);
};
