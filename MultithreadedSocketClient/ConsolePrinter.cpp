#include "ConsolePrinter.h"

#include <iostream>
#include <Windows.h>

using std::cout;

/// <summary>
/// Function to print a specified string of text slowly.
/// </summary>
void ConsolePrinter::SlowPrint(
	const string& Text,
	int SleepIntervalMs, int PauseAfterFinishMs
)
{
	for (int i = 0; i < Text.size(); ++i)
	{
		printf("%c", Text[i]);
		Sleep(SleepIntervalMs);
	}

	Sleep(PauseAfterFinishMs);
}
