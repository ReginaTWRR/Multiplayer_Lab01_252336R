#include "MessageSender.h"

int MessageSender::SendInitiationMessages(
    SessionInfo SessionList[], SOCKET ClientSocket
)
{
    if (SendWelcomeMessage(ClientSocket) == SOCKET_ERROR)
    {
        return SOCKET_ERROR;
    }

    if (SendInfoNoticeMessages(SessionList, ClientSocket) == SOCKET_ERROR)
    {
        return SOCKET_ERROR;
    }

    return 1;
}

bool MessageSender::SendWhisper(
    const char* MessageBuffer, size_t MessageBufferLength, SOCKET SenderSocket
)
{
    // TODO: Implement whispering
    return false;
}

int MessageSender::SendWelcomeMessage(SOCKET ClientSocket)
{
    char WelcomeMessage[BUFFSIZE]{};

    sprintf_s(
        WelcomeMessage,
        "<Welcome to my Multithreaded Server! Your Session ID is [%llu]. "
        "Type /help for a list of available commands.>\n",
        ClientSocket
    );

    return send(ClientSocket, WelcomeMessage, strlen(WelcomeMessage), 0);
}

int MessageSender::SendInfoNoticeMessages(
    SessionInfo SessionList[], SOCKET ClientSocket
)
{
    int Result = 1;

    char InfoMessage[BUFFSIZE]{};
    char NoticeMessage[BUFFSIZE]{};

    bool WasInfoMessageSent = false;

    for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
    {
        SOCKET* CurrentSocket = &SessionList[i].Socket;

        if (*CurrentSocket == INVALID_SOCKET) continue;
        // If this is the client's socket, don't need to report. Just continue
        if (*CurrentSocket == ClientSocket) continue;

        // Send a message to the new client listing other clients already in the server
        Result = SendAMessage(
            InfoMessage, "<Already connected client with Session ID [%llu]>\n",
            ClientSocket, *CurrentSocket
        );

        if (Result == SOCKET_ERROR)
        {
            return SOCKET_ERROR;
        }

        WasInfoMessageSent = true;

        // Send a message to all other clients to inform them of the new client
        Result = SendAMessage(
            NoticeMessage, "<New client has connected. Session ID is [%llu]>\n",
            *CurrentSocket, ClientSocket
        );

        if (Result == SOCKET_ERROR)
        {
            return SOCKET_ERROR;
        }
    }

    // If the new client joined an empty server, send a message to acknowledge that
    if (!WasInfoMessageSent)
    {
        sprintf_s(
            InfoMessage,
            "<No other connected clients. Invite a friend to join the server!>\n"
        );

        if (send(ClientSocket, InfoMessage, strlen(InfoMessage), 0) == SOCKET_ERROR)
        {
            return SOCKET_ERROR;
        }
    }

    return Result;
}

int MessageSender::SendAMessage(
    char Buffer[], const char* Message,
    SOCKET TargetSocket, SOCKET OtherSocket
)
{
    sprintf_s(Buffer, BUFFSIZE, Message, OtherSocket);

    if (send(TargetSocket, Buffer, strlen(Buffer), 0) == SOCKET_ERROR)
    {
        return SOCKET_ERROR;
    }

    return 1;
}
