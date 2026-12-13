// A class defining the possible prompts and responses that the server can send to
// clients.
#pragma once

#include "ClientContext.h"
#include "MessageSender.h"

#include <string>
#include <vector>
#include <functional>

using std::string;
using std::vector;
using std::function;

enum class QueryType
{
	None,
	ChatroomJoin,
	ChatroomCreateAskName,
	ChatroomJoinAskCode
};

struct QueryResponse
{
	string Name{};
	vector<string> Answers{};
	function<bool(ClientContext* Ctx)> Action{};

	QueryResponse(
		const string& Name,
		const vector<string>& Answers,
		const function<bool(ClientContext* Ctx)>& Action
	)
		: Name{ Name }
		, Answers{ Answers }
		, Action{ Action }
	{
	}
};

class Query
{
public:
	Query(
		QueryType Type,
		const string& Prompt,
		const vector<QueryResponse>& Responses
	);
	~Query() = default;

	bool Send(MessageSender* MsgSender, SOCKET TargetSocket);
	bool Receive(ClientContext* Ctx);

	// Getters
	QueryType GetType() const;
	
private:
	string GetPrint() const;

	QueryType Type{};
	string Prompt{};
	vector<QueryResponse> Responses{};

	int SendCount{ 0 };
};
