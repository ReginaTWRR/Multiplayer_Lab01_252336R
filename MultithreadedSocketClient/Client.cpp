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
	int i{}, Result{};

	// Receive until the peer closes the connection
	while (1)
	{
		PrintPrompt();

		for (i = 0; i < (DEFAULT_BUFLEN - 1); ++i)
		{
			MessageBuffer[i] = getchar();

			if (MessageBuffer[i] == '\n')
			{
				MessageBuffer[i] = '\0';
				break;
			}
		}

		MessageBuffer[i] = '\0';	// In case '\n' is not encountered in the loop
		BufferLen = i + 1;

		// Before sending the message over, put it into a packet
		Result = SendPacket(MessageBuffer);

		if (Result == -1)
		{
			printf("Send failed: %d\n", WSAGetLastError());

			closesocket(ConnectSocket);
			WSACleanup();

			return;
		}
	}
}

void Client::Exit()
{
	// Close & cleanup
	closesocket(ConnectSocket);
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
	char	MessageBuffer[DEFAULT_BUFLEN];	/// Buffer to recv from socket
	int		Result;							/// Return value for function result

	do
	{
		memset(MessageBuffer, '\0', DEFAULT_BUFLEN);
		Result = recv(ConnectSocket, MessageBuffer, DEFAULT_BUFLEN, 0);

		if (Result > 0)
		{
			if (IsDebugging)
			{
				printf("\n Bytes received: %d\n", Result);
				printf("Message received: ");
			}

			printf("%s\n", MessageBuffer);
		}
		else if (Result == 0)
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

/// <summary>
/// Function to send messages as packets over to the server.
/// </summary>
/// <returns>The total length of the packet. If any error, return -1.</returns>
int Client::SendPacket(char MessageBuffer[])
{
	int Result{};

	char DataBuffer[BUFSIZ]{};		// To be used for adding data
	char PacketBuffer[BUFSIZ]{};	// To be used for encoding data into the packet

	memset(DataBuffer, '\0', BUFSIZ);
	memset(PacketBuffer, '\0', BUFSIZ);

	// Add data to the packet
	Result = PktManager->AddData(DataBuffer, "TXT", MessageBuffer);

	if (Result == -1) return -1;

	// Check if the text entered is a command or a normal message, use the
	// PacketId to demarcate what it is for the server
	const char* PacketId = (MessageBuffer[0] == '/') ? CMD_PACKET_ID : MSG_PACKET_ID;

	// Encode the packet
	Result = PktManager->EncodeData(
		PacketBuffer, BUFSIZ, PacketId, DataBuffer, (int)strlen(DataBuffer)
	);

	if (Result == -1) return -1;

	// Send the packet over to the server on the connected socket
	int PacketBufferLength = (int)strlen(PacketBuffer);
	Result = send(ConnectSocket, PacketBuffer, PacketBufferLength, 0);

	if (Result == SOCKET_ERROR) return -1;

	if (IsDebugging)
	{
		printf("Bytes sent: %ld\n", Result);
	}

	return PacketBufferLength;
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
