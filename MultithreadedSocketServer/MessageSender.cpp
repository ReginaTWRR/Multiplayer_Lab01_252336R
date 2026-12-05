#include "MessageSender.h"

#include <iostream>
using std::cout;
using std::endl;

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
    SessionInfo SessionList[],
    const char* MessageBuffer, size_t MessageBufferLength,
    int SenderSessionID
)
{
    if (SenderSessionID < 0 || SenderSessionID >= MAX_SESSION_LIMIT) return false;

    bool IsSuccess{ false };
    int Result{};

    // Convert the const char* MessageBuffer to a fixed-size char array
    char MsgBuffer[BUFSIZ]{};

    strncpy_s(MsgBuffer, MessageBuffer, MessageBufferLength);
    MsgBuffer[sizeof(MsgBuffer) - 1] = '\0';    // Null-terminate the array

    // Get past the command trigger, i.e. /w or /whisper
    int ParseIndex{ 0 };
    ParseIndex = ParseMessage(MsgBuffer, MessageBufferLength, 0, ' ') + 1;

    // Get the target socket from the MessageBuffer
    unsigned int TargetSocketInt{};
    char TargetSocketArray[BUFSIZ]{};

    for (int i = ParseIndex; i < MessageBufferLength; ++i)
    {
        if (MsgBuffer[i] == ' ')
        {
            ParseIndex = i + 1;
            break;
        }

        TargetSocketArray[i - ParseIndex] = MsgBuffer[i];
    }

    TargetSocketInt = atoi(TargetSocketArray);

    // Get the target and sender sockets
    SOCKET TargetSocket = (SOCKET)TargetSocketInt;
    SOCKET SenderSocket = SessionList[SenderSessionID].Socket;

    if (TargetSocket != INVALID_SOCKET)
    {
        // Get the whispered message
        const char* WhisperedMessage = &MsgBuffer[ParseIndex];

        // Send the whisper message to the sender socket
        char WhisperMessage[BUFSIZ]{};

        sprintf_s(
            WhisperMessage,
            "<Sender %llu sent: %s>",
            SenderSocket, WhisperedMessage
        );

        Result = send(TargetSocket, WhisperMessage, strlen(WhisperMessage), 0);

        if (Result != SOCKET_ERROR)
        {
            IsSuccess = true;
        }
    }

    // Report the result to the sender
    char ResultMessage[BUFSIZ]{};

    if (IsSuccess)
    {
        // Send the success message
        sprintf_s(
            ResultMessage,
            "<Message sent to %llu>",
            TargetSocket
        );
    }
    else
    {
        // Send the failure message
        sprintf_s(
            ResultMessage,
            "<Failed to whisper to %llu>",
            TargetSocket
        );
    }

    Result = send(SenderSocket, ResultMessage, strlen(ResultMessage), 0);

    if (Result == SOCKET_ERROR)
    {
        return false;
    }

    return IsSuccess;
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

/// <summary>
/// A helper function to parse messages.
/// </summary>
/// <param name="Buffer">The buffer to parse.</param>
/// <param name="BufferLength">The length of the buffer array passed.</param>
/// <param name="Delimiter">The function returns upon encountering this char.</param>
/// <returns>The index where the delimiter was encountered.
/// If the delimiter was not encountered, -1 is returned.</returns>
int MessageSender::ParseMessage(
    char Buffer[], int BufferLength, int StartIndex, char Delimiter
)
{
    // Check that StartIndex is valid
    if (StartIndex < 0 || StartIndex > BufferLength - 1) return -1;

    for (int i = StartIndex; i < BufferLength; ++i)
    {
        if (Buffer[i] == Delimiter)
        {
            return i;
        }
    }

    return -1;
}
