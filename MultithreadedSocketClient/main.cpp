///------------------------------
/// Multithread Socket Client

#include "Client.h"

int main(void)
{
    PacketManager* PktManager = new PacketManager{};
    ConsolePrinter* ConPrinter = new ConsolePrinter{};
    Client* Clt = new Client{ PktManager, ConPrinter };

    if (Clt->Init())
    {
        Clt->Run();
    }

    Clt->Exit();

    delete ConPrinter;
    delete Clt;

    return 0;
}
