#pragma once

#include "ClientContext.h"
#include "SessionInfo.h"

#include <string>
#include <vector>

using std::string;
using std::vector;

constexpr int MAX_CLIENT_COUNT = 3;

class Chatroom
{
public:
	Chatroom(const string& Name, const string& JoinCode);
	~Chatroom() = default;

	bool Join(ClientContext* Ctx);

	// Getters
	string GetName() const;
	string GetCode() const;
	vector<SessionInfo>* GetClientsList();

private:
	string Name{};
	string JoinCode{};
	vector<SessionInfo> Clients{};
};
