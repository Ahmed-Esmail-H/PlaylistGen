#pragma once
#include <map>
#include <string>
#include <functional>
#include "raygui.h"

using std::map;
using std::string;
using std::function;


#include "advance/style_advance.h"
#include "amber/style_amber.h"
#include "ashes/style_ashes.h"
#include "bluish/style_bluish.h"
#include "brick/style_brick.h"
#include "candy/style_candy.h"
#include "cherry/style_cherry.h"
#include "cyber/style_cyber.h"
#include "dark/style_dark.h"
#include "enefete/style_enefete.h"
#include "genesis/style_genesis.h"
#include "jungle/style_jungle.h"
#include "lavanda/style_lavanda.h"
#include "pocket/style_pocket.h"
#include "rltech/style_rltech.h"
#include "sunny/style_sunny.h"
#include "terminal/style_terminal.h"
#include "turbo/style_turbo.h"
#include "wisteria/style_wisteria.h"

map<string, function<void()>> themes = {
    { "Default",  GuiLoadStyleDefault },
    { "Advance",  GuiLoadStyleAdvance },
    { "Amber",    GuiLoadStyleAmber },
    { "Ashes",    GuiLoadStyleAshes },
    { "Bluish",   GuiLoadStyleBluish },
    { "Brick",    GuiLoadStyleBrick },
    { "Candy",    GuiLoadStyleCandy },
    { "Cherry",   GuiLoadStyleCherry },
    { "Cyber",    GuiLoadStyleCyber },
    { "Dark",     GuiLoadStyleDark },
    { "Enefete",  GuiLoadStyleEnefete },
    { "Genesis",  GuiLoadStyleGenesis },
    { "Jungle",   GuiLoadStyleJungle },
    { "Lavanda",  GuiLoadStyleLavanda },
    { "Pocket",   GuiLoadStylePocket },
    { "RLTech",   GuiLoadStyleRLTech },
    { "Sunny",    GuiLoadStyleSunny },
    { "Terminal", GuiLoadStyleTerminal },
    { "Turbo",    GuiLoadStyleTurbo },
    { "Wisteria", GuiLoadStyleWisteria },
};


string themeNames()
{
    string result;
    for (const auto& [name, load] : themes)
    {
        if (!result.empty()) 
            result += ";";

        result += name;
    }
    return result;
}