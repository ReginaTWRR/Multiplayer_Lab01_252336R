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
	return ActiveQuery->Send(MsgSender, TargetSocket);
}

bool QueryManager::ResendQuery(SOCKET TargetSocket)
{
	if (!ActiveQuery) return false;
	return ActiveQuery->Send(MsgSender, TargetSocket);
}

void QueryManager::QuitQuery()
{
	// TODO: Implement quitting a query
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
						SOCKET SenderSocket = Ctx->SessionList[Ctx->SessionId].Socket;
						return SendQuery(
							QueryType::ChatroomCreateAskName, SenderSocket
						);
					}
				}
			}
		},
		Query{
			QueryType::ChatroomCreateAskName,
			"What would you like to name the chatroom?",
			{
				// Quit chatroom creation
				QueryResponse{
					"Quit Chatroom Creation",
					{"quit", "q"},
					[this](ClientContext* Ctx) -> bool
					{
						QuitQuery();
						return true;
					}
				},
				// Enter a name for the chatroom
				QueryResponse{
					"Enter a Name",
					{""},
					[this](ClientContext* Ctx) -> bool
					{
						return ChrManager->CreateNew(Ctx);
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

	Query* AnsweredQuery = ActiveQuery;
	ActiveQuery = nullptr;	// The query response's action might start a new query

	Result = AnsweredQuery->Receive(Ctx);

	if (!Result)
	{
		// The response was invalid, so this query is still active
		ActiveQuery = AnsweredQuery;
		return false;
	}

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
