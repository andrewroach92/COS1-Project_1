#include "Creature.h"
#include "AsciiArt.h"
#include "InputHelper.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>


Creature::Creature(std::string name, std::string species, std::string element, int maxHp, int attack, int defense, int speed,
	std::vector<Move> moves) : m_name(name), m_species(species), m_element(element), m_level(1), m_xp(0), m_xpToNextLevel(50),
	m_hp(maxHp), m_maxHp(maxHp), m_attack(attack), m_defense(defense), m_speed(speed), m_hunger(20), m_moves(moves)
{

}

// Getters
std::string Creature::getName() const
{
	return m_name;
}
std::string Creature::getSpecies() const
{
	return m_species;
}
std::string Creature::getElement() const
{
	return m_element;
}
int Creature::getLevel() const
{
	return m_level;
}
int Creature::getXp() const
{
	return m_xp;
}
int Creature::getXpToNextLevel() const
{
	return m_xpToNextLevel;
}
int Creature::getHp() const
{
	return m_hp;
}
int Creature::getMaxHp() const
{
	return m_maxHp;
}
int Creature::getAttack() const
{
	return m_attack;
}
int Creature::getDefense() const
{
	return m_defense;
}
int Creature::getSpeed() const
{
	return m_speed;
}
int Creature::getHunger() const
{
	return m_hunger;
}
bool Creature::isFainted() const
{
	return m_hp <= 0;
}
const std::vector<Move>& Creature::getMoves() const
{
	return m_moves;
}

void Creature::setName(const std::string& newName)
{
	if (!newName.empty())
	{
		m_name = newName;
	}
}

void Creature::feed(int foodValue)
{
	m_hunger = std::max(0, m_hunger - foodValue);
	heal(foodValue / 2);
	std::cout << m_name << " ate happily! hunger is now " << m_hunger << "/100.\n";
}

void Creature::heal(int healAmount)
{
	m_hp = std::min(m_maxHp, m_hp + healAmount);
}

void Creature::trainStat(int statChoice)
{
	if (m_hunger >= 85)
	{
		std::cout << "[!] " << m_name << " is too hungry to train! Feed it first.\n";
		return;
	}

	m_hunger = std::min(100, m_hunger + 15);
	switch (statChoice)
	{
	case 1:
		m_attack += 2;
		std::cout << m_name << "practiced strikes! Attack rose to " << m_attack << ".\n";
		break;
	case 2:
		m_defense += 2;
		std::cout << m_name << "practiced guarding! Defense rose to " << m_defense << ".\n";
		break;
	case 3:
		m_speed += 2;
		std::cout << m_name << " ran agility drills! Speed rose to " << m_speed << ".\n";
		break;
	}
	gainXp(15);
}

void Creature::takeDamage(int damage)
{
	m_hp = std::max(0, m_hp - damage);
}

void Creature::gainXp(int amount)
{
	m_xp += amount;
	while (m_xp >= m_xpToNextLevel)
	{
		m_xp -= m_xpToNextLevel;
		levelUp();
	}
}

void Creature::levelUp()
{
	++m_level;
	m_xpToNextLevel += 25;
	m_maxHp += 8;
	m_hp = m_maxHp;
	m_attack += 2;
	m_defense += 2;
	m_speed += 2;

	std::cout << "\n*** LEVEL UP! " << m_name << " reached level " << m_level << "! ***\n";
}

void Creature::displayArt() const
{
	std::cout << AsciiArt::getCreatureArt(m_species) << "\n";
}

void Creature::displayStatusCard() const
{
	std::cout << "+--------------------------------------+\n";
	std::cout << "  " << m_name << " (" << m_species << ") - Lv." << m_level << "\n";
	std::cout << "  Element: " << m_element << "\n";
	std::cout << "+--------------------------------------+\n";

	if (m_element == "Fire") InputHelper::setColor(ConsoleColor::Red);
	else if (m_element == "Water") InputHelper::setColor(ConsoleColor::Cyan);
	else if (m_element == "Grass") InputHelper::setColor(ConsoleColor::Green);

	displayArt();
	InputHelper::resetColor();

	int hpSegment = (m_maxHp > 0) ? (m_hp * 10) / m_maxHp : 0;
	std::string hpBar(hpSegment, '#');
	hpBar += std::string(10 - hpSegment, '-');

	std::cout << "+--------------------------------------+\n";
	std::cout << "  HP:      [";
	if (hpSegment <= 3) InputHelper::setColor(ConsoleColor::Red);
	else if (hpSegment <= 6) InputHelper::setColor(ConsoleColor::Yellow);
	else InputHelper::setColor(ConsoleColor::Green);
	std::cout << hpBar;
	InputHelper::resetColor();
	std::cout << "] " << m_hp << "/" << m_maxHp << "\n";

	std::cout << "  Hunger;  " << m_hunger << " / 100\n";
	std::cout << "  XP:      " << m_xp << " / " << m_xpToNextLevel << "\n";
	std::cout << "  ATK: " << m_attack << " | DEF: " << m_defense << " | SPD: " << m_speed << "\n";
	std::cout << "+--------------------------------------+\n";
}

