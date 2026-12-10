#include "Server.h"

bool Server::Init(MessageSender* MsgSender, CommandManager* CmdManager)
{
	// Initialise dependencies
	if (!MsgSender || !CmdManager)
	{
		printf("Server: Failed to initialise dependencies.");
		return false;
	}

	this->MsgSender = MsgSender;
	this->CmdManager = CmdManager;

	// Used to return function results
	int Result{};

	// Initialise the session structure array
	for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
	{
		SessionInfo* SessInfo = &SessionList[i];

		memset(SessInfo, '\0', sizeof(struct SessionInfo));
		SessInfo->Socket = INVALID_SOCKET;
	}

	// Initialise Winsock
	Result = WSAStartup(MAKEWORD(2, 2), &WsaData);

	if (Result != NO_ERROR)
	{
		printf("Error at WSAStartUp()\n");
		return false;
	}
	else
	{
		printf("WSAStartup success.");
	}

	// Create a socket for listening for incoming connection requests
	ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (ListenSocket == INVALID_SOCKET)
	{
		printf("Socket function failed with error: %d\n", WSAGetLastError());
		WSACleanup();
		return false;
	}
	else
	{
		printf("Socket creation success.\n");
	}

	// The sockaddr_in structure specifies the address family,
	// IP address, and port for the socket that is being bound.
	ServerAddress.sin_family = AF_INET;
	ServerAddress.sin_port = htons(DEFAULT_PORT);
	ServerAddress.sin_addr.s_addr = htonl(INADDR_ANY);

	// Bind the socket
	Result = bind(
		ListenSocket, (SOCKADDR*)&ServerAddress, sizeof(ServerAddress)
	);

	if (Result == SOCKET_ERROR)
	{
		printf("Bind failed with error: %d\n", WSAGetLastError());

		closesocket(ListenSocket);
		WSACleanup();

		return false;
	}
	else
	{
		printf("Bind returned success.\n");
	}

	// Listen for incoming connection requests on the created socket
	Result = listen(ListenSocket, SOMAXCONN);

	if (Result == SOCKET_ERROR)
	{
		printf("Listen function failed with error: %d\n", WSAGetLastError());
		return false;
	}

	printf("Listening on socket...\n");

	// Initialise the command manager
	CmdManager->Init();

	return true;
}

void Server::Run()
{
	int SessionId{};

	// Main loop
	do
	{
		// Create a socket for accepting incoming requests
		printf("Waiting for client to connect...\n");

		ClientAddressLen = sizeof(ClientAddress);

		// Accept the connection
		ClientSocket = accept(
			ListenSocket, (struct sockaddr*)&ClientAddress, &ClientAddressLen
		);

		if (ClientSocket == INVALID_SOCKET)
		{
			printf("Accept failed with error: %d\n", WSAGetLastError());

			closesocket(ListenSocket);
			WSACleanup();

			return;
		}

		// Add the new session to our SessionList
		SessionId = AddNewSession(ClientSocket);

		if (SessionId == -1)
		{
			printf("Session list is full.\n");
			closesocket(ClientSocket);
			continue;
		}

		SessionInfo* SessInfo = &SessionList[SessionId];
		HANDLE* hThread = &SessInfo->hThread;

		printf(
			"Client connected. IP Address: %d.%d.%d.%d, Port Number: %d, SessionIndex: %d\n",
			ClientAddress.sin_addr.S_un.S_un_b.s_b1,
			ClientAddress.sin_addr.S_un.S_un_b.s_b2,
			ClientAddress.sin_addr.S_un.S_un_b.s_b3,
			ClientAddress.sin_addr.S_un.S_un_b.s_b4,
			ntohs(ClientAddress.sin_port),
			SessionId
		);

		// Send the initiation message to the client
		int Result = MsgSender->SendInitiation(SessionList, ClientSocket);

		if (Result == SOCKET_ERROR)
		{
			printf("Send failed: %d\n", WSAGetLastError());
			CloseSession(SessionId);
			return;
		}

		// Create thread for new connected session
		ThreadContext* Ctx = new ThreadContext{
			this, SessionId
		};

		*hThread = CreateThread(
			NULL, 0,
			RecvThread,				// Thread function
			Ctx,					// Passing argument
			0, &SessInfo->dwThreadID
		);

		// If the function fails, the return value is NULL
		if (*hThread == NULL)
		{
			printf("Create thread failed with error: %d", WSAGetLastError());
			CloseSession(SessionId);
			delete Ctx;
		}
	} while (1);
}

void Server::Exit() const
{
	// Close an existing socket
	closesocket(ListenSocket);

	// Terminate use of the Winsock 2 DLL (Ws2_32.dll)
	WSACleanup();
}

bool Server::RequestCloseClient(ClientContext* Ctx)
{
	SOCKET SenderSocket = SessionList[Ctx->SessionId].Socket;

	// Check if the client has a valid session in the server
	if (IsSocketConnected(SenderSocket) == -1)
	{
		MsgSender->SendAMessage(
			SenderSocket,
			"<Failed to quit the server.>\n"
		);

		return false;
	}

	// Send quit message to clients
	MsgSender->SendQuit(Ctx);

	// Disable sends and receives on this socket (CloseSession() is called on
	// the DoRecv() thread)
	shutdown(SenderSocket, SD_BOTH);

	return true;
}

