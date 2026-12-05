//------------------------------
// Simple multithreaded socket server.
//

#include <iostream>

#include "Server.h"

using namespace std;

int main(void)
{
    MessageSender* MsgSender = new MessageSender();
    CommandManager* CmdManager = new CommandManager(MsgSender);
    Server* Srv = new Server(MsgSender, CmdManager);

    if (Srv->Init())
    {
        Srv->Run();
    }

    Srv->Exit();

    delete Srv;
    delete CmdManager;
    delete MsgSender;

    return 0;
}
