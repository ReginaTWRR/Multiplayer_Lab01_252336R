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
    PacketCommunicator* PktCommunicator = new PacketCommunicator{};
    CommandManager* CmdManager = new CommandManager{};
    MessageSender* MsgSender = new MessageSender{};

    bool ShouldInitServer =
        PktCommunicator->Init(PktManager, CmdManager, MsgSender) &&
        CmdManager->Init(Svr, MsgSender) &&
        MsgSender->Init(Svr, PktCommunicator);

    if (ShouldInitServer && Svr->Init(PktCommunicator, MsgSender))
    {
        Svr->Run();
    }

    Svr->Exit();

    delete MsgSender;       MsgSender = nullptr;
    delete CmdManager;      CmdManager = nullptr;
    delete PktCommunicator; PktCommunicator = nullptr;
    delete Svr;             Svr = nullptr;

    return 0;
}
