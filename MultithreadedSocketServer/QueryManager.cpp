#include "QueryManager.h"

bool QueryManager::Init(MessageSender* MsgSender)
{
	// Initialise dependencies
	if (!MsgSender)
	{
		printf("QueryManager: Failed to initialise dependencies.");
		return false;
	}

	this->MsgSender = MsgSender;

	DefineQueries();

	return true;
}

bool QueryManager::SendQuery(QueryType Type, SOCKET TargetSocket)
{
	Query* Qry = FindQueryByType(Type);
	if (!Qry) return false;

	ActiveQuery = Qry;

	Qry->Send();
	MsgSender->SendAMessage(TargetSocket, ActiveQuery->GetPrint(), QRY_PACKET_ID);

	return true;
}

void QueryManager::DefineQueries()
{
	Queries = {
		// Chatroom
		Query{
			QueryType::Chatroom,
			"Would you like to join a chatroom or create a new one?",
			{
				QueryResponse{
					"Join Chatroom",
					{"join", "j"},
					[this]() -> bool
					{
						// TODO: Implement the response for joining a chatroom
						return false;
					}
				},
				QueryResponse{
					"Create Chatroom",
					{"create", "c"},
					[this]() -> bool
					{
						// TODO: Implement the response for creating a chatroom
						return false;
					}
				}
			}
		}
	};
}

bool QueryManager::ReceiveResponse(const string& Message)
{
	bool Result{};

	if (!ActiveQuery) return false;

	Result = ActiveQuery->Receive(Message);
	if (!Result) return false;

	ActiveQuery = nullptr;

	return true;
}

Query* QueryManager::FindQueryByType(QueryType Type)
{
	if (Queries.empty()) return nullptr;

	for (Query& Qry : Queries)
	{
		if (Qry.GetType() == Type)
		{
			return &Qry;
		}
	}

	return nullptr;
}
