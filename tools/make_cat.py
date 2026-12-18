#!/usr/bin/env python3
"""Makes how the cat moves: its walk, trot and gallops, and what it does on the spot, as whole-body poses.

    python tools/make_cat.py      Writes examples/creatures/assets/cat.moves.json

Built the same way as make_dog.py. The walk and trot go by published measurements of house cats, and the gallops by 3D
recordings of running cheetahs from AcinoSet (Joska et al., ICRA 2021), made smaller for a cat's size. Only how they move
was compared: none of the recordings are used here.
"""
import math
from pathlib import Path

import make_dog
from moves_kit import Act, Body, Gait, get_rise, make_fronts, start, wave, write_file

ROOT = Path(__file__).resolve().parent.parent
MOVES = ROOT / "examples" / "creatures" / "assets" / "cat.moves.json"

# The same cat as in libs/creatures, as (aside, up, ahead) in metres. Its hips are as high as where its legs join on average,
# as the creatures count it.
CAT = Body(spine=[(0, 0.232, -0.17), (0, 0.242, -0.085), (0, 0.238, 0.0), (0, 0.232, 0.085), (0, 0.238, 0.15)],
           limbs={"hind": (0, [(0.032, 0.218, -0.14), (0.036, 0.132, -0.08), (0.031, 0.062, -0.166), (0.029, 0.014, -0.152)]),
                  "fore": (3, [(0.026, 0.238, 0.1), (0.029, 0.178, 0.13), (0.031, 0.135, 0.04), (0.029, 0.04, 0.05), (0.027, 0.012, 0.065)]),
                  "neck": (4, [(0, 0.258, 0.16), (0, 0.3, 0.215), (0, 0.325, 0.245), (0, 0.325, 0.29)]),
                  "tail": (0, [(0, 0.255, -0.2), (0, 0.222, -0.248), (0, 0.18, -0.288), (0, 0.15, -0.34), (0, 0.145, -0.395), (0, 0.168, -0.445)])},
           hips=0.228, paw=0.03, shanks={"hind": 16.0, "fore": 28.0})

# How the legs fold. Up to 1 the paw is down, and from there to 2 it's in the air.
WALK_LEGS = {
    "hind": {"heel": [(0, 0), (0.62, 0), (1, 40), (1.25, 50), (1.6, 14), (1.88, -14), (2, 0)],
             "shank": [(0, 16), (0.25, 10), (0.55, -10), (0.8, -24), (1, -42), (1.22, -50), (1.45, -28), (1.65, -4), (1.85, 14), (2, 16)],
             "blade": [(0, 0), (2, 0)]},
    "fore": {"heel": [(0, 0), (0.68, 0), (1, 48), (1.3, 84), (1.58, 50), (1.85, -14), (2, 0)],
             "shank": [(0, 50), (0.35, 36), (0.72, 18), (1, -14), (1.32, -60), (1.58, -16), (1.82, 44), (2, 50)],
             "blade": [(0, 14), (0.4, 6), (0.85, -13), (1.05, -12), (1.3, 2), (1.65, 14), (2, 14)]},
}
TROT_LEGS = {
    "hind": {"heel": [(0, 0), (0.42, 0), (1, 64), (1.2, 66), (1.5, 18), (1.85, -16), (2, 0)],
             "shank": [(0, 16), (0.45, 9), (0.7, -6), (1, -42), (1.15, -50), (1.35, -28), (1.6, 4), (1.8, 16), (2, 16)],
             "blade": [(0, 0), (2, 0)]},
    "fore": {"heel": [(0, 0), (0.6, 0), (1, 54), (1.3, 104), (1.55, 70), (1.85, -14), (2, 0)],
             "shank": [(0, 58), (0.35, 36), (0.7, 16), (1, -18), (1.34, -76), (1.58, -28), (1.78, 52), (2, 58)],
             "blade": [(0, 20), (0.5, 3), (1, -18), (1.12, -19), (1.4, 8), (1.65, 22), (2, 20)]},
}
RUN_LEGS = {
    "hind": {"heel": [(0, 0), (0.35, 0), (1, 76), (1.2, 78), (1.55, 24), (1.88, -18), (2, 0)],
             "shank": [(0, 24), (0.4, 12), (0.7, -18), (1, -60), (1.18, -64), (1.5, -40), (1.75, -6), (1.9, 18), (2, 24)],
             "blade": [(0, 0), (2, 0)]},
    "fore": {"heel": [(0, 0), (0.45, 0), (1, 60), (1.25, 112), (1.5, 74), (1.82, -14), (2, 0)],
             "shank": [(0, 70), (0.35, 46), (0.7, 20), (1, -16), (1.26, -74), (1.5, -18), (1.76, 62), (2, 70)],
             "blade": [(0, 16), (0.3, 6), (0.75, -12), (1, -13), (1.3, -2), (1.6, 16), (1.8, 22), (2, 16)]},
}


