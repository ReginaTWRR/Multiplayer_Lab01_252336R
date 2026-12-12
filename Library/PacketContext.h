#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <WinSock2.h>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include <vector>
using std::vector;

enum class DataType
{
	String,
	Number
};

struct PacketData
{
	const char* Name{ nullptr };
	const char* Value{ nullptr };
	DataType Type{};
};

struct PacketContext
{
	SOCKET SendSocket{ INVALID_SOCKET };
	SOCKET RecvSocket{ INVALID_SOCKET };

	char* RawBuffer{ nullptr };
	char* PacketBuffer{ nullptr };

	char* PacketId{ nullptr };

	const vector<PacketData>* Datas{ nullptr };

	PacketContext(
		SOCKET SendSocket, SOCKET RecvSocket,
		char* RawBuffer, char* PacketBuffer,
		char* PacketId, const vector<PacketData>* Datas
	)
		: SendSocket{ SendSocket }, RecvSocket{ RecvSocket }
		, RawBuffer{ RawBuffer }, PacketBuffer{ PacketBuffer }
		, PacketId{ PacketId }, Datas{ Datas }
	{
	}
};
