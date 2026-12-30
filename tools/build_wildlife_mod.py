#!/usr/bin/env python3
"""Build @KeybrosNZWildlife: Kiwi DE's packed wildlife mod with the scripts from this repository.

The models, textures, sounds and config come straight out of Kiwi DE's released PBO, so no
model.cfg is needed and the animals keep their bones. Three things change: the Scripts folder is
replaced, three models get their texture paths fixed (see SKIN_FIXES), and the config requires
Keybros Core.

    python tools/build_wildlife_mod.py            writes dist/@KeybrosNZWildlife and a zip
"""
import argparse
import hashlib
import pathlib
import shutil
import struct
import time

REPO = pathlib.Path(__file__).resolve().parent.parent
RELEASE = REPO / "@NZAmbienceAndWildlife"
SOURCE_PBO = RELEASE / "addons" / "NZAmbienceAndWildlife.pbo"
SCRIPTS = REPO / "NZAmbienceAndWildlife" / "Scripts"
MOD = "@KeybrosNZWildlife"
PBO_NAME = "keybros_nz_wildlife.pbo"
PREFIX = b"nzambienceandwildlife\\"

# These models were packed with "p:\nzambienceandwildlife\..." as the texture path, which only
# exists on the PC they were made on, and their config has no texture to fall back on. Dropping
# "p:\" makes the path 3 characters shorter, so each texture is renamed to be 3 longer. The path
# keeps its length and nothing else inside the packed model moves.
SKIN_FIXES = {
    "Animals\\Kakapo\\Data\\kakapo.p3d": ("kakapo_co.paa", "kakapo_de_co.paa"),
    "Animals\\Korora\\Data\\korora.p3d": ("korora.paa", "korora_co.paa"),
    "Animals\\Possum\\Data\\possum.p3d": ("possum_fur_co.paa", "possum_fur_de_co.paa"),
}
ENTRY = "<4sIIII"  # packing method, original size, reserved, timestamp, stored size

MOD_CPP = '''name = "Keybros NZ Wildlife";
author = "Kiwi DE, KeybroAU";
overview = "Kiwi DE's NZ Ambience and Wildlife, built by KeybroAU with script fixes.";
'''

README = '''Keybros NZ Wildlife

Kiwi DE's NZ Ambience and Wildlife, packed as your own mod with the gunshot fix
and the kakapo, korora and possum skins fixed.
The animals, models and sounds are Kiwi DE's work.

1. Drag Keybro.biprivatekey onto sign.bat. It signs the mod and copies Keybro.bikey
   into the mod's keys folder. Skip this if you only test on a server with
   verifySignatures = 0.
2. Copy @KeybrosNZWildlife into your DayZ folder, or add it as a local mod in the
   DayZ Launcher.
3. On a server, add Keybros Core and then @KeybrosNZWildlife to -mod=, and copy Keybro.bikey into the
   server's keys folder. The setup steps are in Server_Files\\INSTALL.txt.

It needs Keybros Core: https://steamcommunity.com/sharedfiles/filedetails/?id=3866229033

Take Kiwi DE's @NZAmbienceAndWildlife out first. Both mods add the same animals, so
they can't run together.
'''

SIGN_BAT = r'''@echo off
setlocal
if "%~1"=="" (
  echo Drag Keybro.biprivatekey onto this file.
  pause
  exit /b 1
)
set "SIGN=%DAYZ_TOOLS%\Bin\DsUtils\DSSignFile.exe"
if not exist "%SIGN%" for /f "tokens=2,*" %%A in ('reg query "HKCU\Software\Bohemia Interactive\Dayz Tools" /v path 2^>nul') do set "SIGN=%%B\Bin\DsUtils\DSSignFile.exe"
if not exist "%SIGN%" set "SIGN=%ProgramFiles(x86)%\Steam\steamapps\common\DayZ Tools\Bin\DsUtils\DSSignFile.exe"
if not exist "%SIGN%" (
  echo Can't find DSSignFile.exe. Set DAYZ_TOOLS to your DayZ Tools folder and try again.
  pause
  exit /b 1
)
if not exist "%~dpn1.bikey" (
  echo Can't find %~n1.bikey next to the private key.
  pause
  exit /b 1
)
set "MOD=%~dp0@KeybrosNZWildlife"
del /q "%MOD%\addons\*.bisign" 2>nul
"%SIGN%" "%~1" "%MOD%\addons\keybros_nz_wildlife.pbo"
if not exist "%MOD%\addons\*.bisign" (
  echo Signing failed.
  pause
  exit /b 1
)
if not exist "%MOD%\keys" mkdir "%MOD%\keys"
copy /y "%~dpn1.bikey" "%MOD%\keys\" >nul
echo Signed. The mod is ready to use.
pause
'''


def read_pbo(path):
    blob = path.read_bytes()
    pos = 0

    def text():
        nonlocal pos
        end = blob.index(b"\0", pos)
        value = blob[pos:end]
        pos = end + 1
        return value

    properties, headers = [], []
    while True:
        name = text()
        header = struct.unpack_from(ENTRY, blob, pos)
        pos += struct.calcsize(ENTRY)
        if not name and header[0] == b"sreV":
            while key := text():
                properties.append((key, text()))
        elif not name:
            break
        elif header[0] != b"\0\0\0\0":
            raise SystemExit(f"{name} is packed in a way this script can't read")
        else:
            headers.append((name.decode("latin1"), header))
    files = {}
    for name, header in headers:
        files[name] = (header[3], blob[pos:pos + header[4]])
        pos += header[4]
    if blob[pos + 1:pos + 21] != hashlib.sha1(blob[:pos]).digest():
        raise SystemExit(f"{path.name} is damaged: its checksum does not match")
    return properties, files


