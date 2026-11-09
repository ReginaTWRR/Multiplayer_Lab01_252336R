// MessageBroadcaster: A class to manage the broadcasting of messages out to clients.
#pragma once

#include <WinSock2.h>
#include <stdio.h>

#define BUFSIZE     1024

#include "Singleton.h"

class MessageBroadcaster final : public Singleton<MessageBroadcaster>
{
	friend class Singleton<MessageBroadcaster>;

public:
	void SendInitiationMessages(const fd_set& ReadFds, SOCKET ClientSocket);
	void SendToAll(const fd_set& ReadFds, char Message[], int MessageLength);
	void WhisperToOne(
		const fd_set& ReadFds,
		char RawMessage[], int RawMessageLength,
		SOCKET ClientSocket
	);

private:
	void SendWelcomeMessage(SOCKET ClientSocket);
};
