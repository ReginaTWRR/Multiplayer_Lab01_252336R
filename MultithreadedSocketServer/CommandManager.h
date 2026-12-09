// A class to manage all Commands available to users.
#pragma once

#include "Command.h"
#include "ClientContext.h"
#include "MessageSender.h"

class CommandManager final
{
public:
	CommandManager(MessageSender* MsgSender);
	~CommandManager() = default;

	void Init();
	Command* CheckReceivedCommand(ClientContext* Ctx);

private:
	void DefineCommands();
	void PrintAllCommands();

	vector<Command> Commands;

	MessageSender* MsgSender{ nullptr };
};
