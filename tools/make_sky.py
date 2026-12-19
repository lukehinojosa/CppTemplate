#!/usr/bin/env python3
"""Works out a picture of a sky with clouds, for engine::SkyPicture: python tools/make_sky.py examples/outdoors/assets/day.hdr

Needs numpy. The same numbers always give the same sky.
"""

import argparse
import sys
from pathlib import Path

try:
    import numpy as np
except ImportError:
    sys.exit("This needs numpy: python -m pip install numpy")

EARTH = 6360e3
AIR_TOP = 6420e3
BLUE = np.array([5.8e-6, 13.5e-6, 33.1e-6])  # How much air scatters red, green and blue
HAZE = 4e-6
SUN_SIZE = 0.00465  # Radians from its middle to its edge
CLOUDS_FROM, CLOUDS_TO = 1400.0, 2900.0
NOISE = 96


def directions(width, height):
    down = (np.arange(height) + 0.5) / height * np.pi
    turn = ((np.arange(width) + 0.5) / width - 0.5) * 2 * np.pi
    down, turn = np.meshgrid(down, turn, indexing="ij")
    return np.stack([np.sin(down) * np.sin(turn), np.cos(down), -np.sin(down) * np.cos(turn)], -1)


def leave(places, ways, radius):
    """How far until a way from inside leaves a ball around the earth's middle"""
    along = (places * ways).sum(-1)
    return -along + np.sqrt(np.maximum(along**2 - (places**2).sum(-1) + radius**2, 0))


def air(places, ways, steps):
    """How much air and haze is met on the way out, as if all of it were as thick as at the ground"""
    far = leave(places, ways, AIR_TOP)
    total = np.zeros(far.shape + (2,))
    for i in range(steps):
        at = places + ways * (far * (i + 0.5) / steps)[..., None]
        up = np.maximum(np.linalg.norm(at, axis=-1) - EARTH, 0)
        total += np.stack([np.exp(-up / 8000), np.exp(-up / 1200)], -1) * (far / steps)[..., None]
    return total


def dim(amount):
    return np.exp(-(amount[..., :1] * BLUE + amount[..., 1:] * HAZE * 1.1))


def lean(cosine, g):
    return (1 - g * g) / (4 * np.pi * (1 + g * g - 2 * g * cosine) ** 1.5)


def make_air(ways, sun):
    """The clear sky, for a sun that gives 1"""
    ways = ways.copy()
    ways[..., 1] = np.maximum(ways[..., 1], 0.002)
    ways /= np.linalg.norm(ways, axis=-1, keepdims=True)
    eye = np.broadcast_to([0.0, EARTH + 200, 0.0], ways.shape)
    far = leave(eye, ways, AIR_TOP)
    cosine = (ways @ sun)[..., None]
    light = np.zeros(ways.shape)
    met = np.zeros(far.shape + (2,))
    steps = 40
    last = np.zeros(far.shape)
    for i in range(steps):
        until = far * ((i + 1) / steps) ** 2  # Closer together near the ground, where most of the air is
        step = until - last
        at = eye + ways * ((until + last) / 2)[..., None]
        last = until
        up = np.maximum(np.linalg.norm(at, axis=-1) - EARTH, 0)
        here = np.stack([np.exp(-up / 8000), np.exp(-up / 1200)], -1) * step[..., None]
        seen = dim(met + here / 2 + air(at, np.broadcast_to(sun, at.shape), 8))
        met += here
        light += seen * (here[..., :1] * BLUE * 3 / (16 * np.pi) * (1 + cosine**2) + here[..., 1:] * HAZE * lean(cosine, 0.76))
        light += dim(met) * here[..., :1] * BLUE * 0.035  # Light that has been scattered before
    return light


