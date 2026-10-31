// ClientCommand: A struct to define commands that clients can make to the server.
// The server responds by executing a defined function associated with the command.
#pragma once

#include <string>
#include <functional>

struct ClientCommand
{
    std::string Command{};
    std::function<bool(void)> Execute{};

    ClientCommand(const std::string& Command, const std::function<bool(void)>& Execute)
        : Command{ Command }, Execute{ Execute }
    {
    }
};
