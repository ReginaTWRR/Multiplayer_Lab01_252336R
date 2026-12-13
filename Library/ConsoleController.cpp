#include "ConsoleController.h"

void ConsoleController::Init()
{
	hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
}

void ConsoleController::SaveCursorPosition()
{
	CONSOLE_SCREEN_BUFFER_INFO ConsoleSBInfo{};
	GetConsoleScreenBufferInfo(hConsole, &ConsoleSBInfo);
	CursorPosition = &ConsoleSBInfo.dwCursorPosition;
}

void ConsoleController::MoveCursorToSavedPosition()
{
	SetConsoleCursorPosition(hConsole, *CursorPosition);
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

void ConsoleController::SetColor(int TextColor, int BgColor) const
{
	SetConsoleTextAttribute(hConsole, (BgColor << 4) | TextColor);	// Bitshift operations
}
