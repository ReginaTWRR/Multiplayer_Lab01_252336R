#pragma once

struct SessionInfo {
    SOCKET           Socket;                        /// Socket Handle
    char             IPAddress[16];                 /// IP Address, ‘xxx.xxx.xxx.xxx’
    char             MessageBuffer[DEFAULT_BUFLEN]; /// Message buffer
    int              MessageSize;                   /// Message size in the buffer
    HANDLE           hThread;
    DWORD            dwThreadID;                    // unsigned long
    CRITICAL_SECTION cs_SessionList;
    // more information, what you need for your server.
};

extern SessionInfo SessionList[MAX_SESSION_LIMIT];
