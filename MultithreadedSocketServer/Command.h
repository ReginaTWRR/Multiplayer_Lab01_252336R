// A class to define commands that clients can make to the server.
// The server responds by executing a defined function associated with the command.
#pragma once

#include <WinSock2.h>
#include <vector>
#include <string>
#include <functional>

#include "SessionInfo.h"
#include "ClientContext.h"

using std::vector;
using std::string;
using std::function;

class Command
{
public:
	Command(
		const string& Name,
		const string& Description,
		const vector<string>& Triggers,
		const function<bool(ClientContext* Ctx)>& Action
	);
	~Command() = default;

	bool Execute(ClientContext* Ctx);
	bool CheckReceivedTrigger(ClientContext* Ctx);
	string GetPrint() const;

private:
	string Name{};
	string Description{};
	vector<string> Triggers{};
	function<bool(ClientContext* Ctx)> Action{};
};
