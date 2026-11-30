#include "Input.h"
#include <windows.h>
namespace Input {
static DWORD last[256] = {};
bool Pressed(int key, DWORD delay) {
    DWORD now = GetTickCount();
    if ((GetAsyncKeyState(key)&0x8000) && now-last[key]>=delay) {
        last[key]=now; return true;
    }
    return false;
}
void Update() {}
}
