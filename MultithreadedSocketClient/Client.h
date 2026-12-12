// A class to manage the client.
#pragma once

#define _WINSOCK_DEPRECATED_NO_WARNINGS

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <WinSock2.h>
#include <stdio.h>

/// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include "PacketManager.h"
#include "ConsolePrinter.h"

#define DEFAULT_BUFLEN 1024
#define DEFAULT_PORT   7890

class Client final
{
public:
	Client() = default;
	~Client() = default;

	bool Init(PacketManager* PktManager, ConsolePrinter* ConPrinter);
	void Run();
	void Exit();

private:
	static DWORD WINAPI RecvThread(void* arg);
	void DoRecv();

	int SendPacket(char MessageBuffer[]);

	// Helper functions
	void PrintPrompt() const;

	WSADATA     WsaData{};							/// Variable to initialize Winsock
	sockaddr_in ServerAddress{};					/// Socket address to connect to server
	SOCKET		ConnectSocket = INVALID_SOCKET;		/// Socket to connect to server
	HANDLE      hThread{};
	DWORD       dwThreadID{};
	char        MessageBuffer[DEFAULT_BUFLEN]{};	/// Buffer to recv from socket
	int         BufferLen{};						/// Length of the message buffer

	bool IsDebugging{ false };

	PacketManager* PktManager{ nullptr };
	ConsolePrinter* ConPrinter{ nullptr };
};
