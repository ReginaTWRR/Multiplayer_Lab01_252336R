#include "QueryManager.h"

bool QueryManager::Init(ChatroomManager* ChrManager, MessageSender* MsgSender)
{
	// Initialise dependencies
	if (!ChrManager || !MsgSender)
	{
		printf("QueryManager: Failed to initialise dependencies.");
		return false;
	}

	this->ChrManager = ChrManager;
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
		// Join a chatroom
		Query{
			QueryType::ChatroomJoin,
			"Would you like to join an existing chatroom or create a new one?",
			{
				// Join an existing chatroom
				QueryResponse{
					"Join Chatroom",
					{"join", "j"},
					[this](ClientContext* Ctx) -> bool
					{
						// TODO: Implement joining an existing chatroom
						return true;
					}
				},
				// Create a new chatroom
				QueryResponse{
					"Create Chatroom",
					{"create", "c"},
					[this](ClientContext* Ctx) -> bool
					{
						return ChrManager->AskNewChatroomName(Ctx);
					}
				}
			}
		}
	};
}

bool QueryManager::ReceiveResponse(ClientContext* Ctx)
{
	bool Result{};

	if (!ActiveQuery) return false;

	Result = ActiveQuery->Receive(Ctx);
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
