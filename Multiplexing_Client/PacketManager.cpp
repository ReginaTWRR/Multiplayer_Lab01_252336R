#include "PacketManager.h"

/// <summary>
/// Return the number value from Packet which has DataName
/// </summary>
/// <param name="Buffer">(out): The return buffer after adding the data and value.</param>
/// <param name="DataName">(in): The name of the data which you want to add in.</param>
/// <param name="Value">(in): The data value which you want to add in.</param>
/// <returns>
/// The total length of the packet inside the Buffer.
/// If any error, the function will return -1.
/// </returns>
int PacketManager::AddData(char Buffer[], const char DataName[], const int Value)
{
	// Check that the buffer length is within BUFFSIZE
	// Not unsigned: size_t is optimised for string lengths
	size_t BufferLength = strlen(Buffer);
	if (BufferLength >= BUFFSIZE) return -1;

	// Written = Number of characters that we have written on the buffer
	int Written = snprintf(
		&Buffer[BufferLength],				// Buffer
		BUFFSIZE - BufferLength,			// Number of bytes to write to buffer
		BufferLength ? " %s=%d" : "%s=%d"	// Format string to print
	);

	// Check that Written is valid
	if (Written < 0 || (size_t)Written >= BUFFSIZE - BufferLength) return -1;

	return (int)BufferLength;
}

/// <summary>
/// Pick up the string value which has the data name as DataName and
/// copy it into ReturnData from Packet
/// </summary>
/// <param name="Buffer">(out): The return buffer after adding the data and value.</param>
/// <param name="DataName">(in): The name of the data which you want to add in.</param>
/// <param name="Value">(in): The data value which you want to add in.</param>
/// <returns>
/// The total length of the packet inside the Buffer.
/// If any error, the function will return -1.
/// </returns>
int PacketManager::AddData(char Buffer[], const char DataName[], const char Value[])
{
	size_t BufferLength = strlen(Buffer);
	if (BufferLength >= BUFFSIZE) return -1;

	int Written = snprintf(
		&Buffer[BufferLength],
		BUFFSIZE - BufferLength,
		BufferLength ? " %s=%s" : "%s=%s"
	);

	if (Written < 0 || (size_t)Written >= BUFFSIZE - BufferLength) return -1;

	return (int)BufferLength;
}

/// <summary>
/// Return the number value from Packet which has DataName
/// </summary>
/// <param name="Packet">(in): The original packet buffer.</param>
/// <param name="DataName">(in): The name of the data which we want to find the value.</param>
/// <returns>
/// If the Packet doesn't have the data value of DataName, return 0.
/// Else, return the number value from Packet which has DataName.
/// </returns>
int PacketManager::ParserData(const char Packet[], const char DataName[])
{
	char Value[2]{};

	int PacketLength = (int)strlen(Packet);

	for (int i = 0; i < PacketLength - 2; ++i)
	{

	}

	return 0;
}

/// <summary>
/// Pick up the string value which has the data name as DataName and
/// copy it into ReturnData from Packet.
/// </summary>
/// <param name="Packet"></param>
/// <param name="DataName"></param>
/// <param name="ReturnData">(out): If we want to find the string value then it will come to this variable.</param>
/// <param name="ReturnSize">(in/out): Pass in the size of the ReturnData buffer; it comes back as the string length of ReturnData</param>
/// <returns>If the Packet doesn't have the data value of DataName, return 0.</returns>
int PacketManager::ParserData(
	const char Packet[], const char DataName[],
	char ReturnData[], int& ReturnSize
)
{
	return 0;
}

void PacketManager::TestInput()
{
	char PacketBuffer[BUFFSIZE];

	// If you want to make the packet data such as,
	// ATT=65 DEF=50 DEX=60 HP=92 MSG="Your Status"

	memset(PacketBuffer, '\0', BUFFSIZE);
	AddData(PacketBuffer, "ATT", 65);
	AddData(PacketBuffer, "DEF", 50);
	AddData(PacketBuffer, "DEX", 60);
	AddData(PacketBuffer, "HP", 92);
	AddData(PacketBuffer, "MSG", "Your Status");

	// If the packet is
	// Packet = <CHRSTA 044 ATT=65 DEF=50 DEX=60 HP=92 MSG="Your Status">
	// <: The start marker (Packet header)
	// CHRSTA: Character status (Packet ID / Name)
	// 044: String length of the data part (Size of data)
	// ATT: Labels each value (Data name)
	// 65: The data itself written as text (Value)
	// >: The end marker (Packet trailer)

	CharacterData PCData{};
	char MessageString[BUFFSIZE];

	PCData.Attack = ParserData(PacketBuffer, "ATT");
	PCData.Defence = ParserData(PacketBuffer, "DEF");
	PCData.Dexterity = ParserData(PacketBuffer, "DEX");
	PCData.HP = ParserData(PacketBuffer, "HP");
	int MessageSize = BUFFSIZE; // in: buffer size, out: string length
	ParserData(PacketBuffer, "MSG", MessageString, MessageSize);
}
