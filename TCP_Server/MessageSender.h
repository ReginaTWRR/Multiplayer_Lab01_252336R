// MessageSender: A class to manage outgoing messages from the server.
#pragma once

#include <WinSock2.h>
#include <string>

#include "Singleton.h"

class MessageSender final : public Singleton<MessageSender>
{
	friend class Singleton<MessageSender>;
public:
	void Init(const SOCKET& ConnectedSocket);
	bool RequestSend(const std::string& Message);

	int Result = 0;		// Return value for function result

private:
	MessageSender() = default;
	~MessageSender() = default;

	const SOCKET* ConnectedSocket{};
};
