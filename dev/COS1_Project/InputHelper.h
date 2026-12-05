#pragma once
#include <string>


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
};