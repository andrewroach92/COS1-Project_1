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
    else if (species == "Sparkfox") 
    {
        return R"(
             /\_/\   ((
            ( >.< )  ))
             > ^ <  //
            / | | \//
           (_/   \_)
        )";
    }
    else if (species == "Tidecrab") 
    {
        return R"(
            (\/)  _  (\/)
             \ \_/ \_/ /
              ( o   o )
             /|=======|\
            (_/       \_)
        )";
    }
    else if (species == "Mossback")
    {
        return R"(
              .-------.
             / #  #  # \
            ( o       o )
             \_________/
              U  U U  U
        )";
        // Fallback placeholder art for any new species you add later
        return R"(???????)";
    }
}