#include "GameMenu.h"
#include <iostream>
#include <limits>
#include <cstdlib>


GameMenu::GameMenu() : m_isRunning(true)
{

}

void GameMenu::clearScreen() const
{
	system("cls");
}

void GameMenu::pauseScreen() const
{
	std::cout << "\nPress Enter to continue...";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::cin.get();
}

int GameMenu::getValidatedChoice(int minOption, int maxOption) const
{
	int choice = 0;
	while (true)
	{
		std::cout << "enter choice (" << minOption << "-" << maxOption << "): ";
		if (std::cin >> choice)
		{
			if (choice >= minOption && choice <= maxOption)
			{
				return choice;
			}
			std::cout << "[!] Please enter a number between " << minOption << " and " << maxOption << ". [!]\n";
		}
		else
		{
			std::cout << "[!] Invalid input. plase enter a number. [!]\n";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
	}
}

void GameMenu::displayTitleBanner() const
{
	std::cout << R"(############################################################
============================================================
                     T A M E R   H A V E N
============================================================
############################################################)" << "\n";
}

void GameMenu::startNewGame()
{
	clearScreen();
	std::cout << "=== Bringing your world to life ===\n\n";
	std::cout << "[System] Initializing Tamer profile and starter creature...\n";
	std::cout << "[System] Connect Player and Creature classes here\n";
	pauseScreen();
}

void GameMenu::loadSavedGame()
{
	clearScreen();
	std::cout << "=== LOADING YOUR WORLD ===\n\n";
	std::cout << "[System] Looking for saved worlds\n";
	std::cout << "[System] Week 4 Milestone\n";
	pauseScreen();
}

void GameMenu::showHowToPlay()
{
	clearScreen();
	std::cout << "=== HOW TO PLAY ===\n\n";
	std::cout << "Explore the camp using W, A, S, D.\n";
	std::cout << "Feed, Rest, and Train your creatures to boost its stats.\n";
	std::cout << "Enter wild zones to battle creatures and earn XP!\n";
	pauseScreen();
}

void GameMenu::run()
{
	while (m_isRunning)
	{
		clearScreen();
		displayTitleBanner();

		std::cout << " 1. New Game\n";
		std::cout << " 2. Load Game\n";
		std::cout << " 3. How to Play\n";
		std::cout << " 4. Exit\n\n";

		int menuChoice = getValidatedChoice(1, 4);

		switch (menuChoice)
		{
		case 1:
			startNewGame();
			break;
		case 2:
			loadSavedGame();
			break;
		case 3:
			showHowToPlay();
			break;
		case 4:
			clearScreen();
			std::cout << "Until we meet again your creatures will be waiting! Storing your creatures...\n";
			m_isRunning = false;
			break;
		}
	}
}