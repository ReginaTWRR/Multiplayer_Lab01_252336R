///------------------------------
/// Multithread Socket Client

#include "Client.h"

int main(void)
{
    Client* Clt = new Client{};

    PacketManager* PktManager = new PacketManager{};
    ConsoleController* ConController = new ConsoleController{};

    if (Clt->Init(PktManager, ConController))
    {
        Clt->Run();
    }

    Clt->Exit();

    delete ConController;   ConController = nullptr;
    delete Clt;             Clt = nullptr;

    return 0;
}
