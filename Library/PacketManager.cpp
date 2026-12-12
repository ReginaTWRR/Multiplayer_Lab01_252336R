#include "PacketManager.h"

/// <summary>
/// Append the DataName and Value into the Buffer.
/// e.g. Buffer output: "ATT=65 DEF=50 DEX=60 HP=92 MSG="Your Status"
/// </summary>
/// <param name="Buffer">(out): The return buffer after adding the data and value.</param>
/// <param name="DataName">(in): The name of the data which we want to add in.</param>
/// <param name="Value">(in): The data value which we want to add in.</param>
/// <returns>The total length of the packet inside the Buffer.
/// If any error, the function will return -1.</returns>
int PacketManager::AddData(char Buffer[], const char DataName[], const int Value)
{
	size_t BufferLength = strlen(Buffer);
	if (BufferLength >= BUFSIZ) return -1;

	size_t RemainingBuffer = BUFSIZ - BufferLength;
	string FormatString = BufferLength != 0 ? " %s=%d" : "%s=%d";

	// snprintf prints the specified string till the specified length in the
	// specified format. In this case, we are writing the data value pair to the
	// end of the Buffer.
	int Written = snprintf(
		&Buffer[BufferLength],				// Pointer to the buffer
		RemainingBuffer,					// Max. no. of bytes to be written
		FormatString.c_str(),				// Format string, space only between pairs
		DataName, Value
	);

	if (
		Written < 0 ||								// Encoding error occurred
		(size_t)Written >= BUFSIZ - BufferLength	// Didn't fit
		) return -1;

	return (int)strlen(Buffer);	// Return the new strlen
}

int PacketManager::AddData(char Buffer[], const char DataName[], const char Value[])
{
	size_t BufferLength = strlen(Buffer);
	if (BufferLength >= BUFSIZ) return -1;

	size_t RemainingBuffer = BUFSIZ - BufferLength;
	string FormatString = BufferLength != 0 ? " %s=\"%s\"" : "%s=\"%s\"";

	int Written = snprintf(
		&Buffer[BufferLength],
		RemainingBuffer,
		FormatString.c_str(),
		DataName, Value
	);

	if (Written < 0 || (size_t)Written >= BUFSIZ - BufferLength) return -1;

	return (int)strlen(Buffer);
}

int PacketManager::ParseData(const char Packet[], const char DataName[])
{
	string DataString{};
	return GetData(Packet, DataName, DataString);
}

/// <summary>
/// Return the value of the data which we want to pick up from Packet.
/// </summary>
/// <param name="Packet">(in): The original packet buffer.</param>
/// <param name="DataName">(in): The name of the data which we want to find the value.</param>
/// <param name="ReturnData">(out): If we want to find the string value then it will
/// come into this variable.</param>
/// <param name="ReturnSize">(in/out): Pass in the size of the ReturnData buffer, it
/// comes back as the string length of ReturnData.</param>
/// <returns>If the packet doesn't have the data value of DataName, return 0.</returns>
int PacketManager::ParseData(
	const char Packet[], const char DataName[], char ReturnData[], int& ReturnSize
)
{
	string DataString{};
	GetData(Packet, DataName, DataString);

	// Do some validations and formatting
	if (DataString.empty() || (int)DataString.size() >= ReturnSize)	// Not found, or won't fit
	{
		if (ReturnSize > 0)
		{
			ReturnData[0] = '\0';	// Null-terminate the return value to mark it as empty
		}

		ReturnSize = 0;

		return 0;
	}

	strcpy_s(ReturnData, ReturnSize, DataString.c_str());
	ReturnSize = (int)DataString.size();

	return ReturnSize;
}

/// <summary>
/// Encode the final sending packet including the packet header, trailer, and
/// length of the data.
/// </summary>
/// <param name="Packet">(out): The final packet buffer after encoding.</param>
/// <param name="MaxBufferSize">(in): Maximum available size of the Packet buffer (in bytes).</param>
/// <param name="PacketId">(in): The ID code of this packet.</param>
/// <param name="PacketData">(in): The data string of the packet. This is the
/// result buffer from the AddData() function.</param>
/// <param name="PacketDataLength">(in): The string length of PacketData.</param>
/// <returns>The total length of the packet. If any error, return -1.</returns>
int PacketManager::EncodeData(
	char Packet[],
	const int MaxBufferSize,
	const char PacketId[], const char PacketData[], const int PacketDataLength
)
{
	int PacketIdLength = (int)strlen(PacketId);

	if (PacketDataLength < 0 || PacketDataLength > MaxBufferSize) return -1;
	if (PacketIdLength > 6) return -1;	// Must fit in 6 characters

	int Total = PacketIdLength + PacketDataLength + 7;	// < ID _ 000 _ DATA >
	if (Total + 1 > MaxBufferSize) return -1;	// +1 for the '\0'

	sprintf_s(
		Packet, MaxBufferSize, "<%s %03d %.*s>",
		PacketId, PacketDataLength, PacketDataLength, PacketData
	);

	if (IsDebugging)
	{
		printf("Encoded message: %s\n", Packet);
	}

	return Total;	// Total packet length
}

