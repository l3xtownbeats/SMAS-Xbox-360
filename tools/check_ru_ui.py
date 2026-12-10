#!/usr/bin/env python3
"""Static guardrails for Russian UI-only localization of the Xbox 360 port."""
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
ALLOWED = {
    ".github/workflows/build-super-mario-ru.yml",
    "INSTALL_RU.txt",
    "SuperMarioAllStars-main/src/app/app.cpp",
    "SuperMarioAllStars-main/src/app/canvas.h",
    "SuperMarioAllStars-main/src/app/file_select.cpp",
    "SuperMarioAllStars-main/src/app/launcher.cpp",
    "SuperMarioAllStars-main/src/app/menu.cpp",
    "SuperMarioAllStars-main/src/app/menu.h",
    "SuperMarioAllStars-main/src/app/music.cpp",
    "SuperMarioAllStars-main/src/app/utf8.cpp",
    "SuperMarioAllStars-main/src/platform/xenon/video_xenon.cpp",
    "tools/check_ru_ui.py",
}

def read(rel: str) -> str:
    return (ROOT / rel).read_text(encoding="utf-8")

def fail(message: str) -> None:
    print("RU UI CHECK FAILED:", message, file=sys.stderr)
    raise SystemExit(1)

changed = subprocess.check_output(
    ["git", "diff", "--name-only", "origin/main...HEAD"], cwd=ROOT, text=True
).splitlines()
unexpected = sorted(set(changed) - ALLOWED)
if unexpected:
    fail("files outside the UI/font/build allowlist changed: " + ", ".join(unexpected))

utf8 = read("SuperMarioAllStars-main/src/app/utf8.cpp")
canvas_h = read("SuperMarioAllStars-main/src/app/canvas.h")
menu_h = read("SuperMarioAllStars-main/src/app/menu.h")
menu = read("SuperMarioAllStars-main/src/app/menu.cpp")
launcher = read("SuperMarioAllStars-main/src/app/launcher.cpp")
file_select = read("SuperMarioAllStars-main/src/app/file_select.cpp")
music = read("SuperMarioAllStars-main/src/app/music.cpp")
video = read("SuperMarioAllStars-main/src/platform/xenon/video_xenon.cpp")
achievements = read("SuperMarioAllStars-main/src/game/achievements.cpp")

# Translation table must be comprehensive, unique, and complete for achievement text.
pairs = re.findall(r'^\s*\{"((?:\\.|[^"])*)","((?:\\.|[^"])*)"\},?$', utf8, re.M)
if len(pairs) < 600:
    fail(f"expected at least 600 UI translations, found {len(pairs)}")
keys = [source for source, target in pairs]
if len(keys) != len(set(keys)):
    fail("duplicate source strings in the Russian translation table")
if any(not target for source, target in pairs):
    fail("empty Russian translation")

# The C++ initializer list must be syntactically complete (except its final optional comma).
table_start = utf8.index("static const std::unordered_map")
table_end = utf8.index("\n  };", table_start)
table_lines = [
    line.strip() for line in utf8[table_start:table_end].splitlines()
    if line.strip().startswith('{"')
]
if not table_lines or any(not line.endswith(",") for line in table_lines[:-1]):
    fail("missing comma between Russian translation table entries")

translated = set(keys)

achievement_rows = re.findall(
    r'^\s*\{"[^"]+",\s*GameId::[A-Za-z0-9_]+,\s*"((?:\\.|[^"])*)",\s*"((?:\\.|[^"])*)"',
    achievements, re.M
)
if len(achievement_rows) != 82:
    fail(f"expected 82 achievements in the source, found {len(achievement_rows)}")
missing_achievement_text = [
    text for name, description in achievement_rows for text in (name, description)
    if text not in translated
]
if missing_achievement_text:
    fail(f"achievement text not translated: {missing_achievement_text[:5]}")

