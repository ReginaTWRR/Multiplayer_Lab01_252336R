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
    MessageSender* MsgSender = new MessageSender{};
    QueryManager* QryManager = new QueryManager{};
    CommandManager* CmdManager = new CommandManager{};
    ChatroomManager* ChrManager = new ChatroomManager{};

    bool ShouldInitServer =
        MsgSender->Init(Svr, PktManager) &&
        QryManager->Init(ChrManager, MsgSender) &&
        CmdManager->Init(Svr, MsgSender) &&
        ChrManager->Init(MsgSender);

    if (ShouldInitServer && Svr->Init(PktManager, MsgSender, QryManager, CmdManager))
    {
        Svr->Run();
    }

    Svr->Exit();

    delete ChrManager;      ChrManager = nullptr;
    delete CmdManager;      CmdManager = nullptr;
    delete QryManager;      QryManager = nullptr;
    delete MsgSender;       MsgSender = nullptr;
    delete PktManager;      PktManager = nullptr;
    delete Svr;             Svr = nullptr;

    _CrtDumpMemoryLeaks();
    return 0;
}
