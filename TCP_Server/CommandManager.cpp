#include "CommandManager.h"
#include "ConnectionManager.h"

void CommandManager::Init()
{
    DefineCommands();
}

void CommandManager::DefineCommands()
{
    commands = {
        // Help
        ClientCommand{
            {"/help", "/h"},
            "See a list of all commands available.",
            [this]() -> bool
            {
                return PrintAllCommands();
            }
        },
        // Quit
        ClientCommand{
            {"/quit", "/exit", "/close", "/q"},
            "Exit the server and quit the client.",
            [this]() -> bool
            {
                ConnectionManager* connectionMan = &ConnectionManager::GetInstance();
                return connectionMan->RequestCloseConnection(*commandSender);
            }
        }
    };
}

bool CommandManager::PrintAllCommands()
{
    std::string print = "\n";

    for (const ClientCommand& command : commands)
    {
        print += command.GetPrint() + "\n";
    }

    ConnectionManager* connectionMan = &ConnectionManager::GetInstance();

    return connectionMan->SendAMessage(*commandSender, print);
}

const ClientCommand* CommandManager::CheckReceivedCommand(
    SOCKET& commandSender, char messageBuffer[]
)
{
    this->commandSender = &commandSender;

    for (const ClientCommand& command : commands)
    {
        if (command.CheckReceivedCommand(messageBuffer))
        {
            return &command;
        }
    }

    return nullptr;
}
