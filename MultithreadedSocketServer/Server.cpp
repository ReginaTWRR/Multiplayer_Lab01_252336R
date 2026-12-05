#include "Server.h"

Server::Server(MessageSender* MsgSender, CommandManager* CmdManager)
	: MsgSender{ MsgSender }, CmdManager{ CmdManager }
{
}

bool Server::Init()
{
	// Used to return function results
	int Result{};

	// Initialise the session structure array
	for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
	{
		SessionInfo* SessionID = &SessionList[i];

		memset(SessionID, '\0', sizeof(struct SessionInfo));
		SessionID->Socket = INVALID_SOCKET;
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
	int SessionIndex{};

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
		SessionIndex = AddNewSession(ClientSocket);

		if (SessionIndex == -1)
		{
			printf("Session list is full.\n");
			closesocket(ClientSocket);
			continue;
		}

		SessionInfo* SessionID = &SessionList[SessionIndex];
		HANDLE* hThread = &SessionID->hThread;

		printf(
			"Client connected. IP Address: %d.%d.%d.%d, Port Number: %d, SessionIndex: %d\n",
			ClientAddress.sin_addr.S_un.S_un_b.s_b1,
			ClientAddress.sin_addr.S_un.S_un_b.s_b2,
			ClientAddress.sin_addr.S_un.S_un_b.s_b3,
			ClientAddress.sin_addr.S_un.S_un_b.s_b4,
			ntohs(ClientAddress.sin_port),
			SessionIndex
		);

		// Send the initiation message to the client
		int Result = MsgSender->SendInitiationMessages(SessionList, ClientSocket);

		if (Result == SOCKET_ERROR)
		{
			printf("Send failed: %d\n", WSAGetLastError());
			CloseSession(SessionIndex);
			return;
		}

		// Create thread for new connected session
		ThreadContext* Ctx = new ThreadContext{
			this, SessionIndex
		};

		*hThread = CreateThread(
			NULL, 0,
			RecvThread,				// Thread function
			Ctx,					// Passing argument
			0, &SessionID->dwThreadID
		);

		// If the function fails, the return value is NULL
		if (*hThread == NULL)
		{
			printf("Create thread failed with error: %d", WSAGetLastError());
			CloseSession(SessionIndex);
			delete Ctx;
		}
	} while (1);
}

void Server::Exit()
{
	// Close an existing socket
	closesocket(ListenSocket);

	// Terminate use of the Winsock 2 DLL (Ws2_32.dll)
	WSACleanup();
}

int Server::AddNewSession(SOCKET NewSocket)
{
	int SessionIndex{};

	for (SessionIndex = 0; SessionIndex < MAX_SESSION_LIMIT; ++SessionIndex)
	{
		SessionInfo* SessionID = &SessionList[SessionIndex];
		SOCKET* SessionSocket = &SessionID->Socket;

		// Find the empty slot
		if (*SessionSocket == INVALID_SOCKET)
		{
			// Initialise the critical section
			InitializeCriticalSection(&SessionID->cs_SessionList);

			SessionID->Socket = NewSocket;
			SessionID->MessageSize = 0;

			// More information for Session

			return SessionIndex;
		}
	}

	return -1; // SessionList is FULL!
}

void Server::CloseSession(int SessionIndex)
{
	SessionInfo* SessionID = &SessionList[SessionIndex];
	SOCKET SessionSocket = SessionID->Socket;

	// Close an existing socket
	closesocket(SessionSocket);

	// Delete critical section
	// (Release all resources owned by the critical section object)
	DeleteCriticalSection(&SessionID->cs_SessionList);

	printf(
		"Connection closed. SessionIndex: %d, hThread: %p, ThreadID: %lu\n",
		SessionIndex, SessionID->hThread, SessionID->dwThreadID
	);

	// Reset the structure data
	memset(SessionID, '\0', sizeof(struct SessionInfo));
	SessionID->Socket = INVALID_SOCKET;
}

/// <summary>
/// Must be static to match the LPTHREAD_START_ROUTINE of the CreateThread
/// function. Calls DoRecv().
/// </summary>
DWORD WINAPI Server::RecvThread(void* arg)
{
	ThreadContext* Ctx = (ThreadContext*)arg;
	Server* Srv = Ctx->Srv;
	int SessionIndex = Ctx->SessionIndex;

	delete Ctx;

	Srv->DoRecv(SessionIndex);

	return 0;
}

/// <summary>
/// Function that does the actual work for the RecvThread as it has access to class
/// parameters.
/// </summary>
void Server::DoRecv(int SessionIndex)
{
	int RecvResult{};
	char RecvBuffer[DEFAULT_BUFLEN]{};

	SessionInfo* SessionID = &SessionList[SessionIndex];
	SOCKET* SessionSocket = &SessionID->Socket;
	char* SessionMessageBuffer = SessionID->MessageBuffer;

	printf(
		"New thread created for SessionIndex: %d, hThread: %p, ThreadID: %lu\n",
		SessionIndex, SessionID->hThread, SessionID->dwThreadID
	);

	while (1)
	{
		// Receive and echo the message until the peer closes the connection
		RecvResult = recv(
			*SessionSocket, RecvBuffer, DEFAULT_BUFLEN, 0
		);

		if (RecvResult > 0)
		{
			// Copy the RecvBuffer into Session Buffer
			EnterCriticalSection(&SessionID->cs_SessionList);

			memcpy(
				&SessionMessageBuffer[0],
				&RecvBuffer, RecvResult
			);

			SessionID->MessageSize = RecvResult;

			LeaveCriticalSection(&SessionID->cs_SessionList);

			printf(
				"Received from SessionIndex: %d, hThread: %p, ThreadID: %lu\n",
				SessionIndex, SessionID->hThread, SessionID->dwThreadID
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
		CommandContext* Ctx = new CommandContext{
			*SessionSocket, RecvBuffer, strlen(RecvBuffer)
		};
		Command* Cmd = CmdManager->CheckReceivedCommand(Ctx);

		if (Cmd != nullptr)
		{
			Cmd->Execute(Ctx);
		}
		else
		{
			// Echo same message to client
			if (send(*SessionSocket, RecvBuffer, RecvResult, 0) == SOCKET_ERROR)
			{
				printf("Send failed: %d\n", WSAGetLastError());
				break;
			}
		}

		delete Ctx;
	}

	// Close the session
	CloseSession(SessionIndex);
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
