#include "BattleSystem.h"
#include "AsciiArt.h"
#include "InputHelper.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>


BattleSystem::BattleSystem(Player& player, const Creature& wildEnemy) : m_player(player), m_enemy(wildEnemy), m_battleOver(false)
{
	addLog("A wild " + m_enemy.getSpecies() + " (Lv." + std::to_string(m_enemy.getLevel()) + ") appeared!");
}

void BattleSystem::addLog(const std::string& message)
{
	m_battleLog.push_back(message);
	if (m_battleLog.size() > 4)
	{
		m_battleLog.erase(m_battleLog.begin());
	}
}

void BattleSystem::setElementColor(const std::string& element) const
{
	if (element == "Fire")
	{
		InputHelper::setColor(ConsoleColor::Red);
	}
	else if (element == "Water")
	{
		InputHelper::setColor(ConsoleColor::Cyan);
	}
	else if (element == "Grass")
	{
		InputHelper::setColor(ConsoleColor::Green);
	}
	else
	{
		InputHelper::resetColor();
	}
}

void BattleSystem::printHpBar(int hp, int maxHp) const
{
	int segments = (maxHp > 0) ? (hp * 10) / maxHp : 0;
	segments = std::max(0, std::min(10, segments));
	std::string bar(segments, '#');
	bar += std::string(10 - segments, '-');

	std::cout << "[";
	if (segments <= 3)
	{
		InputHelper::setColor(ConsoleColor::Red);
	}
	else if (segments <= 6) 
	{
		InputHelper::setColor(ConsoleColor::Yellow);
	}
	else
	{
		InputHelper::setColor(ConsoleColor::Green);
	}
	std::cout << bar;
	InputHelper::resetColor();
	std::cout << "] " << hp << "/" << maxHp;
}

void BattleSystem::renderBattleScreen() const
{
	InputHelper::clearScreen();
	Creature* active = m_player.getActiveCreature();
	if (active == nullptr)
	{
		return;
	}

	std::cout << "====================================================\n";
	std::cout << "                 WILD CREATURE BATTLE               \n";
	std::cout << "====================================================\n";

	std::cout << " ENEMY: " << m_enemy.getName() << " [" << m_enemy.getElement() << "] - Lv." << m_enemy.getLevel() << "\n";
	std::cout << " HP:    ";
	printHpBar(m_enemy.getHp(), m_enemy.getMaxHp());
	std::cout << "\n";

	setElementColor(m_enemy.getElement());
	std::cout << AsciiArt::getCreatureArt(m_enemy.getSpecies()) << "\n";
	InputHelper::resetColor();

	std::cout << "----------------------------------------------------\n";

	std::cout << " PARTNER: " << active->getName() << " [" << active->getElement() << "] - Lv." << active->getLevel() << "\n";
	std::cout << " HP:      ";
	printHpBar(active->getHp(), active->getMaxHp());
	std::cout << "\n";

	setElementColor(active->getElement());
	std::cout << AsciiArt::getCreatureArt(active->getSpecies()) << "\n";
	InputHelper::resetColor();

	std::cout << "==================== BATTLE LOG ====================\n";
	for (const std::string& entry : m_battleLog)
	{
		std::cout << " > " << entry << "\n";
	}
	std::cout << "====================================================\n";
}

double BattleSystem::getElementMultiplier(const std::string& attackElem, const std::string& defendElem) const
{
	if ((attackElem == "Fire" && defendElem == "Grass") ||
		(attackElem == "Grass" && defendElem == "Water") ||
		(attackElem == "Water" && defendElem == "Fire"))
	{
		return 1.5;
	}
	if ((attackElem == "Fire" && defendElem == "Water") ||
		(attackElem == "Water" && defendElem == "Grass") ||
		(attackElem == "Grass" && defendElem == "Fire"))
	{
		return 0.75;
	}
	return 1.0;
}

int BattleSystem::calculateDamage(const Creature& attacker, const Creature& defender, const Move& move, bool& wasEffective) const
{
	double multipier = getElementMultiplier(move.element, defender.getElement());
	wasEffective = (multipier > 1.0);

	double rawDamage = (static_cast<double>(move.power) * (static_cast<double>(attacker.getAttack()) / std::max(1, defender.getDefense())))
		* multipier;
	int finalDamage = static_cast<int>(rawDamage);
	return std::max(2, finalDamage);
}

void BattleSystem::executeAttack(Creature& attacker, Creature& defender, const Move& move)
{
	int hitRoll = (std::rand() % 100) + 1;
	if (hitRoll > move.accuracy)
	{
		addLog(attacker.getName() + " used " + move.name + ", but missed!");
		return;
	}

	bool superEffective = false;
	int damage = calculateDamage(attacker, defender, move, superEffective);
	defender.takeDamage(damage);

	std::string msg = attacker.getName() + " used " + move.name + " for " + std::to_string(damage) + "dmg!";
	if (superEffective)
	{
		msg += " (Super effective!)";
	}
	addLog(msg);
}

