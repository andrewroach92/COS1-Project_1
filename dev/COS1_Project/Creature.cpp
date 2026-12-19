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
	checkEvolution();
}

void Creature::checkEvolution() {
	struct EvoStep {
		int requiredLevel;
		std::string currentSpecies;
		std::string nextSpecies;
		Move learnedMove;
	};

	// Stage 1 -> Stage 2 at Level 25 | Stage 2 -> Stage 3 at Level 50
	const std::vector<EvoStep> evoChart = {
		// 1. Magmora Line [Fire]
		{ 25, "Magmora",     "Solacore",{ "Solar Flare",    "Fire",  24, 95 } },
		{ 50, "Solacore",    "Vulcanox",{ "Volcanic Rupture","Fire", 34, 90 } },

		// 2. Ripplefin Line [Water]
		{ 25, "Ripplefin",   "Tidalkin",{ "Tidal Crash",    "Water", 24, 95 } },
		{ 50, "Tidalkin",    "Leviathor",{ "Abyssal Surge",  "Water", 34, 90 } },

		// 3. Mosskit Line [Grass]
		{ 25, "Mosskit",     "Brambleclaw",{ "Thorn Slash",    "Grass", 24, 95 } },
		{ 50, "Brambleclaw", "Verdantaur",{ "Forest Wrath",   "Grass", 34, 90 } },

		// 4. Sparkfox Line [Fire]
		{ 25, "Sparkfox",    "Flarelynx",{ "Flare Blitz",    "Fire",  24, 95 } },
		{ 50, "Flarelynx",   "Infernoclaw",{ "Hellfire Rend",  "Fire",  34, 90 } },

		// 5. Tidecrab Line [Water]
		{ 25, "Tidecrab",    "Carapincer",{ "Crushing Clamp", "Water", 24, 95 } },
		{ 50, "Carapincer",  "Dreadnaughtus",{ "Tsunami Crush",  "Water", 34, 90 } },

		// 6. Mossback Line [Grass]
		{ 25, "Mossback",    "Boulderdon",{ "Rock Tomb",      "Grass", 24, 95 } },
		{ 50, "Boulderdon",  "Terramoth",{ "Tectonic Slam",  "Grass", 34, 90 } },

		// 7. Emberisk Line [Fire]
		{ 25, "Emberisk",    "Pyreclaw",{ "Blazing Talon",  "Fire",  24, 95 } },
		{ 50, "Pyreclaw",    "Ignisdrake",{ "Dragon Nova",    "Fire",  34, 90 } },

		// 8. Shellpip Line [Water]
		{ 25, "Shellpip",    "Clawtide",{ "Riptide Vice",   "Water", 24, 95 } },
		{ 50, "Clawtide",    "Abyssalord",{ "Maelstrom",      "Water", 34, 90 } },

		// 9. Sproutling Line [Grass]
		{ 25, "Sproutling",  "Thornbush",{ "Needle Storm",   "Grass", 24, 95 } },
		{ 50, "Thornbush",   "Elderwood",{ "Ancient Overgrowth","Grass",34, 90 } }
	};

	for (const EvoStep& step : evoChart) {
		if (m_level >= step.requiredLevel && m_species == step.currentSpecies) {
			if (m_name == m_species) {
				m_name = step.nextSpecies;
			}
			m_species = step.nextSpecies;

			// 1.25x (25%) stat boost upon evolving
			m_maxHp = static_cast<int>(m_maxHp * 1.25);
			m_hp = m_maxHp;
			m_attack = static_cast<int>(m_attack * 1.25);
			m_defense = static_cast<int>(m_defense * 1.25);
			m_speed = static_cast<int>(m_speed * 1.25);

			m_moves.push_back(step.learnedMove);

			InputHelper::setColor(ConsoleColor::Yellow);
			std::cout << "\n========================================\n";
			std::cout << "  EVOLUTION! " << step.currentSpecies << " evolved into " << m_species << "!\n";
			std::cout << "  Stats boosted by 25% and learned " << step.learnedMove.name << "!\n";
			std::cout << "========================================\n";
			InputHelper::resetColor();
			displayArt();
			break;
		}
	}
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
	int roll = std::rand() % 9;
	int spawnLevel = std::max(1, targetLevel + (std::rand() % 2) - 1);

	if (roll < 3)
	{
		Creature wild = Creature::createStarter(roll + 1);
		wild.setName("Wild " + wild.getSpecies());
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else if (roll == 3)
	{
		Creature wild("Wild Sparkfox", "Sparkfox", "Fire", 38, 13, 8, 14, getDefaultMovesForSpecies("Sparkfox"));
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else if (roll == 4)
	{
		Creature wild("Wild Tidecrab", "Tidecrab", "Water", 44, 11, 14, 8, getDefaultMovesForSpecies("Tidecrab"));
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else if (roll == 5)
	{
		Creature wild("Wild Mossback", "Mossback", "Grass", 46, 10, 13, 7, getDefaultMovesForSpecies("Mossback"));
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else if (roll == 6)
	{
		Creature wild("Wild Emberisk", "Emberisk", "Fire", 40, 13, 10, 13, getDefaultMovesForSpecies("Emberisk"));
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else if (roll == 7)
	{
		Creature wild("Wild Shellpip", "Shellpip", "Water", 43, 12, 13, 9, getDefaultMovesForSpecies("Shellpip"));
		wild.setWildLevel(spawnLevel);
		return wild;
	}
	else
	{
		Creature wild("Wild Sproutling", "Sproutling", "Grass", 45, 11, 11, 11, getDefaultMovesForSpecies("Sproutling"));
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
		return { { "Scratch", "Normal", 12, 100 },{ "Ember Spark", "Fire", 18, 95 } };
	}
	if (species == "Solacore")
	{
		return { { "Scratch", "Normal", 12, 100 },{ "Ember Spark", "Fire", 18, 95 },{ "Solar Flare", "Fire", 24, 95 } };
	}
	if (species == "Vulcanox")
	{
		return { { "Scratch", "Normal", 12, 100 },{ "Ember Spark", "Fire", 18, 95 },{ "Solar Flare", "Fire", 24, 95 },{ "Volcanic Rupture", "Fire", 34, 90 } };
	}

	if (species == "Ripplefin")
	{
		return { { "Tackle", "Normal", 12, 100 },{ "Bubble Jet", "Water", 18, 95 } }; 
	}
	if (species == "Tidalkin")
	{
		return { { "Tackle", "Normal", 12, 100 },{ "Bubble Jet", "Water", 18, 95 },{ "Tidal Crash", "Water", 24, 95 } }; 
	}
	if (species == "Leviathor")
	{
		return { { "Tackle", "Normal", 12, 100 },{ "Bubble Jet", "Water", 18, 95 },{ "Tidal Crash", "Water", 24, 95 },{ "Abyssal Surge", "Water", 34, 90 } }; 
	}

	if (species == "Mosskit")
	{
		return { { "Vine Whip", "Grass", 16, 95 },{ "Quick Nibble", "Normal", 12, 100 } }; 
	}
	if (species == "Brambleclaw")
	{
		return { { "Vine Whip", "Grass", 16, 95 },{ "Quick Nibble", "Normal", 12, 100 },{ "Thorn Slash", "Grass", 24, 95 } }; 
	}
	if (species == "Verdantail")
	{
		return { { "Vine Whip", "Grass", 16, 95 },{ "Quick Nibble", "Normal", 12, 100 },{ "Thorn Slash", "Grass", 24, 95 },{ "Forest Wrath", "Grass", 34, 90 } }; 
	}

	if (species == "Sparkfox")
	{
		return { { "Quick Bite", "Normal", 12, 100 },{ "Flame Dash", "Fire", 17, 95 } }; 
	}
	if (species == "Flarelynx")
	{
		return { { "Quick Bite", "Normal", 12, 100 },{ "Flame Dash", "Fire", 17, 95 },{ "Flare Blitz", "Fire", 24, 95 } }; 
	}
	if (species == "Infernoclaw")
	{
		return { { "Quick Bite", "Normal", 12, 100 },{ "Flame Dash", "Fire", 17, 95 },{ "Flare Blitz", "Fire", 24, 95 },{ "Hellfire Rend", "Fire", 34, 90 } };
	}

	if (species == "Tidecrab")
	{
		return { { "Claw Pinch", "Normal", 13, 100 },{ "Aqua Snap", "Water", 17, 95 } }; 
	}
	if (species == "Carapincer")
	{
		return { { "Claw Pinch", "Normal", 13, 100 },{ "Aqua Snap", "Water", 17, 95 },{ "Crushing Clamp", "Water", 24, 95 } }; 
	}
	if (species == "Dreadnaughtus")
	{
		return { { "Claw Pinch", "Normal", 13, 100 },{ "Aqua Snap", "Water", 17, 95 },{ "Crushing Clamp", "Water", 24, 95 },{ "Tsunami Crush", "Water", 34, 90 } }; 
	}

	if (species == "Mossback")
	{
		return { { "Body Slam", "Normal", 13, 100 },{ "Spore Shot", "Grass", 16, 95 } }; 
	}
	if (species == "Boulderdon")
	{
		return { { "Body Slam", "Normal", 13, 100 },{ "Spore Shot", "Grass", 16, 95 },{ "Rock Tomb", "Grass", 24, 95 } }; 
	}
	if (species == "Terramoth")
	{
		return { { "Body Slam", "Normal", 13, 100 },{ "Spore Shot", "Grass", 16, 95 },{ "Rock Tomb", "Grass", 24, 95 },{ "Tectonic Slam", "Grass", 34, 90 } }; 
	}

	if (species == "Emberisk")
	{
		return { { "Tail Whip", "Normal", 12, 100 },{ "Cinder Spit", "Fire", 17, 95 } }; 
	}
	if (species == "Pyreclaw")
	{
		return { { "Tail Whip", "Normal", 12, 100 },{ "Cinder Spit", "Fire", 17, 95 },{ "Blazing Talon", "Fire", 24, 95 } }; 
	}
	if (species == "Ignisdrake")
	{
		return { { "Tail Whip", "Normal", 12, 100 },{ "Cinder Spit", "Fire", 17, 95 },{ "Blazing Talon", "Fire", 24, 95 },{ "Dragon Nova", "Fire", 34, 90 } }; 
	}

	if (species == "Shellpip")
	{
		return { { "Shell Bash", "Normal", 12, 100 },{ "Water Pulse", "Water", 17, 95 } }; 
	}
	if (species == "Clawtide")
	{
		return { { "Shell Bash", "Normal", 12, 100 },{ "Water Pulse", "Water", 17, 95 },{ "Riptide Vice", "Water", 24, 95 } }; 
	}
	if (species == "Abyssalord")
	{
		return { { "Shell Bash", "Normal", 12, 100 },{ "Water Pulse", "Water", 17, 95 },{ "Riptide Vice", "Water", 24, 95 },{ "Maelstrom", "Water", 34, 90 } }; 
	}

	if (species == "Sproutling")
	{
		return { { "Seed Toss", "Grass", 16, 95 },{ "Tackle", "Normal", 12, 100 } }; 
	}
	if (species == "Thornbush")
	{
		return { { "Seed Toss", "Grass", 16, 95 },{ "Tackle", "Normal", 12, 100 },{ "Needle Storm", "Grass", 24, 95 } }; 
	}
	if (species == "Elderwood")
	{
		return { { "Seed Toss", "Grass", 16, 95 },{ "Tackle", "Normal", 12, 100 },{ "Needle Storm", "Grass", 24, 95 },{ "Ancient Overgrowth", "Grass", 34, 90 } };
	}

	return { { "Tackle", "Normal", 12, 100 } };
}