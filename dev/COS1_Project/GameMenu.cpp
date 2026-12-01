#include "GameMenu.h"
#include "AsciiArt.h"
#include <iostream>
#include <limits>
#include <cstdlib>


GameMenu::GameMenu() : m_isRunning(true), m_player(nullptr)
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

std::string GameMenu::getValidatedName(const std::string& prompt) const
{
	std::string input;
	while (true)
	{
		std::cout << prompt;
		std::getline(std::cin, input);

		// Trim leading space
		size_t firstChar = input.find_first_not_of(" \t\r\n");
		if (firstChar != std::string::npos)
		{
			input = input.substr(firstChar);
			return input;
		}
		std::cout << "[!] Name cannot be empty. Please try again.\n";
	}
}

void GameMenu::displayTitleBanner() const
{
	std::cout << AsciiArt::getTitleBanner() << "\n";
}

void GameMenu::startNewGame()
{
	clearScreen();
	std::cout << "=== Bringing your world to life ===\n\n";
	std::cout << "[System] Initializing Tamer profile and starter creature...\n";
	pauseScreen();

	clearScreen();
	std::cout << "=============================================\n";
	std::cout << "          WELCOME TO TAMER HAVEN\n";
	std::cout << "=============================================\n\n";

	std::string tamerName = getValidatedName("Enter your Tamer name: ");
	m_player = std::make_unique<Player>(tamerName);

	clearScreen();
	std::cout << "Welcome, Tamer " << m_player->getName() << "!\n";
	std::cout << "choose your starter partner to begin your journey:\n\n";
	
	// Preview the starter options
	std::cout << "1. Magmora [Fire] - High Attack, Agile Striker\n";
	std::cout << AsciiArt::getCreatureArt("Magmora") << "\n";

	std::cout << "1. water [Water] - High HP, Sturdy Defender\n";
	std::cout << AsciiArt::getCreatureArt("water") << "\n";

	std::cout << "1. grass [Grass] - Balanced stats, Fast Runner\n";
	std::cout << AsciiArt::getCreatureArt("grass") << "\n";

	int starterChoice = getValidatedChoice(1, 3);
	Creature starter = Creature::createStarter(starterChoice);

	std::cout << "\nWould you like to give " << starter.getSpecies() << " a nickname?\n";
	std::cout << "1. Yes\n";
	std::cout << "2. No, keep default name\n";
	int nickChoice = getValidatedChoice(1, 2);

	if (nickChoice == 1)
	{
		std::string nickname = getValidatedName("What would you like to name it?\n");
		starter.setName(nickname);
	}

	m_player->addCreature(starter);

	clearScreen();
	std::cout << "=== ADVENTURE READY ===\n\n";
	m_player->displayInventory();
	std::cout << "\n";
	if (m_player->getActiveCreature() != nullptr)
	{
		m_player->getActiveCreature()->displayStatusCard();
	}
	std::cout << "\n[System] Next Milestone: Enter the camp!";
	std::cout << "\nPress Enter to return to the Main Menu...";
	std::cin.get();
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