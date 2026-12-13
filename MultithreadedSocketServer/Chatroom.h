#pragma once

#include <string>
using std::string;

class Chatroom
{
public:
	Chatroom(const string& Name, const string& JoinCode);
	~Chatroom() = default;

	bool Join(const string& Code) const;

	// Getters
	string GetName() const;
	string GetCode() const;

private:
	string Name{};
	string JoinCode{};
	int ClientCount{ 1 };
};
