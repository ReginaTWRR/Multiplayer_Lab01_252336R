#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <WinSock2.h>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include <vector>
using std::vector;

constexpr size_t MAX_PACKET_ID_SIZE = 7;	// 6 chars + null terminator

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

	PacketData(const char* Name, const char* Value, DataType Type)
		: Name{ Name }, Value{ Value }, Type{ Type }
	{
	}
};
