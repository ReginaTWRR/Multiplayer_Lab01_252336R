#include "Query.h"

using std::to_string;

Query::Query(
	QueryType Type,
	const string& Prompt,
	const vector<QueryResponse>& Responses
)
	: Type{ Type }
	, Prompt{ Prompt }
	, Responses{ Responses }
{
}

bool Query::Send(MessageSender* MsgSender, SOCKET TargetSocket)
{
	if (!MsgSender) return false;

	MsgSender->SendAMessage(TargetSocket, GetPrint(), QRY_PACKET_ID);

	++SendCount;

	return true;
}

bool Query::Receive(ClientContext* Ctx)
{
	string Message = string(Ctx->MessageBuffer);

	for (const QueryResponse& Response : Responses)
	{
		for (const string& Answer : Response.Answers)
		{
			// Empty answers are free-response queries
			if (Answer.empty() || Answer == Message)
			{
				return Response.Action(Ctx);
			}
		}
	}

	return false;
}

QueryType Query::GetType() const
{
	return Type;
}

string Query::GetPrint() const
{
	string Print = "\n" + Prompt + "\n";

	for (int i = 0; i < Responses.size(); ++i)
	{
		Print += to_string(i + 1) + ". " + Responses[i].Name + " (";

		for (const string& Answer : Responses[i].Answers)
		{
			Print += Answer + ", ";
		}

		// Erase the last comma and space
		Print.erase(Print.size() - 2);

		Print += ")\n";
	}

	return Print;
}
