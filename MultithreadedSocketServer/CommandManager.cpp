#include "CommandManager.h"
#include "Server.h"

bool CommandManager::Init(Server* Svr, MessageSender* MsgSender)
{
	// Initialise dependencies
	if (!Svr || !MsgSender)
	{
		printf("CommandManager: Failed to initialise dependencies.");
		return false;
	}

	this->Svr = Svr;
	this->MsgSender = MsgSender;

	DefineCommands();

	return true;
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
				SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;
				return MsgSender->SendAMessage(SenderSocket, GetHelpMenuPrint());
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
		// Clear
		Command{
			"Clear",
			"Clear the screen and all chat messages.",
			{"/clear", "/clr", "/c"},
			[this](ClientContext* Ctx) -> bool
			{
				return MsgSender->SendClearConsole(Ctx);
			}
		},
		// Quit
		Command{
			"Quit",
			"Exit the server and quit the client.",
			{"/quit", "/exit", "/close", "/q"},
			[this](ClientContext* Ctx) -> bool
			{
				return Svr->RequestCloseClient(Ctx);
			}
		}
	};
}

string CommandManager::GetHelpMenuPrint()
{
	string Print = "\n***** Help Menu *****\n\n";

	for (const Command& Cmd : Commands)
	{
		Print += Cmd.GetPrint();
	}

	Print += "\n***** End of Help Menu *****\n";

	return Print;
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
