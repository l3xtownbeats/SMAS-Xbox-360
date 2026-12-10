"""Build a narrowly scoped SMB3 Russian text prototype.

Run with: python3 tools/romlocalize/smb3_throne_room_ru.py <base-rom>
This is NOT the complete SMAS Russian translation. It patches five SMB3
message blocks and adds the 33 uppercase Cyrillic glyphs to blank 2bpp tiles.
"""

from __future__ import annotations

import argparse
import hashlib
import sys
import zlib
from pathlib import Path

BASE_SIZE = 0x200000
BASE_SHA256 = "a9e3e57d591e995e8e0dd228b619b6aed42205eaf55316fa8ff33f236b3a32b3"

# LoROM offsets verified against Maseya/SMAS-Disassembly:
# $21:F185 and $21:FAD9 -> LoROM offsets; each fixed slot is 0x84 (132) bytes.
# $21:BE1C/BE62/BEA8 -> three adjacent 70-byte Toad House strings.
# $38:8000 -> 0x1C0000 (SMB3_GFX_Layer3_Letters, 0x1000 bytes)
TEXT_OFFSETS = (0x10F185, 0x10FAD9, 0x10BE1C, 0x10BE62, 0x10BEA8)
TEXT_SIZES = (132, 132, 70, 70, 70)
TOAD_SOURCE_SHA256 = (
    "7133e480a90c1b203e4bd948b6aac6b41bcc3b6cb3532685989d77ce4ec9e2cf",
    "e4afb911c47e9f1e93d1026618c9d80245690ffe170d3e0232f5c79000271188",
    "fb5ce96b29e6accb8a9d99ca45cfb775f4cf4f2f4528ec4fed308c8e88b398dc",
)
FONT_BANK_OFFSET = 0x1C0000
FIRST_GLYPH_TILE = 0x14
LAST_GLYPH_TILE = 0x34
FONT_OFFSET = FONT_BANK_OFFSET + FIRST_GLYPH_TILE * 16

ALPHABET = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"

# 5x8 bitmap glyphs matching the native Layer-3 2bpp convention:
# plane 1 is all ones (background palette index 2); plane 0 draws palette index 3.
# All 33 uppercase Russian letters fit in 33 verified blank slots.
GLYPHS = {
    "А": ("01110","10001","10001","11111","10001","10001","10001","00000"),
    "Б": ("11111","10000","10000","11110","10001","10001","11110","00000"),
    "В": ("11110","10001","10001","11110","10001","10001","11110","00000"),
    "Г": ("11111","10000","10000","10000","10000","10000","10000","00000"),
    "Д": ("00110","01010","01010","01010","01010","11111","10001","00000"),
    "Е": ("11111","10000","10000","11110","10000","10000","11111","00000"),
    "Ё": ("01010","11111","10000","11110","10000","10000","11111","00000"),
    "Ж": ("10101","10101","01110","00100","01110","10101","10101","00000"),
    "З": ("11110","00001","00010","00110","00001","10001","11110","00000"),
    "И": ("10001","10011","10101","11001","10001","10001","10001","00000"),
    "Й": ("00100","01010","10001","10011","10101","11001","10001","10001"),
    "К": ("10001","10010","10100","11000","10100","10010","10001","00000"),
    "Л": ("00111","01001","01001","01001","10001","10001","10001","00000"),
    "М": ("10001","11011","10101","10101","10001","10001","10001","00000"),
    "Н": ("10001","10001","10001","11111","10001","10001","10001","00000"),
    "О": ("01110","10001","10001","10001","10001","10001","01110","00000"),
    "П": ("11111","10001","10001","10001","10001","10001","10001","00000"),
    "Р": ("11110","10001","10001","11110","10000","10000","10000","00000"),
    "С": ("01111","10000","10000","10000","10000","10000","01111","00000"),
    "Т": ("11111","00100","00100","00100","00100","00100","00100","00000"),
    "У": ("10001","10001","01010","00100","00100","01000","10000","00000"),
    "Ф": ("00100","01110","10101","10101","10101","01110","00100","00000"),
    "Х": ("10001","10001","01010","00100","01010","10001","10001","00000"),
    "Ц": ("10001","10001","10001","10001","10001","10001","11111","00001"),
    "Ч": ("10001","10001","10001","01111","00001","00001","00001","00000"),
    "Ш": ("10101","10101","10101","10101","10101","10101","11111","00000"),
    "Щ": ("10101","10101","10101","10101","10101","10101","11111","00001"),
    "Ъ": ("11000","01000","01000","01110","01001","01001","01110","00000"),
    "Ы": ("10001","10001","10001","11001","10101","10101","11001","00000"),
    "Ь": ("10000","10000","10000","11110","10001","10001","11110","00000"),
    "Э": ("01110","10001","00001","00111","00001","10001","01110","00000"),
    "Ю": ("10010","10101","10101","11101","10101","10101","10010","00000"),
    "Я": ("01111","10001","10001","01111","00101","01001","10001","00000"),
}

