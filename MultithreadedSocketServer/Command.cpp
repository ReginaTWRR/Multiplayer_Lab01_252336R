#include "Command.h"

#include <iostream>
using std::cout;
using std::endl;

Command::Command(
	const string& Name,
	const string& Description,
	const vector<string>& Triggers,
	const function<bool(ClientContext* Ctx)>& Action
)
	: Name{ Name }
	, Description{ Description }
	, Triggers{ Triggers }
	, Action{ Action }
{
}

bool Command::Execute(ClientContext* Ctx)
{
	bool Result = Action(Ctx);
	return Result;
}

/// <summary>
/// Check if the client has triggered this command.
/// </summary>
/// <param name="MessageBuffer">The message buffer received from the client.</param>
/// <returns>A boolean to indicate whether the check is true or false.</returns>
bool Command::CheckReceivedTrigger(ClientContext* Ctx)
{
	string BufferString = Ctx->MessageBuffer;

	// Loop through possible triggers and check how the buffer compares to each
	for (const string& Trigger : Triggers)
	{
		if (BufferString.rfind(Trigger, 0) == 0)
		{
			return true;
		}
	}

	return false;
}

/// <summary>
/// Returns a string with information regarding the command, to be printed out.
/// </summary>
/// <returns>The print containing available triggers and description of the command.</returns>
string Command::GetPrint() const
{
	string Print = "- " + Name + " (";

	// Add all available triggers
	for (const string& Trigger : Triggers)
	{
		Print += Trigger + ", ";
	}

	// Erase the last comma and space
	Print.erase(Print.size() - 2);

	// Add the description
	Print += "): \n " + Description;

	Print += "\n\n";

	return Print;
}
