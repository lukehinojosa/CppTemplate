#!/usr/bin/env python3
"""Draws the platformer example's pictures and lays out its levels, so there's something to open in Tiled and Aseprite.

    python tools/make_platformer.py            everything
    python tools/make_platformer.py pictures   leaving the levels alone, such as after changing them in Tiled

The levels are built from letters further down, which PIECES explains.
"""
import json
import math
import random
import struct
import sys
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FOLDER = ROOT / "examples/platformer/assets/platformer"
TILE = 16
COLUMNS = 8
VIEW_HEIGHT = 180
CLEAR = (0, 0, 0, 0)
OUTLINE = (43, 33, 58)

GRASS = ((56, 122, 72), (88, 168, 80), (148, 208, 96))
EARTH = ((86, 56, 62), (112, 74, 70), (142, 98, 80))
WOOD = ((104, 66, 56), (156, 104, 70), (196, 144, 92))
WATER = ((44, 108, 168), (70, 148, 200), (190, 236, 244))
STEEL = ((92, 98, 124), (156, 164, 188), (228, 234, 244))


class Picture:
    def __init__(self, width, height):
        self.width, self.height = width, height
        self.pixels = [CLEAR] * (width * height)

    def get(self, x, y):
        return self.pixels[y * self.width + x] if 0 <= x < self.width and 0 <= y < self.height else CLEAR

    def put(self, x, y, color):
        x, y = int(x), int(y)
        if 0 <= x < self.width and 0 <= y < self.height:
            self.pixels[y * self.width + x] = tuple(color) if len(color) == 4 else (*color, 255)

    def box(self, x, y, width, height, color):
        for j in range(height):
            for i in range(width):
                self.put(x + i, y + j, color)

    def oval(self, x, y, across, down, color):
        for j in range(int(y - down), int(y + down) + 1):
            for i in range(int(x - across), int(x + across) + 1):
                if ((i + 0.5 - x) / across) ** 2 + ((j + 0.5 - y) / down) ** 2 <= 1.0:
                    self.put(i, j, color)

    def outline(self, color=OUTLINE):
        """Round everything that's been drawn."""
        edges = [(x, y) for y in range(self.height) for x in range(self.width)
                 if self.get(x, y)[3] == 0 and any(self.get(x + i, y + j)[3] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
        for x, y in edges:
            self.put(x, y, color)

    def paste(self, other, x, y):
        for j in range(other.height):
            for i in range(other.width):
                if other.get(i, j)[3]:
                    self.put(x + i, y + j, other.get(i, j))

    def save(self, name):
        rows = b"".join(b"\0" + bytes(part for pixel in self.pixels[y * self.width:(y + 1) * self.width] for part in pixel) for y in range(self.height))

        def chunk(kind, data):
            return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

        path = FOLDER / name
        header = struct.pack(">IIBBBBB", self.width, self.height, 8, 6, 0, 0, 0)
        path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))
        print(path.relative_to(ROOT).as_posix())


def write_json(name, data):
    path = FOLDER / name
    path.write_text(json.dumps(data, indent=1) + "\n", encoding="utf8", newline="\n")
    print(path.relative_to(ROOT).as_posix())


def draw_earth(tile, seed, top=None, stones=2):
    """Fills a tile from the top given for each column, with a few stones."""
    chance = random.Random(seed)
    for x in range(TILE):
        for y in range(top[x] if top else 0, TILE):
            tile.put(x, y, EARTH[1])
    for _ in range(stones):
        x, y = chance.randrange(1, 13), chance.randrange(6, 14)
        shade = EARTH[chance.choice((0, 2))]
        for i in range(chance.choice((2, 3))):
            if tile.get(x + i, y)[3]:
                tile.put(x + i, y, shade)


def draw_grass(tile, top):
    blades = (5, 4, 4, 6, 5, 4, 5, 4, 6, 5, 4, 4, 5, 6, 4, 4)
    for x in range(TILE):
        for i in range(blades[x]):
            tile.put(x, top[x] + i, GRASS[2] if i == 0 else GRASS[1] if i < blades[x] - 1 else GRASS[0])


