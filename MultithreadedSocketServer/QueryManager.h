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

	bool SendQuery(QueryType Type, ClientContext* Ctx);
	bool ReceiveResponse(ClientContext* Ctx);

	bool ResendQuery(ClientContext* Ctx);

	void QuitQuery(ClientContext* Ctx);

private:
	void DefineQueries();

	// Helper functions
	Query* FindQueryByType(QueryType Type);

	vector<Query> Queries{};

	ChatroomManager* ChrManager{ nullptr };
	MessageSender* MsgSender{ nullptr };
};
