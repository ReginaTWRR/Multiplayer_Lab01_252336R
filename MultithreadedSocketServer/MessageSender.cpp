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
    SessionInfo SessionList[],
    const char* MessageBuffer, size_t MessageBufferLength,
    int SenderSessionID
)
{
    if (SenderSessionID < 0 || SenderSessionID >= MAX_SESSION_LIMIT) return false;

    int Result{};

    WhisperParts Parts{};
    SOCKET SenderSocket = SessionList[SenderSessionID].Socket;

    // Parse the command
    if (!ParseWhisperCommand(string(MessageBuffer, MessageBufferLength), Parts))
    {
        SendAMessage(SenderSocket, "<Failed to whisper>");
        return false;
    }

    SOCKET TargetSocket = Parts.TargetSocket;
    const string* WhisperedMessage = &Parts.Message;

    string WhisperMessage = "<Sender " + to_string(SenderSocket) +
                            " sent: " + *WhisperedMessage;

    // Check whether we have sent the whisper message successfully
    bool IsSuccess = (
        IsSocketConnected(SessionList, TargetSocket) &&
        SendAMessage(TargetSocket, WhisperMessage)
    );

    // Report the result to the sender
    string ResultMessage{};

    if (IsSuccess)
    {
        // Send the success message
        ResultMessage = "<Message sent to " + to_string(TargetSocket) + ">";
    }
    else
    {
        // Send the failure message
        ResultMessage = "<Failed to whisper to " + to_string(TargetSocket) + ">";
    }

    SendAMessage(SenderSocket, ResultMessage);

    return IsSuccess;
}

bool MessageSender::IsSocketConnected(
    const SessionInfo SessionList[], SOCKET Socket
)
{
    if (Socket == INVALID_SOCKET) return false;

    for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
    {
        // There is currently a session using this socket
        if (SessionList[i].Socket == Socket) return true;
    }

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

/// <summary>
/// A helper function to parse through the message buffer for the elements needed
/// to send a successful whisper.
/// </summary>
/// <param name="Buffer">(in)</param>
/// <param name="Parts">(out)</param>
/// <returns>A boolean indicating whether the buffer was successfully parsed.</returns>
bool MessageSender::ParseWhisperCommand(const string& Buffer, WhisperParts& Parts)
{
    // Get past the command trigger, i.e. /w or /whisper
    int BufferLength = Buffer.size();
    int ParseIndex{ 0 };

    for (int i = 0; i < BufferLength; ++i)
    {
        if (Buffer[i] == ' ')
        {
            ParseIndex = i + 1;
            break;
        }
    }

    // Get the target socket from the Buffer
    unsigned int TargetSocketInt{};
    char TargetSocketArray[BUFSIZ]{};

    for (int i = ParseIndex; i < BufferLength; ++i)
    {
        char CurrChar = Buffer[i];

        if (CurrChar == ' ')
        {
            ParseIndex = i + 1;
            break;
        }

        TargetSocketArray[i - ParseIndex] = CurrChar;
    }

    TargetSocketInt = atoi(TargetSocketArray);
    SOCKET TargetSocket = static_cast<SOCKET>(TargetSocketInt);

    if (TargetSocket == INVALID_SOCKET) return false;

    Parts.TargetSocket = TargetSocket;
    Parts.Message = &Buffer[ParseIndex];

    return true;
}

int MessageSender::SendAMessage(
    char Buffer[], const char* Message,
    SOCKET TargetSocket, SOCKET OtherSocket
)
{
    sprintf_s(Buffer, BUFFSIZE, Message, OtherSocket);
    return send(TargetSocket, Buffer, strlen(Buffer), 0);
}

int MessageSender::SendAMessage(SOCKET TargetSocket, const string& Message)
{
    return send(TargetSocket, Message.c_str(), static_cast<int>(Message.size()), 0);
}