def make_ground(edges):
    """The sides with more earth next to them are added up: up 1, right 2, down 4 and left 8."""
    tile = Picture(TILE, TILE)
    draw_earth(tile, edges + 5)
    for i in range(TILE):
        if not edges & 8:
            tile.put(0, i, OUTLINE)
            tile.put(1, i, EARTH[2])
        if not edges & 2:
            tile.put(15, i, OUTLINE)
            tile.put(14, i, EARTH[0])
    if not edges & 4:
        for i in range(TILE):
            tile.put(i, 15, OUTLINE)
            tile.put(i, 14, EARTH[0])
    if not edges & 1:
        draw_grass(tile, [0] * TILE)
    for x, y, sides in ((0, 0, 9), (15, 0, 3), (0, 15, 12), (15, 15, 6)):
        if not edges & sides:
            tile.put(x, y, CLEAR)
    return tile


def make_slope(left, right):
    """With the heights of its sides, from 0 at the bottom to 1 at the top."""
    tile = Picture(TILE, TILE)
    top = [min(round(TILE * (1.0 - (left + (right - left) * (x + 0.5) / TILE))), TILE - 1) for x in range(TILE)]
    draw_earth(tile, 3, top)
    draw_grass(tile, top)
    return tile


def make_platform():
    tile = Picture(TILE, TILE)
    tile.box(0, 0, 16, 5, WOOD[1])
    tile.box(0, 0, 16, 1, WOOD[2])
    tile.box(0, 4, 16, 1, WOOD[0])
    tile.box(0, 5, 16, 1, OUTLINE)
    for x in (2, 7, 12):
        tile.put(x, 2, WOOD[0])
        tile.put(x + 1, 2, WOOD[0])
    tile.box(15, 0, 1, 5, WOOD[0])
    return tile


def make_spikes():
    tile = Picture(TILE, TILE)
    for start in (0, 5, 10):
        for y in range(6, 16):
            half = (y - 5) / 4.4
            for x in range(6):
                if abs(x + 0.5 - 3.0) <= half:
                    tile.put(start + x, y, STEEL[2] if x < 2 else STEEL[1] if x < 4 else STEEL[0])
    tile.outline()
    return tile


def make_water(frame):
    tile = Picture(TILE, TILE)
    for x in range(TILE):
        top = 3 + round(1.2 * math.sin((x / TILE + frame / 4) * math.tau))
        for y in range(top, TILE):
            tile.put(x, y, (*WATER[2], 230) if y == top else (*WATER[1], 190) if y < top + 4 else (*WATER[0], 190))
    return tile


def make_deep_water():
    tile = Picture(TILE, TILE)
    tile.box(0, 0, 16, 16, (*WATER[0], 190))
    for x, y in ((3, 4), (4, 4), (10, 9), (11, 9), (12, 9)):
        tile.put(x, y, (*WATER[1], 190))
    return tile


