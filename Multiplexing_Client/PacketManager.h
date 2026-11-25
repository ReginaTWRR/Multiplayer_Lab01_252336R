// PacketManager: A class to manage server packets.
#pragma once

#include <string.h>
#include <stdio.h>
#include <string>

#include "Singleton.h"
#include "CharacterData.h"

#define BUFFSIZE 1024

class PacketManager final : public Singleton<PacketManager>
{
	friend class Singleton<PacketManager>;
private:
	PacketManager() = default;
	~PacketManager() = default;

	// Text-based Packet Builder
	int AddData(char Buffer[], const char DataName[], const int Value);
	int AddData(char Buffer[], const char DataName[], const char Value[]);

	int ParserData(const char Packet[], const char DataName[]);
	int ParserData(
		const char Packet[], const char DataName[],
		char ReturnData[], int& ReturnSize
	);

	void TestInput();
};
