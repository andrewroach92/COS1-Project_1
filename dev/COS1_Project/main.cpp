#include <Windows.h>
#include "GameMenu.h"

int main()
{
	// Configure Windows console to support UTF-8 box-drawing characters and set window title
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleTitleA("Tamer Haven");

	GameMenu mainMenu;
	mainMenu.run();

	return 0;
}