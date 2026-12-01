"""Generate native Tab5 VLW glyphs from the project's OFL-licensed Barlow font."""
from pathlib import Path
from struct import pack

from PIL import ImageFont

ROOT = Path(__file__).resolve().parents[1]
ALPHABET = "".join(map(chr, range(32, 127))) + "ÁÉÍÓÖŐÚÜŰáéíóöőúüű°×–…"
for size in (24, 30, 33, 45, 72, 138):
    font = ImageFont.truetype(str(ROOT / "docs/assets/Barlow-SemiBold.ttf"), size)
    letters = sorted("0123456789:-" if size == 138 else ALPHABET)
    ascent, descent = font.getmetrics()
    headers = bytearray(pack(">6i", len(letters), 11, size, 0, ascent, descent))
    pixels = bytearray()
    for char in letters:
        mask, (left, top) = font.getmask2(char, mode="L", anchor="ls")
        width, height = mask.size
        headers.extend(pack(">7i", ord(char), height, width, round(font.getlength(char)), -top, left, 0))
        pixels.extend(bytes(mask))
    (ROOT / f"FlightTab/data/barlow{size}.vlw").write_bytes(headers + pixels)
