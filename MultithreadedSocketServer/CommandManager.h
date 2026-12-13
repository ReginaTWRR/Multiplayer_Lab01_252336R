// A class to manage all Commands available to users.
#pragma once

#include "Command.h"
#include "ClientContext.h"
#include "MessageSender.h"

class Server;
class CommandManager final
{
public:
	CommandManager() = default;
	~CommandManager() = default;

	bool Init(Server* Svr, MessageSender* MsgSender);
	Command* CheckReceivedCommand(ClientContext* Ctx);

private:
	void DefineCommands();
	string GetHelpMenuPrint();

	vector<Command> Commands{};

	Server* Svr{ nullptr };
	MessageSender* MsgSender{ nullptr };
};
