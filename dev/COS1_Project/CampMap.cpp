#include "CampMap.h"
#include "InputHelper.h"
#include "BattleSystem.h"
#include "SaveManager.h"
#include <iostream>
#include <cctype>
#include <cstdlib>


CampMap::CampMap(Player& player) : m_player(player), m_playerRow(5), m_playerCol(9), m_inCamp(true),
m_statusMessage("Welcome to Tamer Haven camp! Walk onto a station tile to interact.")
{
	initializeMap();
}

void CampMap::initializeMap()
{
	// # = Border, . = Path, F = Feeding, T = Training, R = Rest Cabin, W = Wild Grass
	m_grid =
	{
		"####################",
		"#..F............T..#",
		"#..................#",
		"#......~~~~~~......#",
		"#......~R...~......#",
		"#..................#",
		"#..................#",
		"#..WWWW......WWWW..#",
		"#..WWWW......WWWW..#",
		"####################"
	};
}

void CampMap::render() const
{
	InputHelper::clearScreen();
	std::cout << "==============================================\n";
	std::cout << "            TAMER HAVEN - BASE CAMP           \n";
	std::cout << "==============================================\n";

	// Top HUD showing active creature status
	Creature* active = m_player.getActiveCreature();
	if (active != nullptr)
	{
		std::cout << " Partner: " << active->getName() << " (Lv." << active->getLevel() << ")" << " | HP: " << active->getHp() << "/" <<
			active->getMaxHp() << " | Hunger: " << active->getHunger() << "/100\n";
	}
	std::cout << " Gold: " << m_player.getGold() << "G" << " | Food: " << m_player.getFoodCount() << " | Potions: " << m_player.getPotionCount()
		<< "\n" << "----------------------------------------------------\n\n";

	// Draw the 2D ASCII Grid with the player overlaid at (m_playerRow, m_playerCol)
	for (int r = 0; r < static_cast<int>(m_grid.size()); ++r) 
	{
		std::cout << "          ";
		for (int c = 0; c < static_cast<int>(m_grid[r].size()); ++c)
		{
			if (r == m_playerRow && c == m_playerCol)
			{
				InputHelper::setColor(ConsoleColor::Yellow);
				std::cout << '@';
			}
			else
			{
				char tile = m_grid[r][c];
				switch (tile)
				{
				case '#':
					InputHelper::setColor(ConsoleColor::DarkGray);
					break;
				case 'W':
					InputHelper::setColor(ConsoleColor::Green);
					break;
				case 'F':
					InputHelper::setColor(ConsoleColor::Magenta);
					break;
				case 'T':
					InputHelper::setColor(ConsoleColor::Red);
					break;
				case 'R':
				case '~':
					InputHelper::setColor(ConsoleColor::Cyan);
					break;
				default:
					InputHelper::resetColor();
					break;
				}
				std::cout << tile;
			}
		}
		InputHelper::resetColor();
		std::cout << "\n";
	}
	std::cout << "\n------------------------------------------------------\n";
	std::cout << "\n LEGEND: [@] You  [F] Feed  [T] Train  [R] Rest  [W] Wild\n";
	std::cout << "\n KEYS:   [W/A/S/D] Move  [C] Status Card [V] Save [Q] Main Menu\n";
	std::cout << "\n------------------------------------------------------\n";
	std::cout << " > " << m_statusMessage << "\n";
}

void CampMap::handleMovement(char key)
{
	char upperKey = static_cast<char>(std::toupper(static_cast<unsigned char>(key)));

	if (upperKey == 'Q')
	{
		m_inCamp = false;
		return;
	}

	if (upperKey == 'V')
	{
		if (SaveManager::saveGame(m_player))
		{
			m_statusMessage = "Game saved successfully to savegame.txt!";
		}
		else
		{
			m_statusMessage = "Failed to save game!";
		}
		return;
	}

	if (upperKey == 'C')
	{
		InputHelper::clearScreen();
		if (m_player.getActiveCreature() != nullptr)
		{
			m_player.getActiveCreature()->displayStatusCard();
		}
		m_player.displayParty();
		InputHelper::pauseScreen("\nPress Enter to return to canmp...");
		m_statusMessage = "Checked partner status.";
		return;
	}

	int nextRow = m_playerRow;
	int nextCol = m_playerCol;

	if (upperKey == 'W') nextRow--;
	else if (upperKey == 'S') nextRow++;
	else if (upperKey == 'A') nextCol--;
	else if (upperKey == 'D') nextCol++;
	else
	{
		m_statusMessage = "Use W, A, S, D to move, C for Status, or Q to quit to menu.";
		return;
	}

	// Check map Boundaries and walls
	if (nextRow >= 0 && nextRow < static_cast<int>(m_grid.size()) && nextCol >= 0 && nextCol < static_cast<int>(m_grid[nextRow].size()))
	{
		char targetTile = m_grid[nextRow][nextCol];
		if (targetTile == '#' || targetTile == '~')
		{
			m_statusMessage = "Your path is blocked!";
		}
		else
		{
			m_playerRow = nextRow;
			m_playerCol = nextCol;
			m_statusMessage = "Exploring camp...";
			checkTileInteraction(targetTile);
		}
	}
}

