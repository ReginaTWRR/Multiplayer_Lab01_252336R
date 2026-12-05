// A class to define commands that clients can make to the server.
// The server responds by executing a defined function associated with the command.
#pragma once

#include <WinSock2.h>
#include <vector>
#include <string>
#include <functional>

using std::vector;
using std::string;
using std::function;

struct CommandContext
{
	SOCKET ClientSocket{ INVALID_SOCKET };
	const char* MessageBuffer{};
	size_t MessageBufferLength{};

	CommandContext(
		SOCKET ClientSocket, const char* MessageBuffer, size_t MessageBufferLength
	)
		: ClientSocket{ ClientSocket }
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
