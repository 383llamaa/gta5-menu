#include <windows.h>
#include "main.h"
#include "natives.h"
#include "core/Menu.h"
#include "core/Input.h"
#include "modules/Player.h"
#include "modules/Weapons.h"
#include "modules/Aimbot.h"
#include "modules/ESP.h"
#include "modules/Vehicle.h"
#include "modules/Noclip.h"
#include "modules/Money.h"
#include "utils/Logger.h"

namespace {
void ScriptMain() {
    Logger::Info("Legacy Trainer started");
    Menu::Initialize();
    Player::Initialize();
    Weapons::Initialize();
    Aimbot::Initialize();
    ESP::Initialize();
    Vehicle::Initialize();
    Noclip::Initialize();
    Money::Initialize();

    while (true) {
        Input::Update();
        Player::Update();
        Weapons::Update();
        Aimbot::Update();
        ESP::Update();
        Vehicle::Update();
        Noclip::Update();
        Money::Update();
        Menu::Render();
        WAIT(0);
    }
}
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(module, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(module);
    return TRUE;
}
