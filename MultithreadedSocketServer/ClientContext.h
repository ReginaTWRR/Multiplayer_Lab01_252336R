#pragma once
#include "SessionInfo.h"

struct ClientContext
{
	SessionInfo* SessionList{ nullptr };
	int SessionId;
	const char* MessageBuffer{ nullptr };
	size_t MessageBufferLength{};

	ClientContext(
		SessionInfo* SessionList, int SessionId,
		const char* MessageBuffer, size_t MessageBufferLength
	)
		: SessionList{ SessionList } , SessionId{ SessionId }
		, MessageBuffer{ MessageBuffer }, MessageBufferLength{ MessageBufferLength }
	{
	}
};
