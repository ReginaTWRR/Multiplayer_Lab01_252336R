#include "Client.h"

bool Client::Init(PacketManager* PktManager, ConsoleController* ConController)
{
	// Initialise dependencies
	if (!PktManager || !ConController)
	{
		printf("Client: Failed to initialise dependencies.");
		return false;
	}

	this->PktManager = PktManager;
	this->ConController = ConController;

	// Return value for function result
	int Result{};

	// Initiate use of the Winsock Library by a process
	Result = WSAStartup(MAKEWORD(2, 2), &WsaData);

	if (Result != NO_ERROR)
	{
		printf("WSAStartup failed: %d\n", Result);
		return false;
	}

	// Create a new socket for application
	ConnectSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (ConnectSocket == INVALID_SOCKET)
	{
		printf("Error at socket(): %ld\n", WSAGetLastError());
		WSACleanup();
		return false;
	}

	// The sockaddr_in structure specifies the address family,
	// IP address, and port of the server to be connected to.
	ServerAddress.sin_family = AF_INET;
	// Connecting to local machine. "127.0.0.1" is the loopback address.
	ServerAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
	ServerAddress.sin_port = htons(DEFAULT_PORT);

	// Establish a connection to a specified socket
	Result = connect(
		ConnectSocket, (SOCKADDR*)&ServerAddress, sizeof(ServerAddress)
	);

	if (Result == SOCKET_ERROR)
	{
		printf("Unable to connect to server: %ld\n", WSAGetLastError());
		closesocket(ConnectSocket);
		WSACleanup();
		return false;
	}

	printf("Connected to the server.\n");

	// Create thread for receive message
	hThread = CreateThread(
		NULL, 0,
		RecvThread,	// Thread function
		this,		// Passing argument
		0, &dwThreadId
	);

	if (IsDebugging)
	{
		printf("RecvThread created. Handle[%p], ThreadID[%lu]\n", hThread, dwThreadId);
		PktManager->TestInput();
	}

	return true;
}

void Client::Run()
{
	char RawBuffer[BUFSIZ]{};
	memset(RawBuffer, '\0', BUFSIZ);

	// Receive until the peer closes the connection
	while (ShouldRun)
	{
		int Result{};

		PrintPrompt();

		memset(RawBuffer, '\0', BUFSIZ);

		int i{};
		for (i = 0; i < (BUFSIZ - 1); ++i)
		{
			RawBuffer[i] = getchar();
			if (RawBuffer[i] == '\n') break;
		}

		RawBuffer[i] = '\0';	// In case '\n' is not encountered in the loop

		// Before sending the message over, put it into a packet
		string PacketId{};

		if (IsAnsweringQuery)
		{
			PacketId = QRYANS_PACKET_ID;
		}
		else if (RawBuffer[0] == '/')
		{
			PacketId = CMD_PACKET_ID;
		}
		else
		{
			PacketId = MSG_PACKET_ID;
		}

		vector<PacketData> Datas = {
			PacketData{ TXT_DATA_NAME, RawBuffer, DataType::String }
		};

		Result = PktManager->SendPacket(ConnectSocket, PacketId.c_str(), Datas);

		if (Result == -1)
		{
			printf("Send failed: %d\n", WSAGetLastError());
			break;
		}

		if (IsDebugging)
		{
			printf("Bytes sent: %ld\n", Result);
		}
	}
}

void Client::Exit() const
{
	if (hThread)
	{
		shutdown(ConnectSocket, SD_BOTH);	// Disable sends and recvs on this socket

		// Wait for the thread to be ready to be closed (i.e. In its signaled state)
		// INFINITE means the function will return only when the object is signaled
		WaitForSingleObject(hThread, INFINITE);

		CloseHandle(hThread);
	}

	// Close an existing socket
	closesocket(ConnectSocket);

	// Terminate use of the Winsock 2 DLL (Ws2_32.dll)
	WSACleanup();
}

/// <summary>
/// Must be static to match the LPTHREAD_START_ROUTINE of the CreateThread
/// function. Calls DoRecv().
/// </summary>
DWORD WINAPI Client::RecvThread(void* arg)
{
	Client* Clt = (Client*)arg;
	Clt->DoRecv();
	return 0;
}

/// <summary>
/// Function that does the actual work for the RecvThread as it has access to class
/// parameters.
/// </summary>
void Client::DoRecv()
{
	do
	{
		// Process the packet received from the server
		int RecvResult = PktManager->RecvPackets(ConnectSocket);

		if (RecvResult > 0)
		{
			if (IsDebugging)
			{
				printf("\n Bytes received: %d\n", RecvResult);
				printf("Message received: ");
			}

			Packet Pkt{};

			while (PktManager->UsePacket(Pkt))
			{
				bool bResult = InterpretPacket(Pkt);
				if (!bResult) break;
			}
		}
		else if (RecvResult == 0)
		{
			ConController->SlowPrint("<Disconnected from server.>\n");
			break;
		}
		else
		{
			printf("Recv failed: %d\n", WSAGetLastError());
			break;
		}

		PrintPrompt();
	} while (1);

	ShouldRun = false;

	// Simulate the Enter key being pressed (Get past the getchar() call in Run())
	INPUT_RECORD Inp{};
	Inp.EventType = KEY_EVENT;
	Inp.Event.KeyEvent.bKeyDown = true;
	Inp.Event.KeyEvent.wRepeatCount = 1;
	Inp.Event.KeyEvent.wVirtualKeyCode = VK_RETURN;
	Inp.Event.KeyEvent.uChar.AsciiChar = '\r';

	DWORD Written{};
	WriteConsoleInputA(GetStdHandle(STD_INPUT_HANDLE), &Inp, 1, &Written);
}

bool Client::InterpretPacket(const Packet& Pkt)
{
	// Check if the raw buffer received is a query or some normal info
	const char* PktId = Pkt.PacketId.c_str();
	const char* Message = Pkt.RawBuffer.c_str();

	// The text is a query
	if (strstr(PktId, QRY_PACKET_ID))
	{
		// Highlight the text in yellow
		ConController->SetColor(COLOR_YELLOW);
		printf("<%s>\n\n", Message);
		ConController->SetColor();

		IsAnsweringQuery = true;
	}
	// The text indicates that the previous query answer was ok
	else if (strstr(PktId, ANSOK_PACKET_ID))
	{
		// Highlight the text in blue
		ConController->SetColor(COLOR_BLUE);
		printf("<%s>\n\n", Message);
		ConController->SetColor();

		IsAnsweringQuery = false;
	}
	// The text is info
	else if (strstr(PktId, INF_PACKET_ID))
	{
		// Just show it on the console normally
		printf("<%s>\n\n", Message);
	}
	// The text is a signal that we should clear the console screen
	else if (strstr(PktId, CLS_PACKET_ID))
	{
		// Clear screen
		system("cls");
	}
	// The text is not a packet type that the client recognises
	else
	{
		return false;
	}

	return true;
}

void Client::PrintPrompt() const
{
	if (IsDebugging)
	{
		printf("Enter messages: ");
	}
	else
	{
		printf(">");
	}
}