def walk_body(pose, t):
    """Low and smooth, with its head held still, its shoulder blades rolling and its tail carried up in a curve."""
    front = 0.5 * wave(t, 2, 2 * 0.48)  # Highest with a foreleg straight under it
    back = 0.5 * wave(t, 2, 2 * 0.31)
    side = wave(t, 1, 0.30)  # 1 when the left hind leg carries it
    ahead = wave(t, 1, 0.47)  # The same for the left foreleg
    pose.place = (0.016 * (side + ahead) / 2, -0.03 + 0.012 * (front + back), 0.004 * wave(t, 2, 0.1))
    pose.pitch = 1.4 * (front - back)
    pose.roll = -1.6 * side
    pose.twist = -3.0 * ahead + 1.0 * side
    pose.bend = 6.0 * wave(t, 1, 0.8)
    pose.yaw = -1.2 * wave(t, 1, 0.9)
    pose.arch = 2.0 + 0.8 * wave(t, 2, 0.2)
    nod = wave(t, 2, 2 * 0.36)
    pose.neck = (-26 - 1.5 * nod, -6 - 0.8 * nod)
    pose.head = -12 - 1.0 * wave(t, 2, 2 * 0.4)
    pose.neck_aside = -3.0 * wave(t, 1, 0.83)
    pose.tail = (-2, -6 + 2 * wave(t, 2, 0.3), 16)
    pose.tail_aside = tuple(8 * wave(t, 1, 0.88 + 0.11 * i) for i in range(3))


def trot_body(pose, t):
    """Springs off each pair of legs, rolling towards the pair in the air, with a steady head."""
    bounce = wave(t, 2, 2 * 0.2)  # Lowest half way through a pair's time on the ground
    side = wave(t, 1, 0.98)  # 1 as the left hind paw comes down
    pose.place = (0.012 * wave(t, 1, 0.25), -0.03 + get_rise(GAITS["trot"], t), 0.008 * wave(t, 2, 0.15))
    pose.pitch = 0.5 + 0.7 * wave(t, 2, 0.5)
    pose.roll = 3.5 * side
    pose.twist = 2.0 * wave(t, 1, 0.22)
    pose.bend = 6.0 * wave(t, 1, 0.93)
    pose.yaw = -1.2 * wave(t, 1, 0.1)
    pose.arch = 2.5 - 2.0 * bounce
    pose.neck = (-24 + 2.0 * bounce, -8 + 1.0 * bounce)
    pose.neck_aside = -3.0 * wave(t, 1, 0.95)
    pose.head = -9 + 1.0 * bounce
    pose.tail = (6 + 4 * bounce, -4 - 5 * wave(t, 2, 2 * 0.28), 10 - 6 * wave(t, 2, 2 * 0.34))
    pose.tail_aside = tuple(6 * wave(t, 1, 0.2 + 0.1 * i) for i in range(3))


def make_run_body(name, strength, arch, pitch):
    """Folds its back to bring its hind legs up under it, and unfolds it to throw them back and reach out with its forelegs,
    as a cheetah does. The arch and pitch are how far each goes either way, in degrees."""
    def body(pose, t):
        pose.place = (0.0, get_rise(GAITS[name], t, (0.17, 0.07)), 0.02 * strength * wave(t, 1, 0.35))
        pose.pitch = 0.5 + pitch * wave(t, 1, 0.1)
        pose.arch = 3.0 + arch * wave(t, 1, 0.97)
        pose.roll = 3.0 * wave(t, 1, 0.36)
        pose.twist = 2.5 * wave(t, 1, 0.45)
        pose.bend = 4.0 * wave(t, 1, 0.08)
        pose.yaw = -1.5 * wave(t, 1, 0.2)
        # The neck makes up for most of what the body does, so the head goes up and down less
        pose.neck = (-22 - 0.9 * pose.pitch + 0.6 * pose.arch + 8 * strength * wave(t, 1, 0.0), -8)
        pose.head = -6 + 3 * strength * wave(t, 1, 0.0)
        pose.tail = (-4 + 6 * strength * wave(t, 1, 0.85), 4 + 6 * strength * wave(t, 1, 0.95), 10 + 8 * strength * wave(t, 1, 0.05))
        pose.tail_aside = tuple(6 * wave(t, 1, 0.1 + 0.1 * i) for i in range(3))
    return body


# A running cat's hind paws trail behind it after they leave the ground, and its forepaws reach forward at once
RUN_CARRY = {"hind": (0.9, 0.3), "fore": (0.2, 0.6)}

