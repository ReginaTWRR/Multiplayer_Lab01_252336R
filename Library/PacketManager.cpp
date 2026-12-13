#include "PacketManager.h"

/// <summary>
/// Function to send a packet to a target socket.
/// </summary>
/// <param name="TargetSocket">(in)</param>
/// <param name="PacketId">(in)</param>
/// <param name="Datas">(in)</param>
/// <returns>The total length of the packet. If any error, return -1.</returns>
int PacketManager::SendPacket(
	SOCKET TargetSocket, const char* PacketId, vector<PacketData>& Datas
)
{
	int Result{};

	if (TargetSocket == INVALID_SOCKET || !PacketId || Datas.empty()) return -1;

	// Add data to the packet
	char DataBuffer[BUFSIZ]{};	// To be used for adding data
	memset(DataBuffer, '\0', BUFSIZ);

	Result = AddData(DataBuffer, Datas);
	if (Result == -1) return -1;

	// Encode the packet
	char PacketBuffer[BUFSIZ]{};
	memset(PacketBuffer, '\0', BUFSIZ);

	Result = EncodeData(
		PacketBuffer, BUFSIZ, PacketId, DataBuffer, (int)strlen(DataBuffer)
	);
	if (Result == -1) return -1;

	// Send the packet over to the target socket
	int PacketBufferLength = (int)strlen(PacketBuffer);

	Result = send(TargetSocket, PacketBuffer, PacketBufferLength, 0);
	if (Result == SOCKET_ERROR) return -1;

	return PacketBufferLength;
}

/// <summary>
/// Function to recv packets sent over from other sockets.
/// </summary>
/// <param name="RecvSocket">(in)</param>
/// <returns>The total length of what was received. If any error, return -1.</returns>
int PacketManager::RecvPackets(SOCKET RecvSocket)
{
	int RecvResult{}, PcktResult{};

	if (RecvSocket == INVALID_SOCKET) return -1;

	memset(RecvBuffer, '\0', BUFSIZ);

	// Recv incoming data continuously (This function should be called in a loop)
	RecvResult = recv(RecvSocket, RecvBuffer, BUFSIZ - 1, 0);
	if (RecvResult <= 0) return RecvResult;

	RecvBuffer[RecvResult] = '\0';	// Null-terminate to indicate end

	// Look for '<' and '>', indicating the start and end of packets
	const char* Pos = RecvBuffer;

	while (*Pos != '\0')
	{
		// Check if we should start a new packet
		if (*Pos == '<')
		{
			if (!CurrentPacket)
			{
				// Create a new packet internally and store a reference to it
				CurrentPacket = new Packet{};
			}
		}
		// Check if we should end a packet
		else if (*Pos == '>')
		{
			if (CurrentPacket)
			{
				// Push the '>' back into the CurrentPacket
				CurrentPacket->PacketBuffer.push_back(*Pos);

				// Copy the CurrentPacket into the RawPackets vector
				RawPackets.push_back(*CurrentPacket);

				// Delete CurrentPacket
				delete CurrentPacket;	CurrentPacket = nullptr;
			}
		}

		// Push the current character back into the CurrentPacket
		if (CurrentPacket)
		{
			CurrentPacket->PacketBuffer.push_back(*Pos);
		}

		++Pos;
	}

	// Process the complete packets that we have received
	ProcessPackets();

	return RecvResult;
}

/// <summary>
/// Function to read and erase a processed packet.
/// </summary>
/// <param name="Pkt">(out)</param>
/// <returns> True if success. If any error, return false.</returns>
bool PacketManager::UsePacket(Packet& Pkt)
{
	if (ProcessedPackets.empty()) return false;

	// Get the first item in the ProcessedPackets vector
	Pkt = ProcessedPackets[0];

	// Remove it from the vector
	ProcessedPackets.erase(ProcessedPackets.begin());

	return true;
}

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
	string FormatString = BufferLength ? " %s=%d" : "%s=%d";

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

/// <summary>
/// Append the DataName and Value into the Buffer.
/// e.g. Buffer output: "ATT=65 DEF=50 DEX=60 HP=92 MSG="Your Status"
/// </summary>
/// <param name="Buffer">(out): The return buffer after adding the data and value.</param>
/// <param name="DataName">(in): The name of the data which we want to add in.</param>
/// <param name="Value">(in): The data value which we want to add in.</param>
/// <returns>The total length of the packet inside the Buffer.
/// If any error, the function will return -1.</returns>
int PacketManager::AddData(char Buffer[], const char DataName[], const char Value[])
{
	size_t BufferLength = strlen(Buffer);
	if (BufferLength >= BUFSIZ) return -1;

	size_t RemainingBuffer = BUFSIZ - BufferLength;
	string FormatString = BufferLength ? " %s=\"%s\"" : "%s=\"%s\"";

	int Written = snprintf(
		&Buffer[BufferLength],
		RemainingBuffer,
		FormatString.c_str(),
		DataName, Value
	);

	if (Written < 0 || (size_t)Written >= BUFSIZ - BufferLength) return -1;

	return (int)strlen(Buffer);
}

