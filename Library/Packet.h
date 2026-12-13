#pragma once

#include "PacketData.h"

#include <string>
#include <vector>

using std::string;
using std::vector;

struct Packet
{
	string PacketBuffer{};	// The original form that the packet was received in
	string PacketId{};
	string RawBuffer{};		// The raw data entered from the other side, after processing the packet

	vector<PacketData> Datas{};
};