def require_addon(config, addon):
    """Add an addon to requiredAddons[] in a binarised config, and move every offset after it."""
    offsets, arrays = [12], []

    def text(pos):
        end = config.index(b"\0", pos)
        return config[pos:end].decode("latin1"), end + 1

    def number(pos):
        value = shift = 0
        while True:
            byte = config[pos]
            pos += 1
            value |= (byte & 127) << shift
            shift += 7
            if byte < 128:
                return value, pos

    def skip_value(kind, pos):
        if kind in (0, 4):
            return text(pos)[1]
        if kind in (1, 2):
            return pos + 4
        if kind == 3:
            return skip_array(pos)
        raise SystemExit(f"config.bin has a value this script can't read at {pos}")

    def skip_array(pos):
        count, pos = number(pos)
        for _ in range(count):
            pos = skip_value(config[pos], pos + 1)
        return pos

    def read_class(pos, path):
        count, pos = number(text(pos)[1])
        for _ in range(count):
            entry = config[pos]
            pos += 1
            if entry == 0:
                name, pos = text(pos)
                offsets.append(pos)
                read_class(struct.unpack_from("<I", config, pos)[0], path + (name,))
                pos += 4
            elif entry == 1:
                pos = skip_value(config[pos], text(pos + 1)[1])
            elif entry in (2, 5):
                name, start = text(pos + 4 if entry == 5 else pos)
                pos = skip_array(start)
                if path[:1] == ("CfgPatches",) and name == "requiredAddons":
                    arrays.append((start, pos))
            elif entry in (3, 4):
                pos = text(pos)[1]
            else:
                raise SystemExit(f"config.bin has an entry this script can't read at {pos}")
        offsets.append(pos)

    read_class(16, ())
    if len(arrays) != 1 or config[arrays[0][0]] >= 127:
        raise SystemExit("config.bin does not have the one requiredAddons list this script expects")
    start, end = arrays[0]
    added = b"\0" + addon.encode() + b"\0"
    result = bytearray(config)
    for pos in offsets:
        target = struct.unpack_from("<I", config, pos)[0]
        if target >= end:
            struct.pack_into("<I", result, pos, target + len(added))
    result[start] += 1
    result[end:end] = added
    return bytes(result)


def fix_skins(files):
    for model, (old, new) in SKIN_FIXES.items():
        folder = model.rsplit("\\", 1)[0] + "\\"
        before = b"p:\\" + PREFIX + (folder + old).lower().encode()
        after = PREFIX + (folder + new).lower().encode()
        stamp, data = files[model]
        if len(before) != len(after) or before not in data:
            raise SystemExit(f"{model}: the texture path is not the one this script expects")
        files[model] = (stamp, data.replace(before, after))
        files[folder + new] = files.pop(folder + old)
        # texHeaders.bin lists every texture by path, one after another, so names can change length.
        stamp, headers = files["texHeaders.bin"]
        listed = (folder + old).lower().encode() + b"\0"
        if headers.lower().count(listed) != 1:
            raise SystemExit(f"{old} is not listed once in texHeaders.bin")
        start = headers.lower().index(listed)
        renamed = headers[start:start + len(folder)] + new.encode() + b"\0"
        files["texHeaders.bin"] = (stamp, headers[:start] + renamed + headers[start + len(listed):])


def write_pbo(path, properties, files):
    out = bytearray(b"\0" + struct.pack(ENTRY, b"sreV", 0, 0, 0, 0))
    for key, value in properties:
        out += key + b"\0" + value + b"\0"
    out += b"\0"
    names = sorted(files, key=str.lower)
    for name in names:
        stamp, data = files[name]
        out += name.encode("latin1") + b"\0" + struct.pack(ENTRY, b"\0\0\0\0", 0, 0, stamp, len(data))
    out += b"\0" + struct.pack(ENTRY, b"\0\0\0\0", 0, 0, 0, 0)
    for name in names:
        out += files[name][1]
    path.write_bytes(bytes(out) + b"\0" + hashlib.sha1(out).digest())


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=pathlib.Path, default=REPO / "dist")
    args = parser.parse_args()

    properties, files = read_pbo(SOURCE_PBO)
    files = {name: entry for name, entry in files.items() if not name.lower().startswith("scripts\\")}
    fix_skins(files)
    stamp, config = files["config.bin"]
    files["config.bin"] = (stamp, require_addon(config, "KeybrosCore"))
    now = int(time.time())
    for script in sorted(SCRIPTS.rglob("*.c")):
        name = "Scripts\\" + "\\".join(script.relative_to(SCRIPTS).parts)
        data = script.read_bytes().replace(b"\r\n", b"\n").replace(b"\n", b"\r\n")
        files[name] = (now, data)

    package = args.out / "KeybrosNZWildlife"
    if package.exists():
        shutil.rmtree(package)
    mod = package / MOD
    (mod / "addons").mkdir(parents=True)
    write_pbo(mod / "addons" / PBO_NAME, properties, files)
    (mod / "mod.cpp").write_text(MOD_CPP, newline="\r\n")
    (mod / "Server_Files").mkdir()
    shutil.copy(RELEASE / "Server_Files" / "custom" / "nz_wildlife_types.xml", mod / "Server_Files")
    guide = (SCRIPTS.parent / "Server_Files" / "INSTALL.txt").read_text()
    (mod / "Server_Files" / "INSTALL.txt").write_text(guide, newline="\r\n")
    (package / "README.txt").write_text(README, newline="\r\n")
    (package / "sign.bat").write_text(SIGN_BAT, newline="\r\n")
    archive = shutil.make_archive(str(package), "zip", package)
    print(f"Built {mod}\nZip: {archive}")


if __name__ == "__main__":
    main()
