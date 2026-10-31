// CommandManager: A class to manage all ClientCommands available to users.
#pragma once

#include <vector>

#include "Singleton.h"
#include "ClientCommand.h"
#include "MessageSender.h"

class CommandManager final : public Singleton<CommandManager>
{
	friend class Singleton<CommandManager>;
public:
	void Init();
	const ClientCommand* CheckReceivedCommand(char messageBuffer[]);

private:
	CommandManager() = default;
	~CommandManager() = default;

	void DefineCommands();
	bool PrintAllCommands();

	std::vector<ClientCommand> commands;

	MessageSender* msgSender{};
};
