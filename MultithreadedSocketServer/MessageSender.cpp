#include "MessageSender.h"
#include "Server.h"

bool MessageSender::Init(Server* Svr, PacketManager* PktManager)
{
    // Initialise dependencies
    if (!Svr || !PktManager)
    {
        printf("MessageSender: Failed to initialise dependencies.");
        return false;
    }

    this->Svr = Svr;
    this->PktManager = PktManager;

    return true;
}

int MessageSender::SendInitiation(
    SessionInfo SessionList[], SOCKET ClientSocket
)
{
    if (SendWelcome(ClientSocket) == SOCKET_ERROR)
    {
        return SOCKET_ERROR;
    }

    if (SendInfoNotice(SessionList, ClientSocket) == SOCKET_ERROR)
    {
        return SOCKET_ERROR;
    }

    return 1;
}

bool MessageSender::SendBroadcast(ClientContext* Ctx)
{
    bool IsSuccess{ true };

    SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;

    string BroadcastedMessage = string(
        Ctx->MessageBuffer, Ctx->MessageBufferLength
    );
    string BroadcastMessage = "CHAT: [" + to_string(SenderSocket) +
                                "] " + BroadcastedMessage;

    int Result{};

    // Send out the broadcast
    Result = SendABroadcast(Ctx->SessionList, BroadcastMessage);
    if (Result == SOCKET_ERROR) IsSuccess = false;

    if (!IsSuccess)
    {
        // Send the failure message
        SendAMessage(SenderSocket, "Failed to send broadcast.");
    }

    return IsSuccess;
}

bool MessageSender::SendWhisper(ClientContext* Ctx)
{
    int Result{};

    WhisperParts Parts{};

    SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;

    // Parse the command
    if (!ParseWhisperCommand(
        string(Ctx->MessageBuffer, Ctx->MessageBufferLength), Parts
    ))
    {
        SendAMessage(SenderSocket, "Failed to whisper.");
        return false;
    }

    SOCKET TargetSocket = Parts.TargetSocket;
    const string* WhisperedMessage = &Parts.Message;

    string WhisperMessage = "Sender " + to_string(SenderSocket) +
                            " sent: " + *WhisperedMessage;

    // Check whether we have sent the whisper message successfully
    bool IsSuccess = (
        (Svr->IsSocketConnected(TargetSocket) != -1) &&
        SendAMessage(TargetSocket, WhisperMessage)
    );

    // Report the result to the sender
    string ResultMessage{};

    if (IsSuccess)
    {
        // Send the success message
        ResultMessage = "Message sent to " + to_string(TargetSocket) + ".";
    }
    else
    {
        // Send the failure message
        ResultMessage = "Failed to whisper to " + to_string(TargetSocket) + ".";
    }

    SendAMessage(SenderSocket, ResultMessage);

    return IsSuccess;
}

bool MessageSender::SendUserList(ClientContext* Ctx)
{
    SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;

    string Message = "\n***** User List *****\nTotal: " +
                        to_string(Svr->GetClientCount()) + "\n\n";

    // Loop through all connected clients and print out their SessionIds
    for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
    {
        SOCKET CurrentSocket = Ctx->SessionList[i].Socket;
        if (CurrentSocket == INVALID_SOCKET) continue;
        
        Message += "      [" + to_string(CurrentSocket) + "]";

        // If this is the client's socket, point it out to them
        if (CurrentSocket == SenderSocket)
        {
            Message += " <--- This is you";
        }

        Message += "\n";
    }

    Message += "\n***** End of List *****\n";

    SendAMessage(SenderSocket, Message);

    return true;
}

bool MessageSender::SendClearConsole(ClientContext* Ctx)
{
    SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;
    SendAMessage(SenderSocket, "", CLS_PACKET_ID);
    return true;
}

