// A class to manage server queries.
#pragma once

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

	bool Init(MessageSender* MsgSender);

	bool SendQuery(QueryType Type, SOCKET TargetSocket);
	bool ReceiveResponse(const string& Message);

private:
	void DefineQueries();

	// Helper functions
	Query* FindQueryByType(QueryType Type);

	vector<Query> Queries{};
	Query* ActiveQuery{ nullptr };

	MessageSender* MsgSender{ nullptr };
};
