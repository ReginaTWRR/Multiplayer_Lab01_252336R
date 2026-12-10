///------------------------------
/// Multithread Socket Client

#include "Client.h"

int main(void)
{
    ConsolePrinter* ConPrinter = new ConsolePrinter{};
    Client* Clt = new Client{ ConPrinter };

    if (Clt->Init())
    {
        Clt->Run();
    }

    Clt->Exit();

    delete ConPrinter;
    delete Clt;

    return 0;
}
