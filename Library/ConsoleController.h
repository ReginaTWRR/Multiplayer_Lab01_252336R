// A class to format and print text to the console.
#pragma once

#include <string>
#include <Windows.h>

using std::string;

class ConsoleController final
{
public:
	ConsoleController() = default;
	~ConsoleController() = default;

	void Init();

	void SaveCursorPosition();
	void MoveCursorToSavedPosition();

	void SlowPrint(
		const string& Text,
		int SleepIntervalMs = 50, int PauseAfterFinishMs = 0
	);

private:
	HANDLE HConsole{};
	COORD* CursorPosition{ nullptr };
};
