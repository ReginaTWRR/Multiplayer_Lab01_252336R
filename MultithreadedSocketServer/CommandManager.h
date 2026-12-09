// A class to manage all Commands available to users.
#pragma once

#include "Command.h"
#include "ClientContext.h"
#include "MessageSender.h"

class Server;
class CommandManager final
{
public:
	CommandManager(Server* Svr, MessageSender* MsgSender);
	~CommandManager() = default;

	void Init();
	Command* CheckReceivedCommand(ClientContext* Ctx);

private:
	void DefineCommands();
	void PrintAllCommands();

	vector<Command> Commands;

	Server* Svr{ nullptr };
	MessageSender* MsgSender{ nullptr };
};
