#include "ChatroomManager.h"

bool ChatroomManager::Init(MessageSender* MsgSender)
{
	if (!MsgSender)
	{
		printf("ChatroomManager: Failed to initialise dependencies.");
		return false;
	}

	this->MsgSender = MsgSender;

	return true;
}

bool ChatroomManager::AskNewChatroomName(ClientContext* Ctx)
{
	SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;
	int Result = MsgSender->SendAMessage(
		SenderSocket, "What would you like to name the chatroom?", QRY_PACKET_ID
	);

	if (Result == -1) return false;

	return true;
}

bool ChatroomManager::CreateNew(const string& Name)
{
	if (Chatrooms.size() >= MAX_CHATROOM_COUNT) return false;

	Chatroom* NewChatroom = new Chatroom{ Name, CurrentJoinCode };
	Chatrooms.push_back(*NewChatroom);

	// Increment the join code
	int iJoinCode = atoi(CurrentJoinCode.c_str());
	++iJoinCode;

	char chJoinCode[JOIN_CODE_DIGIT_COUNT]{};
	_itoa_s(iJoinCode, chJoinCode, 10);

	CurrentJoinCode = string(chJoinCode);

	return true;
}
