#include "ChatroomManager.h"

bool ChatroomManager::Init(MessageSender* MsgSender)
{
	// Initialise dependencies
	if (!MsgSender)
	{
		printf("ChatroomManager: Failed to initialise dependencies.");
		return false;
	}

	this->MsgSender = MsgSender;

	// Initialise the chatrooms vector
	Chatrooms.reserve(MAX_CHATROOM_COUNT);

	return true;
}

bool ChatroomManager::CreateNew(ClientContext* Ctx)
{
	if (Chatrooms.size() >= MAX_CHATROOM_COUNT) return false;

	// Push the new chatroom back into the Chatrooms vector
	string ChatroomName = Ctx->MessageBuffer;

	Chatrooms.push_back(Chatroom{ ChatroomName, CurrentJoinCode });
	Chatroom* NewChatroom = &Chatrooms.back();

	// Add the client's reference to the chatroom
	Ctx->SessionList[Ctx->SessionId].ActiveChatroom = NewChatroom;

	// Let the client know that they are now in a chatroom
	SOCKET TargetSocket = Ctx->SessionList[Ctx->SessionId].Socket;
	MsgSender->SendAMessage(
		TargetSocket,
		"Successfully created the \'" + ChatroomName + "\' chatroom.",
		ANSOK_PACKET_ID
	);

	// Increment the join code
	int iJoinCode = atoi(CurrentJoinCode.c_str());
	++iJoinCode;

	char chJoinCode[JOIN_CODE_DIGIT_COUNT]{};
	_itoa_s(iJoinCode, chJoinCode, 10);

	CurrentJoinCode = string(chJoinCode);

	return true;
}
