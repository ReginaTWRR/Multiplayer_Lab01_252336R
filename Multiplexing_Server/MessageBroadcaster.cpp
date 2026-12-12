#include "MessageBroadcaster.h"
#include "MultiplexingServer.h"

void MessageBroadcaster::SendInitiationMessages(
	const fd_set& ReadFds, SOCKET ClientSocket
)
{
	// Send welcome message to the new client
	SendWelcomeMessage(ClientSocket);

	// Send info and notice messages
	char InfoMessage[BUFFSIZE]{}, NoticeMessage[BUFFSIZE]{};

	// Loop through the clients
	// Start from 1 because 0 is the server's socket
	for (u_int i = 1; i < ReadFds.fd_count; ++i)
	{
		SOCKET CurrentSocket = ReadFds.fd_array[i];

		// If this is the client itself, don't need to include. CONTINUE
		if (CurrentSocket == ClientSocket) continue;

		// Define the info message
		sprintf_s(
			InfoMessage,
			"<Already connected client with Session ID [%llu]>\n",
			CurrentSocket
		);

		// Define the notice message
		sprintf_s(
			NoticeMessage,
			"<New client has connected. Session ID is [%llu]>\n",
			ClientSocket
		);

		// Send info message to the client
		send(ClientSocket, InfoMessage, (int)strlen(InfoMessage), 0);

		// Send notice message to all other clients
		send(CurrentSocket, NoticeMessage, (int)strlen(NoticeMessage), 0);
	}
}

void MessageBroadcaster::SendToAll(
	const fd_set& ReadFds, char Message[], int MessageLength
)
{
	// Loop through the entire array and send the message to all clients
	for (u_int i = 1; i < ReadFds.fd_count; ++i)
	{
		send(ReadFds.fd_array[i], Message, MessageLength, 0);
	}
}

void MessageBroadcaster::WhisperToOne(
	const fd_set& ReadFds,
	char RawMessage[], int RawMessageLength,
	SOCKET ClientSocket
)
{
	char TargetSessionID[BUFFSIZE]{};

	int MsgIdx, FDIdx{};

	char WhisperMessage[BUFFSIZE]{}, SuccessMessage[BUFFSIZE]{};
	char FailMessage[] = "<Failed to send the message>";

	// Find out where the message starts and extract the TargetSessionID
	for (MsgIdx = 1; MsgIdx < RawMessageLength && MsgIdx < BUFFSIZE; ++MsgIdx)
	{
		if (RawMessage[MsgIdx] == ' ') break;

		TargetSessionID[MsgIdx - 1] = RawMessage[MsgIdx];
	}

	// Null terminate the char array
	TargetSessionID[MsgIdx - 1] = '\0';

	// Check if the MsgIdx is valid
	if (MsgIdx >= RawMessageLength || RawMessage[MsgIdx] != ' ')
	{
		send(ClientSocket, FailMessage, (int)strlen(FailMessage), 0);
		return;
	}

	// Find the target socket
	MultiplexingServer* muxServer = &MultiplexingServer::GetInstance();
	SOCKET TargetSocket = muxServer->FindSocketWithSessionID(TargetSessionID);

	if (TargetSocket == -1)
	{
		send(ClientSocket, FailMessage, (int)strlen(FailMessage), 0);
		return;
	}

	// Send the whisper message to the target
	sprintf_s(
		WhisperMessage,
		"<Sender [%llu] sent: %s>",
		ClientSocket, &RawMessage[MsgIdx + 1]
	);

	send(TargetSocket, WhisperMessage, (int)strlen(WhisperMessage), 0);

	// Send the success message back to the client
	sprintf_s(
		SuccessMessage,
		"<Message sent to [%llu]>",
		TargetSocket
	);

	send(ClientSocket, SuccessMessage, (int)strlen(SuccessMessage), 0);
}

void MessageBroadcaster::SendWelcomeMessage(SOCKET ClientSocket)
{
	char WelcomeMessage[100]{};

	sprintf_s(
		WelcomeMessage,
		"<Welcome to my I/O Multiplexing Server! Your Session ID is [%lld]\n",
		ClientSocket
	);

	send(ClientSocket, WelcomeMessage, (int)strlen(WelcomeMessage), 0);
}
