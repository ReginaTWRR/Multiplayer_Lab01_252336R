// A class packet management, to ensure that message packets reach, assemble,
// parse, and are processed correctly.
#pragma once

#include <string>
using std::string;

class PacketManager
{
public:
	PacketManager() = default;
	~PacketManager() = default;

	int AddData(char Buffer[], const char DataName[], const int Value);
	int AddData(char Buffer[], const char DataName[], const char Value[]);

	int DataParser(const char Packet[], const char DataName[]);
	int DataParser(
		const char Packet[], const char DataName[],
		char ReturnData[], int& ReturnSize
	);

private:
	int GetData(const char Packet[], const char DataName[], string& DataString);
};