def make_noise(seed):
    """Lumps of several sizes that fit together side by side"""
    random = np.random.default_rng(seed)
    total = np.zeros((NOISE,) * 3)
    for cells, amount in ((4, 1.0), (8, 0.55), (16, 0.3), (32, 0.16)):
        grid = random.random((cells,) * 3)
        at = np.arange(NOISE) / NOISE * cells
        first = at.astype(int)
        part = at - first
        part = part * part * (3 - 2 * part)
        for axis in range(3):
            low = np.take(grid, first % cells, axis)
            high = np.take(grid, (first + 1) % cells, axis)
            shape = [1, 1, 1]
            shape[axis] = NOISE
            grid = low + (high - low) * part.reshape(shape)
        total += (grid - 0.5) * amount
    return (total / total.std()).astype(np.float32)


def read(noise, at):
    at = at * NOISE
    first = np.floor(at).astype(int)
    part = (at - first).astype(np.float32)
    total = np.zeros(at.shape[:-1], np.float32)
    for corner in range(8):
        step = np.array([corner & 1, corner >> 1 & 1, corner >> 2])
        share = np.where(step, part, 1 - part).prod(-1)
        index = (first + step) % NOISE
        total += noise[index[..., 0], index[..., 1], index[..., 2]] * share
    return total


def thickness(noise, at, cover):
    height = (at[..., 1] - CLOUDS_FROM) / (CLOUDS_TO - CLOUDS_FROM)
    flat = at * [1, 0.0, 1]
    heaps = read(noise, flat / 26000 + 0.37)  # Where there are any at all
    lumps = read(noise, at / 5200)
    wisps = read(noise, at / 1100 + 0.61)
    shape = heaps * 0.75 + lumps * 0.55 + cover - np.maximum(height - 0.12, 0) * 2.1
    shape = np.where(shape > -0.4, shape + wisps * 0.17, shape)
    inside = np.clip(height * 14, 0, 1) * np.clip((1 - height) * 5, 0, 1)
    return np.clip(shape * 1.6, 0, 1) * inside * 0.02


