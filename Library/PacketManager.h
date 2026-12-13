// A class packet management, to ensure that message packets reach, assemble,
// parse, and are processed correctly.
#pragma once

#include "PacketData.h"

#include <string>
#include <vector>

using std::string;
using std::vector;

constexpr const char* INF_PACKET_ID = "INF";
constexpr const char* CMD_PACKET_ID = "CMD";
constexpr const char* MSG_PACKET_ID = "MSG";

constexpr const char* TXT_DATA_NAME = "TXT";

struct Packet
{
	string PacketBuffer{};	// The original form that the packet was received in
	string PacketId{};
	string RawBuffer{};		// The raw data entered from the other side, after processing the packet

	vector<PacketData> Datas;
};

class PacketManager
{
public:
	PacketManager() = default;
	~PacketManager() = default;

	int SendPacket(
		SOCKET TargetSocket, const char* PacketId, vector<PacketData>& Datas
	);
	int RecvPackets(SOCKET RecvSocket);

	bool UsePacket(Packet& Pkt);

	int AddData(char Buffer[], const char DataName[], const int Value);
	int AddData(char Buffer[], const char DataName[], const char Value[]);
	int AddData(char Buffer[], const vector<PacketData>& Datas);

	int ParseData(const char Packet[], const char DataName[]);
	int ParseData(
		const char Packet[], const char DataName[],
		char ReturnData[], int& ReturnSize, DataType& ReturnDataType
	);
	int ParseData(char Buffer[], vector<PacketData>& Datas);

	int EncodeData(
		char Packet[],
		const int MaxBufferSize,
		const char PacketId[], const char PacketData[], const int PacketDataLength
	) const;

	int DecodeData(
		const char Packet[],
		char PacketId[], int& PacketIdLength,
		char PacketData[], int& PacketDataLength
	) const;
	int DecodeData(
		const string& Packet,
		string& PacketId, int& PacketIdLength,
		char PacketData[], int& PacketDataLength
	) const;

	bool FindValueByName(
		const vector<PacketData>& Datas, const string& Name, string& Value
	);

	void TestInput();

private:
	int ProcessPackets();

	int GetData(
		const char Packet[],
		const char DataName[], string& DataString, DataType& DataType
	);
	int GetData(const char Packet[], string& DataString, DataType& DataType);

	char RecvBuffer[BUFSIZ]{};		// For receiving a buffer over the stream

	vector<Packet> RawPackets{};	// Container for holding all complete packets received, unprocessed
	vector<Packet> ProcessedPackets{};	// Container for holding all processed packets

	Packet* CurrentPacket{};		// For receiving a complete packet
};
