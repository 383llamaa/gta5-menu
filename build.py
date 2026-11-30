#!/usr/bin/env python3
"""
Organize the flat source files into src/core, src/modules and src/utils,
prepare a MinGW-w64 build environment, then build a Windows x64 .asi.

Run from this directory: python3 build.py
"""
from pathlib import Path
import shutil, subprocess, os, sys

ROOT=Path(__file__).resolve().parent
FLAT=ROOT/"flat_sources"
SRC=ROOT/"src"
VENDOR=ROOT/"vendor"
OUT=ROOT/"dist"
MAP={
 "main.cpp":"", "Menu.cpp":"core", "Menu.h":"core",
 "Input.cpp":"core", "Input.h":"core",
 "Renderer.cpp":"core", "Renderer.h":"core",
 "Player.cpp":"modules", "Player.h":"modules",
 "Weapons.cpp":"modules", "Weapons.h":"modules",
 "Aimbot.cpp":"modules", "Aimbot.h":"modules",
 "ESP.cpp":"modules", "ESP.h":"modules",
 "Vehicle.cpp":"modules", "Vehicle.h":"modules",
 "Noclip.cpp":"modules", "Noclip.h":"modules",
 "Money.cpp":"modules", "Money.h":"modules",
 "Config.cpp":"utils", "Config.h":"utils",
 "Logger.cpp":"utils", "Logger.h":"utils",
}
def run(args):
 print("+"," ".join(map(str,args)),flush=True)
 subprocess.run(list(map(str,args)),check=True)
def organize():
 print("=== Organizing source files ===")
 for name,folder in MAP.items():
  source=FLAT/name
  if not source.exists():
   raise SystemExit(f"Missing required source file: {source}")
  target_dir=SRC/folder
  target_dir.mkdir(parents=True,exist_ok=True)
  target=target_dir/name
  shutil.copy2(source,target)
  print(f"{name} -> {target.relative_to(ROOT)}")
 # keep the SDK include root discoverable from build config
def ensure(command,package):
 if not shutil.which(command):
  if os.name!="posix": raise SystemExit(f"Missing {command}; builder expects Ubuntu Codespaces.")
  run(["sudo","apt-get","update"])
  run(["sudo","apt-get","install","-y",package])
def main():
 organize()
 ensure("x86_64-w64-mingw32-g++","g++-mingw-w64-x86-64")
 ensure("git","git")
 sdk=VENDOR/"ScriptHookV"
 if not sdk.exists():
  VENDOR.mkdir(parents=True,exist_ok=True)
  run(["git","clone","--depth","1","https://github.com/Give-Two/ScriptHookV.git",str(sdk)])
 headers=list(sdk.rglob("main.h"))
 if not headers: raise SystemExit("ScriptHookV SDK main.h not found. Inspect vendor/ScriptHookV and send the output.")
 include=headers[0].parent
 libs=list(sdk.rglob("*.a"))+list(sdk.rglob("*.lib"))
 lib=next((p for p in libs if "scripthookv" in p.name.lower()),None)
 if not lib:
  raise SystemExit("SDK headers found but no ScriptHookV import library (.a/.lib). The checked-out repo may not include the link library. Provide the official SDK package.")
 OUT.mkdir(exist_ok=True)
 sources=[str(p) for p in SRC.rglob("*.cpp")]
 cmd=["x86_64-w64-mingw32-g++","-std=c++17","-O2","-Wall","-Wextra",
      "-shared","-static-libgcc","-static-libstdc++","-Wl,--enable-stdcall-fixup",
      f"-I{include}",f"-I{SRC}",*sources,str(lib),"-o",str(OUT/"LegacyTrainer.asi")]
 run(cmd)
 print("\\nBUILD SUCCESS: "+str(OUT/"LegacyTrainer.asi"))
 print("This is a starter build; several feature modules are placeholders.")
 print("Copy the ASI beside GTA5.exe only after testing in Story Mode.")
if __name__=="__main__": main()
