#include "Weapons.h"
#include "natives.h"
namespace { bool infiniteAmmo=false; }
namespace Weapons {
void Initialize() {}
void Update() {
    Ped p=PLAYER::PLAYER_PED_ID();
    if (ENTITY::DOES_ENTITY_EXIST(p)) PED::SET_PED_INFINITE_AMMO_CLIP(p,infiniteAmmo);
}
void SetInfiniteAmmo(bool enabled) { infiniteAmmo=enabled; }
}
