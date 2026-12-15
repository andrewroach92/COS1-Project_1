#pragma once
#include <string>
#include <vector>
#include "Creature.h"


class Player
{
private:
	std::string m_name;
	int m_gold;
	int m_foodCount;
	int m_potionCount;

	std::vector<Creature> m_party;
	Creature* m_activeCreature; // pointer to the currently active partner in the party

	void updateActivePointer(int index);

public:
	Player(const std::string& name);
	void setInventory(int gold, int foodCount, int potionCount);

	// Getters
	std::string getName() const;
	int getGold() const;
	int getFoodCount() const;
	int getPotionCount() const;
	int getActiveIndex() const;
	Creature* getActiveCreature();
	const std::vector<Creature>& getParty() const;

	// Party management
	void addCreature(const Creature& newCreature);
	bool switchActiveCreature(int index);
	void healAllParty();

	// Item and currency actions
	void addGold(int amount);
	bool spendGold(int amount);
	void addFood(int count);
	bool spendFood(int count = 1);
	void addPotions(int count);
	bool useFoodOnActive();
	bool usePotionOnActive();

	// Display methods
	void displayInventory() const;
	void displayParty() const;
};