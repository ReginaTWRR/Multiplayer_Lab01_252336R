#include "TCPClient.h"

int main(void)
{
    TCPClient client;

    if (client.Init())
    {
        client.Run();
    }

    client.Exit();

    return 0;
}
