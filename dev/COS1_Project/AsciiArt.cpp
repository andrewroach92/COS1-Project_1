#include "AsciiArt.h"


std::string AsciiArt::getTitleBanner()
{
	return R"(############################################################
============================================================
                     T A M E R   H A V E N
============================================================
############################################################)";
}

std::string AsciiArt::getVictoryBanner()
{
	return R"(+----------------------+
|      VICTORY!        |
+----------------------+)";
}

std::string AsciiArt::getDefeatBanner()
{
	return R"(+----------------------+
|       DEFEAT         |
+----------------------+)";
}

std::string AsciiArt::getCreatureArt(const std::string& species)
{
	if (species == "Magmora")
	{
        return R"(      (   )
     (     )
    (  .-.  )
     '-( )-'
       / \
      /   \
     /____ \
       ||||)";
	}
    else if (species == "Ripplefin")
    {
        return R"(      .---.
    .' o o '.
  =(   \_/   )=
    '.     .'
      '---'\
           ))
          ((
           '
)";
    }
    else if (species == "Mosskit")
    {
        return R"(      /\     /\
     /  \___/  \

    |   o   o   |
     \   \_/   /
      '._____.'\
       //   \\  ))
      (_)   (_) \/)";
    }
    // Fallback placeholder art for any new species you add later
    return R"(???????)";
}