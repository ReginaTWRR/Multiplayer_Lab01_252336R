//------------------------------
// Simple multithreaded socket server.
//

// For detecting memory leaks
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#include <iostream>

#include "Server.h"

using namespace std;

int main(void)
{
    Server* Svr = new Server{};

    PacketManager* PktManager = new PacketManager{};
    CommandManager* CmdManager = new CommandManager{};
    MessageSender* MsgSender = new MessageSender{};

    bool ShouldInitServer =
        CmdManager->Init(Svr, MsgSender) &&
        MsgSender->Init(Svr, PktManager);

    if (ShouldInitServer && Svr->Init(PktManager, CmdManager, MsgSender))
    {
        Svr->Run();
    }

    Svr->Exit();

    delete MsgSender;       MsgSender = nullptr;
    delete CmdManager;      CmdManager = nullptr;
    delete PktManager;      PktManager = nullptr;
    delete Svr;             Svr = nullptr;

    _CrtDumpMemoryLeaks();
    return 0;
}
