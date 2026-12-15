#include "Player.h"
#include <iostream>
#include<algorithm>


Player::Player(const std::string& name) : m_name(name), m_gold(50), m_foodCount(3), m_potionCount(2), m_activeCreature(nullptr)
{

}
void Player::setInventory(int gold, int foodCount, int potionCount)
{
	m_gold = std::max(0, gold);
	m_foodCount = std::max(0, foodCount);
	m_potionCount = std::max(0, potionCount);
}

void Player::updateActivePointer(int index)
{
	if (index >= 0 && index < static_cast<int>(m_party.size()))
	{
		m_activeCreature = &m_party[index];
	}
	else
	{
		m_activeCreature = nullptr;
	}
}

// Getters
std::string Player::getName() const
{
	return m_name;
}
int Player::getGold() const
{
	return m_gold;
}
int Player::getFoodCount() const
{
	return m_foodCount;
}
int Player::getPotionCount() const
{
	return m_potionCount;
}
int Player::getActiveIndex() const
{
	if (m_activeCreature == nullptr)
	{
		return 0;
	}
	for (size_t i = 0; i < m_party.size(); ++i)
	{
		if (&m_party[i] == m_activeCreature)
		{
			return static_cast<int>(i);
		}
	}
	return 0;
}
Creature* Player::getActiveCreature()
{
	return m_activeCreature;
}
const std::vector<Creature>& Player::getParty() const
{
	return m_party;
}

// Party managment
void Player::addCreature(const Creature& newCreature)
{
	// Track the current active index before pushing to vector (in case vector reallocates)
	int currentActiveIndex = 0;
	if (m_activeCreature != nullptr && !m_party.empty())
	{
		for (size_t i = 0; i < m_party.size(); ++i)
		{
			if (&m_party[i] == m_activeCreature)
			{
				currentActiveIndex = static_cast<int>(i);
				break;
			}
		}
	}

	m_party.push_back(newCreature);
	updateActivePointer(currentActiveIndex);
}

bool Player::switchActiveCreature(int index)
{
	if (index < 0 || index >= static_cast<int>(m_party.size()))
	{
		std::cout << "[!] Invalid party slot.\n";
		return false;
	}
	if (m_party[index].isFainted())
	{
		std::cout << "[!] " << m_party[index].getName() << " has Fainted and cannot take the lead!\n";
		return false;
	}

	updateActivePointer(index);
	std::cout << m_activeCreature->getName() << " is now your active partner!\n";
	return true;
}

void Player::healAllParty()
{
	for (Creature& member : m_party)
	{
		member.heal(member.getMaxHp());
	}
}

// Item and currency actions
void Player::addGold(int amount)
{
	if (amount > 0)
	{
		m_gold += amount;
	}
}

bool Player::spendGold(int amount)
{
	if (amount <= 0 || m_gold < amount)
	{
		return false;
	}
	m_gold -= amount;
	return true;
}

void Player::addFood(int count)
{
	if (count > 0)
	{
		m_foodCount += count;
	}
}

bool Player::spendFood(int count)
{
	if (count <= 0 || m_foodCount < count)
	{
		return false;
	}
	m_foodCount -= count;
	return true;
}

void Player::addPotions(int count)
{
	if (count > 0)
	{
		m_potionCount += count;
	}
}

bool Player::useFoodOnActive()
{
	if (m_activeCreature == nullptr)
	{
		std::cout << "[!] You do not have an active creature.\n";
		return false;
	}
	if (m_foodCount <= 0)
	{
		std::cout << "[!] You are out of Creature Food.\n";
		return false;
	}

	m_foodCount--;
	m_activeCreature->feed(30);
	return true;
}

bool Player::usePotionOnActive()
{
	if (m_activeCreature == nullptr)
	{
		std::cout << "[!] You do not have an active creature.\n";
		return false;
	}
	if (m_potionCount <= 0)
	{
		std::cout << "[!] You are out of Healing Potions!\n";
		return false;
	}
	if (m_activeCreature->getHp() >= m_activeCreature->getMaxHp())
	{
		std::cout << "[!] " << m_activeCreature->getName() << " is already at full health!\n";
		return false;
	}

	m_potionCount--;
	m_activeCreature->heal(25);
	std::cout << "Used Healing Potion! " << m_activeCreature->getName() << " recovered health (" << m_activeCreature->getHp() << "/"
		<< m_activeCreature->getMaxHp() << ").\n";
	return true;
}

// Display methods
void Player::displayInventory() const
{
	std::cout << "+--------------------------------------+\n";
	std::cout << "  TAMER: " << m_name << "\n";
	std::cout << "  Gold:            " << m_gold << " G\n";
	std::cout << "  Creature Food:   " << m_foodCount << "\n";
	std::cout << "  Healing Potions: " << m_potionCount << "\n";
	std::cout << "+-----------------------------------------------+\n";
}

void Player::displayParty() const
{
	std::cout << "=== " << m_name << "'s Creature Party ===\n";
	if (m_party.empty())
	{
		std::cout << "  (No creatures in party)\n";
		return;
	}

	for (size_t i = 0; i < m_party.size(); ++i)
	{
		std::string activeTag = (&m_party[i] == m_activeCreature) ? " [ACTIVE]" : "";
		std::cout << "  " << (i + 1) << ". " << m_party[i].getName() << " (" << m_party[i].getSpecies() << ") - Lv." << m_party[i].getLevel()
			<< " | HP: " << m_party[i].getHp() << "/" << m_party[i].getMaxHp() << activeTag << "\n";
	}
}