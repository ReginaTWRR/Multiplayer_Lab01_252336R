#include "Chatroom.h"
#include <cstring>

Chatroom::Chatroom(const string& Name, const string& JoinCode)
	: Name{ Name }, JoinCode{ JoinCode }
{
}

bool Chatroom::Join(ClientContext* Ctx)
{
	if (Clients.size() >= MAX_CLIENT_COUNT) return false;

	// Add the client to the Clients vector
	SessionInfo& Session = Ctx->SessionList[Ctx->SessionId];
	Clients.push_back(Session);

	return true;
}

string Chatroom::GetName() const
{
	return Name;
}

string Chatroom::GetCode() const
{
	return JoinCode;
}

vector<SessionInfo>* Chatroom::GetClientsList()
{
	return &Clients;
}
