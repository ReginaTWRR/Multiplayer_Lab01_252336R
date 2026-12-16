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
#include "ConsoleController.h"

#define DEFAULT_BUFLEN 1024
#define DEFAULT_PORT   7890

// TODO: Every client should own its own PacketManager. Don't make it from main
// because every client would then be using the same PacketManager. This might
// corrupt RawPackets, ProcessedPackets, and CurrentPackets.

class Client final
{
public:
	Client() = default;
	~Client() = default;

	bool Init(PacketManager* PktManager, ConsoleController* ConController);
	void Run();
	void Exit() const;

private:
	static DWORD WINAPI RecvThread(void* arg);
	void DoRecv();

	// Helper functions
	bool InterpretPacket(const Packet& Pkt);

	void PrintPrompt() const;

	WSADATA     WsaData{};							/// Variable to initialize Winsock
	sockaddr_in ServerAddress{};					/// Socket address to connect to server
	SOCKET		ConnectSocket = INVALID_SOCKET;		/// Socket to connect to server
	HANDLE		hThread{ nullptr };
	DWORD		dwThreadId{};

	bool IsAnsweringQuery{ false };

	bool ShouldRun{ true };
	bool IsDebugging{ false };

	PacketManager* PktManager{ nullptr };
	ConsoleController* ConController{ nullptr };
};
