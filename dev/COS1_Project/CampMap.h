#pragma once
#include <vector>
#include <string>
#include "Player.h"


class CampMap
{
private:
	Player& m_player;
	std::vector<std::string> m_grid;
	int m_playerRow;
	int m_playerCol;
	bool m_inCamp;
	std::string m_statusMessage;

	void initializeMap();
	void render() const;
	void handleMovement(char key);
	void checkTileInteraction(char tile);

	// Station interactions
	void interactFeedingStation();
	void interactTrainingDummy();
	void interactRestCabin();
	void interactWildGrass();

public:
	CampMap(Player& player);
	void run(); // Runs the camp exploration
};