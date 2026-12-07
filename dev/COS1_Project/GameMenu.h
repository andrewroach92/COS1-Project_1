#pragma once
#include <string>
#include <memory>
#include "Player.h"

class GameMenu
{
private:
	
	bool m_isRunning;
	std::unique_ptr<Player> m_player;

	// Menu actions
	void displayTitleBanner() const;
	void startNewGame();
	void loadSavedGame();
	void showHowToPlay() const;

public:

	GameMenu();
	void run(); // Runs the main menu
};