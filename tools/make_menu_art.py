#!/usr/bin/env python3
"""Draws the pictures the arcade theme and the menus example use, so they can be changed without a paint program.

    python tools/make_menu_art.py

The plate is grey, as a theme's fill colours it. Its corners are meant to be kept whole with slice, while the middle
stretches. The coin is eight frames side by side.
"""
import math
import struct
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SAMPLES = 4  # Across and down each pixel, so edges are smooth


def save(path, width, height, pixel):
    """Writes a PNG, asking pixel(x, y) for red, green, blue and opacity from 0 to 1."""
    rows = bytearray()
    for y in range(height):
        rows.append(0)
        for x in range(width):
            total = [0.0] * 4
            for i in range(SAMPLES * SAMPLES):
                red, green, blue, solid = pixel(x + (i % SAMPLES + 0.5) / SAMPLES, y + (i // SAMPLES + 0.5) / SAMPLES)
                for k, part in enumerate((red * solid, green * solid, blue * solid, solid)):
                    total[k] += part
            solid = total[3] or 1.0
            rows += bytes(round(255 * min(max(part, 0.0), 1.0)) for part in (total[0] / solid, total[1] / solid, total[2] / solid, total[3] / SAMPLES**2))

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    path.parent.mkdir(parents=True, exist_ok=True)
    header = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(bytes(rows), 9)) + chunk(b"IEND", b""))
    print(path.relative_to(ROOT).as_posix())


PLATE = 96


def plate(x, y):
    """A metal plate with a raised edge and a rivet in each corner."""
    shade = 0.9 - 0.06 * y / PLATE
    if y < 5:
        shade = 1.0
    elif y > PLATE - 13:
        shade = 0.6
    elif x < 4 or x > PLATE - 4:
        shade = 0.78
    middle = (PLATE - 8) / 2
    across = min(x, PLATE - x) - 17
    down = (min(y, 2 * middle - y) if y < 2 * middle else 99) - 17
    away = math.hypot(across, down)
    if away < 5.5:
        shade = 0.72 + 0.28 * max(0.0, (-across - down) / 7.8 if x < PLATE / 2 else (across - down) / 7.8)
    elif away < 7:
        shade = 0.62
    return shade, shade, shade, 1.0


COIN = 64
FRAMES = 8


def coin(x, y):
    """A gold coin turning, with one picture after another."""
    frame = int(x // COIN)
    turn = math.cos(math.pi * frame / FRAMES)
    wide = max(abs(turn), 0.12)
    across = (x - frame * COIN - COIN / 2) / wide
    away = math.hypot(across, y - COIN / 2)
    if away > 28:
        return 0.0, 0.0, 0.0, 0.0
    light = 0.5 + 0.5 * (-across * turn - (y - COIN / 2)) / 28
    if away > 23:
        return 0.80 + 0.2 * light, 0.52 + 0.2 * light, 0.08, 1.0
    if abs(across) < 4.5 and abs(y - COIN / 2) < 12:
        return 0.78, 0.48, 0.06, 1.0
    return 1.0, 0.72 + 0.2 * light, 0.2 + 0.3 * light, 1.0


def main():
    save(ROOT / "app/assets/ui/plate.png", PLATE, PLATE, plate)
    save(ROOT / "examples/menus/assets/plate.png", PLATE, PLATE, plate)
    save(ROOT / "examples/menus/assets/coin.png", COIN * FRAMES, COIN, coin)


if __name__ == "__main__":
    main()
