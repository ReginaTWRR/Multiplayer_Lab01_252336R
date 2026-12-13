#include "Server.h"
#include <conio.h>

bool Server::Init(
	PacketManager* PktManager,
	MessageSender* MsgSender,
	QueryManager* QryManager,
	CommandManager* CmdManager
)
{
	// Initialise dependencies
	if (!PktManager || !MsgSender || !QryManager || !CmdManager)
	{
		printf("Server: Failed to initialise dependencies.");
		return false;
	}

	this->PktManager = PktManager;
	this->MsgSender = MsgSender;
	this->QryManager = QryManager;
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

	return true;
}

void Server::Run()
{
	int iResult{};
	bool bResult{};

	int SessionId{};

	// Create a socket for accepting incoming requests
	printf("Waiting for client to connect... (Press ESC to quit)\n");

	// Main loop
	do
	{
		// Check if we should quit the program
		if (_kbhit())
		{
			char key = _getch();
			
			if (key == 0x1b)
			{
				printf("Escape key press detected. Quitting the program...");
				break;
			}
		}

		// Filter client sockets to see which ones are ready to read and write
		FD_ZERO(&ReadFds);
		FD_SET(ListenSocket, &ReadFds);

		Timeout.tv_sec = 5.f;
		Timeout.tv_usec = 0.f;

		iResult = select(0, &ReadFds, nullptr, nullptr, &Timeout);

		if (iResult == 0)
		{
			// So that we can check the ESC key again
			continue;
		}
		else if (iResult == SOCKET_ERROR)
		{
			printf("Select failed with error: %d\n", WSAGetLastError());
			break;
		}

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
		iResult = MsgSender->SendInitiation(SessionList, ClientSocket);

		if (iResult == SOCKET_ERROR)
		{
			printf("Send failed: %d\n", WSAGetLastError());
			CloseSession(SessionId);
			return;
		}

		// Send the chatroom query to the client
		ClientContext* CltContext = new ClientContext{
			SessionList, SessionId, "", 0
		};

		bResult = QryManager->SendQuery(QueryType::ChatroomJoin, CltContext);

		delete CltContext;	CltContext = nullptr;

		if (bResult == false)
		{
			printf("Send failed: %d\n", WSAGetLastError());
			CloseSession(SessionId);
			return;
		}

		// Create thread for new connected session
		ThreadContext* TrdContext = new ThreadContext{
			this, SessionId
		};

		*hThread = CreateThread(
			NULL, 0,
			RecvThread,					// Thread function
			TrdContext,					// Passing argument
			0, &SessInfo->dwThreadID
		);

		// If the function fails, the return value is NULL
		if (*hThread == NULL)
		{
			printf("Create thread failed with error: %d", WSAGetLastError());
			delete TrdContext;	TrdContext = nullptr;
			CloseSession(SessionId);
		}
	} while (1);

	// Close the connected clients
	HANDLE HThreads[MAX_SESSION_LIMIT]{};	// For collecting the client threads

	for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
	{
		HThreads[i] = SessionList[i].hThread;

		SOCKET CurrentSocket = SessionList[i].Socket;
		if (CurrentSocket == INVALID_SOCKET) continue;

		shutdown(CurrentSocket, SD_BOTH);	// Disable sends and recvs on this socket
	}

	for (HANDLE HThread : HThreads)
	{
		if (HThread)
		{
			// Wait for the thread to be ready to be closed (i.e. In its signaled state)
			// INFINITE means the function will return only when the object is signaled
			WaitForSingleObject(HThread, INFINITE);

			CloseHandle(HThread);
		}
	}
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

	// Disable sends and recvs on this socket (CloseSession() is called on the
	// DoRecv() thread)
	shutdown(SenderSocket, SD_BOTH);

	return true;
}

int Server::IsSocketConnected(SOCKET Socket) const
{
	if (Socket == INVALID_SOCKET) return -1;

	for (int i = 0; i < MAX_SESSION_LIMIT; ++i)
	{
		// There is currently a session using this socket
		if (SessionList[i].Socket == Socket) return i;
	}

	return -1;
}

int Server::GetClientCount() const
{
	return ClientCount;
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
			++ClientCount;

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

	--ClientCount;
}

/// <summary>
/// Must be static to match the LPTHREAD_START_ROUTINE of the CreateThread
/// function. Calls DoRecv().
/// </summary>
DWORD WINAPI Server::RecvThread(void* arg)
{
	ThreadContext* Ctx = (ThreadContext*)arg;
	Server* Svr = Ctx->Svr;
	int SessionId = Ctx->SessionId;
	delete Ctx;	Ctx = nullptr;

	Svr->DoRecv(SessionId);

	return 0;
}

/// <summary>
/// Function that does the actual work for the RecvThread as it has access to class
/// parameters.
/// </summary>
void Server::DoRecv(int SessionId)
{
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
		// Process the packet received from the client
		int RecvResult = PktManager->RecvPackets(SessionSocket);

		if (RecvResult > 0)
		{
			Packet Pkt{};

			while (PktManager->UsePacket(Pkt))
			{
				EnterCriticalSection(&SessInfo->cs_SessionList);

				// Copy the RawBuffer into SessionMessageBuffer
				memcpy(
					&SessionMessageBuffer[0],
					Pkt.PacketBuffer.data(), RecvResult
				);

				SessInfo->MessageSize = RecvResult;

				LeaveCriticalSection(&SessInfo->cs_SessionList);

				printf(
					"Received from SessionIndex: %d, hThread: %p, ThreadID: %lu\n",
					SessionId, SessInfo->hThread, SessInfo->dwThreadID
				);

				ReportBytesBufferReceived(Pkt.PacketBuffer);

				ClientContext* Ctx = new ClientContext{
					SessionList, SessionId, Pkt.RawBuffer.c_str(), Pkt.RawBuffer.size()
				};

				bool bResult = InterpretPacket(Pkt, Ctx);

				delete Ctx;	Ctx = nullptr;

				if (!bResult) break;
			}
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
	}

	// Close the session
	CloseSession(SessionId);
}

bool Server::InterpretPacket(const Packet& Pkt, ClientContext* Ctx)
{
	// Check if the raw buffer received is a command or a normal message
	bool Result{};

	const char* PktId = Pkt.PacketId.c_str();

	// The text is an answer to a query
	if (strstr(PktId, QRYANS_PACKET_ID))
	{
		// Receive the answer
		Result = QryManager->ReceiveResponse(Ctx);

		if (!Result)
		{
			QryManager->ResendQuery(Ctx);
		}
	}
	// The text is a command
	else if (strstr(PktId, CMD_PACKET_ID))
	{
		// Execute the command
		Command* Cmd = CmdManager->CheckReceivedCommand(Ctx);

		if (Cmd)
		{
			Result = Cmd->Execute(Ctx);
			if (!Result) return false;
		}
	}
	// The text is a message
	else if (strstr(PktId, MSG_PACKET_ID))
	{
		// Broadcast the message to all clients
		Result = MsgSender->SendBroadcast(Ctx);
		
		if (!Result)
		{
			printf("Send failed: %d\n", WSAGetLastError());
			return false;
		}
	}
	// The text is not a packet type that the server recognises
	else
	{
		return false;
	}

	return true;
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

void Server::ReportBytesBufferReceived(const string& MessageBuffer) const
{
	printf("Bytes received: %zu\n", MessageBuffer.size());
	printf("Buffer received: %s\n", MessageBuffer.c_str());
}