TEXT_BLOCKS = (
    (
        "О,      ",
        "СПАСИБО!",
        "Я СНОВА ",
        "ВЕРНУЛСЯ",
        "К       ",
        "ПРЕЖНЕМУ",
        "ОБЛИКУ. ",
        "ОГРОМНОЕ",
        "СПАСИБО!",
        "ВОТ     ",
        "ПИСЬМО  ",
        "ОТ      ",
        "ПРИНЦЕСС",
        "Ы.      ",
        "        ",
        "        ",
        "",
    ),
    (
        "ОЙ, ЭТО ",
        "УЖАСНО! ",
        "КОРОЛЬ  ",
        "ПРЕВРАЩЕ",
        "Н!      ",
        "ПОЖАЛУЙС",
        "ТА,     ",
        "НАЙДИ   ",
        "ВОЛШЕБНУ",
        "Ю       ",
        "ПАЛОЧКУ,",
        "ЧТОБЫ   ",
        "ВЕРНУТЬ ",
        "ЕГО     ",
        "ОБРАТНО.",
        "        ",
        "",
    ),
    (
        "ВЫБЕРИ", "КОРОБКУ.", "ЕЁ", "СОДЕРЖИ",
        "МОЕ", "ПОМОЖЕТ", "ТЕБЕ", "В ПУТИ.", "",
    ),
    (
        "ОДИН", "СВИСТОК,", "И ТЫ", "ПОПАДЕШЬ",
        "В", "ДАЛЕКУЮ", "СТРАНУ!", "", "",
    ),
    (
        "ПРИВЕТ!", "ТЫ НАШЕЛ", "МОЙ", "МАГАЗИН",
        "СТРАННЫХ", "И ДИВНЫХ", "ВЕЩЕЙ!", "", "",
    ),
)

PUNCTUATION = {
    " ": 0xFE,  # Existing blank glyph/control code in this text format.
    "!": 0xD4,
    "?": 0xD5,
    "'": 0xD6,
    ".": 0xD7,
    ",": 0xD8,
}

ORIGINAL_THANKS_HEX = (
    "fec8a7d8b3a7a0adaafea7a4a0b5a4adb2d4fefefefefec2d6acfea1a0a2aafe"
    "b3aefeacb8feaeaba3fefefefeb2a4aba5fea0a6a0a8add7fefefefefefefefe"
    "fefefecda7a0adaafeb8aeb4feb2aefeacb4a2a7d7fefefefec1a4b1a4fea8b2"
    "fea0feaba4b3b3a4b1fefefefefefea5b1aeacfeb3a7a4fec9b1a8ada2a4b2b2"
    "d7fefefe"
)
ORIGINAL_KING_HEX = (
    "fec8a7d8a8b3d6b2feb3a4b1b1a8a1aba4d4fefefefefecda7a4fec4a8ada6fe"
    "a7a0b2fea1a4a4adfefefefefeb3b1a0adb2a5aeb1aca4a3d4fefefefefefefe"
    "fefefec9aba4a0b2a4fea5a8ada3feb3a7a4fefefefefefefec6a0a6a8a2fed0"
    "a0ada3feb2aefeb6a4fea2a0adfefea2a7a0ada6a4fea7a8acfea1a0a2aad7fe"
    "fefefefe"
)

