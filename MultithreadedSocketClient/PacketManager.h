// A class packet management, to ensure that message packets reach, assemble,
// parse, and are processed correctly.
#pragma once

class PacketManager
{
public:
	PacketManager() = default;
	~PacketManager() = default;

	int AddData(char Buffer[], const char DataName[], const int Value);
	int AddData(char Buffer[], const char DataName[], const char Value[]);
};
