#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <WinSock2.h>

// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#include <string>
using std::string;

constexpr size_t MAX_PACKET_ID_SIZE = 7;	// 6 chars + null terminator

enum class DataType
{
	String,
	Number
};

struct PacketData
{
	string Name{};
	string Value{};
	DataType Type{};
};
