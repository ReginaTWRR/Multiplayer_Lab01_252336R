#include "TCPClient.h"

TCPClient::TCPClient()
{
	memset(MessageBuffer, '\0', DEFAULT_BUFLEN);
}

bool TCPClient::Init()
{
    ///----------------------
    /// 1. Initiate use of the Winsock Library by a process
    Result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (NO_ERROR != Result)
    {
        printf("WSAStartup failed: %d\n", Result);
        return false;
    }

    ///----------------------
    /// 2. Create a new socket for application
    ConnectSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (INVALID_SOCKET == ConnectSocket)
    {
        printf("Error at socket(): %ld\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    ///----------------------
    /// The sockaddr_in structure specifies the address family,
    /// IP address, and port of the server to be connected to.
    ServerAddress.sin_family = AF_INET;
    /// Connecting to local machine. "127.0.0.1" is the loopback address.
    ServerAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
    ServerAddress.sin_port = htons(DEFAULT_PORT);

    ///----------------------
    /// 3. Establish a connection to a specified socket
    if (SOCKET_ERROR == connect(ConnectSocket, (SOCKADDR*)&ServerAddress,
        sizeof(ServerAddress)))
    {
        closesocket(ConnectSocket);
        printf("Unable to connect to server: %ld\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    printf("Connected to server.\n");

    // Receive the welcome message from the client
    memset(MessageBuffer, '\0', DEFAULT_BUFLEN);
    Result = recv(ConnectSocket, MessageBuffer, DEFAULT_BUFLEN, 0);

    if (0 < Result)
    {
        if (isDebugging)
        {
            printf("Message received : ");
        }

        printf("%s \n", MessageBuffer);
    }

	return true;
}

void TCPClient::Run()
{
    /// Receive until the peer closes the connection
    while (1)
    {
        printf("<###>");

        for (i = 0; i < (DEFAULT_BUFLEN - 1); i++)
        {
            MessageBuffer[i] = getchar();
            if (MessageBuffer[i] == '\n')
            {
                MessageBuffer[i++] = '\0';
                break;
            }
        }
        BufferLen = i;

        /// 4. Send & receive the data on a connected socket
        if (SOCKET_ERROR == (Result = send(ConnectSocket, MessageBuffer, BufferLen, 0)))
        {
            printf("Send failed: %d\n", WSAGetLastError());
            return;
        }

        if (isDebugging)
        {
            printf("Bytes sent: %ld\n", Result);
        }

        memset(MessageBuffer, '\0', DEFAULT_BUFLEN);
        Result = recv(ConnectSocket, MessageBuffer, DEFAULT_BUFLEN, 0);

        if (0 < Result)
        {
            if (isDebugging)
            {
                printf("Bytes received   : %d\n", Result);
                printf("Message received : ");
            }

            printf("%s \n", MessageBuffer);
        }
        else if (0 == Result)
        {
            printf("Connection closed\n");
        }
        else
        {
            printf("Recv failed: %d\n", WSAGetLastError());
            break;
        }

        if (isDebugging)
        {
            printf("Bytes sent : %d\n", Result);
        }

        // If the response is close, close the connection and terminate
        if (!strcmp("<RTN CLOSE_OK>", MessageBuffer))
        {
            printf("Request approved. Closing client...");
            break;
        }
    }
}

void TCPClient::Exit()
{
    /// 5. close & cleanup
    // Close
    if (ConnectSocket != INVALID_SOCKET)
    {
        closesocket(ConnectSocket);
        ConnectSocket = INVALID_SOCKET;
    }

    // Cleanup
    WSACleanup();
}
