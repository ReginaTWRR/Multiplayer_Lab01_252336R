//------------------------------
// Simple multithreaded socket server.
//

#include <iostream>

#include "Server.h"

using namespace std;

int main(void)
{
    Server* Svr = new Server{};
    MessageSender* MsgSender = new MessageSender{ Svr };
    CommandManager* CmdManager = new CommandManager{ Svr, MsgSender };

    if (Svr->Init(MsgSender, CmdManager))
    {
        Svr->Run();
    }

    Svr->Exit();

    delete MsgSender;
    delete CmdManager;
    delete Svr;

    return 0;
}
