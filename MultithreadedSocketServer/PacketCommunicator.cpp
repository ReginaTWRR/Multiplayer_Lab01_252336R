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
	if (strstr(PacketId, CmdPacketId))
	{
		// Execute the command
		Command* Cmd = CmdManager->CheckReceivedCommand(Ctx);

		if (Cmd != nullptr)
		{
			if (!Cmd->Execute(Ctx)) return -1;
		}
	}
	// The text is a message
	else if (strstr(PacketId, MsgPacketId))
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
