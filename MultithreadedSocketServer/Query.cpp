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

void Query::Send()
{
	++SendCount;
}

bool Query::Receive(ClientContext* Ctx)
{
	string Message = string(Ctx->MessageBuffer);

	for (const QueryResponse& Response : Responses)
	{
		for (const string& Answer : Response.Answers)
		{
			if (Message.rfind(Answer, 0) == 0)
			{
				return Response.Action(Ctx);
			}
		}
	}

	return false;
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

QueryType Query::GetType() const
{
	return Type;
}
