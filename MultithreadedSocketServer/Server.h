// A class to manage the server.
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <WinSock2.h>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include "PacketManager.h"
#include "MessageSender.h"
#include "QueryManager.h"
#include "CommandManager.h"

#define DEFAULT_PORT      7890
#define MAX_SESSION_LIMIT 100

class Server final
{
public:
	Server() = default;
	~Server() = default;

	bool Init(
		PacketManager* PktManager,
		MessageSender* MsgSender,
		QueryManager* QryManager,
		CommandManager* CmdManager
	);
	void Run();
	void Exit() const;

	bool RequestCloseClient(ClientContext* Ctx);

	int IsSocketConnected(SOCKET Socket) const;

	// Getters
	int GetClientCount() const;

private:
	int AddNewSession(SOCKET NewSocket);
	void CloseSession(int SessionID);

	static DWORD WINAPI RecvThread(void* arg);
	void DoRecv(int SessionID);

	// Helper functions
	bool InterpretPacket(const Packet& Pkt, ClientContext* Ctx);

	void ReportBytesBufferReceived(int MessageSize, char MessageBuffer[]);
	void ReportBytesBufferReceived(const string& MessageBuffer) const;

	WSADATA     WsaData{};						/// Declare some variables
	sockaddr_in ServerAddress{};				/// Socket address to be passed to bind
	sockaddr_in ClientAddress{};				/// Address of connected socket
	SOCKET      ListenSocket = INVALID_SOCKET;  /// Listening socket to be created
	SOCKET      ClientSocket = INVALID_SOCKET;  /// Client socket to be created
	int         ClientAddressLen{};				/// Length for sockaddr_in.

	fd_set		ReadFds{};
	TIMEVAL		Timeout{};						/// Struct timeval timeout

	SessionInfo SessionList[MAX_SESSION_LIMIT]{};

	int ClientCount{ 0 };	// Track the number of clients currently connected

	PacketManager* PktManager{ nullptr };
	MessageSender* MsgSender{ nullptr };
	QueryManager* QryManager{ nullptr };
	CommandManager* CmdManager{ nullptr };
};

// Need to have this struct to pass information into the RecvThread() function
// as one parameter.
struct ThreadContext
{
	Server* Srv{ nullptr };
	int SessionId{};
};
