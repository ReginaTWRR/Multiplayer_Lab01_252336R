#include "Client.h"

Client::Client(PacketManager* PktManager, ConsolePrinter* ConPrinter)
	: PktManager{ PktManager }, ConPrinter{ ConPrinter }
{
}

bool Client::Init()
{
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


		// Send and receive the data on a connected socket
		Result = send(ConnectSocket, MessageBuffer, BufferLen, 0);

		if (Result == SOCKET_ERROR)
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

void Client::PrintPrompt()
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
