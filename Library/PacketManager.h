// A class packet management, to ensure that message packets reach, assemble,
// parse, and are processed correctly.
#pragma once

#include "Packet.h"
#include "PacketData.h"

#include <string>
#include <vector>

using std::string;
using std::vector;

constexpr const char* INF_PACKET_ID = "INF";		// Sent by server
constexpr const char* CMD_PACKET_ID = "CMD";		// Sent by client
constexpr const char* MSG_PACKET_ID = "MSG";		// Sent by client
constexpr const char* CLS_PACKET_ID = "CLS";		// Sent by server

constexpr const char* QRY_PACKET_ID = "QRY";		// Sent by server
constexpr const char* QRYANS_PACKET_ID = "QRYANS";	// Sent by client
constexpr const char* ANSOK_PACKET_ID = "ANSOK";	// Sent by server

constexpr const char* TXT_DATA_NAME = "TXT";

class PacketManager final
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
	int GetData(const char*& Pos, string& DataString, DataType& DataType);

	char RecvBuffer[BUFSIZ]{};		// For receiving a buffer over the stream

	vector<Packet> RawPackets{};	// Container for holding all complete packets received, unprocessed
	vector<Packet> ProcessedPackets{};	// Container for holding all processed packets

	Packet* CurrentPacket{};		// For receiving a complete packet
};
