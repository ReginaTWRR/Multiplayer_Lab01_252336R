// A class to manage the sending and receiving of packets.
#pragma once

#include "PacketManager.h"
#include "CommandManager.h"
#include "MessageSender.h"

class PacketCommunicator
{
public:
	PacketCommunicator() = default;
	~PacketCommunicator() = default;

	bool Init(
		PacketManager* PktManager,
		CommandManager* CmdManager,
		MessageSender* MsgSender
	);

	int RecvPacket(ClientContext* Ctx);
	int SendPacket(ClientContext* Ctx);

private:
	PacketManager* PktManager{ nullptr };
	CommandManager* CmdManager{ nullptr };
	MessageSender* MsgSender{ nullptr };
};
