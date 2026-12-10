// A class to format and print text to the console.
#pragma once

#include <string>
using std::string;

class ConsolePrinter
{
public:
	ConsolePrinter() = default;
	~ConsolePrinter() = default;

	void SlowPrint(
		const string& Text,
		int SleepIntervalMs = 100, int PauseAfterFinishMs = 0
	);
};
