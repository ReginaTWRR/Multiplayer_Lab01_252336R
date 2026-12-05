// A class to define commands that clients can make to the server.
// The server responds by executing a defined function associated with the command.
#pragma once

#include <WinSock2.h>
#include <vector>
#include <string>
#include <functional>

#include "SessionInfo.h"

using std::vector;
using std::string;
using std::function;

struct CommandContext
{
	SessionInfo* SessionList{ nullptr };
	int ClientSessionID{};
	const char* MessageBuffer{};
	size_t MessageBufferLength{};

	CommandContext(
		SessionInfo* SessionList, int ClientSessionID,
		const char* MessageBuffer, size_t MessageBufferLength
	)
		: SessionList{ SessionList }, ClientSessionID { ClientSessionID }
		, MessageBuffer{ MessageBuffer }, MessageBufferLength{ MessageBufferLength }
	{
	}
};

class Command
{
public:
	Command(
		const string& Name,
		const string& Description,
		const vector<string>& Triggers,
		const function<bool(CommandContext* Ctx)>& Action
	);
	~Command() = default;

	bool Execute(CommandContext* Ctx);
	bool CheckReceivedTrigger(CommandContext* Ctx);
	string GetPrint() const;

private:
	string Name{};
	string Description{};
	vector<string> Triggers{};
	function<bool(CommandContext* Ctx)> Action{};
};
