// A class to manage the sending of messages from the server to clients.
#pragma once

#include <WinSock2.h>
#include <stdio.h>
#include <string>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include "SessionInfo.h"
#include "ClientContext.h"

using std::string;
using std::to_string;

struct WhisperParts
{
    SOCKET TargetSocket{ INVALID_SOCKET };
    string Message{};
};

class Server;
class PacketCommunicator;
class MessageSender final
{
public:
    MessageSender() = default;
	~MessageSender() = default;

    bool Init(Server* Svr, PacketCommunicator* PktCommunicator);

	int SendInitiation(SessionInfo SessionList[], SOCKET ClientSocket);

    bool SendBroadcast(ClientContext* Ctx);
    bool SendWhisper(ClientContext* Ctx);
    bool SendUserList(ClientContext* Ctx);
    bool SendQuit(ClientContext* Ctx);

    int SendAMessage(SOCKET TargetSocket, const string& Message);
    int SendABroadcast(const SessionInfo* SessionList, const string& Message);

private:
    int SendWelcome(SOCKET ClientSocket);
    int SendInfoNotice(SessionInfo SessionList[], SOCKET ClientSocket);

    bool ParseWhisperCommand(const string& Buffer, WhisperParts& Parts);

    Server* Svr{ nullptr };
    PacketCommunicator* PktCommunicator{ nullptr };
};
