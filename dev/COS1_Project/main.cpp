#include <Windows.h>
#include <cstdlib>
#include <ctime>
#include "GameMenu.h"

int main()
{
	// Seed random number generator for wild encounters and battle variance
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	// Configure Windows console to support UTF-8 box-drawing characters and set window title
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleTitleA("Tamer Haven");

	GameMenu mainMenu;
	mainMenu.run();

	return 0;
}