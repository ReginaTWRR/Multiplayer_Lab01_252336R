#include "TCPServer.h"

bool TCPServer::Init()
{
    connectionMan = &ConnectionManager::GetInstance();
    connectionMan->Init();

    if (!StartServer())
    {
        printf("TCPServer: Failed to start the server. Terminating...");
        return false;
    }

    return true;
}

bool TCPServer::StartServer()
{
    ///----------------------
    /// 1. Initiate use of the Winsock Library by a process
    Result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (Result != NO_ERROR)
    {
        printf("Error at WSAStartup()\n");
        return false;
    }
    else
    {
        printf("WSAStartup success.\n");
    }

    ///----------------------
    /// 2. Create a new socket for application
    ServerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (ServerSocket == INVALID_SOCKET)
    {
        printf("socket function failed with error: %u\n", WSAGetLastError());
        return false;
    }
    else
    {
        printf("socket creation success.\n");
    }

    ///----------------------
    /// 3-1. The sockaddr_in structure specifies the address family,
    ///      IP address, and port for the socket that is being bound.
    ServerAddress.sin_family = AF_INET;
    ServerAddress.sin_port = htons(DEFAULT_PORT);
    ServerAddress.sin_addr.s_addr = htonl(INADDR_ANY);

    ///----------------------
    /// 3-2. Bind the socket with server address & port number
    Result = bind(ServerSocket, (SOCKADDR*)&ServerAddress, sizeof(ServerAddress));
    if (Result == SOCKET_ERROR)
    {
        printf("bind failed with error %u\n", WSAGetLastError());
        return false;
    }
    else
    {
        printf("bind returned success\n");
    }

    ///----------------------
    /// 4. Places a socket in a state in which it is listening for an incoming
    ///    connection.
    Result = listen(ServerSocket, SOMAXCONN);
    if (Result == SOCKET_ERROR)
    {
        printf("listen function failed with error: %d\n", WSAGetLastError());
        return false;
    }

    return true;
}

void TCPServer::Run()
{
    while (1)
    {
        printf("Waiting for client to connect...\n");

        SOCKET ConnectedSocket = connectionMan->TryConnect(ServerSocket);

        if (ConnectedSocket == INVALID_SOCKET) break;

        connectionMan->RunConnection(ConnectedSocket);

        connectionMan->CloseConnection(ConnectedSocket);
    }
}

void TCPServer::Exit()
{
    ///----------------------
    /// 7. Closes an existing socket
    if (ServerSocket != INVALID_SOCKET)
    {
        closesocket(ServerSocket);
        ServerSocket = INVALID_SOCKET;
    }

    ///----------------------
    /// 8. Terminate use of the Winsock Library
    WSACleanup();
}
