#include "ClientCommand.h"

#include <iostream>

ClientCommand::ClientCommand(
	const std::vector<std::string>& calls, const std::string& description,
	const std::function<bool(void)>& action
)
	: calls{ calls }, description{ description }
	, action{ action }
{
}

bool ClientCommand::Execute() const
{
	return action();
}

bool ClientCommand::CheckReceivedCommand(char messageBuffer[]) const
{
	for (const std::string& call : calls)
	{
		if (messageBuffer == call)
		{
			return true;
		}
	}

	return false;
}

std::string ClientCommand::GetPrint() const
{
	std::string print{};

	// Print all available calls
	for (const std::string& call : calls)
	{
		print += call + ",";
	}

	// Go back and erase the comma
	print += "\b \b";

	// Print the description
	print += ": \n " + description;

	return print;
}