# Translation is applied only through an explicitly named UI conversion function.
if "std::wstring widenUtf8(const std::string& s) { return decodeUtf8(s); }" not in utf8:
    fail("raw UTF-8 conversion was changed; filenames/paths must not be localized")
if "std::wstring widenUiUtf8(const std::string& s) { return decodeUtf8(translateUi(s)); }" not in utf8:
    fail("UI-only UTF-8 conversion is missing")
if "std::wstring widenUiUtf8(const std::string& s);" not in canvas_h:
    fail("UI conversion declaration missing from canvas.h")
if "static std::wstring widenUi(const std::string& s);" not in menu_h:
    fail("Menu::widenUi declaration missing")
if "std::wstring Menu::widen(const std::string& s) { return widenUtf8(s); }" not in menu:
    fail("Menu::widen must remain a raw UTF-8 conversion")
if "std::wstring Menu::widenUi(const std::string& s) { return widenUiUtf8(s); }" not in menu:
    fail("Menu::widenUi must route user-facing strings through the translation table")

# The launcher marks interface copy explicitly, leaving game titles and ROM names untouched.
if "uiText ? Menu::widenUi(t) : Menu::widen(t)" not in launcher:
    fail("launcher does not distinguish UI copy from user/game data")
if "Menu::widenUi(keys)" not in launcher:
    fail("launcher footer hints are not localized")
if "Menu::widenUi(title_)" not in file_select or "Menu::widenUi(hint)" not in file_select:
    fail("file selector UI headings/hints are not localized")
if "namedTrack ? Menu::widen(title) : Menu::widenUi(title)" not in music:
    fail("music player does not preserve user soundtrack names")
if "♫ Воспроизводится" not in music:
    fail("music player playback status is not translated")
for required in (
    "Couldn't reach GitHub to check for updates",
    "Super Mario All-Stars PC Port, on the Xbox 360",
    "Super Mario All-Stars PC Port",
    "PC port by Darhkfox",
    "Classic sound test",
):
    if required not in translated:
        fail("missing Russian UI string: " + required)
if "source.rfind(playerPrefix, 0) == 0" not in utf8:
    fail("dynamic player binding titles are not translated")
if "source.rfind(achievementStatePrefix, 0) == 0" not in utf8:
    fail("saved-state achievement warning is not translated")

# The Retro style uses scalable Cyrillic glyphs, rather than substituting '?'.
if "bool hasCyrillic(const std::wstring& s)" not in menu:
    fail("Retro Cyrillic detection is missing")
if "style == kRetro && !hasCyrillic(s)" not in menu:
    fail("Retro style does not switch Cyrillic text to a font with Cyrillic glyphs")
for needed in (
    "for (uint32_t c = 0x0410; c <= 0x044F; c++) cps.push_back(c);",
    "cps.push_back(0x0401);",
    "cps.push_back(0x0451);",
    "glyphInfo = fallbackInfo;",
):
    if needed not in video:
        fail("scalable Cyrillic font/fallback check failed: " + needed)

if "↑↓ Выбор      ←→ Изменить" not in menu or "Ⓐ Подтвердить" not in menu or "Ⓑ Подтвердить" not in menu:
    fail("menu key legend is not translated for both A/B layouts")

# Hard boundary: no changes to emulation, ROM, audio, input, saves, or game mechanics.
for forbidden in (
    "src/platform/xenon/audio_sdl3.cpp",
    "src/platform/xenon/input_sdl3.cpp",
    "src/core/",
    "src/game/",
    ".sfc",
    ".smc",
):
    if any(forbidden in p for p in changed):
        fail("forbidden gameplay/audio/ROM path changed: " + forbidden)

print(
    f"RU UI CHECK PASS: {len(pairs)} unique translations, 82 achievement entries, "
    "Russian key legends and Cyrillic font fallback."
)
print("RU UI CHECK PASS: raw UTF-8 paths/user names remain untranslated.")
print("RU UI CHECK PASS: changed files restricted to UI text, font rendering, documentation and CI.")
