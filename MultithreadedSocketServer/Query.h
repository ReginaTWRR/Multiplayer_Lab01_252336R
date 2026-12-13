// A class defining the possible prompts and responses that the server can send to
// clients.
#pragma once

#include <string>
#include <vector>
#include <functional>

using std::string;
using std::vector;
using std::function;

enum class QueryType
{
	None,
	Chatroom
};

struct QueryResponse
{
	string Name{};
	vector<string> Answers{};
	function<bool()> Action{};

	QueryResponse(
		const string& Name,
		const vector<string>& Answers,
		const function<bool()>& Action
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

	void Send();
	bool Receive(const string& Message);

	string GetPrint() const;

	// Getters
	QueryType GetType() const;
	
private:
	QueryType Type{};
	string Prompt{};
	vector<QueryResponse> Responses{};

	int SendCount{ 0 };
};
