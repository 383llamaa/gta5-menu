#include "Menu.h"
#include "Input.h"
#include "../modules/Player.h"
#include "../modules/Weapons.h"
#include "../modules/Aimbot.h"
#include "../modules/ESP.h"
#include "../modules/Vehicle.h"
#include "../modules/Noclip.h"
#include "../modules/Money.h"
#include "../utils/Logger.h"
#include "natives.h"
#include <string>

namespace Menu {
static bool open = false;
static int tab = 0;
static int selected = 0;
static const char* tabs[] = {"PLAYER","AIMBOT","ESP","VEHICLES","WEAPONS","MONEY","SETTINGS"};
void Initialize() { Logger::Info("Menu initialized; F5 toggles it"); }
static void DrawText(const char* s, float x, float y, float scale, int r, int g, int b) {
    UI::SET_TEXT_FONT(0); UI::SET_TEXT_SCALE(scale, scale); UI::SET_TEXT_COLOUR(r,g,b,255);
    UI::SET_TEXT_OUTLINE(); UI::BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(s); UI::END_TEXT_COMMAND_DISPLAY_TEXT(x,y);
}
void Render() {
    if (Input::Pressed(VK_F5)) open = !open;
    if (!open) return;
    if (Input::Pressed(VK_LEFT)) { tab = (tab + 6) % 7; selected = 0; }
    if (Input::Pressed(VK_RIGHT)) { tab = (tab + 1) % 7; selected = 0; }
    if (Input::Pressed(VK_UP)) selected = (selected + 9) % 10;
    if (Input::Pressed(VK_DOWN)) selected = (selected + 1) % 10;
    if (Input::Pressed(VK_BACK)) open = false;

    GRAPHICS::DRAW_RECT(0.17f,0.39f,0.30f,0.60f,8,8,12,225,false);
    GRAPHICS::DRAW_RECT(0.17f,0.105f,0.30f,0.055f,150,15,35,245,false);
    DrawText("LEGACY TRAINER",0.055f,0.086f,0.40f,255,255,255);
    for (int i=0;i<7;i++) DrawText(tabs[i],0.035f+i*0.041f,0.145f,0.21f,
        i==tab?255:150,i==tab?65:150,i==tab?75:150);
    DrawText("MODULE MENU FOUNDATION",0.055f,0.22f,0.28f,235,235,235);
    DrawText("Modules are isolated in their own source files.",0.055f,0.27f,0.22f,190,190,190);
    DrawText("F5 MENU  LEFT/RIGHT TAB  BACKSPACE CLOSE",0.035f,0.67f,0.18f,190,190,190);
}
}
