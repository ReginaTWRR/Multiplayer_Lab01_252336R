///------------------------------
/// Multithread Socket Client

#include "Client.h"

int main(void)
{
    Client* Clt = new Client();

    if (Clt->Init())
    {
        Clt->Run();
    }

    Clt->Exit();

    delete Clt;

    return 0;
}
