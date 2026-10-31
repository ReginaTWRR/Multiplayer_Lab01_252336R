#include "TCPServer.h"

int main(void)
{
    TCPServer* server = &TCPServer::GetInstance();

    if (server->Init())
    {
        server->Run();
    }

    server->Exit();

    return 0;
}
