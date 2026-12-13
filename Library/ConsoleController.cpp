#include "ConsoleController.h"

void ConsoleController::Init()
{
	HConsole = GetStdHandle(STD_OUTPUT_HANDLE);
}

void ConsoleController::SaveCursorPosition()
{
	CONSOLE_SCREEN_BUFFER_INFO ConsoleSBInfo{};
	GetConsoleScreenBufferInfo(HConsole, &ConsoleSBInfo);
	CursorPosition = &ConsoleSBInfo.dwCursorPosition;
}

void ConsoleController::MoveCursorToSavedPosition()
{
	SetConsoleCursorPosition(HConsole, *CursorPosition);
	CursorPosition = nullptr;
}

/// <summary>
/// Function to print a specified string of text slowly.
/// </summary>
void ConsoleController::SlowPrint(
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
