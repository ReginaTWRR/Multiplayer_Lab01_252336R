#include "CommandManager.h"

void CommandManager::Init()
{
    msgSender = &MessageSender::GetInstance();

    DefineCommands();
}

void CommandManager::DefineCommands()
{
    commands = {
        // Help command
        ClientCommand(
            {"/help", "/h"},
            "See a list of all commands available.",
            [this]() -> bool
            {
                return PrintAllCommands();
            }
        ),
        // Quit command
        ClientCommand(
            {"/quit", "/exit", "/close"},
            "Exit the server and quit the client.",
            [this]() -> bool
            {
                std::string Message = "Request approved. Closing client...";
                return msgSender->RequestSend(Message);
            }
        )
    };
}

bool CommandManager::PrintAllCommands()
{
    std::string print = "\n";

    for (const ClientCommand& command : commands)
    {
        print += command.GetPrint() + "\n";
    }

    return msgSender->RequestSend(print);
}

const ClientCommand* CommandManager::CheckReceivedCommand(char messageBuffer[])
{
    for (const ClientCommand& command : commands)
    {
        if (command.CheckReceivedCommand(messageBuffer))
        {
            return &command;
        }
    }

    return nullptr;
}
