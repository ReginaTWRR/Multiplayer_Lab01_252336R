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
            "help",
            [this]() -> bool
            {
                std::string Message = "There are no commands right now...";
                return msgSender->RequestSend(Message);
            }
        ),
        // Close command
        ClientCommand(
            "close self",
            [this]() -> bool
            {
                std::string Message = "Request approved. Closing client...";
                return msgSender->RequestSend(Message);
            }
        )
    };
}

const ClientCommand* CommandManager::CheckReceivedCommand(char messageBuffer[])
{
    for (const ClientCommand& command : commands)
    {
        if (messageBuffer == command.Command)
        {
            return &command;
        }
    }

    return nullptr;
}
