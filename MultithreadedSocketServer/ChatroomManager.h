#pragma once

#include "Chatroom.h"
#include "ClientContext.h"
#include "MessageSender.h"

#include <vector>
using std::vector;

constexpr int MAX_CHATROOM_COUNT = 10;
constexpr int JOIN_CODE_DIGIT_COUNT = 2;

class ChatroomManager final
{
public:
	ChatroomManager() = default;
	~ChatroomManager() = default;

	bool Init(MessageSender* MsgSender);
	bool AskNewChatroomName(ClientContext* Ctx);

private:
	bool CreateNew(const string& Name);

	vector<Chatroom> Chatrooms{};
	string CurrentJoinCode{ "01" };

	MessageSender* MsgSender{ nullptr };
};
