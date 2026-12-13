// A class to manage the sending of messages from the server to clients.
#pragma once

#include <WinSock2.h>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include "PacketManager.h"
#include "SessionInfo.h"
#include "ClientContext.h"

#include <stdio.h>
#include <string>

using std::string;
using std::to_string;

struct WhisperParts
{
    SOCKET TargetSocket{ INVALID_SOCKET };
    string Message{};
};

class Server;
class MessageSender final
{
public:
    MessageSender() = default;
	~MessageSender() = default;

    bool Init(Server* Svr, PacketManager* PktManager);

	int SendInitiation(SessionInfo SessionList[], SOCKET ClientSocket);

    bool SendBroadcast(ClientContext* Ctx);
    bool SendWhisper(ClientContext* Ctx);
    bool SendUserList(ClientContext* Ctx);
    bool SendClearConsole(ClientContext* Ctx);
    bool SendQuit(ClientContext* Ctx);

    int SendAMessage(
        SOCKET TargetSocket, const string& Message,
        const char* PacketId = INF_PACKET_ID
    );

    int SendABroadcast(const SessionInfo* SessionList, const string& Message);
    int SendABroadcast(ClientContext* Ctx, const string& Message);

private:
    int SendWelcome(SOCKET ClientSocket);
    int SendInfoNotice(SessionInfo SessionList[], SOCKET ClientSocket);

    bool ParseWhisperCommand(const string& Buffer, WhisperParts& Parts);

    Server* Svr{ nullptr };
    PacketManager* PktManager{ nullptr };
};
