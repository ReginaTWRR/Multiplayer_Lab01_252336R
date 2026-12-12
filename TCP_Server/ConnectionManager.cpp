#include "ConnectionManager.h"

ConnectionManager::ConnectionManager()
{
    memset(MessageBuffer, '\0', DEFAULT_BUFLEN);
}

void ConnectionManager::Init()
{
    commandMan = &CommandManager::GetInstance();
    commandMan->Init();
}

SOCKET ConnectionManager::TryConnect(const SOCKET& ServerSocket)
{
    ClientConnection newConnection{};
    SOCKET& ConnectedSocket = newConnection.ConnectedSocket;
    sockaddr_in& ClientAddress = newConnection.ClientAddress;
    int& ClientAddressLen = newConnection.ClientAddressLen;

    ///----------------------
    /// 5. Permits an incoming connection attempt on a socket
    ClientAddressLen = sizeof(ClientAddress);
    ConnectedSocket = accept(
        ServerSocket, (struct sockaddr*)&ClientAddress,
        &ClientAddressLen
    );

    if (ConnectedSocket == INVALID_SOCKET)
    {
        printf("accept failed with error: %ld\n", WSAGetLastError());
        return INVALID_SOCKET;
    }
    
    printf("Client connected. IP Address : %d.%d.%d.%d, Port Number :%d\n",
        ClientAddress.sin_addr.S_un.S_un_b.s_b1,
        ClientAddress.sin_addr.S_un.S_un_b.s_b2,
        ClientAddress.sin_addr.S_un.S_un_b.s_b3,
        ClientAddress.sin_addr.S_un.S_un_b.s_b4,
        ntohs(ClientAddress.sin_port));

    // Send a welcome message to the client
    if (SendAMessage(ConnectedSocket, welcomeMsg) == false) return INVALID_SOCKET;

    return newConnection.ConnectedSocket;
}

void ConnectionManager::RunConnection(SOCKET& ConnectedSocket)
{
    ///----------------------
    /// 6. Send & receive the data on a connected socket
    while (1)
    {
        memset(MessageBuffer, '\0', DEFAULT_BUFLEN);
        Result = recv(ConnectedSocket, MessageBuffer, DEFAULT_BUFLEN, 0);
        if (0 < Result)
        {
            if (isDebugging)
            {
                printf("Bytes received  : %d\n", Result);
                printf("Buffer received : %s\n", MessageBuffer);
            }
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
        const ClientCommand* command = commandMan->CheckReceivedCommand(
            ConnectedSocket, MessageBuffer
        );

        if (command != nullptr)
        {
            if (command->Execute() == false) break;
        }
        else
        {
            // Check if the client sent a predefined message
            if (!strcmp(MessageBuffer, "<MSG \"HELLO WORLD!\">"))
            {
                strcpy_s(MessageBuffer, "<RTN OK>");
                Result = (int)strlen(MessageBuffer);

                printf("HELLO WORLD!");
            }
            else
            {
                printf(MessageBuffer);

                strcpy_s(MessageBuffer, "<RTN PRINT OK>");
                Result = (int)strlen(MessageBuffer);
            }

            /// Echo same message to client
            if (!SendAMessage(ConnectedSocket, MessageBuffer)) break;
        }
    }
}

void ConnectionManager::CloseConnection(SOCKET& ConnectedSocket)
{
    // Close the client socket when the connection is lost
    if (ConnectedSocket != INVALID_SOCKET)
    {
        closesocket(ConnectedSocket);
        ConnectedSocket = INVALID_SOCKET;
    }
}

bool ConnectionManager::SendAMessage(const SOCKET& destination, const std::string& message)
{
    int messageLength = (int)message.length();

    Result = send(destination, message.c_str(), messageLength, 0);

    if (Result == SOCKET_ERROR)
    {
        printf("Send failed: %d\n", WSAGetLastError());
        return false;
    }

    if (isDebugging)
    {
        printf("Bytes sent : %d\n", Result);
    }

    return true;
}

bool ConnectionManager::RequestCloseConnection(SOCKET& ConnectedSocket)
{
    std::string message = "<RTN CLOSE_OK>";

    if (!SendAMessage(ConnectedSocket, message)) return false;

    CloseConnection(ConnectedSocket);

    return true;
}