/// <summary>
/// This function is called from the Server's RequestCloseClient()
/// </summary>
bool MessageSender::SendQuit(ClientContext* Ctx)
{
    SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;

    // Send the server's approval message to the sender
    string ResultMessage = "Request approved, quitting the server...";
    SendAMessage(SenderSocket, ResultMessage);

    // Let other clients know that someone has just left
    string QuitMessage = "[" + to_string(SenderSocket) +
                            "] has left the server. Goodbye!";
    SendABroadcast(Ctx->SessionList, QuitMessage);

    return true;
}

int MessageSender::SendAMessage(
    SOCKET TargetSocket, const string& Message, const char* PacketId
)
{
    if (TargetSocket == INVALID_SOCKET) return -1;

    vector<PacketData> Datas = {
        PacketData{ TXT_DATA_NAME, Message.c_str(), DataType::String }
    };

    return PktManager->SendPacket(TargetSocket, PacketId, Datas);
}

/// <summary>
/// Function to send a message to all clients.
/// </summary>
/// <returns>0 if success, SOCKET_ERROR if an error was encountered.</returns>
int MessageSender::SendABroadcast(const SessionInfo* SessionList, const string& Message)
{
    int Result{};

    // Loop through all connected clients and send them the message
    for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
    {
        SOCKET CurrentSocket = SessionList[i].Socket;
        if (CurrentSocket == INVALID_SOCKET) continue;

        Result = SendAMessage(CurrentSocket, Message);
        if (Result == SOCKET_ERROR) return Result;
    }

    return 0;
}

/// <summary>
/// Function to send a message to all clients.
/// </summary>
/// <returns>0 if success, SOCKET_ERROR if an error was encountered.</returns>
int MessageSender::SendABroadcast(ClientContext* Ctx, const string& Message)
{
    // TODO: Fix this, it doesn't work

    int Result{};

    // Loop through all connected clients in the chatroom and send them the message
    SessionInfo& Session = Ctx->SessionList[Ctx->SessionId];
    vector<SessionInfo>* Clients = Session.ActiveChatroom->GetClientsList();

    for (const SessionInfo& Client : *Clients)
    {
        if (Client.Socket == INVALID_SOCKET) continue;

        Result = SendAMessage(Client.Socket, Message);
        if (Result == SOCKET_ERROR) return Result;
    }

    return 0;
}

int MessageSender::SendWelcome(SOCKET ClientSocket)
{
    string WelcomeMessage = "Welcome to my Multithreaded Server! "
                            "Your Session ID is [" + to_string(ClientSocket) +
                            "]. Type /help for a list of available commands.";

    return SendAMessage(ClientSocket, WelcomeMessage);
}

int MessageSender::SendInfoNotice(
    SessionInfo SessionList[], SOCKET ClientSocket
)
{
    int Result = 1;

    string InfoMessage{};
    string NoticeMessage{};

    bool WasInfoMessageSent = false;

    for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
    {
        SOCKET CurrentSocket = SessionList[i].Socket;

        if (CurrentSocket == INVALID_SOCKET) continue;
        // If this is the client's socket, don't need to report. Just continue
        if (CurrentSocket == ClientSocket) continue;

        // Send a message to the new client listing other clients already in the server
        InfoMessage = "Already connected client with Session ID [" +
                        to_string(CurrentSocket) + "].";

        Result = SendAMessage(ClientSocket, InfoMessage);

        if (Result == SOCKET_ERROR)
        {
            return SOCKET_ERROR;
        }

        WasInfoMessageSent = true;

        // Send a message to all other clients to inform them of the new client
        NoticeMessage = "New client has connected. Session ID is [" +
            to_string(ClientSocket) + "].";

        Result = SendAMessage(CurrentSocket, NoticeMessage);

        if (Result == SOCKET_ERROR)
        {
            return SOCKET_ERROR;
        }
    }

    // If the new client joined an empty server, send a message to acknowledge that
    if (!WasInfoMessageSent)
    {
        InfoMessage = "No other connected clients. "
                        "Invite a friend to join the server!";

        if (SendAMessage(ClientSocket, InfoMessage) == SOCKET_ERROR)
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
    int BufferLength = (int)Buffer.size();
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