def encode_tile(rows: tuple[str, ...]) -> bytes:
    if len(rows) != 8 or any(len(row) != 5 for row in rows):
        raise ValueError("Each glyph must be exactly 5x8 pixels.")
    out = bytearray()
    for y, row in enumerate(rows):
        plane0 = 0
        for x, bit in enumerate(row):
            if bit == "1":
                bit_mask = 1 << (7 - (x + 1))  # one blank column at left
                plane0 |= bit_mask
            elif bit != "0":
                raise ValueError(f"Bad glyph pixel in row {y}: {bit!r}")
        # In the native glyph atlas plane 1 is 0xFF on every row.
        out.extend((plane0, 0xFF))
    return bytes(out)


def make_font_data() -> bytes:
    if set(ALPHABET) != set(GLYPHS) or len(ALPHABET) != 33:
        raise ValueError("Cyrillic font table is incomplete or duplicated.")
    return b"".join(encode_tile(GLYPHS[ch]) for ch in ALPHABET)


def make_text_data(lines: tuple[str, ...], expected_size: int) -> bytes:
    row_count = (expected_size + 7) // 8
    last_width = expected_size - (row_count - 1) * 8
    if len(lines) != row_count:
        raise ValueError(f"Expected {row_count} text rows, got {len(lines)}.")
    char_to_code = {ch: FIRST_GLYPH_TILE + i for i, ch in enumerate(ALPHABET)}
    char_to_code.update(PUNCTUATION)
    data = bytearray()
    for row_index, line in enumerate(lines):
        width = 8 if row_index < row_count - 1 else last_width
        if len(line) > width:
            raise ValueError(f"Text row {row_index + 1} exceeds its {width}-tile width.")
        try:
            data.extend(char_to_code[ch] for ch in line.ljust(width))
        except KeyError as exc:
            raise ValueError(f"Text contains an unmapped character: {exc.args[0]!r}") from exc
    if len(data) != expected_size:
        raise ValueError("Encoded message has an unexpected length.")
    return bytes(data)


def ips_record(offset: int, payload: bytes) -> bytes:
    if not 0 <= offset <= 0xFFFFFF or not 0 < len(payload) <= 0xFFFF:
        raise ValueError("IPS record is outside the format limits.")
    return offset.to_bytes(3, "big") + len(payload).to_bytes(2, "big") + payload


