#!/usr/bin/env python3
"""Build LegacyTrainer.asi from a Linux GitHub Codespace."""
from pathlib import Path
import os, shutil, subprocess, sys

ROOT = Path(__file__).resolve().parent
VENDOR = ROOT / "vendor"
SDK_REPO = VENDOR / "ScriptHookV"
OUT = ROOT / "dist"

def run(args, cwd=None):
    print("+", " ".join(map(str, args)), flush=True)
    subprocess.run(list(map(str, args)), cwd=cwd, check=True)

def ensure_tool(command, package):
    if shutil.which(command):
        return
    if os.name != "posix":
        raise SystemExit(f"Missing {command}; this script is for Ubuntu Codespaces.")
    run(["sudo", "apt-get", "update"])
    run(["sudo", "apt-get", "install", "-y", package])

def main():
    ensure_tool("x86_64-w64-mingw32-g++", "g++-mingw-w64-x86-64")
    ensure_tool("git", "git")

    if not SDK_REPO.exists():
        VENDOR.mkdir(parents=True, exist_ok=True)
        run(["git", "clone", "--depth", "1",
             "https://github.com/Give-Two/ScriptHookV.git", str(SDK_REPO)])

    headers = list(SDK_REPO.rglob("main.h"))
    if not headers:
        raise SystemExit("SDK main.h not found. Check the ScriptHookV SDK checkout.")
    main_header = headers[0]
    include_dir = main_header.parent

    native_header = list(include_dir.rglob("natives.h"))
    if not native_header:
        raise SystemExit("natives.h not found beside the ScriptHookV SDK headers.")

    libraries = list(SDK_REPO.rglob("*.a")) + list(SDK_REPO.rglob("*.lib"))
    shv_lib = next((p for p in libraries if "scripthookv" in p.name.lower()), None)
    if shv_lib is None:
        raise SystemExit(
            "ScriptHookV headers were found, but no ScriptHookV import library "
            "(.a or .lib) was found. This repository checkout may not contain "
            "the SDK linker library. A compatible SDK package is required."
        )

    OUT.mkdir(parents=True, exist_ok=True)
    output = OUT / "LegacyTrainer.asi"
    source = ROOT / "src" / "main.cpp"

    cmd = [
        "x86_64-w64-mingw32-g++",
        "-std=c++17", "-O2", "-Wall", "-Wextra",
        "-shared", "-static-libgcc", "-static-libstdc++",
        "-Wl,--enable-stdcall-fixup",
        f"-I{include_dir}",
        str(source), str(shv_lib),
        "-o", str(output),
    ]
    run(cmd, cwd=ROOT)
    print(f"\nSUCCESS: {output}")
    print("Copy the .asi beside GTA5.exe in GTA V Legacy.")
    print("Install a compatible ScriptHookV.dll and ASI loader separately.")

if __name__ == "__main__":
    main()
