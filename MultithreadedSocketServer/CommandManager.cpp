#include "CommandManager.h"
#include "Server.h"

CommandManager::CommandManager(Server* Svr, MessageSender* MsgSender)
	: Svr{ Svr }, MsgSender{ MsgSender }
{
}

void CommandManager::Init()
{
	DefineCommands();
}

void CommandManager::DefineCommands()
{
	Commands = {
		// Help
		Command{
			"Help",
			"See a list of all commands available.",
			{"/help", "/h"},
			[this](ClientContext* Ctx) -> bool
			{
				PrintAllCommands();
				return true;
			}
		},
		// Whisper
		Command{
			"Whisper",
			"Send a direct message to someone else.",
			{"/whisper", "/w"},
			[this](ClientContext* Ctx) -> bool
			{
				return MsgSender->SendWhisper(Ctx);
			}
		},
		// List
		Command{
			"List",
			"View a list of all connected clients.",
			{"/list", "/l"},
			[this](ClientContext* Ctx) -> bool
			{
				return MsgSender->SendUserList(Ctx);
			}
		},
		// Quit
		Command{
			"Quit",
			"Exit the server and quit the client.",
			{"/quit", "/exit", "/close", "/q"},
			[this](ClientContext* Ctx) -> bool
			{
				return Svr->RequestCloseClient(Ctx->SessionId);
			}
		}
	};
}

void CommandManager::PrintAllCommands()
{
	string Print = "\n";

	for (const Command& Cmd : Commands)
	{
		Print += Cmd.GetPrint() + "\n";
	}

	// TODO: Send the print back to the client
}

/// <summary>
/// Checks if the client has sent a command.
/// </summary>
/// <returns>nullptr if no command was triggered, else return the triggered command.</returns>
Command* CommandManager::CheckReceivedCommand(ClientContext* Ctx)
{
	for (Command& Cmd : Commands)
	{
		if (Cmd.CheckReceivedTrigger(Ctx))
		{
			return &Cmd;
		}
	}

	return nullptr;
}