def apply_ips(base: bytes, patch: bytes) -> bytes:
    if not patch.startswith(b"PATCH") or not patch.endswith(b"EOF"):
        raise ValueError("Malformed IPS patch.")
    out = bytearray(base)
    pos = 5
    while patch[pos:pos + 3] != b"EOF":
        if pos + 5 > len(patch):
            raise ValueError("Truncated IPS record.")
        offset = int.from_bytes(patch[pos:pos + 3], "big")
        size = int.from_bytes(patch[pos + 3:pos + 5], "big")
        pos += 5
        if size == 0:
            raise ValueError("RLE IPS records are not used in this patch.")
        if pos + size > len(patch) or offset + size > len(out):
            raise ValueError("IPS record is truncated or extends beyond the ROM.")
        out[offset:offset + size] = patch[pos:pos + size]
        pos += size
    if pos != len(patch) - 3:
        raise ValueError("Unexpected trailing bytes in IPS patch.")
    return bytes(out)


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def build(base_path: Path, out_rom: Path, out_ips: Path) -> None:
    base = base_path.read_bytes()
    if len(base) != BASE_SIZE:
        raise ValueError(f"Expected a {BASE_SIZE:,}-byte ROM; got {len(base):,} bytes.")
    actual_sha = sha256(base)
    if actual_sha != BASE_SHA256:
        raise ValueError(
            "Wrong base ROM. This prototype is locked to the verified USA dump. "
            f"Expected SHA-256 {BASE_SHA256}; got {actual_sha}."
        )

    expected_originals = (ORIGINAL_THANKS_HEX, ORIGINAL_KING_HEX)
    for offset, size, expected in zip(TEXT_OFFSETS[:2], TEXT_SIZES[:2], expected_originals):
        if base[offset:offset + size].hex() != expected:
            raise ValueError(f"The original SMB3 message at 0x{offset:06X} does not match.")
    for offset, size, expected_sha in zip(TEXT_OFFSETS[2:], TEXT_SIZES[2:], TOAD_SOURCE_SHA256):
        original = base[offset:offset + size]
        if len(original) != size or sha256(original) != expected_sha:
            raise ValueError(f"The original SMB3 Toad House message at 0x{offset:06X} does not match.")
    blank_tiles = base[FONT_OFFSET:FONT_OFFSET + len(ALPHABET) * 16]
    if blank_tiles != bytes(len(ALPHABET) * 16):
        raise ValueError("Candidate Cyrillic tile slots are not blank in this ROM.")

    font_data = make_font_data()
    text_data = [make_text_data(lines, size) for lines, size in zip(TEXT_BLOCKS, TEXT_SIZES)]
    if len(font_data) != len(ALPHABET) * 16 or len(text_data) != len(TEXT_OFFSETS):
        raise ValueError("Unexpected font or text payload length.")

    patch = b"PATCH" + ips_record(FONT_OFFSET, font_data)
    for offset, payload in zip(TEXT_OFFSETS, text_data):
        patch += ips_record(offset, payload)
    patch += b"EOF"

    patched = bytearray(base)
    patched[FONT_OFFSET:FONT_OFFSET + len(font_data)] = font_data
    for offset, payload in zip(TEXT_OFFSETS, text_data):
        patched[offset:offset + len(payload)] = payload
    if apply_ips(base, patch) != bytes(patched):
        raise ValueError("IPS read-back validation failed.")

    out_rom.parent.mkdir(parents=True, exist_ok=True)
    out_ips.parent.mkdir(parents=True, exist_ok=True)
    out_rom.write_bytes(patched)
    out_ips.write_bytes(patch)

    changed = sum(a != b for a, b in zip(base, patched))
    print(f"Base ROM SHA-256: {actual_sha}")
    print(f"Patched ROM SHA-256: {sha256(patched)}")
    print(f"Patched ROM CRC32: {zlib.crc32(patched) & 0xFFFFFFFF:08X}")
    print(f"IPS SHA-256: {sha256(patch)}")
    print(f"Changed bytes: {changed}")
    print(f"Font data: 0x{FONT_OFFSET:06X} (+0x{len(font_data):X})")
    for offset, payload in zip(TEXT_OFFSETS, text_data):
        print(f"Text data: 0x{offset:06X} (+0x{len(payload):X})")
    print(f"Output ROM: {out_rom}")
    print(f"Output IPS: {out_ips}")
    print("NOTICE: five SMB3 message blocks only; this is not a complete localization.")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base_rom", type=Path, help="Verified Super Mario All-Stars (USA).sfc")
    parser.add_argument("--out-rom", type=Path, default=Path("SMAS_SMB3_RU_text_test.sfc"))
    parser.add_argument("--out-ips", type=Path, default=Path("SMAS_SMB3_RU_text_test.ips"))
    args = parser.parse_args()
    try:
        build(args.base_rom, args.out_rom, args.out_ips)
    except (OSError, ValueError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
