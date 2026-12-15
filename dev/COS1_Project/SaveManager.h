#pragma once
#include <string>
#include <memory>
#include "Player.h"


class SaveManager
{
public:
	static bool saveGame(const Player& player, const std::string& filename = "savegame.txt");
	static std::unique_ptr<Player> loadGame(const std::string& filename = "savegame.txt");
};