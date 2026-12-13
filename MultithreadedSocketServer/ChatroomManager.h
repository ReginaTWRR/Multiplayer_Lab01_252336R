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

	bool CreateNew(ClientContext* Ctx);
	bool JoinExisting(ClientContext* Ctx);

private:
	// Helper functions
	void JoinChatroom(Chatroom* Chr, ClientContext* Ctx);
	Chatroom* FindChatroomByCode(const string& JoinCode);

	vector<Chatroom> Chatrooms{};
	string CurrentJoinCode{ "01" };

	MessageSender* MsgSender{ nullptr };
};
