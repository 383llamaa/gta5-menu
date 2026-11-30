# Modular Legacy Trainer source pack

The source files are deliberately supplied flat in `flat_sources/`. Running `python3 build.py` copies them into the intended layout:

- `src/main.cpp`
- `src/core/` — menu, input, renderer
- `src/modules/` — player, weapons, aimbot, ESP, vehicle, noclip, money
- `src/utils/` — config and logger

The build script then installs MinGW-w64 if needed, fetches the ScriptHookV SDK source, locates headers and an import library, and attempts to compile `dist/LegacyTrainer.asi`.

## Important honesty about feature completeness

This is a modular **starter scaffold**, not a finished all-features cheat:
- Menu foundation and F5 toggle are present.
- God Mode and Infinite Ammo toggles are implemented in the starter module files.
- Aimbot, ESP, vehicle targeting, noclip, and Story Mode money modules are placeholders and are not functional yet.
- The script may stop if the checked-out SDK repository does not contain the matching import library. It will report that instead of pretending a valid ASI was built.
- Codespaces can compile but cannot run GTA V. Test only in Story Mode, never GTA Online.

Run:
```bash
python3 build.py
```
