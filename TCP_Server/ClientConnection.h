// ClientConnection: A class to store and organise data and functions related to
// a single client connection.
#pragma once

#include <WinSock2.h>
#include <string>

struct ClientConnection
{
	SOCKET      ConnectedSocket = INVALID_SOCKET;   // Connected socket from client
	sockaddr_in ClientAddress{};                    // Client address
	int         ClientAddressLen{};                 // Length for client sockaddr_in.
};
