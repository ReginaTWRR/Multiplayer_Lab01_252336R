// A class to format and print text to the console.
#pragma once

#include <string>
#include <Windows.h>

using std::string;

constexpr int COLOR_BLACK = 0;
constexpr int COLOR_BLUE = 1;
constexpr int COLOR_GREEN = 2;
constexpr int COLOR_CYAN = 3;
constexpr int COLOR_RED = 4;
constexpr int COLOR_MAGENTA = 5;
constexpr int COLOR_BROWN = 6;
constexpr int COLOR_LIGHT_GRAY = 7;
constexpr int COLOR_DARK_GRAY = 8;
constexpr int COLOR_LIGHT_BLUE = 9;
constexpr int COLOR_LIGHT_GREEN = 10;
constexpr int COLOR_LIGHT_CYAN = 11;
constexpr int COLOR_LIGHT_RED = 12;
constexpr int COLOR_LIGHT_MAGENTA = 13;
constexpr int COLOR_YELLOW = 14;
constexpr int COLOR_WHITE = 15;

class ConsoleController final
{
public:
	ConsoleController() = default;
	~ConsoleController() = default;

	void Init();

	// Cursor
	void SaveCursorPosition();
	void MoveCursorToSavedPosition();

	// Printer
	void SlowPrint(
		const string& Text,
		int SleepIntervalMs = 50, int PauseAfterFinishMs = 0
	);

	// Formatter
	void SetColor(
		int TextColor = COLOR_LIGHT_GRAY, int BgColor = COLOR_BLACK
	) const;

private:
	HANDLE hConsole{};
	COORD* CursorPosition{ nullptr };
};
