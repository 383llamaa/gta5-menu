#include "Player.h"
#include "natives.h"
namespace { bool godMode=false; }
namespace Player {
void Initialize() {}
void Update() {
    Ped p=PLAYER::PLAYER_PED_ID();
    if (ENTITY::DOES_ENTITY_EXIST(p)) ENTITY::SET_ENTITY_INVINCIBLE(p,godMode);
}
void SetGodMode(bool enabled) { godMode=enabled; }
}
