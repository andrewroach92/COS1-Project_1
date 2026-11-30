#pragma once
#include <string>


class GameMenu
{
private:
	
	bool m_isRunning;

	// Helper methods for display and validation
	void clearScreen() const;
	void pauseScreen() const;
	void displayTitleBanner() const;
	int getValidatedChoice(int minOption, int maxOption) const;

	// Menu actions
	void startNewGame();
	void loadSavedGame();
	void showHowToPlay();

public:

	GameMenu();
	void run(); // Runs the main menu
};