/// <summary>
/// Function to add a vector of data into the specified buffer.
/// </summary>
/// <param name="Buffer">(out): The return buffer after adding the data and value.</param>
/// <param name="Datas">(in): The vector of PacketData that we want to add.</param>
/// <returns>The length of the buffer after data has been added.
/// If any error, the function will return -1.</returns>
int PacketManager::AddData(char Buffer[], const vector<PacketData>& Datas)
{
	int Result{};

	if (Datas.empty()) return -1;

	// Loop through the vector and add the data into the buffer according to the
	// data type specified.
	for (const PacketData& Data : Datas)
	{
		if (Data.Type == DataType::String)
		{
			Result = AddData(Buffer, Data.Name.c_str(), Data.Value.c_str());
		}
		else if (Data.Type == DataType::Number)
		{
			Result = AddData(Buffer, Data.Name.c_str(), atoi(Data.Value.c_str()));
		}

		if (Result == -1) return -1;
	}

	return (int)strlen(Buffer);
}

int PacketManager::ParseData(const char Packet[], const char DataName[])
{
	string DataString{};
	DataType DataType{};

	return GetData(Packet, DataName, DataString, DataType);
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
	const char Packet[], const char DataName[],
	char ReturnData[], int& ReturnSize, DataType& ReturnDataType
)
{
	string DataString{};
	GetData(Packet, DataName, DataString, ReturnDataType);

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
/// Function to parse the data buffer returned after decoding and return a vector of PacketData.
/// </summary>
/// <param name="Buffer">(in): The data buffer returned after decoding.</param>
/// <param name="Datas">(out): The vector of PacketData to return accordingly.</param>
/// <returns>The total length of the buffer. If any error, return -1.</returns>
int PacketManager::ParseData(char Buffer[], vector<PacketData>& Datas)
{
	if (Buffer[0] == '\0') return -1;
	if (Buffer[0] == '<' || Buffer[0] == ' ') return -1;

	Datas.clear();

	const char* Pos = Buffer;

	string DataName{}, DataString{};
	DataType DataType{};

	// Check that we have not reached the end of the data
	while (*Pos != '\0')
	{
		DataName.clear();
		DataString.clear();

		// Copy up to the equal sign
		while (*Pos != '=' && *Pos != '\0')
		{
			DataName.push_back(*Pos++);
		}

		if (*Pos != '=') return -1;	// Invalid, no equal sign

		// Skip the equal sign
		++Pos;

		// Get the data value
		GetData(Pos, DataString, DataType);

		// Push our values into the Datas vector
		Datas.push_back(PacketData{ DataName, DataString, DataType });
	}

	return (int)strlen(Buffer);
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
) const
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
) const
{
	PacketIdLength = PacketDataLength = 0;

	int PacketLength = (int)strlen(Packet);

	if (
		PacketLength < 8 || Packet[0] != '<' ||
		Packet[PacketLength - 1] != '>'	// Last character is a \n
	) return -1;	// "<X 000>" is the smallest

	// 1. Packet ID: From after '>' up to the first space.
	int Pos = 1;

	while (Pos < PacketLength && Packet[Pos] != ' ')
	{
		++Pos;
	}

	// Verify that the Packet ID is valid
	int IdLength = Pos - 1;
	if (
		IdLength <= 0 || IdLength > (int)MAX_PACKET_ID_SIZE ||
		Pos + 5 > PacketLength
	) return -1;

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

	return DataLength;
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
	const string& Packet,
	string& PacketId, int& PacketIdLength,
	char PacketData[], int& PacketDataLength
) const
{
	int PacketLength = int(Packet.size());	// Note: size() excludes '\0'

	if (
		PacketLength < 7 || Packet[0] != '<' ||
		Packet[PacketLength - 1] != '>'
	) return -1;	// "<X 000>" is the smallest (7 characters excluding '\0')

	// 1. Packet ID: From after '<' up to the first space.
	int Pos = 1;

	while (Pos < PacketLength && Packet[Pos] != ' ')
	{
		++Pos;
	}

	// Verify that the Packet ID is valid
	int IdLength = Pos - 1;

	if (
		IdLength <= 0 || IdLength > (int)MAX_PACKET_ID_SIZE
		|| Pos + 5 > PacketLength
	) return -1;

	// 2. Size: The 3 characters after the ID, followed by a space. It is the size
	// that the packet claims to have.
	if (Packet[Pos + 4] != ' ') return -1;	// Check that it is 3 digits

	int Size = atoi(&Packet[Pos + 1]);	// atoi stops at the space

	Pos += 5;

	// 3. Data: Everything between the size and the end trailer must be exactly Size characters.
	int DataLength = (PacketLength - 1) - Pos;
	if (DataLength != Size || DataLength >= BUFSIZ) return -1;	// Verify the data length

	// Set all the data before returning
	PacketId = string(&Packet[1], IdLength);

	memcpy(PacketData, &Packet[Pos], DataLength);
	PacketData[DataLength] = '\0';

	PacketIdLength = IdLength;
	PacketDataLength = DataLength;

	return DataLength;
}

