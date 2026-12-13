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

bool QueryManager::SendQuery(QueryType Type, ClientContext* Ctx)
{
	Query* Qry = FindQueryByType(Type);
	if (!Qry) return false;

	SessionInfo& Session = Ctx->SessionList[Ctx->SessionId];
	Session.ActiveQuery = Qry;

	return Qry->Send(MsgSender, Session.Socket);
}

bool QueryManager::ResendQuery(ClientContext* Ctx)
{
	SessionInfo& Session = Ctx->SessionList[Ctx->SessionId];
	if (!Session.ActiveQuery) return false;

	return Session.ActiveQuery->Send(MsgSender, Session.Socket);
}

void QueryManager::QuitQuery(ClientContext* Ctx)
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
						return SendQuery(QueryType::ChatroomJoinAskCode, Ctx);
					}
				},
				// Create a new chatroom
				QueryResponse{
					"Create Chatroom",
					{"create", "c"},
					[this](ClientContext* Ctx) -> bool
					{
						return SendQuery(QueryType::ChatroomCreateAskName, Ctx);
					}
				}
			}
		},
		// Ask for the name of a new chatroom that we are creating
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
						QuitQuery(Ctx);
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
		},
		Query{
			QueryType::ChatroomJoinAskCode,
			"Please enter the join code: ",
			{
				// Quit chatroom joining
				QueryResponse{
					"Quit Chatroom Joining",
					{"quit", "q"},
					[this](ClientContext* Ctx) -> bool
					{
						QuitQuery(Ctx);
						return true;
					}
				},
				// Enter the join code of the chatroom
				QueryResponse{
					"Enter the Join Code (2-digit number)",
					{""},
					[this](ClientContext* Ctx) -> bool
					{
						return ChrManager->JoinExisting(Ctx);
					}
				}
			}
		}
	};
}

bool QueryManager::ReceiveResponse(ClientContext* Ctx)
{
	bool Result{};

	SessionInfo& Session = Ctx->SessionList[Ctx->SessionId];
	if (!Session.ActiveQuery) return false;

	Query* AnsweredQuery = Session.ActiveQuery;
	Session.ActiveQuery = nullptr;	// The query response's action might start a new query

	Result = AnsweredQuery->Receive(Ctx);

	if (!Result)
	{
		// The response was invalid, so this query is still active
		Session.ActiveQuery = AnsweredQuery;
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
