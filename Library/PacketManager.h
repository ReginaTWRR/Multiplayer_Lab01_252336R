// A class packet management, to ensure that message packets reach, assemble,
// parse, and are processed correctly.
#pragma once

#include <string>
using std::string;

constexpr const char* CmdPacketId = "CMD";
constexpr const char* MsgPacketId = "MSG";

class PacketManager
{
public:
	PacketManager() = default;
	~PacketManager() = default;

	int AddData(char Buffer[], const char DataName[], const int Value);
	int AddData(char Buffer[], const char DataName[], const char Value[]);

	int ParseData(const char Packet[], const char DataName[]);
	int ParseData(
		const char Packet[], const char DataName[],
		char ReturnData[], int& ReturnSize
	);

	int EncodeData(
		char Packet[],
		const int MaxBufferSize,
		const char PacketId[], const char PacketData[], const int PacketDataLength
	);
	int DecodeData(
		const char Packet[],
		char PacketId[], int& PacketIdLength,
		char PacketData[], int& PacketDataLength
	);

	void TestInput();

private:
	int GetData(const char Packet[], const char DataName[], string& DataString);

	bool IsDebugging{ false };
};
