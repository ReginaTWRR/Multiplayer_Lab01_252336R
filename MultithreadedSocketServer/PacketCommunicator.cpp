#include "PacketCommunicator.h"
#include <string>

bool PacketCommunicator::Init(
	PacketManager* PktManager,
	CommandManager* CmdManager,
	MessageSender* MsgSender
)
{
	// Initialise dependencies
	if (!PktManager || !CmdManager || !MsgSender)
	{
		printf("PacketCommunicator: Failed to initialise dependencies.");
		return false;
	}

	this->PktManager = PktManager;
	this->CmdManager = CmdManager;
	this->MsgSender = MsgSender;

	return true;
}

/// <summary>
/// Function to the recv the packet sent over from the client.
/// </summary>
/// <returns> The total length of the data. If any error, return -1.</returns>
int PacketCommunicator::RecvPacket(ClientContext* Ctx)
{
	int Result{};

	char PacketId[BUFSIZ]{}, PacketData[BUFSIZ]{};
	int PacketIdLength{}, PacketDataLength{};

	memset(PacketId, '\0', BUFSIZ);
	memset(PacketData, '\0', BUFSIZ);

	const char* MessageBuffer = Ctx->MessageBuffer;

	// Check if the text received is a command or a normal message, the PacketId
	// has been demarcated accordingly by the client
	Result = PktManager->DecodeData(
		MessageBuffer, PacketId, PacketIdLength, PacketData, PacketDataLength
	);

	if (Result == -1) return -1;

	// The text is a command
	if (strstr(PacketId, CMD_PACKET_ID))
	{
		// Execute the command
		Command* Cmd = CmdManager->CheckReceivedCommand(Ctx);

		if (Cmd != nullptr)
		{
			if (!Cmd->Execute(Ctx)) return -1;
		}
	}
	// The text is a message
	else if (strstr(PacketId, MSG_PACKET_ID))
	{
		// Broadcast the message to all client
		if (!MsgSender->SendBroadcast(Ctx))
		{
			printf("Send failed: %d\n", WSAGetLastError());
			return -1;
		}
	}
	// The text is not a packet type that the server recognises
	else
	{
		return -1;
	}

	return PacketDataLength;
}

/// <summary>
/// Function to send a packet to the client.
/// </summary>
/// <returns>The total length of the packet. If any error, return -1.</returns>
int PacketCommunicator::SendPacket(ClientContext* Ctx)
{
	int Result{};

	char DataBuffer[BUFSIZ]{};		// To be used for adding data
	char PacketBuffer[BUFSIZ]{};	// To be used for encoding data into the packet

	memset(DataBuffer, '\0', BUFSIZ);
	memset(PacketBuffer, '\0', BUFSIZ);

	SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;
	const char* MessageBuffer = Ctx->MessageBuffer;

	// Add data to the packet
	Result = PktManager->AddData(DataBuffer, "TXT", MessageBuffer);

	if (Result == -1) return -1;

	const char* PacketId = INF_PACKET_ID;

	// Encode the packet
	Result = PktManager->EncodeData(
		PacketBuffer, BUFSIZ, PacketId, DataBuffer, (int)strlen(DataBuffer)
	);

	if (Result == -1) return -1;

	// Send the packet over to the client
	int PacketBufferLength = (int)strlen(PacketBuffer);
	Result = send(SenderSocket, PacketBuffer, PacketBufferLength, 0);

	if (Result == SOCKET_ERROR) return -1;

	return PacketBufferLength;
}
