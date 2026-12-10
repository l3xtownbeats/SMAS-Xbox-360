"""Build a narrowly scoped SMB3 Russian throne-room text prototype.

Run with: python3 tools/romlocalize/smb3_throne_room_ru.py <base-rom>
This is NOT the complete SMAS Russian translation. It patches one SMB3 message
and adds 32 Cyrillic glyphs to 32 blank 2bpp tiles in the SMB3 Layer-3 font set.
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
# $21:FAD9 -> 0x10FAD9 (128-byte message block)
# $38:8000 -> 0x1C0000 (SMB3 Layer-3 letter graphics region)
TEXT_OFFSET = 0x10FAD9
TEXT_SIZE = 128
FONT_BANK_OFFSET = 0x1C0000
FIRST_GLYPH_TILE = 0x14
LAST_GLYPH_TILE = 0x33
FONT_OFFSET = FONT_BANK_OFFSET + FIRST_GLYPH_TILE * 16

ALPHABET = "АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"

# 5x8 monochrome bitmap glyphs. One foreground bit is encoded as SNES 2bpp
# palette index 3; zero is transparent. The alphabet omits Ё, leaving 32 unique
# uppercase characters for 32 verified blank tile slots.
GLYPHS = {
    "А": ("01110","10001","10001","11111","10001","10001","10001","00000"),
    "Б": ("11111","10000","10000","11110","10001","10001","11110","00000"),
    "В": ("11110","10001","10001","11110","10001","10001","11110","00000"),
    "Г": ("11111","10000","10000","10000","10000","10000","10000","00000"),
    "Д": ("00110","01010","01010","01010","01010","11111","10001","00000"),
    "Е": ("11111","10000","10000","11110","10000","10000","11111","00000"),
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

TEXT_LINES = (
    "О, УЖАС!",
    "КОРОЛЬ  ",
    "ПРЕВРАЩ ",
    "ЕН!     ",
    "НАЙДИ   ",
    "ВОЛШЕБН ",
    "УЮ      ",
    "ПАЛОЧКУ,",
    "ЧТОБЫ   ",
    "ВЕРНУТЬ ",
    "ЕГО     ",
    "ОБРАТНО.",
    "        ",
    "        ",
    "        ",
    "        ",
)

PUNCTUATION = {
    " ": 0xFE,  # Existing blank glyph/control code in this text format.
    "!": 0xD4,
    "?": 0xD5,
    "'": 0xD6,
    ".": 0xD7,
    ",": 0xD8,
}

ORIGINAL_TEXT_HEX = (
    "fec8a7d8a8b3d6b2feb3a4b1b1a8a1aba4d4fefefefefecda7a4fec4a8ada6"
    "fea7a0b2fea1a4a4adfefefefefeb3b1a0adb2a5aeb1aca4a3d4fefefefefe"
    "fefefefefec9aba4a0b2a4fea5a8ada3feb3a7a4fefefefefefefec6a0a6a8"
    "a2fed0a0ada3feb2aefeb6a4fea2a0adfefea2a7a0ada6a4fea7a8acfea1a0"
    "a2aad7fe"
)


def encode_tile(rows: tuple[str, ...]) -> bytes:
    if len(rows) != 8 or any(len(row) != 5 for row in rows):
        raise ValueError("Each glyph must be exactly 5x8 pixels.")
    out = bytearray()
    for y, row in enumerate(rows):
        plane0 = 0
        plane1 = 0
        for x, bit in enumerate(row):
            if bit == "1":
                bit_mask = 1 << (7 - (x + 1))
                plane0 |= bit_mask
                plane1 |= bit_mask  # SNES 2bpp palette index 3.
            elif bit != "0":
                raise ValueError(f"Bad glyph pixel in row {y}: {bit!r}")
        out.extend((plane0, plane1))
    return bytes(out)


def make_font_data() -> bytes:
    if set(ALPHABET) != set(GLYPHS) or len(ALPHABET) != 32:
        raise ValueError("Cyrillic font table is incomplete or duplicated.")
    return b"".join(encode_tile(GLYPHS[ch]) for ch in ALPHABET)


def make_text_data() -> bytes:
    if len(TEXT_LINES) != 16 or any(len(line) != 8 for line in TEXT_LINES):
        raise ValueError("Text must remain exactly 16 rows by 8 columns.")
    char_to_code = {ch: FIRST_GLYPH_TILE + i for i, ch in enumerate(ALPHABET)}
    char_to_code.update(PUNCTUATION)
    try:
        data = bytes(char_to_code[ch] for line in TEXT_LINES for ch in line)
    except KeyError as exc:
        raise ValueError(f"Text contains an unmapped character: {exc.args[0]!r}") from exc
    if len(data) != TEXT_SIZE:
        raise ValueError("Encoded message has an unexpected length.")
    return data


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

    if base[TEXT_OFFSET:TEXT_OFFSET + TEXT_SIZE].hex() != ORIGINAL_TEXT_HEX:
        raise ValueError("The original SMB3 message does not match the expected bytes.")
    blank_tiles = base[FONT_OFFSET:FONT_OFFSET + 32 * 16]
    if blank_tiles != bytes(32 * 16):
        raise ValueError("Candidate Cyrillic tile slots are not blank in this ROM.")

    font_data = make_font_data()
    text_data = make_text_data()
    if len(font_data) != 512:
        raise ValueError("Unexpected font payload length.")

    patch = (
        b"PATCH"
        + ips_record(FONT_OFFSET, font_data)
        + ips_record(TEXT_OFFSET, text_data)
        + b"EOF"
    )
    patched = bytearray(base)
    patched[FONT_OFFSET:FONT_OFFSET + len(font_data)] = font_data
    patched[TEXT_OFFSET:TEXT_OFFSET + len(text_data)] = text_data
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
    print(f"Text data: 0x{TEXT_OFFSET:06X} (+0x{len(text_data):X})")
    print(f"Output ROM: {out_rom}")
    print(f"Output IPS: {out_ips}")
    print("NOTICE: one SMB3 message only; this is not a complete localization.")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base_rom", type=Path, help="Verified Super Mario All-Stars (USA).sfc")
    parser.add_argument("--out-rom", type=Path, default=Path("SMAS_SMB3_ThroneRoom_RU_test.sfc"))
    parser.add_argument("--out-ips", type=Path, default=Path("SMAS_SMB3_ThroneRoom_RU_test.ips"))
    args = parser.parse_args()
    try:
        build(args.base_rom, args.out_rom, args.out_ips)
    except (OSError, ValueError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
