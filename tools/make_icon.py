#!/usr/bin/env python3
"""Makes a game's icon into what each platform wants. The build runs this; only "draw" is for running by hand.

    python tools/make_icon.py draw                      the template's own icon, app/assets/icon.png
    python tools/make_icon.py ico icon.png icon.ico     every size Windows asks for, in one file
    python tools/make_icon.py scale icon.png 192 out.png

Icons are square PNGs with 8 bits for each of red, green, blue and opacity, 256 pixels across or more.
"""
import struct
import sys
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SIZES = (16, 20, 24, 32, 40, 48, 64, 128, 256)
SIGNATURE = b"\x89PNG\r\n\x1a\n"


def predict(kind, left, up, corner):
    if kind == 4:
        guess = left + up - corner
        return min((left, up, corner), key=lambda value: abs(guess - value))
    return (0, left, up, (left + up) // 2)[kind]


def read(path):
    """Gives the width and the bytes of a PNG, as rows of red, green, blue and opacity."""
    data = Path(path).read_bytes()
    if data[:8] != SIGNATURE:
        sys.exit(f"{path} isn't a PNG")
    width, height, depth, color, _, _, interlaced = struct.unpack(">IIBBBBB", data[16:29])
    if width != height or depth != 8 or color not in (2, 6) or interlaced:
        sys.exit(f"{path} has to be square, with 8 bits a channel, and not interlaced or limited to a palette")
    packed, at = b"", 8
    while at < len(data):
        size = struct.unpack(">I", data[at:at + 4])[0]
        if data[at + 4:at + 8] == b"IDAT":
            packed += data[at + 8:at + 8 + size]
        at += size + 12
    raw, channels = zlib.decompress(packed), 4 if color == 6 else 3
    stride, before, pixels = width * channels, bytearray(width * channels), bytearray()
    for y in range(height):
        kind, row = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        if kind:
            for i in range(stride):
                left, corner = (row[i - channels], before[i - channels]) if i >= channels else (0, 0)
                row[i] = (row[i] + predict(kind, left, before[i], corner)) & 255
        before = row
        if channels == 4:
            pixels += row
        else:
            for x in range(width):
                pixels += row[x * 3:x * 3 + 3] + b"\xff"
    return width, bytes(pixels)


def scale(width, pixels, size):
    """Averages what each new pixel covers, or repeats pixels when it's larger."""
    if size == width:
        return pixels
    out = bytearray()
    edges = [(i * width // size, max((i + 1) * width // size, i * width // size + 1)) for i in range(size)]
    for top, bottom in edges:
        for left, right in edges:
            total = [0, 0, 0, 0]
            for y in range(top, bottom):
                for at in range((y * width + left) * 4, (y * width + right) * 4, 4):
                    solid = pixels[at + 3]
                    total[0] += pixels[at] * solid
                    total[1] += pixels[at + 1] * solid
                    total[2] += pixels[at + 2] * solid
                    total[3] += solid
            solid = total[3] or 1
            out += bytes((total[0] // solid, total[1] // solid, total[2] // solid, total[3] // ((bottom - top) * (right - left))))
    return bytes(out)


def encode(size, pixels):
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    rows = b"".join(b"\0" + pixels[y * size * 4:(y + 1) * size * 4] for y in range(size))
    header = struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)
    return SIGNATURE + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b"")


def write_ico(source, target):
    width, pixels = read(source)
    images = [encode(size, scale(width, pixels, size)) for size in SIZES]
    entries, at = b"", 6 + 16 * len(images)
    for size, image in zip(SIZES, images):
        entries += struct.pack("<BBBBHHII", size % 256, size % 256, 0, 0, 1, 32, len(image), at)
        at += len(image)
    Path(target).write_bytes(struct.pack("<HHH", 0, 1, len(images)) + entries + b"".join(images))


def write_scaled(source, size, target):
    width, pixels = read(source)
    Path(target).parent.mkdir(parents=True, exist_ok=True)
    Path(target).write_bytes(encode(size, scale(width, pixels, size)))


DRAWN = 512
SAMPLES = 3
TOP, LEFT, RIGHT = (0.98, 0.98, 1.0), (0.72, 0.78, 1.0), (0.30, 0.31, 0.74)


def is_inside(x, y, corners):
    """Whether a point is in a shape whose corners go clockwise."""
    ends = corners[1:] + corners[:1]
    return all((bx - ax) * (y - ay) - (by - ay) * (x - ax) >= 0 for (ax, ay), (bx, by) in zip(corners, ends))


def look_up(x, y):
    """A box seen from above one corner, on a rounded tile that goes from blue to violet."""
    edge, round_by = 0.03, 0.22
    across = max(abs(x - 0.5) - (0.5 - edge - round_by), 0)
    down = max(abs(y - 0.5) - (0.5 - edge - round_by), 0)
    if across * across + down * down > round_by * round_by:
        return (0, 0, 0, 0)
    middle, half, rise = 0.5, 0.27, 0.155
    peak, waist, foot = 0.19, 0.19 + 2 * rise, 0.81
    faces = ((TOP, [(middle, peak), (middle + half, peak + rise), (middle, waist), (middle - half, peak + rise)]),
             (LEFT, [(middle - half, peak + rise), (middle, waist), (middle, foot), (middle - half, foot - rise)]),
             (RIGHT, [(middle, waist), (middle + half, peak + rise), (middle + half, foot - rise), (middle, foot)]))
    for color, corners in faces:
        if is_inside(x, y, corners):
            return (*color, 1)
    along = (x + y) / 2
    return (0.30 + 0.32 * along, 0.42 - 0.12 * along, 0.96, 1)


def draw(target):
    pixels = bytearray()
    for y in range(DRAWN):
        for x in range(DRAWN):
            total = [0.0] * 4
            for i in range(SAMPLES * SAMPLES):
                red, green, blue, solid = look_up((x + (i % SAMPLES + 0.5) / SAMPLES) / DRAWN, (y + (i // SAMPLES + 0.5) / SAMPLES) / DRAWN)
                for k, part in enumerate((red * solid, green * solid, blue * solid, solid)):
                    total[k] += part
            solid = total[3] or 1
            pixels += bytes(round(255 * part) for part in (total[0] / solid, total[1] / solid, total[2] / solid, total[3] / SAMPLES**2))
    Path(target).write_bytes(encode(DRAWN, bytes(pixels)))


def main():
    words = sys.argv[1:]
    if words == ["draw"]:
        draw(ROOT / "app" / "assets" / "icon.png")
    elif len(words) == 3 and words[0] == "ico":
        write_ico(words[1], words[2])
    elif len(words) == 4 and words[0] == "scale":
        write_scaled(words[1], int(words[2]), words[3])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
