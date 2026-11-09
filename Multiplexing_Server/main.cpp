#include <stdio.h>
#include <string.h>
#include <winsock2.h>

/// Link with ws2_32.lib
#pragma comment(lib, "Ws2_32.lib")

#define BUFSIZE     1024
#define PORT_NUMBER 7890

void SendWelcomeMessage(SOCKET ClientSocket)
{
    char WelcomeMessage[100]{};

    sprintf_s(
        WelcomeMessage,
        "<Welcome to my I/O multiplexing server! Your Session ID is %lld>\n",
        ClientSocket
    );

    send(ClientSocket, WelcomeMessage, strlen(WelcomeMessage), 0);
}

void SendMessages(const fd_set& ReadFds, SOCKET ClientSocket)
{
    // Send welcome message to the new client
    SendWelcomeMessage(ClientSocket);

    /* Send info and notice messages */
    char InfoMessage[100]{};
    char NoticeMessage[100]{};
    
    // Loop through the clients
    // Start from 1: 0 is the server's socket.
    for (int i = 1; i < ReadFds.fd_count; ++i)
    {
        SOCKET CurrentSocket = ReadFds.fd_array[i];

        // If this is the client itself, don't need to include.
        if (CurrentSocket == ClientSocket) continue;

        // Define the info message
        sprintf_s(
            InfoMessage,
            "<Already connected client with Session ID %lld>\n",
            CurrentSocket
        );

        // Define the notice message
        sprintf_s(
            NoticeMessage,
            "<New client has connected. Session ID is %lld>\n",
            ClientSocket
        );

        // Send info message to the client
        send(ClientSocket, InfoMessage, strlen(InfoMessage), 0);

        // Send notice message to all other clients
        send(CurrentSocket, NoticeMessage, strlen(NoticeMessage), 0);
    }
}

void SendToAll(const fd_set& ReadFds, char Message[], int MessageLength)
{
    for (int i = 1; i < ReadFds.fd_count; ++i)
    {
        send(ReadFds.fd_array[i], Message, MessageLength, 0);
    }
}

SOCKET FindSocketWithSessionID(const fd_set& ReadFds, char SessionID[])
{
    // Find the target socket
    for (int i = 1; i < ReadFds.fd_count; ++i)
    {
        SOCKET CurrentSocket = ReadFds.fd_array[i];

        // Check if this is the socket that we are looking for
        if (CurrentSocket == atoi(SessionID))
        {
            return CurrentSocket;
        }
    }

    return -1;
}

void WhisperToOne(
    const fd_set& ReadFds,
    char RawMessage[], int RawMessageLength,
    SOCKET ClientSocket
)
{
    char TargetSessionID[BUFSIZE]{};

    int MsgIdx{};
    int FDIdx{};

    char WhisperMessage[BUFSIZE]{};
    char SuccessMessage[BUFSIZE]{};
    char FailMessage[] = "<Failed to send the message>";

    // Find out where the message starts and extract the TargetSessionID
    for (MsgIdx = 1; MsgIdx < RawMessageLength && MsgIdx < BUFSIZE; ++MsgIdx)
    {
        if (RawMessage[MsgIdx] == ' ') break;

        TargetSessionID[MsgIdx - 1] = RawMessage[MsgIdx];
    }

    // Null terminate the char array
    TargetSessionID[MsgIdx - 1] = '\0';

    // Do verifications
    if (MsgIdx >= RawMessageLength || RawMessage[MsgIdx] != ' ')
    {
        send(ClientSocket, FailMessage, strlen(FailMessage), 0);
        return;
    }

    // Find the target socket
    SOCKET TargetSocket = FindSocketWithSessionID(ReadFds, TargetSessionID);

    if (TargetSocket == -1)
    {
        send(ClientSocket, FailMessage, strlen(FailMessage), 0);
        return;
    }

    // Send the whisper message to the target
    sprintf_s(
        WhisperMessage,
        "<Sender %llu sent: %s>",
        ClientSocket, &RawMessage[MsgIdx + 1]
    );

    send(TargetSocket, WhisperMessage, strlen(WhisperMessage), 0);

    // Send the success message back to the client
    sprintf_s(
        SuccessMessage,
        "<Message sent to %llu>",
        TargetSocket
    );

    send(ClientSocket, SuccessMessage, strlen(SuccessMessage), 0);
}

