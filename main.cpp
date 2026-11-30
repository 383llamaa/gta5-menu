// Legacy Trainer - native ScriptHookV ASI starter.
// F5: open/close | Up/Down: select | Left/Right: tabs | Enter: toggle | Backspace: close
// Implemented in this starter: menu UI, God Mode, Infinite Ammo.
// ESP/aimbot/vehicle targeting/money/noclip are clearly marked as planned modules.

#include <windows.h>
#include <string>
#include "main.h"
#include "natives.h"

namespace
{
    bool g_menuOpen = false;
    bool g_godMode = false;
    bool g_infiniteAmmo = false;
    int g_selected = 0;
    int g_tab = 0;
    DWORD g_lastToggle = 0;
    DWORD g_lastNav = 0;

    enum Tab { PLAYER, AIMBOT, ESP, VEHICLES, WEAPONS, MONEY, SETTINGS, TAB_COUNT };
    const char* kTabs[TAB_COUNT] = {
        "PLAYER", "AIMBOT", "ESP", "VEHICLES", "WEAPONS", "MONEY", "SETTINGS"
    };

    struct PlayerOption { const char* label; bool* enabled; };
    PlayerOption g_playerOptions[] = {
        {"God Mode", &g_godMode},
        {"Infinite Ammo", &g_infiniteAmmo}
    };

    bool Pressed(int key, DWORD& last, DWORD delay = 170)
    {
        const DWORD now = GetTickCount();
        if ((GetAsyncKeyState(key) & 0x8000) && now - last >= delay)
        {
            last = now;
            return true;
        }
        return false;
    }

    void Text(const char* value, float x, float y, float scale,
              int r = 245, int g = 245, int b = 245, int a = 255)
    {
        UI::SET_TEXT_FONT(0);
        UI::SET_TEXT_SCALE(scale, scale);
        UI::SET_TEXT_COLOUR(r, g, b, a);
        UI::SET_TEXT_OUTLINE();
        UI::BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
        UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(value);
        UI::END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
    }

    void Rect(float x, float y, float width, float height,
              int r, int g, int b, int a)
    {
        GRAPHICS::DRAW_RECT(x, y, width, height, r, g, b, a, false);
    }

    void DrawMenu()
    {
        if (!g_menuOpen) return;

        // Main panel and red title strip.
        Rect(0.17f, 0.385f, 0.30f, 0.59f, 9, 9, 13, 225);
        Rect(0.17f, 0.105f, 0.30f, 0.055f, 150, 15, 35, 245);
        Text("LEGACY TRAINER", 0.055f, 0.086f, 0.42f, 255, 255, 255);

        // Tabs.
        for (int i = 0; i < TAB_COUNT; ++i)
        {
            const float x = 0.035f + static_cast<float>(i) * 0.041f;
            const bool active = (i == g_tab);
            Text(kTabs[i], x, 0.145f, 0.22f,
                 active ? 255 : 155, active ? 65 : 155, active ? 75 : 155);
        }

        if (g_tab == PLAYER)
        {
            for (int i = 0; i < 2; ++i)
            {
                const float y = 0.215f + static_cast<float>(i) * 0.060f;
                const bool selected = (i == g_selected);
                Rect(0.17f, y + 0.012f, 0.27f, 0.047f,
                     selected ? 105 : 24, selected ? 12 : 24,
                     selected ? 28 : 31, 235);
                const std::string line = std::string(g_playerOptions[i].label) +
                    (*g_playerOptions[i].enabled ? "   [ON]" : "   [OFF]");
                Text(line.c_str(), 0.055f, y, 0.30f);
            }
        }
        else
        {
            Text("MODULE NOT IMPLEMENTED YET", 0.055f, 0.22f, 0.29f, 245, 85, 95);
            Text("This tab is reserved for the next build.", 0.055f, 0.27f, 0.23f);
        }

        Text("F5 OPEN/CLOSE   ARROWS NAVIGATE   ENTER TOGGLE",
             0.035f, 0.665f, 0.19f, 190, 190, 190);
    }

    void HandleInput()
    {
        if (Pressed(VK_F5, g_lastToggle, 250))
            g_menuOpen = !g_menuOpen;

        if (!g_menuOpen) return;

        if (Pressed(VK_UP, g_lastNav))
        {
            if (g_tab == PLAYER) g_selected = (g_selected + 1) % 2;
        }
        if (Pressed(VK_DOWN, g_lastNav))
        {
            if (g_tab == PLAYER) g_selected = (g_selected + 1) % 2;
        }
        if (Pressed(VK_LEFT, g_lastNav))
            g_tab = (g_tab + TAB_COUNT - 1) % TAB_COUNT;
        if (Pressed(VK_RIGHT, g_lastNav))
            g_tab = (g_tab + 1) % TAB_COUNT;
        if (Pressed(VK_RETURN, g_lastNav) && g_tab == PLAYER)
            *g_playerOptions[g_selected].enabled = !*g_playerOptions[g_selected].enabled;
        if (Pressed(VK_BACK, g_lastNav))
            g_menuOpen = false;
    }

    void ApplyOptions()
    {
        const Ped playerPed = PLAYER::PLAYER_PED_ID();
        if (!ENTITY::DOES_ENTITY_EXIST(playerPed)) return;

        ENTITY::SET_ENTITY_INVINCIBLE(playerPed, g_godMode);
        PED::SET_PED_INFINITE_AMMO_CLIP(playerPed, g_infiniteAmmo);
    }
}

void ScriptMain()
{
    while (true)
    {
        HandleInput();
        ApplyOptions();
        DrawMenu();
        WAIT(0);
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
        scriptRegister(module, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH)
        scriptUnregister(module);
    return TRUE;
}
