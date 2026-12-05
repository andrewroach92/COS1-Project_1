#pragma once
#include <string>


enum class ConsoleColor
{
	Default = 7,
	DarkGray = 8,
	Blue = 9,
	Green = 10,
	Cyan = 11,
	Red = 12,
	Magenta = 13,
	Yellow = 14,
	White = 15
};

class InputHelper
{
public:
	// Reads a line and uses try/catch with stoi to validate an integer in range
	static int getInt(const std::string& prompt, int minOption, int maxOption);

	// Reads a non-empty string safely using std::getline
	static std::string getString(const std::string& prompt);

	// Console screen utilities
	static void clearScreen();
	static void pauseScreen(const std::string& message = "\nPress Enter to continue...");

	// Reads a single keypress immediately
	static char getSingleKey();

	static void setColor(ConsoleColor color);
	static void resetColor();
};