#include "PacketManager.h"
#include <string>

using std::string;

/// <summary>
/// Append the DataName and Value into the Buffer.
/// e.g. Buffer output: "ATT=65 DEF=50 DEX=60 HP=92 MSG="Your Status"
/// </summary>
/// <param name="Buffer">(out): The return buffer after adding the data and value.</param>
/// <param name="DataName">(in): The name of the data which we want to add in.</param>
/// <param name="Value">(in): The data value which we want to add in.</param>
/// <returns>The total length of the packet inside the Buffer.
/// If any error, the function will return -1.</returns>
int PacketManager::AddData(char Buffer[], const char DataName[], const int Value)
{
	size_t BufferLength = strlen(Buffer);
	if (BufferLength >= BUFSIZ) return -1;

	size_t RemainingBuffer = BUFSIZ - BufferLength;
	string FormatString = BufferLength != 0 ? " %s=%d" : "%s=%d";

	// snprintf prints the specified string till the specified length in the
	// specified format. In this case, we are writing the data value pair to the
	// end of the Buffer.
	int Written = snprintf(
		&Buffer[BufferLength],				// Pointer to the buffer
		RemainingBuffer,					// Max. no. of bytes to be written
		FormatString.c_str(),				// Format string, space only between pairs
		DataName, Value
	);

	if (
		Written < 0 ||								// Encoding error occurred
		(size_t)Written >= BUFSIZ - BufferLength	// Didn't fit
	) return -1;

	return (int)strlen(Buffer);	// Return the new strlen
}

int PacketManager::AddData(char Buffer[], const char DataName[], const char Value[])
{
	size_t BufferLength = strlen(Buffer);
	if (BufferLength >= BUFSIZ) return -1;

	size_t RemainingBuffer = BUFSIZ - BufferLength;
	string FormatString = BufferLength != 0 ? " %s=\"%s\"" : "%s=\"%s\"";

	int Written = snprintf(
		&Buffer[BufferLength],
		RemainingBuffer,
		FormatString.c_str(),
		DataName, Value
	);

	if (Written < 0 || (size_t)Written >= BUFSIZ - BufferLength) return -1;

	return (int)strlen(Buffer);
}
