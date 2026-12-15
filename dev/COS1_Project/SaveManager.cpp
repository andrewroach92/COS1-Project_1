#include "SaveManager.h"
#include <fstream>
#include <iostream>
#include <stdexcept>


bool SaveManager::saveGame(const Player& player, const std::string& filename)
{
	std::ofstream outFile(filename);
	if (!outFile.is_open())
	{
		std::cout << "[!] Error: Could not open " << filename << " for saving.\n";
		return false;
	}

	// Player info
	outFile << player.getName() << "\n";
	outFile << player.getGold() << "\n";
	outFile << player.getFoodCount() << "\n";
	outFile << player.getPotionCount() << "\n";
	outFile << player.getActiveIndex() << "\n";

	// Party size
	const std::vector<Creature>& party = player.getParty();
	outFile << party.size() << "\n";

	// Each creature's stats
	for (const Creature& c : party)
	{
		outFile << c.getName() << "\n";
		outFile << c.getSpecies() << "\n";
		outFile << c.getElement() << "\n";
		outFile << c.getLevel() << "\n";
		outFile << c.getXp() << "\n";
		outFile << c.getXpToNextLevel() << "\n";
		outFile << c.getHp() << "\n";
		outFile << c.getMaxHp() << "\n";
		outFile << c.getAttack() << "\n";
		outFile << c.getDefense() << "\n";
		outFile << c.getSpeed() << "\n";
		outFile << c.getHunger() << "\n";
	}

	outFile.close();
	return true;
}

std::unique_ptr<Player> SaveManager::loadGame(const std::string& filename)
{
	std::ifstream inFile(filename);
	if (!inFile.is_open())
	{
		std::cout << "[!] No save file found (" << filename << "). Start a New Game first!\n";
		return nullptr;
	}

	try
	{
		std::string line;

		auto readLine = [&inFile, &line]() -> std::string
			{
				if (!std::getline(inFile, line))
				{
					throw std::runtime_error("Unexpected end of save file.");
				}
				return line;
			};

		std::string playerName = readLine();
		int gold = std::stoi(readLine());
		int food = std::stoi(readLine());
		int potions = std::stoi(readLine());
		int activeIndex = std::stoi(readLine());
		int partySize = std::stoi(readLine());

		if (partySize <= 0 || partySize > 50)
		{
			throw std::runtime_error("Invalid party size in save file.");
		}

		auto loadedPlayer = std::make_unique<Player>(playerName);
		loadedPlayer->setInventory(gold, food, potions);

		for (int i = 0; i < partySize; ++i)
		{
			std::string cName = readLine();
			std::string species = readLine();
			std::string element = readLine();
			int level = std::stoi(readLine());
			int xp = std::stoi(readLine());
			int xpToNext = std::stoi(readLine());
			int hp = std::stoi(readLine());
			int maxHp = std::stoi(readLine());
			int attack = std::stoi(readLine());
			int defense = std::stoi(readLine());
			int speed = std::stoi(readLine());
			int hunger = std::stoi(readLine());

			std::vector<Move> moves = Creature::getDefaultMovesForSpecies(species);
			Creature c(cName, species, element, maxHp, attack, defense, speed, moves);
			c.restoreProgress(level, xp, xpToNext, hp, maxHp, attack, defense, speed, hunger);
			loadedPlayer->addCreature(c);
		}

		// Restores whichever creature was active (unless fainted)
		if (activeIndex > 0 && activeIndex < partySize)
		{
			loadedPlayer->switchActiveCreature(activeIndex);
		}

		inFile.close();
		return loadedPlayer;
	}
	catch (const std::exception& e)
	{
		std::cout << "[!] Save file appears corrupted or unreadable (" << e.what() << ").\n";
		inFile.close();
		return nullptr;
	}
}