def make_tuft():
    tile = Picture(TILE, TILE)
    for x, height, lean in ((2, 4, 0), (4, 7, 1), (6, 5, 0), (9, 8, -1), (11, 5, 1), (13, 4, 0)):
        for i in range(height):
            tile.put(x + (lean if i > height // 2 else 0), 15 - i, GRASS[2] if i == height - 1 else GRASS[1])
    return tile


def make_flower(petals):
    tile = Picture(TILE, TILE)
    tile.box(7, 9, 1, 7, GRASS[1])
    tile.put(8, 12, GRASS[2])
    tile.put(6, 13, GRASS[1])
    for x, y in ((7, 5), (5, 7), (9, 7), (7, 9), (6, 6), (8, 6), (6, 8), (8, 8)):
        tile.put(x, y, petals)
    tile.box(6, 6, 3, 3, petals)
    tile.put(7, 7, (255, 224, 120))
    return tile


def make_mushroom():
    tile = Picture(TILE, TILE)
    tile.box(6, 11, 4, 5, (240, 224, 200))
    tile.oval(8, 9.5, 5.5, 4.0, (208, 72, 84))
    tile.box(2, 11, 4, 2, CLEAR)
    tile.box(10, 11, 4, 2, CLEAR)
    for x, y in ((5, 8), (9, 7), (10, 9), (7, 10)):
        tile.put(x, y, (255, 236, 220))
    tile.outline()
    return tile


def make_sign():
    tile = Picture(TILE, TILE)
    tile.box(7, 10, 2, 6, WOOD[0])
    tile.box(1, 2, 14, 8, WOOD[1])
    tile.box(1, 2, 14, 1, WOOD[2])
    for x, y, width in ((3, 4, 9), (3, 6, 10), (3, 8, 6)):
        tile.box(x, y, width, 1, WOOD[0])
    tile.outline()
    return tile


def make_bush():
    tile = Picture(TILE, TILE)
    for x, y, size in ((4, 12, 3.6), (11.5, 12, 3.9), (8, 9.5, 4.4)):
        tile.oval(x, y, size, size, GRASS[0])
        tile.oval(x - 0.5, y - 1, size - 1, size - 1.2, GRASS[1])
    for x, y in ((7, 7), (8, 6), (3, 10), (11, 9), (12, 10)):
        tile.put(x, y, GRASS[2])
    tile.box(0, 15, 16, 1, GRASS[0])
    return tile


SLOPE_UP, SLOPE_DOWN, LOW_UP, HIGH_UP, HIGH_DOWN, LOW_DOWN, PLATFORM, SPIKES = range(16, 24)
WATER_TOP, DEEP_WATER, TUFT, RED_FLOWER, BLUE_FLOWER, MUSHROOM, SIGN, BUSH = 24, 28, 29, 30, 31, 32, 33, 34
DEEP_EARTH, DEEP_KINDS = 35, 5  # With earth all round, some with more in them than others
SLOPES = {SLOPE_UP: (0, 1), SLOPE_DOWN: (1, 0), LOW_UP: (0, 0.5), HIGH_UP: (0.5, 1), HIGH_DOWN: (1, 0.5), LOW_DOWN: (0.5, 0)}


def make_deep_earth(kind):
    tile = Picture(TILE, TILE)
    draw_earth(tile, kind + 60, stones=(0, 0, 3, 5, 0)[kind])
    if kind == 4:
        tile.oval(8, 8, 4.4, 3.2, EARTH[0])
        tile.oval(7.6, 7.4, 3.6, 2.4, EARTH[2])
    return tile


def make_tiles():
    tiles = {i: make_ground(i) for i in range(16)}
    tiles.update({number: make_slope(*sides) for number, sides in SLOPES.items()})
    tiles.update({WATER_TOP + i: make_water(i) for i in range(4)})
    tiles.update({DEEP_EARTH + i: make_deep_earth(i) for i in range(DEEP_KINDS)})
    tiles.update({PLATFORM: make_platform(), SPIKES: make_spikes(), DEEP_WATER: make_deep_water(), TUFT: make_tuft(), MUSHROOM: make_mushroom(),
                  RED_FLOWER: make_flower((236, 92, 116)), BLUE_FLOWER: make_flower((128, 148, 248)), SIGN: make_sign(), BUSH: make_bush()})
    rows = (max(tiles) + COLUMNS) // COLUMNS
    sheet = Picture(COLUMNS * TILE, rows * TILE)
    for number, tile in tiles.items():
        sheet.paste(tile, number % COLUMNS * TILE, number // COLUMNS * TILE)
    sheet.save("tiles.png")

    def flag(name):
        return {"name": name, "type": "bool", "value": True}

    about = [{"id": i, "properties": [flag("solid")]} for i in (*range(16), *range(DEEP_EARTH, DEEP_EARTH + DEEP_KINDS))]
    about += [{"id": number, "properties": [{"name": "slope", "type": "string", "value": f"{left} {right}"}]} for number, (left, right) in SLOPES.items()]
    about += [{"id": PLATFORM, "properties": [flag("platform")]}, {"id": SPIKES, "properties": [flag("hurts")]}]
    about += [{"id": WATER_TOP, "properties": [flag("hurts")], "animation": [{"duration": 180, "tileid": WATER_TOP + i} for i in range(4)]}]
    about += [{"id": DEEP_WATER, "properties": [flag("hurts")]}]
    write_json("tiles.tsj", {"type": "tileset", "version": "1.10", "name": "tiles", "image": "tiles.png", "imagewidth": sheet.width, "imageheight": sheet.height,
                             "tilewidth": TILE, "tileheight": TILE, "columns": COLUMNS, "tilecount": rows * COLUMNS, "margin": 0, "spacing": 0, "tiles": about})


SKIN, SKIN_SHADE = (248, 204, 160), (220, 160, 128)
HAT, HAT_SHADE = (222, 60, 68), (166, 40, 66)
CLOTHES, CLOTHES_SHADE = (70, 108, 216), (48, 72, 164)
BOOTS = (108, 68, 60)


def make_hero(bob=0, feet=((-3, 0), (2, 0)), hands=((-5, 0), (4, 0)), eyes="open", lean=0):
    """Feet and hands are how far each is from the middle, and how high."""
    frame = Picture(24, 24)
    x = 12 + lean
    y = 8 + bob
    frame.box(x + hands[0][0], y + 6 - hands[0][1], 2, 4, SKIN_SHADE)
    for i, (across, height) in enumerate(feet):
        top = y + 11
        for j in range(top, 21 - height):
            frame.box(12 + across + (lean if j == top else 0), j, 2, 1, CLOTHES_SHADE if i == 0 else CLOTHES)
        frame.box(12 + across, 21 - height, 3, 2, BOOTS)
    frame.box(x - 4, y + 5, 8, 7, CLOTHES)
    frame.box(x - 4, y + 5, 2, 7, CLOTHES_SHADE)
    frame.box(x + 1, y + 7, 2, 2, CLOTHES_SHADE)
    frame.box(x - 4, y - 2, 9, 7, SKIN)
    frame.box(x - 4, y - 2, 2, 7, SKIN_SHADE)
    if eyes == "open":
        frame.box(x + 1, y, 1, 2, OUTLINE)
        frame.box(x + 4, y, 1, 2, OUTLINE)
    else:
        frame.box(x + 1, y + 1, 1, 1, OUTLINE)
        frame.box(x + 4, y + 1, 1, 1, OUTLINE)
    frame.box(x - 4, y - 6, 8, 3, HAT)
    frame.box(x - 4, y - 6, 2, 3, HAT_SHADE)
    frame.box(x - 5, y - 3, 12, 1, HAT_SHADE)
    frame.box(x + hands[1][0], y + 6 - hands[1][1], 2, 4, SKIN)
    frame.outline()
    return frame


def save_sheet(name, motions):
    """As Aseprite exports them. The motions are names, with their frames and milliseconds each."""
    frames = [(frame, time) for _, shown, time in motions for frame in shown]
    size = frames[0][0].width
    sheet = Picture(size * len(frames), size)
    listed, tags, first = [], [], 0
    for i, (frame, time) in enumerate(frames):
        sheet.paste(frame, i * size, 0)
        area = {"x": 0, "y": 0, "w": size, "h": size}
        listed.append({"filename": f"{name} {i}", "frame": {**area, "x": i * size}, "rotated": False, "trimmed": False, "spriteSourceSize": area,
                       "sourceSize": {"w": size, "h": size}, "duration": time})
    for motion, shown, _ in motions:
        tags.append({"name": motion, "from": first, "to": first + len(shown) - 1, "direction": "forward"})
        first += len(shown)
    sheet.save(name + ".png")
    write_json(name + ".json", {"frames": listed, "meta": {"image": name + ".png", "size": {"w": sheet.width, "h": sheet.height}, "scale": "1", "frameTags": tags}})


def make_hero_sheet():
    run = [((-5, 1), (3, 0)), ((-2, 2), (1, 0)), ((1, 3), (-2, 0)), ((3, 0), (-5, 1)), ((1, 0), (-2, 2)), ((-2, 0), (1, 3))]
    swing = [((4, 2), (-5, 1)), ((2, 1), (-3, 1)), ((-2, 0), (1, 0)), ((-5, 1), (4, 2)), ((-3, 1), (2, 1)), ((1, 0), (-2, 0))]
    save_sheet("hero", [
        ("idle", [make_hero(), make_hero(), make_hero(1, hands=((-5, 1), (4, 1))), make_hero(1, hands=((-5, 1), (4, 1))), make_hero(eyes="shut")], 220),
        ("run", [make_hero(0 if i % 3 else 1, feet, hands, lean=1) for i, (feet, hands) in enumerate(zip(run, swing))], 80),
        ("jump", [make_hero(-1, ((-4, 2), (2, 4)), ((-6, 3), (5, 6)))], 100),
        ("fall", [make_hero(0, ((-5, 3), (3, 1)), ((-6, 7), (5, 7)))], 100),
        ("land", [make_hero(2, ((-5, 0), (4, 0)), ((-6, 1), (5, 1)), "shut")], 90),
        ("hurt", [make_hero(0, ((-5, 2), (4, 3)), ((-6, 8), (5, 8)), "shut")], 100),
    ])


def make_gem(turn):
    """Seen from this far round, out of 6."""
    frame = Picture(24, 24)
    half = max(abs(math.cos(turn / 6 * math.pi)) * 5.0, 1.0)
    for y in range(7, 18):
        width = half * (1.0 - abs(y - 11) / (5.0 if y < 11 else 7.5))
        for x in range(24):
            away = (x + 0.5 - 12) / max(width, 0.01)
            if abs(away) <= 1.0:
                frame.put(x, y, (214, 250, 255) if away < -0.35 and y < 12 else (96, 220, 236) if away < 0.3 else (48, 156, 208))
    frame.outline((28, 62, 104))
    return frame


def make_slug(stretch):
    frame = Picture(24, 24)
    long = 7 + stretch
    frame.oval(12, 19, long, 4.2, (176, 104, 196))
    frame.oval(11, 18, long - 2, 2.6, (212, 148, 224))
    frame.box(0, 22, 24, 2, CLEAR)
    frame.box(12 + long - 4, 12, 2, 5, (176, 104, 196))
    frame.box(12 + long - 1, 13, 2, 4, (176, 104, 196))
    frame.box(12 + long - 4, 11, 2, 2, (255, 255, 255))
    frame.box(12 + long - 1, 12, 2, 2, (255, 255, 255))
    frame.outline()
    frame.put(12 + long - 3, 12, OUTLINE)
    frame.put(12 + long, 13, OUTLINE)
    return frame


def make_flat_slug():
    frame = Picture(24, 24)
    frame.oval(12, 21.5, 9, 2.0, (176, 104, 196))
    frame.box(0, 23, 24, 1, CLEAR)
    frame.outline()
    return frame


def make_spring(height):
    frame = Picture(24, 24)
    top = 22 - height
    for i in range(0, height, 3):
        frame.box(8, 22 - i - 2, 8, 1, STEEL[1])
        frame.box(8 if i % 6 else 15, 22 - i - 3, 1, 2, STEEL[0])
    frame.box(5, 22, 14, 1, STEEL[0])
    frame.box(5, top - 2, 14, 3, (240, 180, 64))
    frame.box(5, top - 2, 14, 1, (255, 224, 128))
    frame.outline()
    return frame


def make_lantern(is_lit, flicker=0):
    frame = Picture(24, 24)
    frame.box(11, 11, 2, 12, WOOD[0])
    frame.box(8, 22, 8, 1, WOOD[0])
    frame.box(8, 4, 8, 8, (255, 214, 110) if is_lit else (88, 92, 120))
    if is_lit:
        frame.box(10, 6 - flicker, 4, 5 + flicker, (255, 246, 208))
    frame.box(7, 3, 10, 1, STEEL[0])
    frame.box(9, 1, 6, 2, STEEL[0])
    frame.box(7, 12, 10, 1, STEEL[0])
    frame.outline()
    return frame


def make_door(glow):
    frame = Picture(24, 24)
    frame.oval(12, 10, 9, 8, WOOD[1])
    frame.box(3, 10, 18, 13, WOOD[1])
    frame.oval(12, 10.5, 6.5, 6, (255, 226 + glow, 150 + glow * 2))
    frame.box(6, 10, 13, 13, (255, 226 + glow, 150 + glow * 2))
    frame.oval(12, 13, 3.5, 4, (255, 246, 214))
    frame.box(9, 13, 7, 10, (255, 246, 214))
    frame.box(0, 23, 24, 1, CLEAR)
    frame.outline()
    return frame


def make_things():
    save_sheet("things", [
        ("gem", [make_gem(i) for i in range(6)], 110),
        ("slug", [make_slug(i) for i in (0, 1, 2, 1)], 160),
        ("flat", [make_flat_slug()], 100),
        ("spring", [make_spring(5)], 100),
        ("sprung", [make_spring(2), make_spring(13), make_spring(10), make_spring(7)], 70),
        ("lantern", [make_lantern(False)], 100),
        ("lit", [make_lantern(True, i) for i in (0, 1)], 180),
        ("door", [make_door(i) for i in (0, 6, 12, 6)], 200),
    ])


def mix(a, b, share):
    return tuple(round(x + (y - x) * share) for x, y in zip(a, b))


def make_sky():
    sky = Picture(16, 360)
    for y in range(sky.height):
        share = min(y / 250, 1.0)
        band = share * 9
        for x in range(sky.width):
            # Two shades next to each other are mixed in a pattern, as there are only a few
            step = int(band) + (1 if band % 1 > ((x % 2) * 2 + (y % 2) * (3 - (x % 2) * 2) + 0.5) / 4 else 0)
            sky.put(x, y, mix((92, 156, 220), (236, 226, 206), min(step / 9, 1.0)))
    sky.save("sky.png")


def make_hills(name, width, height, parts, shades, trees):
    """The parts are waves added up, each with how many fit the picture and how tall it is, so it repeats."""
    hills = Picture(width, height)
    chance = random.Random(name)
    tops = []
    for x in range(width):
        wave = sum(size * math.sin((x / width * count + shift) * math.tau) for count, size, shift in parts)
        tops.append(round(height * 0.42 - wave))
        for y in range(max(tops[-1], 0), height):
            deep = y - tops[-1]
            hills.put(x, y, shades[2] if deep < 2 else shades[1] if deep < 14 + chance.choice((0, 0, 1)) else shades[0])
    for _ in range(trees):
        x, size = chance.randrange(width), chance.randrange(9, 20)
        ground = tops[x] + 2
        for i in range(size):
            half = (i % 7 + i // 3) * 0.55 + 0.6
            for j in range(-int(half), int(half) + 1):
                hills.put((x + j) % width, ground - size + i, shades[1] if j < 0 else shades[0])
    hills.save(name + ".png")


def make_clouds():
    clouds = Picture(480, 90)
    chance = random.Random(4)
    for start in range(0, 480, 120):
        x, y = start + chance.randrange(24, 70), chance.randrange(24, 70)
        puffs = [(i * 11 - 22 + chance.randrange(4), chance.randrange(5, 12)) for i in range(5)]
        for shade, lift in (((214, 226, 236, 255), 0), ((250, 252, 252, 255), -2)):
            for across, size in puffs:
                for lap in (0, -480):  # What goes past the end comes in at the start
                    clouds.oval(x + across + lap, y - size * 0.4 + lift, size, size * 0.8, shade)
        for i in range(-40, 50):
            for j in range(4, 16):
                clouds.put((x + i) % 480, y + j, CLEAR)
    clouds.save("clouds.png")


def make_pictures():
    make_tiles()
    make_hero_sheet()
    make_things()
    make_sky()
    make_clouds()
    make_hills("far", 512, 190, ((1, 16, 0.1), (3, 12, 0.4), (7, 4, 0.0)), ((124, 168, 180), (140, 184, 188), (164, 204, 200)), 26)
    make_hills("near", 640, 170, ((2, 14, 0.3), (5, 9, 0.7), (11, 3, 0.2)), ((72, 128, 124), (88, 148, 128), (120, 180, 140)), 34)


# What each letter in a level is. The rest are things, which aren't tiles: @ where the hero starts, * a gem, e a slug, S a
# spring, C a lantern that's started again from, D the way out, and numbers for signs.
PIECES = {"/": SLOPE_UP, "\\": SLOPE_DOWN, "(": LOW_UP, "[": HIGH_UP, "]": HIGH_DOWN, ")": LOW_DOWN, "-": PLATFORM, "^": SPIKES, "~": WATER_TOP, "w": DEEP_WATER}
PLANTS = {",": TUFT, "r": RED_FLOWER, "b": BLUE_FLOWER, "m": MUSHROOM, "B": BUSH}
THINGS = {"@": "start", "*": "gem", "e": "slug", "S": "spring", "C": "lantern", "D": "door"}


class Land:
    """A level's letters, built from left to right. Each piece of ground can have letters standing on it, and more above,
    by how many tiles up they are."""

    def __init__(self, height, ground):
        self.height, self.ground = height, ground  # The row of the highest earth
        self.columns = []

    def flat(self, standing, above=None):
        for i, letter in enumerate(standing):
            column = ["."] * self.ground + ["#"] * (self.height - self.ground)
            column[self.ground - 1] = letter
            for up, letters in (above or {}).items():
                if i < len(letters) and letters[i] != ".":
                    column[self.ground - 1 - up] = letters[i]
            self.columns.append(column)
        return self

    def up(self, pieces):
        """Slopes: / for a steep tile and ([ for two gentle ones."""
        for piece in pieces:
            self.flat(piece)
            self.ground -= piece in "/["
        return self

    def down(self, pieces):
        for piece in pieces:
            self.ground += piece in "\\]"
            self.flat(piece)
        return self

    def step(self, up):
        self.ground -= up
        return self

    def pit(self, wide, letter, above=None):
        """Water or spikes a tile below the ground. What's above is counted as in flat()."""
        self.ground += 1
        self.flat(letter * wide, {up + 1: letters for up, letters in (above or {}).items()})
        if letter == "~":
            for column in self.columns[-wide:]:
                column[self.ground:] = "w" * (self.height - self.ground)
        self.ground -= 1
        return self

    def write(self):
        return ["".join(column[y] for column in self.columns) for y in range(self.height)]


def make_meadow():
    land = Land(20, 16)
    land.flat("....@..1..,r...B....", {2: "................---", 3: ".................*"})
    land.flat(",..r......", {4: "...---", 5: "....*"})
    land.up("([/").flat(".b.,.", {2: ".*.*"}).down("\\])")
    land.flat("..2....,.e....m.", {3: "...........*"})
    land.up("//").flat("B..", {3: ".*"}).up("/").flat(",...r", {3: "..---", 4: "...*"}).down("\\\\\\")
    land.flat(".,.3..")
    land.pit(4, "~", {2: ".**"})
    land.flat(".C.")
    land.pit(7, "~", {1: "..---", 3: "...*"})
    land.flat(",..r..", {3: "....---", 5: ".....*"})
    land.up("([").flat("..e..,.", {3: "..---", 6: "..---", 7: "...*"}).down("])")
    land.flat(".b.4...S..,", {7: "......*.*"})
    land.step(5).flat(".,..r.", {2: "..**"}).down("\\])\\\\")
    land.flat("5.")
    land.pit(6, "^", {1: ".--.-", 3: ".*..*"})
    land.flat("..,B..r..D..b...m.,....")
    return land.write()


def make_climb():
    land = Land(34, 30)
    land.flat("....@..1..b..S..", {5: "............---", 6: ".............*"})
    land.step(4).flat(",..r..e....", {2: "........*"})
    land.up("([/").flat(".C..")
    land.pit(6, "^", {2: "..---", 4: "...*"})
    land.flat(".,..S.", {6: ".*...*"})
    land.step(5).flat("..,..e....b.", {3: "....---", 6: ".......---", 7: ".......*.*"})
    land.down("\\\\").flat("..m.", {3: "..---"})
    land.pit(8, "~", {2: "..---", 4: "......---", 6: "......*.*"})
    land.flat(".C2.,..S..")
    land.step(5).flat("r..,.", {3: "..---", 4: "...*"})
    land.step(3).flat(".e....,..", {3: "....---"})
    land.up("([/(").up("[").flat("..b.", {2: ".**"})
    land.step(2).flat(".,..r..D..B.,...b.")
    return land.write()


LEVELS = {"meadow": make_meadow, "climb": make_climb}


def lay_out(name, rows):
    width, height = len(rows[0]), len(rows)
    chance = random.Random(name)
    solid = {"#", *(letter for letter, number in PIECES.items() if number in SLOPES)}

    def at(x, y):
        return rows[min(max(y, 0), height - 1)][min(max(x, 0), width - 1)]

    ground, plants, things = [0] * (width * height), [0] * (width * height), []
    for y in range(height):
        for x in range(width):
            letter, index = at(x, y), y * width + x
            if letter == "#":
                sides = ((0, -1), (1, 0), (0, 1), (-1, 0))
                edges = sum(1 << i for i, (across, down) in enumerate(sides) if at(x + across, y + down) in solid)
                ground[index] = 1 + (edges if edges < 15 else chance.choices(range(DEEP_EARTH, DEEP_EARTH + DEEP_KINDS), (30, 30, 5, 3, 1))[0])
            elif letter in PIECES:
                ground[index] = 1 + PIECES[letter]
            elif letter in PLANTS:
                plants[index] = 1 + PLANTS[letter]
            elif letter.isdigit():
                plants[index] = 1 + SIGN
                text_key = {"name": "text", "type": "string", "value": f"signs.{name}.{letter}"}
                things.append({"name": "", "type": "sign", "x": x * TILE, "y": y * TILE, "width": TILE, "height": TILE, "properties": [text_key]})
            elif letter in THINGS:
                things.append({"name": "", "type": THINGS[letter], "x": x * TILE + TILE // 2, "y": (y + 1) * TILE, "width": 0, "height": 0, "point": True})
            else:
                assert letter == ".", f"{name} has a {letter!r}, which isn't anything"

    def layer(title, tiles):
        return {"type": "tilelayer", "name": title, "width": width, "height": height, "x": 0, "y": 0, "opacity": 1, "visible": True, "data": tiles}

    def backdrop(title, parallax, offset=None):
        if offset is None:  # Its bottom meets the view's, in the lowest part of the level
            offset = round(VIEW_HEIGHT / 2 + parallax * (height * TILE - VIEW_HEIGHT / 2)) - struct.unpack(">I", (FOLDER / (title + ".png")).read_bytes()[20:24])[0]
        return {"type": "imagelayer", "name": title, "image": title + ".png", "repeatx": True, "parallaxx": parallax, "parallaxy": parallax, "offsetx": 0,
                "offsety": offset, "x": 0, "y": 0, "opacity": 1, "visible": True}

    layers = [backdrop("sky", 0.0, -VIEW_HEIGHT // 2), backdrop("clouds", 0.1, -60), backdrop("far", 0.25), backdrop("near", 0.45), layer("ground", ground),
              layer("plants", plants)]
    for i, thing in enumerate(things):
        thing.update(id=i + 1, rotation=0, visible=True)
    layers.append({"type": "objectgroup", "name": "things", "objects": things, "x": 0, "y": 0, "opacity": 1, "visible": True})
    for i, each in enumerate(layers):
        each["id"] = i + 1
    write_json(name + ".tmj", {"type": "map", "version": "1.10", "orientation": "orthogonal", "renderorder": "right-down", "infinite": False, "width": width,
                               "height": height, "tilewidth": TILE, "tileheight": TILE, "backgroundcolor": "#ece2ce", "nextlayerid": len(layers) + 1,
                               "nextobjectid": len(things) + 1, "tilesets": [{"firstgid": 1, "source": "tiles.tsj"}], "layers": layers})


def main():
    FOLDER.mkdir(parents=True, exist_ok=True)
    make_pictures()
    if "pictures" not in sys.argv[1:]:
        for name, make in LEVELS.items():
            lay_out(name, make())


if __name__ == "__main__":
    main()
