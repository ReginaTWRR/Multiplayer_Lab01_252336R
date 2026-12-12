#include "MultiplexingServer.h"

bool MultiplexingServer::Init(int Port)
{
	// Assign the port with the one passed in from main()
	this->Port = Port;

	// Get references
	msgBroadcaster = &MessageBroadcaster::GetInstance();

	// Startup WSA
	if (WSAStartup(MAKEWORD(2, 2), &WsaData) != 0)
	{
		printf("MultiplexingServer: WSAStartup() error!\n");
		return false;
	}

	// Setup the server socket and address
	ServerSocket = socket(AF_INET, SOCK_STREAM, 0);

	if (ServerSocket == INVALID_SOCKET)
	{
		printf("MultiplexingServer: socket() error!\n");
		return false;
	}

	ServerAddr.sin_family = AF_INET;
	ServerAddr.sin_port = htons(Port);
	ServerAddr.sin_addr.s_addr = htonl(INADDR_ANY);

	// Bind the socket and address
	Result = bind(ServerSocket, (SOCKADDR*)&ServerAddr, sizeof(ServerAddr));

	if (Result == SOCKET_ERROR)
	{
		printf("MultiplexingServer: bind() error!\n");
		return false;
	}

	// Listen for client connection requests
	Result = listen(ServerSocket, 5);

	if (Result == SOCKET_ERROR)
	{
		printf("MultiplexingServer: listen() error!\n");
		return false;
	}

	// Clear the fd_set and add the socket to it
	FD_ZERO(&ReadFds);
	FD_SET(ServerSocket, &ReadFds);

	return true;
}

void MultiplexingServer::Run()
{
	while (true)
	{
		TempFds = ReadFds;
		Timeout.tv_sec = 5;
		Timeout.tv_usec = 0;

		// Filter client sockets to see which ones are ready to read and write
		Result = select(0, &TempFds, 0, 0, &Timeout);

		if (Result == SOCKET_ERROR)
		{
			// select() function returned error
			printf("MultiplexingServer: select() error!\n");
			return;
		}
		else if (Result == 0)
		{
			// select() function returned by timeout
			printf("MultiplexingServer: select() returned by timeout\n");
		}
		else if (Result <= 0)
		{
			printf("MultiplexingServer: select() returned error!\n");
		}
		else
		{
			for (Index = 0; Index < TempFds.fd_count; ++Index)
			{
				SOCKET CurrentSocket = TempFds.fd_array[Index];

				if (CurrentSocket == ServerSocket)
				{
					// New connection requested by new client
					ClientSocket = accept(
						ServerSocket, (SOCKADDR*)&ClientAddr, &ClientLen
					);

					FD_SET(ClientSocket, &ReadFds);

					printf(
						"New client accepted: Socket handle [%llu]\n",
						ClientSocket
					);

					// Send initiation messages
					msgBroadcaster->SendInitiationMessages(ReadFds, ClientSocket);
				}
				else
				{
					// Something to read from socket
					// Reset the entire message to 0
					memset(Message, '\0', BUFFSIZE);

					Result = recv(CurrentSocket, Message, BUFFSIZE, 0);

					if (Result == 0)
					{
						// Connection closed message has arrived
						sprintf_s(
							Message,
							"Connection closed: Socket handle [%llu]\n",
							CurrentSocket
						);

						CloseConnection(CurrentSocket, Message);
					}
					else if (Result <= 0)
					{
						// recv() function returned error
						sprintf_s(
							Message,
							"Exceptional error: Socket handle [%llu]",
							CurrentSocket
						);

						CloseConnection(CurrentSocket, Message);
					}
					else
					{
						// Message received
						if (Message[0] == '/')
						{
							msgBroadcaster->WhisperToOne(
								ReadFds, Message, Result, ClientSocket
							);
						}
						else
						{
							msgBroadcaster->SendToAll(ReadFds, Message, Result);
						}
					}
				}
			}
		}
	}
}

void MultiplexingServer::Exit()
{
	WSACleanup();
}

SOCKET MultiplexingServer::FindSocketWithSessionID(char SessionID[])
{
	// Find the target socket
	for (u_int i = 1; i < ReadFds.fd_count; ++i)
	{
		SOCKET CurrentSocket = ReadFds.fd_array[i];

		// Check if this is the socket that we are looking for
		if (CurrentSocket == atoi(SessionID))
		{
			return CurrentSocket;
		}
	}

	// Failed to find the socket, just return an invalid socket
	return -1;
}

void MultiplexingServer::CloseConnection(SOCKET TargetSocket, const char* CloseMessage)
{
	closesocket(TargetSocket);
	printf("MultiplexingServer: %s", CloseMessage);
	FD_CLR(TargetSocket, &ReadFds);
}
