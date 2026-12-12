#include "Client.h"

bool Client::Init(PacketManager* PktManager, ConsolePrinter* ConPrinter)
{
	// Initialise dependencies
	if (!PktManager || !ConPrinter)
	{
		printf("Client: Failed to initialise dependencies.");
		return false;
	}

	this->PktManager = PktManager;
	this->ConPrinter = ConPrinter;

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
		0, &dwThreadID
	);

	if (IsDebugging)
	{
		printf("RecvThread created. Handle[%p], ThreadID[%lu]\n", hThread, dwThreadID);
		PktManager->TestInput();
	}

	return true;
}

void Client::Run()
{
	char RawBuffer[BUFSIZ]{};
	memset(RawBuffer, '\0', BUFSIZ);

	// Receive until the peer closes the connection
	while (1)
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
		const char* PacketId = (RawBuffer[0] == '/') ?
								CMD_PACKET_ID : MSG_PACKET_ID;

		vector<PacketData> Datas = {
			PacketData{ TXT_DATA_NAME, RawBuffer, DataType::String }
		};

		Result = PktManager->SendPacket(ConnectSocket, PacketId, Datas);

		if (Result == -1)
		{
			printf("Send failed: %d\n", WSAGetLastError());

			closesocket(ConnectSocket);
			WSACleanup();

			return;
		}

		if (IsDebugging)
		{
			printf("Bytes sent: %ld\n", Result);
		}
	}
}

void Client::Exit() const
{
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
	char RawBuffer[BUFSIZ]{};
	char PacketId[MAX_PACKET_ID_SIZE]{};

	memset(RawBuffer, '\0', BUFSIZ);
	memset(PacketId, '\0', MAX_PACKET_ID_SIZE);

	vector<PacketData> Datas{};

	do
	{
		// Process the packet received from the server
		int RecvResult = PktManager->RecvPacket(
			ConnectSocket, RawBuffer, Datas, PacketId
		);

		if (RecvResult > 0)
		{
			if (IsDebugging)
			{
				printf("\n Bytes received: %d\n", RecvResult);
				printf("Message received: ");
			}

			printf("%s\n", RawBuffer);
		}
		else if (RecvResult == 0)
		{
			ConPrinter->SlowPrint("<Disconnected from server.>\n");
			break;
		}
		else
		{
			printf("Recv failed: %d\n", WSAGetLastError());
			break;
		}

		PrintPrompt();
	} while (1);

	// Close the thread
	Exit();
	ExitProcess(0);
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
