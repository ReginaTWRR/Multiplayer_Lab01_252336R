// ConnectionManager: A class to manage client connections within the server.
#pragma once

#define DEFAULT_BUFLEN 1024

#include "Singleton.h"
#include "ClientConnection.h"
#include "CommandManager.h"

const std::string welcomeMsg = "Welcome! Your ID is ###";

class ConnectionManager final : public Singleton<ConnectionManager>
{
	friend Singleton<ConnectionManager>;
public:
	void Init();

	SOCKET TryConnect(const SOCKET& ServerSocket);
	void RunConnection(SOCKET& ConnectedSocket);
	void CloseConnection(SOCKET& ConnectedSocket);

	bool SendAMessage(const SOCKET& destination, const std::string& message);
	bool RequestCloseConnection(SOCKET& ConnectedSocket);

private:
	ConnectionManager();
	~ConnectionManager() = default;

	char        MessageBuffer[DEFAULT_BUFLEN];      // Message buffer to recv from socket
	int         Result = 0;		                    // Return value for function result

	CommandManager* commandMan{};

	bool isDebugging = false;
};
