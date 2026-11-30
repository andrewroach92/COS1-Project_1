#pragma once
#include <string>
#include <memory>
#include "Player.h"

class GameMenu
{
private:
	
	bool m_isRunning;
	std::unique_ptr<Player> m_player;

	// Helper methods for display and validation
	void clearScreen() const;
	void pauseScreen() const;
	void displayTitleBanner() const;
	int getValidatedChoice(int minOption, int maxOption) const;
	std::string getValidatedName(const std::string& prompt) const;

	// Menu actions
	void startNewGame();
	void loadSavedGame();
	void showHowToPlay();

public:

	GameMenu();
	void run(); // Runs the main menu
};