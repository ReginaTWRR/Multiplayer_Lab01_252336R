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

int PacketManager::DataParser(const char Packet[], const char DataName[])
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
int PacketManager::DataParser(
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
