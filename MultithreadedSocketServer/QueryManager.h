// A class to manage server queries.
#pragma once

#include "ChatroomManager.h"
#include "ClientContext.h"
#include "MessageSender.h"
#include "Query.h"

#include <vector>
using std::vector;

class QueryManager final
{
public:
	QueryManager() = default;
	~QueryManager() = default;

	bool Init(ChatroomManager* ChrManager, MessageSender* MsgSender);

	bool SendQuery(QueryType Type, SOCKET TargetSocket);
	bool ReceiveResponse(ClientContext* Ctx);

	bool ResendQuery(SOCKET TargetSocket);

	void QuitQuery();

private:
	void DefineQueries();

	// Helper functions
	Query* FindQueryByType(QueryType Type);

	vector<Query> Queries{};
	Query* ActiveQuery{ nullptr };

	ChatroomManager* ChrManager{ nullptr };
	MessageSender* MsgSender{ nullptr };
};
