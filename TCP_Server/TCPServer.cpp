#include "TCPServer.h"

TCPServer::TCPServer()
{
    memset(MessageBuffer, '\0', DEFAULT_BUFLEN);
}

bool TCPServer::Init()
{
	msgSender = &MessageSender::GetInstance();
	msgSender->Init(ConnectedSocket);

	commandMan = &CommandManager::GetInstance();
	commandMan->Init();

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

        ///----------------------
        /// 5. Permits an incoming connection attempt on a socket
        ClientAddressLen = sizeof(ClientAddress);
        ConnectedSocket = accept(ServerSocket, (struct sockaddr*)&ClientAddress,
            &ClientAddressLen);

        if (ConnectedSocket == INVALID_SOCKET)
        {
            printf("accept failed with error: %ld\n", WSAGetLastError());
            return;
        }
        else
        {
            printf("Client connected. IP Address : %d.%d.%d.%d, Port Number :%d\n",
                ClientAddress.sin_addr.S_un.S_un_b.s_b1,
                ClientAddress.sin_addr.S_un.S_un_b.s_b2,
                ClientAddress.sin_addr.S_un.S_un_b.s_b3,
                ClientAddress.sin_addr.S_un.S_un_b.s_b4,
                ntohs(ClientAddress.sin_port));
        }

        // Send a welcome message to the client
        if (msgSender->RequestSend(welcomeMsg) == false)
        {
            break;
        }

        ///----------------------
        /// 6. Send & receive the data on a connected socket
        while (1)
        {
            memset(MessageBuffer, '\0', DEFAULT_BUFLEN);
            Result = recv(ConnectedSocket, MessageBuffer, DEFAULT_BUFLEN, 0);
            if (0 < Result)
            {
                printf("Bytes received  : %d\n", Result);
                printf("Buffer received : %s\n", MessageBuffer);
            }
            else if (0 == Result)
            {
                printf("Connection closed\n");
                break;
            }
            else
            {
                printf("Recv failed: %d\n", WSAGetLastError());
                break;
            }

            // Check if we have received a command from the client
            const ClientCommand* command = commandMan->CheckReceivedCommand(MessageBuffer);
            if (command != nullptr)
            {
                if (command->Execute() == false)
                {
                    break;
                }
            }
            else
            {
                /// Echo same message to client
                Result = send(ConnectedSocket, MessageBuffer, Result, 0);
                if (Result == SOCKET_ERROR)
                {
                    printf("Send failed: %d\n", WSAGetLastError());
                    break;
                }
                printf("Bytes sent : %d\n", Result);
            }
        }

        // Close the client socket when the connection is lost
        closesocket(ConnectedSocket);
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
