#include "Chatroom.h"
#include <cstring>

Chatroom::Chatroom(const string& Name, const string& JoinCode)
	: Name{ Name }, JoinCode{ JoinCode }
{
}

bool Chatroom::Join(const string& Code) const
{
	if (_stricmp(Code.c_str(), JoinCode.c_str()) == 0)
	{
		return true;
	}

	return false;
}

string Chatroom::GetName() const
{
	return Name;
}

string Chatroom::GetCode() const
{
	return JoinCode;
}