# The walk and trot go by measurements of house cats; the gallops by cheetahs, for a cat's size. The slower gallop has
# its forepaws land the same way round as its hind paws, and the faster one the other way round.
GAITS = {
    "walk": Gait(CAT, 0.4, 0.68, start(0.22, 0.5), {"hind": 0.64, "fore": 0.64}, make_fronts(0.46, 0.62), {"hind": 0.12, "fore": 0.14}, WALK_LEGS, walk_body),
    "trot": Gait(CAT, 0.85, 0.4, start(0.47, 0.5), {"hind": 0.45, "fore": 0.47}, make_fronts(0.45, 0.6), {"hind": 0.22, "fore": 0.22}, TROT_LEGS, trot_body),
    "gallop": Gait(CAT, 2.7, 0.25, start(0.3, 0.1), {"hind": 0.26, "fore": 0.28}, make_fronts(0.3, 0.8, 0.3, 0.74), {"hind": 0.44, "fore": 0.22}, RUN_LEGS,
                   make_run_body("gallop", 1.0, 7.0, 6.0), carry=RUN_CARRY),
    "fast gallop": Gait(CAT, 4.7, 0.18, start(0.45, 0.1, True), {"hind": 0.2, "fore": 0.22}, make_fronts(0.3, 0.72, 0.3, 0.66), {"hind": 0.54, "fore": 0.35}, RUN_LEGS,
                        make_run_body("fast gallop", 1.2, 13.5, 5.0), carry=RUN_CARRY),
}


# What it does on the spot, or once
def make_idle():
    """Breathing, shifting its weight, and the tip of its tail curling."""
    keys = []
    for i in range(17):
        t = i / 16
        breath = math.sin(2 * math.pi * 4 * t)
        lean = math.sin(2 * math.pi * t)
        keys.append((6.4 * t, {"place": (0.016 * lean, -0.03 + 0.004 * breath - 0.004 * abs(lean), 0.008 * math.sin(2 * math.pi * t + 1)),
                               "roll": 1.2 * lean, "bend": -2.0 * lean, "arch": 2.0 + 0.6 * breath, "pitch": 0.4 * breath,
                               "neck": (-20 + 1.0 * breath + 4 * math.sin(2 * math.pi * t + 2), -4), "head": -8 + 3 * math.sin(2 * math.pi * 2 * t),
                               "neck_aside": 6 * math.sin(2 * math.pi * t + 0.6), "tail": (-36, -12, 26 + 10 * math.sin(2 * math.pi * 2 * t)),
                               "tail_aside": (4 * lean, 6 * lean, 14 * math.sin(2 * math.pi * 2 * t + 1))}))
    return Act(CAT, keys, is_loop=True, rate=8)


def reshape(act, share, reach=1.0, low=1.0, tail=0.0, tuck=1.0):
    """The dog's version of something, done in less time as a smaller animal would. Its forepaws can go further, as a cat's
    are shorter for its size, its body less far down, as its back is thicker, and its tail higher, as it's longer. Its
    forepaws can also be tucked up less, as its forelegs fold up tighter already."""
    keys = []
    for when, values in act.keys:
        changed = dict(values)
        for paw in ("fore.L", "fore.R"):
            if paw in changed:
                aside, up, ahead, heel = changed[paw]
                changed[paw] = (aside, up * tuck, ahead * reach, heel * tuck)
        if "tail" in changed:
            root, middle, tip = changed["tail"]
            changed["tail"] = (root + tail, middle, tip)
        if "place" in changed:
            across, up, ahead = changed["place"]
            changed["place"] = (across, up * low, ahead)
        keys.append((when * share, changed))
    return Act(act.body, keys, {name: when * share for name, when in act.events.items()}, act.is_loop, act.rate)


def make_sit():
    """As the dog sits, with its tail laid along the ground behind it and curled round to one side."""
    act = reshape(make_dog.make_sit(CAT), 0.85, low=0.82)
    down, up = act.events["held"], act.events["let go"]
    keys = []
    for when, values in act.keys:
        changed = dict(values)
        if "tail" in changed and down * 0.4 < when <= up:
            changed["tail"] = (102, -50, -40)
            changed["tail_aside"] = (4, 18, 26)
        keys.append((when, changed))
    return Act(CAT, keys, act.events, act.is_loop, act.rate)


# Leaps and stops go as fast as its size says, while settling down and stretching stay unhurried, as a cat's do
SIZE = math.sqrt(CAT.hips / make_dog.DOG.hips)
ACTS = {"idle": make_idle(), "sniff": reshape(make_dog.make_sniff(CAT), 0.8), "shake": reshape(make_dog.make_shake(CAT), SIZE),
        "stretch": reshape(make_dog.make_stretch(CAT), 0.9, reach=1.35), "sit": make_sit(),
        "jump": reshape(make_dog.make_jump(CAT), SIZE, tail=24.0), "running jump": reshape(make_dog.make_running_jump(CAT), SIZE, tail=28.0, tuck=0.7),
        "skid": reshape(make_dog.make_skid(CAT), SIZE, tail=20.0), "bite": reshape(make_dog.make_bite(CAT), SIZE, tail=24.0)}


def main():
    write_file(MOVES, CAT, GAITS, ACTS)


if __name__ == "__main__":
    main()
