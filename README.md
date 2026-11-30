# Legacy Trainer ASI — Codespaces source starter

This ZIP contains original C++ source and a `build.py` helper for preparing a Linux GitHub Codespace and attempting a Windows x64 ASI build.

## Included and working in this starter

- Native ScriptHookV ASI entry point
- Dark/red in-game menu
- F5 open/close
- Keyboard navigation and tabs
- God Mode toggle
- Infinite Ammo Clip toggle

## Not implemented yet

The tabs are present in the menu, but these modules still need their own code and testing:
- Player ESP / skeleton ESP
- Aimbot
- Vehicle ESP / vehicle targeting
- Noclip / fly
- Story Mode money
- Vehicle spawning and teleport features

I am calling this a starter rather than claiming the unfinished features already work.

## Build in Codespaces

Unzip the folder into your repository and run:

```bash
python3 build.py
```

The builder installs MinGW-w64 and Git if missing, clones the ScriptHookV source/SDK repository, locates `main.h` and a ScriptHookV import library, and compiles:

```text
dist/LegacyTrainer.asi
```

If the ScriptHookV repository no longer exposes a compatible import library, the build script stops with an explicit error instead of silently producing a broken file.

## Runtime installation

Codespaces cannot run GTA V. If the build succeeds, copy `dist/LegacyTrainer.asi` to the GTA V Legacy folder containing `GTA5.exe`. You also need a ScriptHookV build compatible with your installed game version and an ASI loader.

Use only in Story Mode, not GTA Online.

## Controls

- F5: open / close
- Up / Down: select item
- Left / Right: switch tabs
- Enter: toggle selected player option
- Backspace: close menu

## SDK source

https://github.com/Give-Two/ScriptHookV

The SDK is fetched by `build.py`; this ZIP does not bundle third-party SDK binaries or GTA game files.