int main(int argc, char** argv)
{
    int          Port = PORT_NUMBER;
    WSADATA      WsaData;
    SOCKET       ServerSocket;
    SOCKADDR_IN  ServerAddr;

    unsigned int Index;
    int          ClientLen = sizeof(SOCKADDR_IN);
    SOCKET       ClientSocket;
    SOCKADDR_IN  ClientAddr;

    fd_set       ReadFds, TempFds;
    TIMEVAL      Timeout; // struct timeval timeout;

    char         Message[BUFSIZE];
    int          Return;

    if (2 == argc)
    {
        Port = atoi(argv[1]);
    }
    printf("Using port number : [%d]\n", Port);

    if (WSAStartup(MAKEWORD(2, 2), &WsaData) != 0)
    {
        printf("WSAStartup() error!\n");
        return 1;
    }

    ServerSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (INVALID_SOCKET == ServerSocket)
    {
        printf("socket() error\n");
        return 1;
    }

    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_port = htons(Port);
    ServerAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (SOCKET_ERROR == bind(ServerSocket, (SOCKADDR*)&ServerAddr,
        sizeof(ServerAddr)))
    {
        printf("bind() error\n");
        return 1;
    }

    if (SOCKET_ERROR == listen(ServerSocket, 5))
    {
        printf("listen() error\n");
        return 1;
    }

    FD_ZERO(&ReadFds);
    FD_SET(ServerSocket, &ReadFds);

    while (1)
    {
        TempFds = ReadFds;
        Timeout.tv_sec = 5;
        Timeout.tv_usec = 0;

        if (SOCKET_ERROR == (Return = select(0, &TempFds, 0, 0, &Timeout)))
        { // Select() function returned error.
            printf("select() error\n");
            return 1;
        }
        if (0 == Return)
        { // Select() function returned by timeout.
            printf("Select returned timeout.\n");
        }
        else if (0 > Return)
        {
            printf("Select returned error!\n");
        }
        else
        {
            for (Index = 0; Index < TempFds.fd_count; Index++)
            {
                SOCKET CurrentSocket = TempFds.fd_array[Index];

                if (CurrentSocket == ServerSocket)
                { // New connection requested by new client.
                    ClientSocket = accept(ServerSocket, (SOCKADDR*)&ClientAddr,
                        &ClientLen);
                    FD_SET(ClientSocket, &ReadFds);
                    printf("New Client Accepted : Socket Handle [%d]\n",
                        ClientSocket);

                    // Send messages
                    SendMessages(ReadFds, ClientSocket);
                }
                else
                { // Something to read from socket.
                    memset(Message, '\0', BUFSIZE);

                    Return = recv(CurrentSocket, Message, BUFSIZE, 0);
                    if (0 == Return)
                    { // Connection closed message has arrived.
                        closesocket(CurrentSocket);
                        printf("Connection closed :Socket Handle [%d]\n",
                            CurrentSocket);
                        FD_CLR(CurrentSocket, &ReadFds);
                    }
                    else if (0 > Return)
                    { // recv() function returned error.
                        closesocket(CurrentSocket);
                        printf("Exceptional error :Socket Handle [%d]\n",
                            CurrentSocket);
                        FD_CLR(CurrentSocket, &ReadFds);
                    }
                    else
                    { // Message recevied.
                        if (Message[0] == '/')
                        {
                            WhisperToOne(ReadFds, Message, Return, CurrentSocket);
                        }
                        else
                        {
                            SendToAll(ReadFds, Message, Return);
                        }
                    }
                }
            }
        }
    }

    WSACleanup();

    return 0;
}