Creature Creature::createStarter(int choice)
{
	if (choice == 1)
	{
		std::vector<Move> moves =
		{
			{ "Scratch", "Normal", 12, 100 },
			{ "Ember Spark", "Fire", 18, 95 }
		};
		return Creature("Magmora", "Magmora", "Fire", 42, 14, 9, 12, moves);
	}
	else if (choice == 2)
	{
		std::vector<Move> moves =
		{
			{ "Tackle", "Normal", 12, 100 },
			{ "Bubble Jet", "Water", 18, 95 }
		};
		return Creature("Ripplefin", "Ripplefin", "Water", 46, 11, 13, 10, moves);
	}
	else
	{
		std::vector<Move> moves =
		{
			{ "Vine Whip", "Grass", 16, 95 },
			{ "Quick Nibble", "Normal", 12, 100 }
		};
		return Creature("Mosskit", "Mosskit", "Grass", 44, 12, 11, 13, moves);
	}
}

void Creature::setWildLevel(int targetLevel)
{
	while (m_level < targetLevel)
	{
		m_level++;
		m_xpToNextLevel += 25;
		m_maxHp += 6;
		m_hp = m_maxHp;
		m_attack += 2;
		m_defense += 2;
		m_speed += 1;
	}
}

Creature Creature::createWildCreature(int targetLevel)
{
	int roll = std::rand() % 6;
	int spawnLevel = std::max(1, targetLevel + (std::rand() % 2) - 1);

	if (roll == 0) 
	{
		std::vector<Move> moves =
		{
			{ "Quick Bite", "Normal", 12, 100 },
			{ "Flame Dash", "Fire", 17, 95 }
		};
		Creature wild("Wild Sparkfox", "Sparkfox", "Fire", 38, 13, 8, 14, moves);
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else if (roll == 1) 
	{
		std::vector<Move> moves =
		{
			{ "Claw Pinch", "Normal", 13, 100 },
			{ "Aqua Snap", "Water", 17, 95 }
		};
		Creature wild("Wild Tidecrab", "Tidecrab", "Water", 44, 11, 14, 8, moves);
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else if (roll == 2)
	{
		std::vector<Move> moves =
		{
			{ "Body Slam", "Normal", 13, 100 },
			{ "Spore Shot", "Grass", 16, 95 }
		};
		Creature wild("Wild Mossback", "Mossback", "Grass", 46, 10, 13, 7, moves);
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else
	{
		int starterIndex = roll - 2; // Maps 3 -> 1, 4 -> 2, 5 -> 3
		Creature wild = Creature::createStarter(starterIndex);
		wild.setName("Wild " + wild.getSpecies());
		wild.setWildLevel(spawnLevel);
		return wild;
	}
}

void Creature::restoreProgress(int level, int xp, int xpToNext, int hp, int maxHp, int attack, int defense, int speed, int hunger)
{
	m_level = level;
	m_xp = xp;
	m_xpToNextLevel = xpToNext;
	m_maxHp = maxHp;
	m_hp = std::max(0, std::min(maxHp, hp));
	m_attack = attack;
	m_defense = defense;
	m_speed = speed;
	m_hunger = std::max(0, std::min(100, hunger));
}

std::vector<Move> Creature::getDefaultMovesForSpecies(const std::string& species)
{
	if (species == "Magmora")
	{
		return { { "Scratch", "Normal", 12, 100 }, { "Ember Spark", "Fire", 18, 95 } };
	}
	else if (species == "Ripplefin")
	{
		return { { "Tackle", "Normal", 12, 100 }, { "Bubble Jet", "Water", 18, 95 } };
	}
	else if (species == "Mosskit")
	{
		return { { "Vine Whip", "Grass", 16, 95 }, { "Quick Nibble", "Normal", 12, 100 } };
	}
	else if (species == "Sparkfox")
	{
		return { { "Quick Bite", "Normal", 12, 100 }, { "Flame Dash", "Fire", 17, 95 } };
	}
	else if (species == "Tidecrab")
	{
		return { { "Claw Pinch", "Normal", 13, 100 }, { "Aqua Snap", "Water", 17, 95 } };
	}
	else if (species == "Mossback")
	{
		return { { "Body Slam", "Normal", 13, 100 }, { "Spore Shot", "Grass", 16, 95 } };
	}
}