void CampMap::checkTileInteraction(char tile)
{
	switch (tile)
	{
	case 'F':
		interactFeedingStation();
		break;
	case 'T':
		interactTrainingDummy();
		break;
	case 'R':
		interactRestCabin();
		break;
	case 'W':
		interactWildGrass();
		break;
	default:
		break;
	}
}

void CampMap::interactFeedingStation()
{
	render();
	std::cout << "\n=== FEEDING STATION ===\n";
	std::cout << "1. Feed Partner (Uses 1 Food | You have: " << m_player.getFoodCount() << ")\n";
	std::cout << "2. Buy Food (10 Gold each | You have: " << m_player.getGold() << "G)\n";
	std::cout << "3. Leave Station\n";

	int choice = InputHelper::getInt("Choose action", 1, 3);
	if (choice == 1)
	{
		m_player.useFoodOnActive();
		m_statusMessage = "Visited the Feeding Station.";
		InputHelper::pauseScreen();
	}
	else if (choice == 2)
	{
		if (m_player.spendGold(10))
		{
			m_player.addFood(1);
			std::cout << "Bought 1 Creature Food!\n";
		}
		else
		{
			std::cout << "Not enough Gold!\n";
		}
		m_statusMessage = "Shopped at the Feeding Station.";
		InputHelper::pauseScreen();
	}
	else
	{
		m_statusMessage = "Stepped away from the Feeding Station.";
	}
}

void CampMap::interactTrainingDummy()
{
	render();
	Creature* active = m_player.getActiveCreature();
	if (active == nullptr) return;

	std::cout << "\n=== TRAINING GROUNDS ===\n";
	std::cout << "Train " << active->getName() << " (+2 Stat, +15 xp, +15 Hunger):\n";
	std::cout << "1. Attack Drills\n";
	std::cout << "2. Defense Sparring\n";
	std::cout << "3. Speed Track\n";
	std::cout << "4. Leave\n";

	int choice = InputHelper::getInt("choose drill", 1, 4);
	if (choice >= 1 && choice <= 3)
	{
		active->trainStat(choice);
		m_statusMessage = "Completed a training session!";
		InputHelper::pauseScreen();
	}
	else
	{
		m_statusMessage = "Left the Training Grounds.";
	}
}

void CampMap::interactRestCabin()
{
	render();
	Creature* active = m_player.getActiveCreature();
	if (active == nullptr) return;

	std::cout << "\n=== REST CABIN ===\n";
	std::cout << "1. Rest & Restore Full Party HP\n";
	std::cout << "2. Use Healing Potion on Active Partner (You have: " << m_player.getPotionCount() << ")\n";
	std::cout << "3. Buy Healing Potion (15 Gold each | You have: " << m_player.getGold() << "G)\n";
	std::cout << "4. Switch Active Partner\n";
	std::cout << "5. Leave Cabin\n";

	int choice = InputHelper::getInt("Choose action", 1, 4);
	if(choice == 1)
	{
		m_player.healAllParty();
		std::cout << "Everyone in your party rested and recovered all HP!\n";
		m_statusMessage = "Rested the entire party at the cabin.";
		InputHelper::pauseScreen();
	}
	else if (choice == 2)
	{
		m_player.usePotionOnActive();
		m_statusMessage = "Used a potion at the cabin.";
		InputHelper::pauseScreen();
	}
	else if (choice == 3)
	{
		if (m_player.spendGold(15))
		{
			m_player.addPotions(1);
			std::cout << "Bought 1 Healing Potion! (Total: " << m_player.getPotionCount() << ")\n";
			m_statusMessage = "Bought a Healing Potion at the Rest Cabin.";
		}
		else 
		{
			std::cout << "[!] Not enough Gold! Win battles to earn more Gold.\n";
			m_statusMessage = "Not enough Gold for a potion.";
		}
		InputHelper::pauseScreen();
	}
	else if (choice == 4)
	{
		std::cout << "\n";
		m_player.displayParty();
		int partySize = static_cast<int>(m_player.getParty().size());
		if (partySize <= 1)
		{
			std::cout << "[!] You only have 1 creature in your party right now!\n";
		}
		else
		{
			int slot = InputHelper::getInt("Select creature slot to lead", 1, partySize);
			m_player.switchActiveCreature(slot - 1);
			m_statusMessage = "Switched active partner!";
		}
		InputHelper::pauseScreen();
	}
	else
	{
		m_statusMessage = "Left the Rest Cabin.";
	}
}

void CampMap::interactWildGrass()
{
	Creature* active = m_player.getActiveCreature();
	if (active == nullptr || active->isFainted())
	{
		m_statusMessage = "Your partner is fainted! Visit the Rest Cabin [R] before entering tall grass.";
		return;
	}
	// 40% chance to trigger a wild encounter per step
	if (std::rand() % 100 < 40)
	{
		Creature wildEnemy = Creature::createWildCreature(active->getLevel());
		BattleSystem battle(m_player, wildEnemy);
		battle.startBattle();
		m_statusMessage = "Returned from a wild battle!";
	}
	else
	{
		m_statusMessage = "Walking through tall wild grass...";
	}
}

void CampMap::run()
{
	while (m_inCamp)
	{
		render();
		char key = InputHelper::getSingleKey();
		handleMovement(key);
	}
}