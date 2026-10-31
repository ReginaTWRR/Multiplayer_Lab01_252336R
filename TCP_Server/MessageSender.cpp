#include "MessageSender.h"

void MessageSender::Init(const SOCKET& ConnectedSocket)
{
    this->ConnectedSocket = &ConnectedSocket;
}

bool MessageSender::RequestSend(const std::string& Message)
{
    int MessageLength = Message.length();
    Result = send(*ConnectedSocket, Message.c_str(), MessageLength, 0);

    if (Result == SOCKET_ERROR)
    {
        printf("Send failed: %d\n", WSAGetLastError());
        return false;
    }

    return true;
}