def add_clouds(light, ways, sun, sunlight, noise, cover):
    up = ways[..., 1]
    seen = np.nonzero(up > 0.015)
    way = ways[seen]
    clear = light[seen]
    random = np.random.default_rng(5)
    start = CLOUDS_FROM / way[:, 1]
    step = np.minimum((CLOUDS_TO - CLOUDS_FROM) / way[:, 1], 14000) / 56
    left = np.ones(len(way))
    found = np.zeros((len(way), 3))
    distance = np.zeros(len(way))
    cosine = way @ sun
    above = light[: light.shape[0] // 4].mean((0, 1))
    start = start + step * random.random(len(way))
    for i in range(56):
        at = way * (start + step * i)[:, None]
        thick = thickness(noise, at, cover)
        inside = np.nonzero((thick > 0) & (left > 0.01))[0]
        if len(inside) == 0:
            continue
        shade = np.zeros(len(inside))
        for distance_on, length in ((40, 80), (140, 120), (290, 180), (530, 300), (950, 540)):
            shade += thickness(noise, at[inside] + sun * distance_on, cover) * length
        towards = lean(cosine[inside], 0.6) * 0.65 + lean(cosine[inside], -0.15) * 0.35
        # What has bounced about inside reaches deeper and goes every way
        lit = np.exp(-shade) * towards + np.exp(-shade * 0.25) * 0.045 + np.exp(-shade * 0.06) * 0.018
        height = np.clip((at[inside, 1] - CLOUDS_FROM) / (CLOUDS_TO - CLOUDS_FROM), 0, 1)
        colour = sunlight * (lit * np.pi)[:, None] * 1.25 + above * (0.45 + 0.6 * height)[:, None]
        taken = 1 - np.exp(-thick[inside] * step[inside])
        found[inside] += colour * (left[inside] * taken)[:, None]
        distance[inside] += (start + step * i)[inside] * left[inside] * taken
        left[inside] *= 1 - taken
    solid = 1 - left
    far = distance / np.maximum(solid, 1e-6)
    haze = np.exp(-far / 32000)[:, None]  # Far ones fade into the sky behind them
    result = clear * left[:, None] + found * haze + clear * (solid[:, None] * (1 - haze))
    light[seen] = result
    through = np.ones(light.shape[:2])
    through[seen] = left
    return through


def pack(row):
    """One part of a row, as runs and stretches"""
    out = bytearray()
    x = 0
    while x < len(row):
        run = 1
        while x + run < len(row) and run < 127 and row[x + run] == row[x]:
            run += 1
        if run >= 4:
            out += bytes((128 + run, row[x]))
            x += run
            continue
        end = x + 1
        while end < len(row) and end - x < 128 and not (end + 3 < len(row) and row[end] == row[end + 1] == row[end + 2] == row[end + 3]):
            end += 1
        out += bytes((end - x,)) + bytes(row[x:end])
        x = end
    return out


def write(path, light):
    height, width, _ = light.shape
    most = light.max(-1)
    fraction, power = np.frexp(most)
    scale = np.where(most > 1e-32, fraction * 256 / np.maximum(most, 1e-32), 0)
    parts = np.concatenate([light * scale[..., None], (power + 128)[..., None]], -1).clip(0, 255).astype(np.uint8)
    with open(path, "wb") as file:
        file.write(b"#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y %d +X %d\n" % (height, width))
        for row in parts:
            file.write(bytes((2, 2, width >> 8, width & 255)))
            for part in range(4):
                file.write(pack(row[:, part].tolist()))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("path", type=Path)
    parser.add_argument("--width", type=int, default=2048)
    parser.add_argument("--sun", type=float, default=32.0, help="degrees above the horizon")
    parser.add_argument("--cover", type=float, default=-0.35, help="more for more clouds")
    parser.add_argument("--seed", type=int, default=7)
    args = parser.parse_args()

    height = args.width // 2
    angle = np.radians(args.sun)
    sun = np.array([np.cos(angle) * 0.6, np.sin(angle), -np.cos(angle) * 0.8])
    ways = directions(args.width, height)
    sky = ways[: height // 2]
    start = np.array([[0.0, EARTH + 200, 0.0]])
    sunlight = dim(air(start, sun[None], 40))[0]

    # The clear sky changes slowly, so a small one stretched out will do
    small = make_air(directions(args.width // 8, height // 8)[: height // 16 + 1], sun)
    down = np.clip((np.arange(height // 2) + 0.5) / 8 - 0.5, 0, height // 16 - 1e-3)
    across = (np.arange(args.width) + 0.5) / 8 - 0.5
    y, x = np.meshgrid(down, across, indexing="ij")
    y0, x0 = np.floor(y).astype(int), np.floor(x).astype(int)
    py, px = (y - y0)[..., None], (x - x0)[..., None]
    wide = args.width // 8
    light = (small[y0, x0 % wide] * (1 - px) + small[y0, (x0 + 1) % wide] * px) * (1 - py)
    light += (small[y0 + 1, x0 % wide] * (1 - px) + small[y0 + 1, (x0 + 1) % wide] * px) * py
    light *= np.array([1.12, 1.06, 1.15]) * np.pi * 1.25  # What ozone takes out, and light that bounces about more

    through = add_clouds(light, sky, sun, sunlight, make_noise(args.seed), args.cover)
    near = np.arccos(np.clip(sky @ sun, -1, 1))
    each = 2 * np.pi * np.pi / (args.width * height)
    disc = np.clip((SUN_SIZE - near) / 0.003 + 0.5, 0, 1) * np.sqrt(1 - sky[..., 1] ** 2) * each
    light += (disc / disc.sum() / (np.sqrt(1 - sky[..., 1] ** 2) * each))[..., None] * sunlight * np.pi * through[..., None]

    # Ground, which fades into the haze far off
    whole = np.zeros((height, args.width, 3))
    whole[: height // 2] = light
    edge = np.minimum(light[-2:].mean(0), 2)
    below = -ways[height // 2 :, :, 1:2]
    fade = np.exp(-below / 0.05)
    whole[height // 2 :] = edge * fade + np.array([0.12, 0.15, 0.07]) * (sunlight * sun[1] + 0.25) * (1 - fade)
    write(args.path, (whole * 3.0).astype(np.float64))
    print(f"Wrote {args.path}, {args.path.stat().st_size // 1024} KB")


if __name__ == "__main__":
    main()
