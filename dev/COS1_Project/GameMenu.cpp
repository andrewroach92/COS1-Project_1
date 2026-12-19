#include "GameMenu.h"
#include "AsciiArt.h"
#include "InputHelper.h"
#include "CampMap.h"
#include"SaveManager.h"
#include <iostream>


GameMenu::GameMenu() : m_isRunning(true), m_player(nullptr)
{

}

void GameMenu::displayTitleBanner() const
{
	std::cout << AsciiArt::getTitleBanner() << "\n";
}

void GameMenu::startNewGame()
{
	InputHelper::clearScreen();
	std::cout << "=============================================\n";
	std::cout << "          WELCOME TO TAMER HAVEN\n";
	std::cout << "=============================================\n\n";

	std::string tamerName = InputHelper::getString("Enter your Tamer name: ");
	m_player = std::make_unique<Player>(tamerName);

	InputHelper::clearScreen();
	std::cout << "Welcome, Tamer " << m_player->getName() << "!\n";
	std::cout << "choose your starter partner to begin your journey:\n\n";
	
	// Preview the starter options
	std::cout << "1. Magmora [Fire] - High Attack, Agile Striker\n";
	InputHelper::setColor(ConsoleColor::Red);
	std::cout << AsciiArt::getCreatureArt("Magmora") << "\n";
	InputHelper::resetColor();

	std::cout << "2. Ripplefin [Water] - High HP, Sturdy Defender\n";
	InputHelper::setColor(ConsoleColor::Cyan);
	std::cout << AsciiArt::getCreatureArt("Ripplefin") << "\n";
	InputHelper::resetColor();

	std::cout << "3. Mosskit [Grass] - Balanced stats, Fast Runner\n";
	InputHelper::setColor(ConsoleColor::Green);
	std::cout << AsciiArt::getCreatureArt("Mosskit") << "\n";
	InputHelper::resetColor();

	int starterChoice = InputHelper::getInt("Enter choice", 1, 3);
	Creature starter = Creature::createStarter(starterChoice);

	std::cout << "\nWould you like to give " << starter.getSpecies() << " a nickname?\n";
	std::cout << "1. Yes\n";
	std::cout << "2. No, keep name\n";
	int nickChoice = InputHelper::getInt("Enter choice", 1, 2);

	if (nickChoice == 1)
	{
		std::string nickname = InputHelper::getString("What would you like to nickname it?\n");
		starter.setName(nickname);
	}

	m_player->addCreature(starter);

	InputHelper::clearScreen();
	std::cout << "=== ADVENTURE READY ===\n\n";
	m_player->displayInventory();
	std::cout << "\n";
	if (m_player->getActiveCreature() != nullptr)
	{
		m_player->getActiveCreature()->displayStatusCard();
	}
	InputHelper::pauseScreen("\nPress Enter to enter Tamer Haven Camp...");

	CampMap camp(*m_player);
	camp.run();
}

void GameMenu::loadSavedGame()
{
	InputHelper::clearScreen();
	std::cout << "=== LOAD SAVED GAME ===\n\n";

	std::unique_ptr<Player> loaded = SaveManager::loadGame();
	if (loaded != nullptr)
	{
		m_player = std::move(loaded);
		std::cout << "Welcome back, Tamer " << m_player->getName() << "!\n";
		m_player->displayParty();
		InputHelper::pauseScreen("\nPress Enter to enter Tamer Haven Camp...");

		CampMap camp(*m_player);
		camp.run();
	}
	else
	{
		InputHelper::pauseScreen();
	}
}

void GameMenu::showHowToPlay() const
{
	InputHelper::clearScreen();
	std::cout << "=========================================\n\n";
	std::cout << "               HOW TO PLAY TAMER HAVEN         \n\n";
	std::cout << "=========================================\n\n";

	std::cout << "[CAMP CONTROLS]\n";
	std::cout << "  W / A / S /D  - Walk around the Base Camp grid\n";
	std::cout << "  C             - View active partner Status Card and Party\n";
	std::cout << "  V             - Save your progress to savegame.txt\n";
	std::cout << "  Q             - Return to the Main Menu\n\n";

	std::cout << "[CAMP STATION]\n";
	std::cout << "  [F] Feeding Station - Feed your creature or buy Creature Food\n";
	std::cout << "  [T] Training Ground - Boost Attack, Defense, or Speed and earn XP\n";
	std::cout << "  [R] Rest Cabin      - Heal your whole party or switch active partners\n";
	std::cout << "  [W] Wild Grass      - Encounter wild creatures to battle or tame!\n\n";

	std::cout << "[BATTLES AND TAMING]\n";
	std::cout << "  - Elements: Fire beats Grass, Grass beats Water, Water beats Fire.\n";
	std::cout << "  - Taming: Weaken wild creatures first, then offer Creature Food to recruit them!\n";

	InputHelper::pauseScreen("\nPress Enter to return to the Main Menu...");
}

void GameMenu::run()
{
	while (m_isRunning)
	{
		InputHelper::clearScreen();
		displayTitleBanner();

		std::cout << " 1. New Game\n";
		std::cout << " 2. Load Game\n";
		std::cout << " 3. How to Play\n";
		std::cout << " 4. Exit\n\n";

		int menuChoice = InputHelper::getInt("Enter choice", 1, 4);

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
			InputHelper::clearScreen();
			std::cout << "Until we meet again your creatures will be waiting! Storing your creatures...\n";
			m_isRunning = false;
			break;
		}
	}
}