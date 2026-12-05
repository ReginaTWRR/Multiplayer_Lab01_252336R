#include "MessageSender.h"

void MessageSender::SendInitiationMessages(
    SessionInfo g_SessionList[], SOCKET ClientSocket
)
{
    SendWelcomeMessage(ClientSocket);
    SendInfoMessage(g_SessionList, ClientSocket);
}

void MessageSender::SendWelcomeMessage(SOCKET ClientSocket)
{
    char WelcomeMessage[BUFFSIZE]{};

    sprintf_s(
        WelcomeMessage,
        "<Welcome to my Multithreaded Server! Your Session ID is [%llu]>\n",
        ClientSocket
    );

    int Result = send(
        ClientSocket,
        WelcomeMessage,
        strlen(WelcomeMessage),
        0
    );
}

void MessageSender::SendInfoMessage(
    SessionInfo g_SessionList[], SOCKET ClientSocket
)
{
    char InfoMessage[BUFFSIZE]{};

    for (int i = 1; i < MAX_SESSION_LIMIT; ++i)
    {
        SOCKET CurrentSocket = g_SessionList[i].Socket;

        if (CurrentSocket == ClientSocket) continue;

        sprintf_s(
            InfoMessage,
            "<Already connected client with Session ID [%llu]>\n",
            CurrentSocket
        );

        send(
            CurrentSocket,
            InfoMessage,
            strlen(InfoMessage),
            0
        );
    }
}
