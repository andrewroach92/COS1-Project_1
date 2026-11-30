#pragma once
#include <string>


class AsciiArt
{
public:
	// Banners and UI graphics
	static std::string getTitleBanner();
	static std::string getVictoryBanner();
	static std::string getDefeatBanner();

	// Creature looked up by species name
	static std::string getCreatureArt(const std::string& species);
};