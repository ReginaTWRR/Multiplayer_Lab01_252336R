#pragma once

#include <WinSock2.h>
#include "Chatroom.h"

#define DEFAULT_BUFLEN      8192
#define MAX_SESSION_LIMIT   100
#define BUFFSIZE            1024

struct SessionInfo {
    SOCKET              Socket;                        /// Socket Handle
    char                IPAddress[16];                 /// IP Address, ‘xxx.xxx.xxx.xxx’
    char                MessageBuffer[DEFAULT_BUFLEN]; /// Message buffer
    int                 MessageSize;                   /// Message size in the buffer
    HANDLE              hThread;
    DWORD               dwThreadID;                    // unsigned long
    CRITICAL_SECTION    cs_SessionList;
    // more information, what you need for your server.
    Chatroom*           ActiveChatroom{ nullptr };
};
