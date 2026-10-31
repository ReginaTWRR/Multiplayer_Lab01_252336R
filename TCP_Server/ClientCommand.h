// ClientCommand: A class to define commands that clients can make to the server.
// The server responds by executing a defined function associated with the command.
#pragma once

#include <string>
#include <vector>
#include <functional>

class ClientCommand
{
public:
    ClientCommand(
        const std::vector<std::string>& calls, const std::string& description,
        const std::function<bool(void)>& action
    );
    ~ClientCommand() = default;

    bool Execute() const;
    bool CheckReceivedCommand(char messageBuffer[]) const;
    std::string GetPrint() const;

private:
    std::vector<std::string> calls{};
    std::string description{};
    std::function<bool(void)> action{};
};
