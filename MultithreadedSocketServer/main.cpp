//------------------------------
// Simple multithreaded socket server.
//

#include <iostream>

#include "Server.h"

using namespace std;

int main(void)
{
    Server* Svr{ nullptr };
    CommandManager* CmdManager{ nullptr };
    MessageSender* MsgSender{ nullptr };

    Svr = new Server{ MsgSender, CmdManager };
    CmdManager = new CommandManager{ Svr, MsgSender };
    MsgSender = new MessageSender{ Svr };

    if (Svr->Init())
    {
        Svr->Run();
    }

    Svr->Exit();

    delete Svr;
    delete CmdManager;
    delete MsgSender;

    return 0;
}