/// <summary>
/// Decode the received packet and pick up PacketID and PacketData from Packet.
/// </summary>
/// <param name="Packet">(in): The original packet which is received from the network.</param>
/// <param name="PacketId">(out): The packet ID code from the packet.</param>
/// <param name="PacketIdLength">(out): The length of the PacketID.</param>
/// <param name="PacketData">(out): The data string part of the packet data.</param>
/// <param name="PacketDataLength">(out): The length of the PacketData.</param>
/// <returns>The total length of the data. If any error, return -1.</returns>
int PacketManager::DecodeData(
	const char Packet[],
	char PacketId[], int& PacketIdLength,
	char PacketData[], int& PacketDataLength
)
{
	PacketIdLength = PacketDataLength = 0;

	int PacketLength = (int)strlen(Packet);
	if (
		PacketLength < 8 || Packet[0] != '<' || Packet[PacketLength - 1] != '>'
		) return -1;	// "<X 000>" is the smallest

	// 1. Packet ID: From after '>' up to the first space.
	int Pos = 1;

	while (Pos < PacketLength && Packet[Pos] != ' ')
	{
		++Pos;
	}

	// Verify that the Packet ID is valid
	int IdLength = Pos - 1;
	if (IdLength <= 0 || IdLength >= BUFSIZ || Pos + 5 > PacketLength) return -1;

	// 2. Size: The 3 characters after the ID, followed by a space.
	if (Packet[Pos + 4] != ' ') return -1;	// Check that it is 3 digits
	int Size = atoi(&Packet[Pos + 1]);	// atoi stops at the space

	Pos += 5;

	// 3. Data: Everything between the size and the trailer must be exactly Size characters.
	int DataLength = (PacketLength - 1) - Pos;
	if (DataLength != Size || DataLength >= BUFSIZ) return -1;	// Verify the length

	// Set all the data before returning
	memcpy(PacketId, &Packet[1], IdLength);
	PacketId[IdLength] = '\0';

	memcpy(PacketData, &Packet[Pos], DataLength);
	PacketData[DataLength] = '\0';

	PacketIdLength = IdLength;
	PacketDataLength = DataLength;

	if (IsDebugging)
	{
		printf(
			"Decoded message: %s Data: %s Length: %d\n",
			PacketId, PacketData, PacketDataLength
		);
	}

	return DataLength;
}

void PacketManager::TestInput()
{
	char PacketBuffer[BUFSIZ];
	memset(PacketBuffer, '\0', BUFSIZ);

	// AddData()
	AddData(PacketBuffer, "ATT", 65);
	AddData(PacketBuffer, "DEF", 50);
	AddData(PacketBuffer, "DEX", 60);
	AddData(PacketBuffer, "HP", 92);
	AddData(PacketBuffer, "MSG", "Your Status");

	printf("Test message: %s\n", PacketBuffer);

	// ParseData()
	struct CharacterData
	{
		int Attack{};
		int Defence{};
		int Dexterity{};
		int Hp{};
	};

	CharacterData PCData{};
	char MessageString[BUFSIZ];
	int MessageSize = BUFSIZ;	// In: Buffer size, out: string length

	PCData.Attack = ParseData(PacketBuffer, "ATT");
	PCData.Defence = ParseData(PacketBuffer, "DEF");
	PCData.Dexterity = ParseData(PacketBuffer, "DEX");
	PCData.Hp = ParseData(PacketBuffer, "HP");

	ParseData(PacketBuffer, "MSG", MessageString, MessageSize);

	printf(
		"Parse ATT: %d, DEF: %d, DEX: %d, HP: %d, MSG: %s\n",
		PCData.Attack, PCData.Defence, PCData.Dexterity, PCData.Hp, MessageString
	);

	// EncodeData()
	char Packet[BUFSIZ];
	int PacketDataLength = (int)strlen(PacketBuffer);
	int PacketLength{};

	PacketLength = EncodeData(
		Packet, BUFSIZ, "STHELS", PacketBuffer, PacketDataLength
	);

	if (PacketLength < 0)
	{
		printf("PacketManager: Failed to encode data.\n");
	}

	// DecodeData()
	char PacketId[BUFSIZ];
	char PacketData[BUFSIZ];
	int PacketIdLength{};

	PacketLength = DecodeData(
		Packet, PacketId, PacketIdLength, PacketData, PacketDataLength
	);

	if (PacketLength < 0)
	{
		printf("PacketManager: Failed to decode data.\n");
	}
}

int PacketManager::GetData(
	const char Packet[], const char DataName[], string& DataString
)
{
	DataString.clear();

	size_t NameLen = strlen(DataName);
	const char* Pos = Packet;

	// Find DataName as a whole name: At the start or after a space, and followed by
	// '='. strstr is a function used to find the first occurrence of one string
	// inside another string. If the substring is found, it returns a pointer to its
	// first occurrence.
	while ((Pos = strstr(Pos, DataName)) != NULL)
	{
		bool IsFirstCharValid = (Pos == Packet) || (Pos[-1] == ' ');
		if (IsFirstCharValid && Pos[NameLen] == '=') break;

		Pos += NameLen;	// Partial match: Keep searching
	}

	if (Pos == NULL) return 0;	// DataName is not in the packet

	Pos += NameLen + 1;	// Skip "NAME=", want to access the actual value now

	// Quoted string: Copy up to the closing quote, spaces included.
	if (*Pos == '"')
	{
		++Pos;	// Skip the first quote

		while (*Pos != '"' && *Pos != '\0')
		{
			DataString.push_back(*Pos++);
		}
	}
	// Number: Copy up to a space, the trailer, or the end.
	else
	{
		while (*Pos != ' ' && *Pos != '\n' && *Pos != '>' && *Pos != '\0')
		{
			DataString.push_back(*Pos++);
		}
	}

	return atoi(DataString.c_str());	// Return the value pair that we found
}
