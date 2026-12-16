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

	return true;
}

bool ChatroomManager::CreateNew(ClientContext* Ctx)
{
	if (Chatrooms.size() >= MAX_CHATROOM_COUNT) return false;

	// Push the new chatroom back into the Chatrooms vector
	string ChatroomName = Ctx->MessageBuffer;

	Chatrooms.push_back(Chatroom{ ChatroomName, CurrentJoinCode });
	Chatroom* NewChatroom = &Chatrooms.back();

	// Let the client know that they have created a new chatroom
	SOCKET TargetSocket = Ctx->SessionList[Ctx->SessionId].Socket;
	MsgSender->SendAMessage(
		TargetSocket,
		"Successfully created a chatroom. Join code: " + NewChatroom->GetCode(),
		ANSOK_PACKET_ID
	);

	// Join the chatroom
	JoinChatroom(NewChatroom, Ctx);

	// Increment the join code
	int iJoinCode = atoi(CurrentJoinCode.c_str());
	++iJoinCode;

	char chJoinCode[JOIN_CODE_DIGIT_COUNT]{};
	_itoa_s(iJoinCode, chJoinCode, 10);

	CurrentJoinCode = string(chJoinCode);

	return true;
}

bool ChatroomManager::JoinExisting(ClientContext* Ctx)
{
	if (Chatrooms.empty()) return false;

	// Get the chatroom that we are attempting to join
	string JoinCode = Ctx->MessageBuffer;

	Chatroom* Chr = FindChatroomByCode(JoinCode);
	if (!Chr) return false;

	JoinChatroom(Chr, Ctx);

	return true;
}

void ChatroomManager::JoinChatroom(Chatroom* Chr, ClientContext* Ctx)
{
	SessionInfo& Session = Ctx->SessionList[Ctx->SessionId];

	// Join the chatroom
	Chr->Join(Ctx);

	// Add the client's reference to the chatroom
	Session.ActiveChatroom = Chr;

	// Let the client know that they are now in a chatroom
	SOCKET TargetSocket = Session.Socket;
	MsgSender->SendAMessage(
		TargetSocket,
		"Joined the \'" + Chr->GetName() + "\' chatroom.",
		ANSOK_PACKET_ID
	);
}

Chatroom* ChatroomManager::FindChatroomByCode(const string& JoinCode)
{
	if (Chatrooms.empty()) return nullptr;

	for (Chatroom& Chr : Chatrooms)
	{
		if (Chr.GetCode() == JoinCode)
		{
			return &Chr;
		}
	}

	return nullptr;
}