int Server::IsSocketConnected(SOCKET Socket)
{
	if (Socket == INVALID_SOCKET) return -1;

	for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
	{
		// There is currently a session using this socket
		if (SessionList[i].Socket == Socket) return i;
	}

	return -1;
}

int Server::AddNewSession(SOCKET NewSocket)
{
	int SessionId{};

	for (SessionId = 0; SessionId < MAX_SESSION_LIMIT; ++SessionId)
	{
		SessionInfo* SessInfo = &SessionList[SessionId];
		SOCKET SessionSocket = SessInfo->Socket;

		// Find the empty slot
		if (SessionSocket == INVALID_SOCKET)
		{
			// Initialise the critical section
			InitializeCriticalSection(&SessInfo->cs_SessionList);

			SessInfo->Socket = NewSocket;
			SessInfo->MessageSize = 0;

			// More information for Session

			return SessionId;
		}
	}

	return -1; // SessionList is FULL!
}

void Server::CloseSession(int SessionId)
{
	SessionInfo* SessInfo = &SessionList[SessionId];
	SOCKET SessionSocket = SessInfo->Socket;

	// Close an existing socket
	closesocket(SessionSocket);

	// Delete critical section
	// (Release all resources owned by the critical section object)
	DeleteCriticalSection(&SessInfo->cs_SessionList);

	printf(
		"Connection closed. SessionIndex: %d, hThread: %p, ThreadID: %lu\n",
		SessionId, SessInfo->hThread, SessInfo->dwThreadID
	);

	// Reset the structure data
	memset(SessInfo, '\0', sizeof(struct SessionInfo));
	SessInfo->Socket = INVALID_SOCKET;
}

/// <summary>
/// Must be static to match the LPTHREAD_START_ROUTINE of the CreateThread
/// function. Calls DoRecv().
/// </summary>
DWORD WINAPI Server::RecvThread(void* arg)
{
	ThreadContext* Ctx = (ThreadContext*)arg;
	Server* Srv = Ctx->Srv;
	int SessionId = Ctx->SessionId;

	delete Ctx;

	Srv->DoRecv(SessionId);

	return 0;
}

/// <summary>
/// Function that does the actual work for the RecvThread as it has access to class
/// parameters.
/// </summary>
void Server::DoRecv(int SessionId)
{
	int RecvResult{};
	char RecvBuffer[DEFAULT_BUFLEN]{};

	SessionInfo* SessInfo = &SessionList[SessionId];
	SOCKET SessionSocket = SessInfo->Socket;
	char* SessionMessageBuffer = SessInfo->MessageBuffer;

	printf(
		"New thread created for SessionIndex: %d, hThread: %p, ThreadID: %lu\n",
		SessionId, SessInfo->hThread, SessInfo->dwThreadID
	);

	while (1)
	{
		// Receive and echo the message until the peer closes the connection
		RecvResult = recv(
			SessionSocket, RecvBuffer, DEFAULT_BUFLEN, 0
		);

		if (RecvResult > 0)
		{
			// Copy the RecvBuffer into Session Buffer
			EnterCriticalSection(&SessInfo->cs_SessionList);

			memcpy(
				&SessionMessageBuffer[0],
				&RecvBuffer, RecvResult
			);

			SessInfo->MessageSize = RecvResult;

			LeaveCriticalSection(&SessInfo->cs_SessionList);

			printf(
				"Received from SessionIndex: %d, hThread: %p, ThreadID: %lu\n",
				SessionId, SessInfo->hThread, SessInfo->dwThreadID
			);
			
			ReportBytesBufferReceived(RecvResult, RecvBuffer);

			// TODO: Process the packet
		}
		else if (RecvResult == 0)
		{
			printf("Connection closed\n");
			break;
		}
		else
		{
			printf("Recv failed: %d\n", WSAGetLastError());
			break;
		}

		// Check if we received a command from the client
		ClientContext* Ctx = new ClientContext{
			SessionList, SessionId, RecvBuffer, strlen(RecvBuffer)
		};
		Command* Cmd = CmdManager->CheckReceivedCommand(Ctx);

		if (Cmd != nullptr)
		{
			Cmd->Execute(Ctx);

			delete Ctx;
			Ctx = nullptr;
		}
		else
		{
			// This is just a normal message. Broadcast it to all clients
			ClientContext* Ctx = new ClientContext{
				SessionList, SessionId, RecvBuffer, strlen(RecvBuffer)
			};

			if (!MsgSender->SendBroadcast(Ctx))
			{
				printf("Send failed: %d\n", WSAGetLastError());
				break;
			}
		}
	}

	// Close the session
	CloseSession(SessionId);
}

void Server::ReportBytesBufferReceived(int MessageSize, char MessageBuffer[])
{
	printf(
		"Bytes received: %d\n",
		MessageSize
	);

	printf(
		"Buffer received: %s\n",
		MessageBuffer
	);
}
