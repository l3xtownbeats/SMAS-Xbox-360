#!/usr/bin/env python3
"""Static guardrails for the Russian UI-only Xbox 360 build."""
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
ALLOWED = {
    ".github/workflows/build-super-mario-ru.yml",
    "INSTALL_RU.txt",
    "SuperMarioAllStars-main/src/app/app.cpp",
    "SuperMarioAllStars-main/src/app/menu.cpp",
    "SuperMarioAllStars-main/src/app/utf8.cpp",
    "SuperMarioAllStars-main/src/platform/xenon/video_xenon.cpp",
    "tools/check_ru_ui.py",
}

def read(rel: str) -> str:
    return (ROOT / rel).read_text(encoding="utf-8")

def fail(message: str) -> None:
    print("RU UI CHECK FAILED:", message, file=sys.stderr)
    raise SystemExit(1)

# Hard boundary: no changes to emulation, ROM, game resources, audio, input or saves.
changed = subprocess.check_output(
    ["git", "diff", "--name-only", "origin/main...HEAD"], cwd=ROOT, text=True
).splitlines()
unexpected = sorted(set(changed) - ALLOWED)
if unexpected:
    fail("files outside the UI/build allowlist changed: " + ", ".join(unexpected))

utf8 = read("SuperMarioAllStars-main/src/app/utf8.cpp")
menu = read("SuperMarioAllStars-main/src/app/menu.cpp")
video = read("SuperMarioAllStars-main/src/platform/xenon/video_xenon.cpp")

# Translation table must remain large and have no duplicate source strings.
pairs = re.findall(r'^\s*\{"((?:\\.|[^"])*)","((?:\\.|[^"])*)"\},?$', utf8, re.M)
if len(pairs) < 500:
    fail(f"expected at least 500 UI translations, found {len(pairs)}")
keys = [source for source, target in pairs]
if len(keys) != len(set(keys)):
    fail("duplicate source strings in the Russian translation table")
if any(not target for source, target in pairs):
    fail("empty Russian translation")
if "std::wstring widenUiUtf8(const std::string& s) { return widenUtf8(translateUi(s)); }" not in utf8:
    fail("the UI-only translation entry point is missing")
if "std::wstring Menu::widen(const std::string& s) { return widenUiUtf8(s); }" not in menu:
    fail("menu text is not translated at the UI boundary")

# Verify all 33 Russian uppercase letters, including Ё, exist in the 5x7 Retro font.
alphabet = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
missing = [letter for letter in alphabet if f"L'{letter}'" not in menu]
if missing:
    fail("Retro pixel font is missing: " + "".join(missing))
if "c >= 0x0430 && c <= 0x044F" not in menu or "c == 0x0451" not in menu:
    fail("Retro font does not map lower-case Cyrillic and ё")

# Verify scalable glyph atlas support for the entire Cyrillic block and fallback face.
if "for (uint32_t c = 0x0400; c <= 0x045F; c++) cps.push_back(c);" not in video:
    fail("scalable font atlas is missing the Cyrillic block")
if "glyphInfo = fallbackInfo;" not in video:
    fail("title font has no Cyrillic fallback face")

# The UI translation and rendering code must be the only code paths touched.
for forbidden in ("src/platform/xenon/audio_sdl3.cpp", "src/core/", "src/game/", ".sfc", ".smc"):
    if any(forbidden in p for p in changed):
        fail("forbidden gameplay/audio/ROM path changed: " + forbidden)

print(f"RU UI CHECK PASS: {len(pairs)} strings, 33 Retro glyphs, scalable Cyrillic atlas.")
print("RU UI CHECK PASS: changed files are limited to menu/launcher text, fonts, install notes and CI.")
