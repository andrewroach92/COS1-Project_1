#pragma once
#include <vector>
#include <string>
#include "Player.h"
#include "Creature.h"


class BattleSystem
{
private:
	Player& m_player;
	Creature m_enemy;
	std::vector<std::string> m_battleLog;
	bool m_battleOver;

	void addLog(const std::string& message);
	void renderBattleScreen() const;
	void printHpBar(int hp, int maxHp) const;
	void setElementColor(const std::string& element) const;

	double getElementMultiplier(const std::string& attackElem, const std::string& defendElem) const;
	int calculateDamage(const Creature& attacker, const Creature& defender, const Move& move, bool& wasEffective) const;

	void executeAttack(Creature& attacker, Creature& defender, const Move& move);
	void executeEnemyTurn(Creature& playerCreature);
	void awardVictoryRewards(Creature& playerCreature);

public:
	BattleSystem(Player& player, const Creature& wildEnemy);
	void startBattle();
};