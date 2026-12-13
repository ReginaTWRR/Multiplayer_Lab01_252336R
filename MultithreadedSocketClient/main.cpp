///------------------------------
/// Multithread Socket Client

// For detecting memory leaks
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#include "Client.h"

int main(void)
{
    Client* Clt = new Client{};

    PacketManager* PktManager = new PacketManager{};
    ConsoleController* ConController = new ConsoleController{};

    ConController->Init();

    if (Clt->Init(PktManager, ConController))
    {
        Clt->Run();
    }

    Clt->Exit();

    delete ConController;   ConController = nullptr;
    delete PktManager;      PktManager = nullptr;
    delete Clt;             Clt = nullptr;

    _CrtDumpMemoryLeaks();
    return 0;
}