/// <summary>
/// Function to find a certain data value by its name.
/// </summary>
/// <param name="Datas">(in)</param>
/// <param name="Name">(in)</param>
/// <param name="Value">(out)</param>
/// <returns></returns>
bool PacketManager::FindValueByName(
	const vector<PacketData>& Datas, const string& Name, string& Value
)
{
	for (const PacketData& Data : Datas)
	{
		if (Data.Name == Name)
		{
			Value = Data.Value;
			return true;
		}
	}

	return false;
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
	int MessageSize{ BUFSIZ };	// In: Buffer size, out: string length
	DataType MessageType{};

	PCData.Attack = ParseData(PacketBuffer, "ATT");
	PCData.Defence = ParseData(PacketBuffer, "DEF");
	PCData.Dexterity = ParseData(PacketBuffer, "DEX");
	PCData.Hp = ParseData(PacketBuffer, "HP");

	ParseData(PacketBuffer, "MSG", MessageString, MessageSize, MessageType);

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

/// <summary>
/// Function to process complete packets received from the stream.
/// </summary>
/// <returns>The number of packets processed. If any error, return -1.</returns>
int PacketManager::ProcessPackets()
{
	char DataBuffer[BUFSIZ]{};	// For parsing data

	// Loop through the Packets vector that we have received, the goal is to fill in
	// their remaining data i.e. PacketId, RawBuffer, and Datas
	for (Packet& RawPacket : RawPackets)
	{
		int Result{};

		int PacketIdLength{}, PacketDataLength{};
		memset(DataBuffer, '\0', BUFSIZ);

		// Decode the packet
		Result = DecodeData(
			RawPacket.PacketBuffer, RawPacket.PacketId, PacketIdLength, DataBuffer, PacketDataLength
		);
		
		if (Result == -1) continue;

		// Parse data from the packet
		Result = ParseData(DataBuffer, RawPacket.Datas);
		if (Result == -1) continue;

		// Update the RawBuffer with the unformatted text
		Result = FindValueByName(RawPacket.Datas, TXT_DATA_NAME, RawPacket.RawBuffer);
		if (Result == -1) continue;

		// Push the RawPacket back into ProcessedPackets
		ProcessedPackets.push_back(RawPacket);
	}

	// Clear the RawPackets vector after we have processed all the packets inside
	RawPackets.clear();

	// Return the size of ProcessedPackets
	return (int)ProcessedPackets.size();
}

int PacketManager::GetData(
	const char Packet[],
	const char DataName[], string& DataString, DataType& DataType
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

	if (Pos == NULL) return -1;	// DataName is not in the packet

	Pos += NameLen + 1;	// Skip "NAME=", want to access the actual value now

	return GetData(Pos, DataString, DataType);
}

/// <summary>
/// Function to get the data value from a packet.
/// </summary>
/// <param name="Pos">(inout)</param>
/// <param name="DataString">(out)</param>
/// <param name="DataType">(out)</param>
/// <returns>The parsed number, or 0 if the value is a string.</returns>
int PacketManager::GetData(
	const char*& Pos, string& DataString, DataType& DataType
)
{
	// Quoted string: Copy up to the closing quote, spaces included.
	if (*Pos == '"')
	{
		++Pos;	// Skip the first quote

		while (*Pos != '"' && *Pos != '\0')
		{
			DataString.push_back(*Pos++);
		}

		++Pos;	// Skip the last quote

		DataType = DataType::String;
	}
	// Number: Copy up to a space, the trailer, or the end.
	else
	{
		while (*Pos != ' ' && *Pos != '\n' && *Pos != '>' && *Pos != '\0')
		{
			DataString.push_back(*Pos++);
		}

		DataType = DataType::Number;
	}

	return atoi(DataString.c_str());	// Return the value pair that we parsed
}
