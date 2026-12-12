///------------------------------
/// Multithread Socket Client

#include "Client.h"

int main(void)
{
    Client* Clt = new Client{};

    PacketManager* PktManager = new PacketManager{};
    ConsolePrinter* ConPrinter = new ConsolePrinter{};

    if (Clt->Init(PktManager, ConPrinter))
    {
        Clt->Run();
    }

    Clt->Exit();

    delete ConPrinter;
    delete Clt;

    return 0;
}
