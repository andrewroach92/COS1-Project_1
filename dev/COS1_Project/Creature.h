#pragma once
#include <string>
#include <vector>


// Represents an attack or skill a creature can use in battle
struct Move
{
	std::string name;
	std::string element;
	int power;
	int accuracy;
};

class Creature
{
private:
	std::string m_name;
	std::string m_species;
	std::string m_element;

	int m_level;
	int m_xp;
	int m_xpToNextLevel;

	int m_hp;
	int m_maxHp;
	int m_attack;
	int m_defense;
	int m_speed;
	int m_hunger; // 0 = Full, 100 = Starving

	std::vector<Move> m_moves;

	void levelUp();

	void checkEvolution();

public:
	Creature(std::string name, std::string species, std::string element, int maxHp, int attack, int defense, int speed, std::vector<Move> moves);

	// Getters
	std::string getName() const;
	std::string getSpecies() const;
	std::string getElement() const;
	int getLevel() const;
	int getXp() const;
	int getXpToNextLevel() const;
	int getHp() const;
	int getMaxHp() const;
	int getAttack() const;
	int getDefense() const;
	int getSpeed() const;
	int getHunger() const;
	bool isFainted() const;
	const std::vector<Move>& getMoves() const;

	// Care and progression methods
	void setName(const std::string& newName);
	void feed(int foodValue);
	void heal(int healAmout);
	void trainStat(int statChoice); // 1 = Attack, 2 = Defense, 3 = Speed
	void takeDamage(int damage);
	void gainXp(int amount);

	// Display methods
	void displayArt() const;
	void displayStatusCard() const;

	// Helper to generate the 3 starter creatures
	static Creature createStarter(int choice);

	// Scales stats up when spawning higher level wild creatures
	void setWildLevel(int targetLevel);

	// Helper to spawn a random wild creature scaled near active level
	static Creature createWildCreature(int targetLevel);

	// Restores exact saved progress when loading from a file
	void restoreProgress(int level, int xp, int xpToNext, int hp,  int maxHp, int attack, int defense, int speed, int hunger);

	// Rebuilds a creature's default move list by species name when loading
	static std::vector<Move> getDefaultMovesForSpecies(const std::string& species);
};