void BattleSystem::executeEnemyTurn(Creature& playerCreature)
{
	if (m_enemy.isFainted() || m_battleOver)
	{
		return;
	}
	const std::vector<Move>& enemyMoves = m_enemy.getMoves();
	if (enemyMoves.empty())
	{
		return;
	}
	int moveIndex = std::rand() % static_cast<int>(enemyMoves.size());
	executeAttack(m_enemy, playerCreature, enemyMoves[moveIndex]);
}

void BattleSystem::awardVictoryRewards(Creature& playerCreature)
{
	int xpReward = 25 + (m_enemy.getLevel() * 10);
	int goldReward = 15 + (m_enemy.getLevel() * 5);

	InputHelper::clearScreen();
	InputHelper::setColor(ConsoleColor::Yellow);
	std::cout << AsciiArt::getVictoryBanner() << "\n";
	InputHelper::resetColor();

	std::cout << "Defeated " << m_enemy.getName() << "!\n";
	std::cout << "Earned +" << goldReward << " Gold and +" << xpReward << " XP!\n";

	m_player.addGold(goldReward);
	if (std::rand() % 100 < 10) // 10% bounus drop chance for a potion
	{
		m_player.addPotions(1);
		std::cout << "Lucky find! The wild creature dropped 1 Healing Potion!\n";
	}
	playerCreature.gainXp(xpReward);
	InputHelper::pauseScreen();
}

void BattleSystem::startBattle()
{
	Creature* active = m_player.getActiveCreature();
	if (active == nullptr || active->isFainted())
	{
		std::cout << "[!] Your active partner has fainted! Visit the Rest Cabin first.\n";
		InputHelper::pauseScreen();
		return;
	}

	while (!m_battleOver)
	{
		renderBattleScreen();

		std::cout << "\nChoose Action:\n";
		std::cout << "  1. Fight\n";
		std::cout << "  2. Use Healing Potion (Have: " << m_player.getPotionCount() << ")\n";
		std::cout << "  3. Tame Creature (Uses 1 Food | Have: " << m_player.getFoodCount() << ")\n";
		std::cout << "  4. Run Away\n";

		int action = InputHelper::getInt("Enter choice", 1, 4);

		if (action == 1)
		{
			const std::vector<Move>& moves = active->getMoves();
			std::cout << "\nSelect Move:\n";
			for (size_t i = 0; i < moves.size(); ++i)
			{
				std::cout << "  " << (i + 1) << ". " << moves[i].name << " [" << moves[i].element << "] (Pow: " << moves[i].power << ")\n";
			}
			std::cout << "  " << (moves.size() + 1) << ". Back\n";

			int moveChoice = InputHelper::getInt("Choose move", 1, static_cast<int>(moves.size()) + 1);
			if (moveChoice == static_cast<int>(moves.size()) + 1)
			{
				continue;
			}

			const Move& selectedMove = moves[moveChoice - 1];

			if (active->getSpeed() >= m_enemy.getSpeed())
			{
				executeAttack(*active, m_enemy, selectedMove);
				if (!m_enemy.isFainted())
				{
					executeEnemyTurn(*active);
				}
			}
			else
			{
				executeEnemyTurn(*active);
				if (!active->isFainted())
				{
					executeAttack(*active, m_enemy, selectedMove);
				}
			}
		}
		else if (action == 2)
		{
			if (m_player.usePotionOnActive())
			{
				addLog("Used a Healing Potion on " + active->getName() + "!");
				executeEnemyTurn(*active);
			}
			else
			{
				InputHelper::pauseScreen();
			}
		}
		else if (action == 3)
		{
			if (!m_player.spendFood(1))
			{
				addLog("Out of Creature Food! Cannot tame.");
			}
			else
			{
				double hpRatio = static_cast<double>(m_enemy.getHp()) / std::max(1, m_enemy.getMaxHp());
				int catchChance = static_cast<int>((1.0 - hpRatio) * 75) + 20;
				int roll = (std::rand() % 100) + 1;

				if (roll <= catchChance)
				{
					m_battleOver = true;
					Creature recruited = m_enemy;
					recruited.setName(recruited.getSpecies());
					recruited.heal(recruited.getMaxHp());
					m_player.addCreature(recruited);

					InputHelper::clearScreen();
					InputHelper::setColor(ConsoleColor::Green);
					std::cout << "=== TAMING SUCCESS! ===\n\n";
					InputHelper::resetColor();
					std::cout << recruited.getSpecies() << " joined your party!\n";
					m_player.displayParty();
					InputHelper::pauseScreen();
					return;
				}
				else
				{
					addLog("Offered food, but " + m_enemy.getName() + " resisted taming!");
					executeEnemyTurn(*active);
				}
			}
		}
		else if (action == 4)
		{
			addLog("Got away safely!");
			renderBattleScreen();
			InputHelper::pauseScreen();
			return;
		}

		if (m_enemy.isFainted())
		{
			m_battleOver = true;
			awardVictoryRewards(*active);
		}
		else if (active->isFainted())
		{
			m_battleOver = true;
			InputHelper::clearScreen();
			InputHelper::setColor(ConsoleColor::Red);
			std::cout << AsciiArt::getDefeatBanner() << "\n";
			InputHelper::resetColor();
			std::cout << active->getName() << " fainted! Hurry back to the Rest Cabin!\n";
			InputHelper::pauseScreen();
		}
	}
}