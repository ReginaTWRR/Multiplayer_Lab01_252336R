//------------------------------
// Lab02.Exercise2
// Simple TCP/IP Echo Server
// Filename : simple_tcp_echo_server.cpp

#ifndef WIN32_LEAN_AND_MEAN
# define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <stdio.h>

/// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN 1024
#define DEFAULT_PORT   9876

#include <string>
#include <functional>

struct ClientCommand
{
    std::string Command{};
    std::function<bool(void)> Execute{};

    ClientCommand(const std::string& Command, const std::function<bool(void)>& Execute)
        : Command{ Command }, Execute{ Execute }
    {
    }
};

int main(void)
{
    WSADATA     wsaData;                            // Variable to initialize Winsock
    SOCKET      ServerSocket = INVALID_SOCKET;      // Server socket for accept client
    SOCKET      ConnectedSocket = INVALID_SOCKET;   // Connected socket from client
    sockaddr_in ServerAddress;                      // Server address
    sockaddr_in ClientAddress;                      // Client address
    char        MessageBuffer[DEFAULT_BUFLEN];      // Message buffer to recv from socket
    int         ClientAddressLen;                   // Length for client sockaddr_in.
    int         Result = 0;                         // Return value for function result

    // Define the help command
    ClientCommand HelpCommand = ClientCommand(
        "help",
        [&]() -> bool
        {
            std::string Message = "There are no commands right now...";
            int MessageLength = Message.length();

            Result = send(ConnectedSocket, Message.c_str(), MessageLength, 0);
            if (Result == SOCKET_ERROR)
            {
                printf("Send failed: %d\n", WSAGetLastError());
                return false;
            }

            return true;
        }
    );

    // Define the close command
    ClientCommand CloseCommand = ClientCommand(
        "close self",
        [&]() -> bool
        {
            std::string Message = "Request approved. Closing client...";
            int MessageLength = Message.length();

            Result = send(ConnectedSocket, Message.c_str(), MessageLength, 0);
            if (Result == SOCKET_ERROR)
            {
                printf("Send failed: %d\n", WSAGetLastError());
                return false;
            }
            
            return true;
        }
    );

    // Define the welcome message
    char WelcomeMessage[] = "Welcome to the TCP Echo Server. Type help to see a list of commands.";
    int WelcomeMessageLength = strlen(WelcomeMessage);

    ///----------------------
    /// 1. Initiate use of the Winsock Library by a process
    Result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (Result != NO_ERROR)
    {
        printf("Error at WSAStartup()\n");
        return 1;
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
        WSACleanup();
        return 1;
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
        closesocket(ServerSocket);
        WSACleanup();
        return 1;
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
        closesocket(ServerSocket);
        WSACleanup();
        return 1;
    }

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
            closesocket(ServerSocket);
            WSACleanup();
            return 1;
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
        Result = send(ConnectedSocket, WelcomeMessage, WelcomeMessageLength, 0);
        if (Result == SOCKET_ERROR)
        {
            printf("Send failed: %d\n", WSAGetLastError());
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
            if (MessageBuffer == HelpCommand.Command)
            {
                if (HelpCommand.Execute() == false)
                {
                    break;
                }
            }
            else if (MessageBuffer == CloseCommand.Command)
            {
                if (CloseCommand.Execute() == false)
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

    ///----------------------
    /// 7. Closes an existing socket
    closesocket(ServerSocket);

    ///----------------------
    /// 8. Terminate use of the Winsock Library
    WSACleanup();
    return 0;
}
