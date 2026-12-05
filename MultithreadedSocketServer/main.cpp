//------------------------------
// Simple multithreaded socket server.
//

#include <iostream>

#include "Server.h"

using namespace std;

int main(void)
{
    MessageSender* MsgSender = new MessageSender();
    Server* Srv = new Server(MsgSender);

    if (Srv->Init())
    {
        Srv->Run();
    }

    Srv->Exit();

    delete Srv;
    delete MsgSender;

    return 0;
}
