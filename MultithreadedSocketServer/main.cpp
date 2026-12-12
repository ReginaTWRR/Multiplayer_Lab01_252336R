//------------------------------
// Simple multithreaded socket server.
//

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
    delete Svr;             Svr = nullptr;

    return 0;
}
