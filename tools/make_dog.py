#!/usr/bin/env python3
"""Makes how the dog moves: its walk, trot and gallops, and what it does on the spot, as whole-body poses.

    python tools/make_dog.py      Writes examples/creatures/assets/dog.moves.json

Each movement here is a few key
poses for the body, and where the paws go. The joints in between are worked out from how a dog folds its legs.
"""
import json
import math
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MOVES = ROOT / "examples" / "creatures" / "assets" / "dog.moves.json"
FRAMES = 24  # In each step

# The same dog as in libs/creatures, as (aside, up, ahead) in metres
SPINE = [(0, 0.545, -0.34), (0, 0.56, -0.2), (0, 0.54, 0.0), (0, 0.525, 0.18), (0, 0.535, 0.305)]
LIMBS = {
    "hind": (0, [(0.063, 0.53, -0.3), (0.082, 0.332, -0.225), (0.08, 0.14, -0.366), (0.078, 0.035, -0.345)]),
    "fore": (3, [(0.057, 0.53, 0.265), (0.086, 0.45, 0.325), (0.092, 0.319, 0.172), (0.08, 0.09, 0.228), (0.078, 0.035, 0.242)]),
    "neck": (4, [(0, 0.57, 0.31), (0, 0.645, 0.382), (0, 0.708, 0.434), (0, 0.713, 0.514)]),
    "tail": (0, [(0, 0.585, -0.39), (0, 0.63, -0.5), (0, 0.65, -0.61), (0, 0.71, -0.71)]),
}
HIPS = 0.53
PAW = 0.075
MIDDLE = 2  # The spine point that everything else is counted from
LEGS = (("hind", 1), ("hind", -1), ("fore", 1), ("fore", -1))


def add(a, b):
    return tuple(x + y for x, y in zip(a, b))


def sub(a, b):
    return tuple(x - y for x, y in zip(a, b))


def scale(a, by):
    return tuple(x * by for x in a)


def length(a):
    return math.sqrt(sum(x * x for x in a))


def about(axis, degrees):
    s = math.sin(math.radians(degrees) / 2)
    return (axis[0] * s, axis[1] * s, axis[2] * s, math.cos(math.radians(degrees) / 2))


def times(a, b):
    """First b and then a."""
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx,
            aw * bz + ax * by - ay * bx + az * bw, aw * bw - ax * bx - ay * by - az * bz)


def undo(q):
    return (-q[0], -q[1], -q[2], q[3])


def rotate(v, q):
    return times(times(q, (*v, 0.0)), undo(q))[:3]


def to_bend(q):
    """An axis times an angle in degrees."""
    q = q if q[3] >= 0 else tuple(-x for x in q)
    size = length(q[:3])
    return scale(q[:3], math.degrees(2 * math.atan2(size, q[3])) / size) if size > 1e-9 else (0.0, 0.0, 0.0)


def pitch(degrees):
    """Nose up."""
    return about((1, 0, 0), -degrees)


def yaw(degrees):
    """To its left."""
    return about((0, 1, 0), degrees)


def roll(degrees):
    """Its left side up."""
    return about((0, 0, 1), degrees)


def smooth(keys, t, is_loop):
    """Through every key without overshooting. The keys are [(when, value), ...], and whens go from 0 to 1 in a loop."""
    if is_loop:
        keys = [(keys[-1][0] - 1, keys[-1][1])] + keys + [(keys[0][0] + 1, keys[0][1]), (keys[1 % len(keys)][0] + 1, keys[1 % len(keys)][1])]
        t %= 1.0
        if t < keys[1][0]:
            keys = [(keys[-4][0] - 1, keys[-4][1])] + keys if len(keys) > 4 else keys
    if t <= keys[0][0]:
        return keys[0][1]
    if t >= keys[-1][0]:
        return keys[-1][1]
    i = max(k for k in range(len(keys) - 1) if keys[k][0] <= t)

    def slope(k):
        if k in (0, len(keys) - 1):
            return 0.0
        before = (keys[k][1] - keys[k - 1][1]) / max(keys[k][0] - keys[k - 1][0], 1e-6)
        after = (keys[k + 1][1] - keys[k][1]) / max(keys[k + 1][0] - keys[k][0], 1e-6)
        if before * after <= 0:
            return 0.0
        return 2 * before * after / (before + after)

    (t0, a), (t1, b) = keys[i], keys[i + 1]
    far = t1 - t0
    s = (t - t0) / far
    return ((2 * s ** 3 - 3 * s ** 2 + 1) * a + (s ** 3 - 2 * s ** 2 + s) * far * slope(i)
            + (3 * s ** 2 - 2 * s ** 3) * b + (s ** 3 - s ** 2) * far * slope(i + 1))


def wave(t, times_round, late):
    return math.cos(2 * math.pi * (times_round * t - late))


class Pose:
    """Everything the body does at one moment. Angles are in degrees, and lengths in hip heights."""

    def __init__(self):
        self.place = (0.0, 0.0, 0.0)  # Of the middle of the back, from where it stands
        self.pitch = self.yaw = self.roll = 0.0
        self.arch = 0.0  # The back rounding up
        self.bend = 0.0  # The back curving, with both ends going to its left
        self.twist = 0.0  # Shoulders rolling one way and hips the other
        self.neck = (0.0, 0.0)  # Each length nose up, from rest
        self.neck_aside = 0.0
        self.head = 0.0  # Nose up, from level
        self.head_aside = 0.0
        self.head_tilt = 0.0
        self.jaw = 0.0  # How far it's open
        self.tail = (0.0, 0.0, 0.0)  # Each length up, from the one before
        self.tail_aside = (0.0, 0.0, 0.0)
        self.paws = {}  # (leg, side): (aside, up, ahead) from where it stands, how far it's tipped onto its toes
        self.blades = {}  # How far each shoulder blade has swung forward
        self.shanks = {}  # Which way the length above the paw points: 0 is straight down, more is paw forward


def place_spine(pose):
    """A frame for each spine point, and how each length between them is turned."""
    whole = times(times(yaw(pose.yaw), pitch(pose.pitch)), roll(pose.roll))
    turns = []
    for i in range(len(SPINE) - 1):
        along = (i + 0.5) / (len(SPINE) - 1) * 2 - 1
        own = times(times(yaw(pose.bend * along), pitch(-pose.arch * along)), roll(pose.twist * along))
        turns.append(times(whole, own))
    places = [None] * len(SPINE)
    places[MIDDLE] = add(SPINE[MIDDLE], scale(pose.place, HIPS))
    for i in range(MIDDLE, len(SPINE) - 1):
        places[i + 1] = add(places[i], rotate(sub(SPINE[i + 1], SPINE[i]), turns[i]))
    for i in range(MIDDLE, 0, -1):
        places[i - 1] = sub(places[i], rotate(sub(SPINE[i], SPINE[i - 1]), turns[i - 1]))
    return places, turns


def hang(point, joint, places, turns):
    return add(places[point], rotate(sub(joint, SPINE[point]), turns[min(point, len(turns) - 1)]))


def two_bones(hip, end, upper, lower, forward):
    """Where the joint between goes, bending forward or back."""
    way = sub(end, hip)
    far = min(length(way), (upper + lower) * 0.9995)
    along = scale(way, 1 / max(length(way), 1e-9))
    reach = (upper ** 2 - lower ** 2 + far ** 2) / (2 * far)
    out = math.sqrt(max(upper ** 2 - reach ** 2, 0.0))
    ahead = (0, 0, forward)
    ahead = sub(ahead, scale(along, sum(x * y for x, y in zip(ahead, along))))
    ahead = scale(ahead, 1 / max(length(ahead), 1e-9))
    return add(hip, add(scale(along, reach), scale(ahead, out)))


def from_to(a, b):
    a, b = scale(a, 1 / length(a)), scale(b, 1 / length(b))
    cross = (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])
    q = (*cross, 1 + sum(x * y for x, y in zip(a, b)))
    size = math.sqrt(sum(x * x for x in q))
    return tuple(x / size for x in q)


def hanging(degrees):
    return (0.0, -math.cos(math.radians(degrees)), math.sin(math.radians(degrees)))


def place_leg(name, side, pose, places, turns):
    point, joints = LIMBS[name]
    joints = [(x * side, y, z) for x, y, z in joints]
    body = turns[min(point, len(turns) - 1)]
    (aside, up, ahead), heel = pose.paws[(name, side)]
    # Tipped up over its toes, or with them held up
    pivot = PAW * 0.65 if heel > 0 else PAW * -0.2
    tipped = rotate((0, joints[-1][1], -pivot), about((1, 0, 0), heel))
    ankle = (joints[-1][0] + aside * HIPS * side, up * HIPS + tipped[1], joints[-1][2] + ahead * HIPS + pivot + tipped[2])
    sizes = [length(sub(b, a)) for a, b in zip(joints, joints[1:])]
    hip = hang(point, joints[0], places, turns)
    made = [hip]
    if name == "fore":
        blade = rotate(rotate(sub(joints[1], joints[0]), about((1, 0, 0), -pose.blades[(name, side)])), body)
        made.append(add(hip, blade))
    shank = pose.shanks[(name, side)]
    above = sub(ankle, scale(hanging(shank), sizes[-1]))
    upper, lower = sizes[-3], sizes[-2]
    # A leg that can't stretch that far straightens its last length towards the hip
    for _ in range(40):
        if length(sub(above, made[-1])) <= (upper + lower) * 0.985:
            break
        aim = sub(ankle, made[-1])
        straight = math.degrees(math.atan2(aim[2], -aim[1]))
        shank += (straight - shank) * 0.15
        above = sub(ankle, scale(hanging(shank), sizes[-1]))
    made.append(two_bones(made[-1], above, upper, lower, 1 if name == "hind" else -1))
    made += [above, ankle]
    result = [from_to(rotate(sub(b, a), body), sub(q, p)) for a, b, p, q in zip(joints, joints[1:], made, made[1:])]
    result = [times(turn, body) for turn in result]
    return made, result + [times(yaw(pose.yaw), about((1, 0, 0), heel))]


def place_neck(pose, places, turns):
    point, joints = LIMBS["neck"]
    body = turns[-1]
    made, result = [hang(point, joints[0], places, turns)], []
    for i in range(3):
        if i < 2:
            turn = times(body, times(yaw(pose.neck_aside * (i + 1) / 2), pitch(sum(pose.neck[:i + 1]))))
        else:
            turn = times(yaw(pose.yaw + pose.bend + pose.neck_aside + pose.head_aside), times(pitch(pose.head), roll(pose.head_tilt)))
        result.append(turn)
        made.append(add(made[-1], rotate(sub(joints[i + 1], joints[i]), turn)))
    return made, result + [times(result[-1], pitch(-pose.jaw))]


def place_tail(pose, places, turns):
    point, joints = LIMBS["tail"]
    made, result = [hang(point, joints[0], places, turns)], []
    turn = turns[0]
    for i in range(3):
        turn = times(turn, times(yaw(-pose.tail_aside[i]), pitch(-pose.tail[i])))
        result.append(turn)
        made.append(add(made[-1], rotate(sub(joints[i + 1], joints[i]), turn)))
    return made, result


def solve(pose):
    """Every joint's place, and every bone's turn since rest, both in the model."""
    places, turns = place_spine(pose)
    joints, bones = {"spine": places}, {f"spine{i + 1}": turn for i, turn in enumerate(turns)}
    for name, side in LEGS:
        made, result = place_leg(name, side, pose, places, turns)
        joints[(name, side)] = made
        bones.update({f"{name}{i + 1}.{'L' if side > 0 else 'R'}": turn for i, turn in enumerate(result)})
    for name, place in (("neck", place_neck), ("tail", place_tail)):
        joints[name], result = place(pose, places, turns)
        bones.update({f"{name}{i + 1}": turn for i, turn in enumerate(result)})
    return joints, bones


class Gait:
    """Each paw comes down at its own time, stays down for a share of the step, and swings through. How far it goes is in
    hip heights, and so is how far the dog travels in a whole step."""

    def __init__(self, speed, seconds, starts, ground, fronts, lift, legs, body):
        self.speed, self.seconds, self.starts = speed, seconds, starts
        self.ground, self.lift = ground, lift  # For the hind legs and the forelegs
        self.fronts, self.legs, self.body = fronts, legs, body  # A front is how much of a paw's way lies ahead of where it stands

    def get_travel(self):
        return self.speed * self.seconds * math.sqrt(9.81 * HIPS) / HIPS

    def get_part(self, leg, t):
        """Whether it's down, and how far through that it is."""
        now, ground = (t - self.starts[leg]) % 1.0, self.ground[leg[0]]
        return (True, now / ground) if now < ground else (False, (now - ground) / (1 - ground))

    def place_paw(self, leg, t):
        is_down, part = self.get_part(leg, t)
        name = leg[0]
        shape, ground = self.legs[name], self.ground[name]
        far = self.get_travel() * ground  # While it's down
        front, back = far * self.fronts[leg], far * (self.fronts[leg] - 1)
        heel, shank, blade = (smooth(shape[what], part if is_down else 1 + part, False) for what in ("heel", "shank", "blade"))
        if is_down:
            return (0.0, 0.0, front + (back - front) * part), heel, shank, blade
        # Leaves and comes back down going the way the ground does, so it neither scuffs nor stamps
        pace = -far * (1 - ground) / ground
        s = part
        ahead = ((2 * s ** 3 - 3 * s ** 2 + 1) * back + (s ** 3 - 2 * s ** 2 + s) * pace * (0.5 if name == "hind" else 0.9)
                 + (3 * s ** 2 - 2 * s ** 3) * front + (s ** 3 - s ** 2) * pace * (0.3 if name == "hind" else 0.6))
        up = self.lift[name] * smooth(LIFTS[name], s, False)
        aside = -0.02 * math.sin(math.pi * s) if name == "hind" else -0.035 * math.sin(math.pi * s)
        return (aside, up, ahead), heel, shank, blade

    def pose(self, t):
        pose = Pose()
        for leg in LEGS:
            place, heel, shank, blade = self.place_paw(leg, t)
            pose.paws[leg] = (place, heel)
            pose.shanks[leg] = shank
            pose.blades[leg] = blade
        self.body(pose, t)
        return pose


# A hind paw is highest early on, as it's pulled up and under. A forepaw folds first, and is highest as it reaches out.
LIFTS = {"hind": [(0, 0.0), (0.16, 0.5), (0.42, 1.0), (0.72, 0.55), (1, 0.0)], "fore": [(0, 0.0), (0.3, 0.6), (0.6, 1.0), (0.85, 0.64), (1, 0.0)]}

# How the legs fold. Up to 1 the paw is down, and from there to 2 it's in the air.
WALK_LEGS = {
    "hind": {"heel": [(0, 0), (0.62, 0), (1, 40), (1.25, 50), (1.6, 14), (1.88, -14), (2, 0)],
             "shank": [(0, 12), (0.25, 6), (0.55, -14), (0.8, -28), (1, -46), (1.22, -54), (1.45, -32), (1.65, -8), (1.85, 10), (2, 12)],
             "blade": [(0, 0), (2, 0)]},
    "fore": {"heel": [(0, 0), (0.68, 0), (1, 48), (1.3, 84), (1.58, 50), (1.85, -14), (2, 0)],
             "shank": [(0, 45), (0.35, 30), (0.72, 8), (1, -22), (1.32, -66), (1.58, -22), (1.82, 40), (2, 45)],
             "blade": [(0, 14), (0.4, 6), (0.85, -13), (1.05, -12), (1.3, 2), (1.65, 14), (2, 14)]},
}
TROT_LEGS = {
    "hind": {"heel": [(0, 0), (0.42, 0), (1, 64), (1.2, 66), (1.5, 18), (1.85, -16), (2, 0)],
             "shank": [(0, 12), (0.45, 5), (0.7, -10), (1, -46), (1.15, -54), (1.35, -32), (1.6, 0), (1.8, 12), (2, 12)],
             "blade": [(0, 0), (2, 0)]},
    "fore": {"heel": [(0, 0), (0.6, 0), (1, 54), (1.3, 104), (1.55, 70), (1.85, -14), (2, 0)],
             "shank": [(0, 53), (0.35, 29), (0.7, 8), (1, -25), (1.34, -81), (1.58, -33), (1.78, 47), (2, 53)],
             "blade": [(0, 20), (0.5, 3), (1, -18), (1.12, -19), (1.4, 8), (1.65, 22), (2, 20)]},
}
RUN_LEGS = {
    "hind": {"heel": [(0, 0), (0.35, 0), (1, 76), (1.2, 78), (1.55, 24), (1.88, -18), (2, 0)],
             "shank": [(0, 20), (0.4, 8), (0.7, -22), (1, -64), (1.18, -68), (1.5, -44), (1.75, -10), (1.9, 14), (2, 20)],
             "blade": [(0, 0), (2, 0)]},
    "fore": {"heel": [(0, 0), (0.45, 0), (1, 60), (1.25, 112), (1.5, 74), (1.82, -14), (2, 0)],
             "shank": [(0, 67), (0.35, 41), (0.7, 13), (1, -23), (1.26, -81), (1.5, -25), (1.76, 59), (2, 67)],
             "blade": [(0, 16), (0.3, 6), (0.75, -12), (1, -13), (1.3, -2), (1.6, 16), (1.8, 22), (2, 16)]},
}


def walk_body(pose, t):
    """Shoulders and hips rise over each leg in turn, so the back rocks, and it curves towards the hind leg going forward."""
    front = 0.5 * wave(t, 2, 2 * 0.48)  # Highest with a foreleg straight under it
    back = 0.5 * wave(t, 2, 2 * 0.31)
    side = wave(t, 1, 0.30)  # 1 when the left hind leg carries it
    ahead = wave(t, 1, 0.47)  # The same for the left foreleg
    pose.place = (0.024 * (side + ahead) / 2, -0.02 + 0.02 * (front + back), 0.006 * wave(t, 2, 0.1))
    pose.pitch = 2.4 * (front - back)
    pose.roll = -2.4 * side
    pose.twist = -3.4 * ahead + 1.2 * side
    pose.bend = 8.0 * wave(t, 1, 0.8)
    pose.yaw = -1.6 * wave(t, 1, 0.9)
    pose.arch = 1.5 + 1.0 * wave(t, 2, 0.2)
    nod = wave(t, 2, 2 * 0.36)  # Down as each forepaw takes the weight
    pose.neck = (-32 - 3.4 * nod, -9 - 1.5 * nod)
    pose.head = -9 - 2.5 * wave(t, 2, 2 * 0.4)
    pose.neck_aside = -4.0 * wave(t, 1, 0.83)
    pose.tail = (-28, 5 + 2 * wave(t, 2, 0.3), 12)
    pose.tail_aside = tuple(11 * wave(t, 1, 0.88 + 0.11 * i) for i in range(3))


def get_rise(gait, t):
    """How high the body is, in hip heights. Each paw pushes while it's down, the hind ones hardest, and in between the dog falls."""
    rise = 0.0
    for leg in LEGS:
        part, share = (t - gait.starts[leg]) % 1.0, gait.ground[leg[0]]
        first = (share - 1) / 2
        middle = share ** 2 * (0.25 - 1 / math.pi ** 2) + (1 - share ** 2) / 2 - share * (1 - share) / 2 - 1 / 6 + first / 2
        pushed = part / 2 - share * math.sin(math.pi * part / share) / (2 * math.pi) if part < share else part - share / 2
        rise += (0.36 if leg[0] == "hind" else 0.14) * (pushed - part ** 2 / 2 + first * part - middle)
    return rise * 9.81 * gait.seconds ** 2 / HIPS


def trot_body(pose, t):
    """Sinks onto each pair of legs and springs off again, rolling towards the pair in the air, with a steady head."""
    bounce = wave(t, 2, 2 * 0.2)  # Lowest half way through a pair's time on the ground
    side = wave(t, 1, 0.98)  # 1 as the left hind paw comes down
    pose.place = (0.018 * wave(t, 1, 0.25), -0.03 + get_rise(GAITS["trot"], t), 0.01 * wave(t, 2, 0.15))
    pose.pitch = 0.5 + 0.9 * wave(t, 2, 0.5)
    pose.roll = 5.0 * side
    pose.twist = 2.0 * wave(t, 1, 0.22)
    pose.bend = 8.0 * wave(t, 1, 0.93)
    pose.yaw = -1.5 * wave(t, 1, 0.1)
    pose.arch = 2.0 - 2.4 * bounce
    pose.neck = (-30 + 2.6 * bounce, -11 + 1.4 * bounce)
    pose.neck_aside = -4.0 * wave(t, 1, 0.95)
    pose.head = -6 + 1.5 * bounce
    pose.tail = (-18 + 5 * bounce, 4 - 6 * wave(t, 2, 2 * 0.28), 8 - 7 * wave(t, 2, 2 * 0.34))
    pose.tail_aside = tuple(8 * wave(t, 1, 0.2 + 0.1 * i) for i in range(3))


def make_run_body(name, strength, reach, rump):
    """Stretches out over the hind legs as they push, and comes down onto the forelegs, rounding its back to bring the hind
    legs under again."""
    def body(pose, t):
        # The two halves of its back rock at different times: nose up, in degrees
        back, front = rump * wave(t, 1, 0.97), 15.5 * wave(t, 1, 0.23)
        pose.place = (0.0, 0.01 + get_rise(GAITS[name], t), 0.025 * strength * wave(t, 1, 0.35))
        pose.pitch = 1.0 + (back + front) / 2
        pose.arch = 3.0 + back - front
        pose.roll = 4.0 * wave(t, 1, 0.36)
        pose.twist = 3.0 * wave(t, 1, 0.45)
        pose.bend = 5.0 * wave(t, 1, 0.08)
        pose.yaw = -2.0 * wave(t, 1, 0.2)
        # The neck makes up for most of what the body does, so the head goes up and down less
        pose.neck = (-reach + 13 * strength * wave(t, 1, 0.0) - 0.9 * pose.pitch + 0.7 * pose.arch, -9)
        pose.head = -6 + 4 * strength * wave(t, 1, 0.0)
        pose.jaw = 8 + 3 * wave(t, 1, 0.1)
        pose.tail = (-20 + 13 * strength * wave(t, 1, 0.85), 6 + 10 * strength * wave(t, 1, 0.95), 8 + 11 * strength * wave(t, 1, 0.05))
        pose.tail_aside = tuple(9 * wave(t, 1, 0.1 + 0.1 * i) for i in range(3))
    return body


def start(along, across, is_crossed=False):
    """When each paw comes down, as the creatures count it."""
    return {("hind", 1): 0.0, ("hind", -1): across, ("fore", 1): along + (across if is_crossed else 0.0),
            ("fore", -1): (along + (0.0 if is_crossed else across)) % 1.0}


def make_fronts(hind, fore, other_hind=None, other_fore=None):
    return {("hind", 1): hind, ("hind", -1): other_hind or hind, ("fore", 1): fore, ("fore", -1): other_fore or fore}


# How long steps take and when paws land go by measurements of real dogs
GAITS = {
    "walk": Gait(0.38, 0.82, start(0.15, 0.5), {"hind": 0.61, "fore": 0.61}, make_fronts(0.46, 0.65), {"hind": 0.13, "fore": 0.15}, WALK_LEGS, walk_body),
    "trot": Gait(0.95, 0.56, start(0.46, 0.5), {"hind": 0.41, "fore": 0.44}, make_fronts(0.45, 0.6), {"hind": 0.18, "fore": 0.23}, TROT_LEGS, trot_body),
    "gallop": Gait(1.6, 0.49, start(0.31, 0.17, True), {"hind": 0.3, "fore": 0.33}, make_fronts(0.43, 0.66, 0.51, 0.59), {"hind": 0.44, "fore": 0.44}, RUN_LEGS,
                   make_run_body("gallop", 1.0, 29, 6.0)),
    "fast gallop": Gait(2.6, 0.42, start(0.42, 0.13, True), {"hind": 0.22, "fore": 0.22}, make_fronts(0.47, 0.64, 0.53, 0.58), {"hind": 0.54, "fore": 0.5}, RUN_LEGS,
                        make_run_body("fast gallop", 1.2, 34, 9.5)),
}


# What it does on the spot, or once
class Act:
    """Key poses through time. Each is (seconds, {what: value}), and whatever a key leaves out stays as it was. Paws are
    given by leg, such as "fore.L", and the rest by what a Pose calls them."""

    USUAL_SHANK = {"hind": 12.5, "fore": 10.0}

    def __init__(self, keys, events=None, is_loop=False, rate=30):
        self.keys, self.events, self.is_loop, self.rate = keys, events or {}, is_loop, rate  # Frames a second
        self.seconds = keys[-1][0]

    def get(self, name, usual, t):
        keys = []
        for when, values in self.keys:
            if name in values:
                keys.append((when, values[name]))
        if not keys:
            return usual
        if keys[0][0] > 0:
            keys.insert(0, (0.0, keys[0][1] if self.is_loop else usual))
        if isinstance(keys[0][1], tuple):
            return tuple(smooth([(when, value[i]) for when, value in keys], t, False) for i in range(len(keys[0][1])))
        return smooth(keys, t, False)

    def pose(self, t):
        pose, rest = Pose(), Pose()
        for name, usual in vars(rest).items():
            if name not in ("paws", "blades", "shanks"):
                setattr(pose, name, self.get(name, usual, t))
        for leg in LEGS:
            key = f"{leg[0]}.{'L' if leg[1] > 0 else 'R'}"
            x, y, z, heel = self.get(key, (0.0, 0.0, 0.0, 0.0), t)
            pose.paws[leg] = ((x, y, z), heel)
            pose.shanks[leg] = self.get(key + ".shank", self.USUAL_SHANK[leg[0]], t)
            pose.blades[leg] = self.get(key + ".blade", 0.0, t)
        return pose


STAND = {"place": (0, 0, 0), "pitch": 0.0, "roll": 0.0, "bend": 0.0, "arch": 0.0, "neck": (0, 0), "head": 0.0, "neck_aside": 0.0, "head_aside": 0.0,
         "head_tilt": 0.0, "tail": (0, 0, 0), "tail_aside": (0, 0, 0)}


def make_idle():
    """Breathing, and leaning from one leg to another."""
    keys = []
    for i in range(17):
        t = i / 16
        breath = math.sin(2 * math.pi * 4 * t)
        lean = math.sin(2 * math.pi * t)
        keys.append((6.4 * t, {"place": (0.022 * lean, -0.006 + 0.004 * breath - 0.006 * abs(lean), 0.012 * math.sin(2 * math.pi * t + 1)),
                               "roll": 1.6 * lean, "bend": -2.5 * lean, "arch": 0.8 * breath, "pitch": 0.5 * breath,
                               "neck": (-5 + 1.2 * breath + 3 * math.sin(2 * math.pi * t + 2), -2), "head": -4 + 2 * math.sin(2 * math.pi * 2 * t),
                               "neck_aside": 4 * math.sin(2 * math.pi * t + 0.6), "tail": (-18, -4, 4), "tail_aside": (5 * lean, 4 * lean, 3 * lean)}))
    return Act(keys, is_loop=True, rate=8)


def make_sniff():
    low = {"place": (0, -0.1, 0.05), "pitch": -8.0, "arch": 8.0, "neck": (-84, -12), "head": -40.0, "tail": (2, 6, 4)}
    keys = [(0.0, {}), (0.7, low)]
    for i in range(7):
        t = 0.95 + i * 0.3
        keys.append((t, {"neck": (-86 + 2 * (i % 2), -12 + 5 * (i % 2)), "head": -42.0 + 7 * (i % 2), "neck_aside": (-11, 4, 13, 8, -4, -13, 0)[i] * 1.0,
                         "tail_aside": (10 * (-1) ** i, 8 * (-1) ** i, 6 * (-1) ** i)}))
    return Act(keys + [(3.1, {**low, "neck_aside": 0.0}), (3.9, STAND)], rate=15)


def make_shake():
    """Starts at the head and runs along to the tail."""
    keys = [(0.0, {}), (0.3, {"place": (0, -0.04, 0), "neck": (-22, -8), "head": -10.0})]
    for i in range(15):
        t = i / 14
        size = math.sin(math.pi * min(t * 1.25, 1.0)) ** 0.7
        late = math.sin(math.pi * min(max(t * 1.25 - 0.25, 0.0), 1.0)) ** 0.7
        way = (-1) ** i
        keys.append((0.4 + 1.15 * t, {"head_tilt": 26.0 * size * way, "neck_aside": 6.0 * size * way, "twist": 9.0 * late * way, "roll": 4.0 * late * way,
                                      "tail_aside": (16 * late * way, 16 * late * way, 14 * late * way)}))
    return Act(keys + [(2.0, {**STAND, "twist": 0.0})])


def make_stretch():
    """Walks its forepaws out until its forelegs are straight, with its chest nearly on the ground and its rump in the air."""
    out = {"fore.L": (0.03, 0, 0.8, 0), "fore.R": (0.03, 0, 0.8, 0), "fore.L.shank": 72.0, "fore.R.shank": 72.0, "fore.L.blade": 38.0, "fore.R.blade": 38.0}
    home = {"fore.L": (0, 0, 0, 0), "fore.R": (0, 0, 0, 0), "fore.L.shank": 10.0, "fore.R.shank": 10.0, "fore.L.blade": 0.0, "fore.R.blade": 0.0}
    low = {"place": (0, -0.34, -0.22), "pitch": -31.0, "arch": -16.0, "neck": (26, 10), "head": 8.0, "tail": (-30, -12, -8), **out}
    keys = [(0.0, home), (0.22, {"fore.L": (0.02, 0.08, 0.2, 12), "fore.L.shank": 14.0, "place": (-0.02, -0.04, -0.05), "pitch": -4.0}),
            (0.42, {"fore.L": (0.02, 0, 0.42, 0), "fore.L.shank": 44.0, "fore.L.blade": 18.0, "fore.R": (0, 0, 0, 0), "fore.R.shank": 4.0}),
            (0.66, {"fore.R": (0.03, 0.08, 0.42, 10), "fore.R.shank": 38.0, "place": (0.01, -0.14, -0.14), "pitch": -14.0, "arch": -5.0}),
            (0.9, {"fore.R": out["fore.R"], "fore.R.shank": 66.0, "fore.R.blade": 34.0, "fore.L": (0.02, 0, 0.42, 0)}),
            (1.1, {"fore.L": (0.03, 0.06, 0.62, 8), "fore.L.shank": 58.0, "place": (0, -0.26, -0.2), "pitch": -24.0}),
            (1.3, {"fore.L": out["fore.L"]}), (1.6, low), (2.0, {"tail_aside": (14, 12, 8), "arch": -19.0, "place": (0, -0.35, -0.24)}), (2.4, {"tail_aside": (-14, -12, -8)}),
            (2.75, {**low, "tail_aside": (6, 6, 4)}), (2.95, {"fore.L": (0.03, 0.06, 0.58, 14), "fore.L.shank": 50.0, "place": (0, -0.25, -0.16), "pitch": -22.0}),
            (3.15, {"fore.L": (0.02, 0, 0.36, 0), "fore.L.shank": 34.0, "fore.L.blade": 16.0, "fore.R": out["fore.R"]}),
            (3.4, {"fore.R": (0.02, 0.08, 0.36, 18), "fore.R.shank": 14.0, "place": (0.01, -0.1, -0.05), "pitch": -9.0, "arch": -4.0}),
            (3.62, {"fore.R": (0, 0, 0, 0), "fore.R.shank": 10.0, "fore.R.blade": 0.0, "fore.L": (0.02, 0, 0.36, 0)}),
            (3.85, {"fore.L": (0.01, 0.07, 0.16, 18), "fore.L.shank": -8.0, "place": (-0.01, -0.02, 0)}), (4.1, {**STAND, **home})]
    return Act(keys, rate=15)


def make_sit():
    """Rocks back, folds its hind legs and lowers its bottom to the ground, walking its forepaws back as it goes. It's down at
    1.35 seconds and up again from 3.85. In between can go on for as long as it likes."""
    hind = {"hind.L": (0.09, 0, 0.38, 0), "hind.R": (0.09, 0, 0.38, 0), "hind.L.shank": 84.0, "hind.R.shank": 84.0}
    fore = {"fore.L": (0, 0, -0.17, 0), "fore.R": (0, 0, -0.12, 0), "fore.L.shank": 4.0, "fore.R.shank": 4.0, "fore.L.blade": -14.0, "fore.R.blade": -14.0}
    home = {"hind.L": (0, 0, 0, 0), "hind.R": (0, 0, 0, 0), "hind.L.shank": 12.5, "hind.R.shank": 12.5, "fore.L": (0, 0, 0, 0), "fore.R": (0, 0, 0, 0),
            "fore.L.shank": 10.0, "fore.R.shank": 10.0, "fore.L.blade": 0.0, "fore.R.blade": 0.0}
    down = {"place": (0, -0.315, -0.2), "pitch": 47.0, "arch": 13.0, "neck": (-28, -12), "head": 0.0, "tail": (17, 20, -27), **hind, **fore}
    keys = [(0.0, home), (0.2, {"place": (0, -0.02, -0.06), "pitch": 2.0, "neck": (-8, -4), "hind.L": (0.03, 0.07, 0.2, 6), "hind.R": (0, 0, 0, 0), "hind.L.shank": 22.0}),
            (0.36, {"hind.L": (0.09, 0, 0.38, 0), "hind.R": (0, 0, 0, 0)}), (0.5, {"hind.R": (0.04, 0.07, 0.2, 6), "hind.L.shank": 46.0, "hind.R.shank": 30.0, "tail": (16, -8, -6)}),
            (0.62, {"place": (0, -0.12, -0.15), "pitch": 14.0, "arch": 10.0, "hind.R": (0.09, 0, 0.38, 0), "fore.L": (0, 0, 0, 0), "fore.R": (0, 0, 0, 0)}),
            (0.8, {"fore.L": (0, 0.05, -0.09, 18), "fore.L.shank": -8.0}), (0.94, {"fore.L": fore["fore.L"], "fore.R": (0, 0, 0, 0), "fore.L.shank": 4.0}),
            (1.08, {"fore.R": (0, 0.05, -0.06, 18), "fore.R.shank": -8.0}), (1.2, {**down, "place": (0, -0.322, -0.195)}), (1.35, down)]
    for i in range(1, 6):
        breath = i % 2
        keys.append((1.35 + 0.5 * i, {"place": (0, -0.315 + 0.005 * breath, -0.2), "arch": 13.0 + breath, "neck": (-28 + 2 * breath, -12)}))
    keys[-1] = (3.85, down)
    # Forepaws out again first, and then it pushes itself up off its hind legs
    up = [(4.05, {"place": (0, -0.29, -0.13), "pitch": 40.0, "neck": (-46, -12), "fore.L": (0, 0.05, -0.06, 18), "fore.R": fore["fore.R"]}),
          (4.2, {"fore.L": (0, 0, 0.04, 0), "fore.R": (0, 0.05, -0.04, 18), "place": (0, -0.22, -0.03), "pitch": 25.0, "hind.L.shank": 62.0, "hind.R.shank": 62.0}),
          (4.35, {"fore.R": (0, 0, 0, 0), "hind.L": hind["hind.L"], "hind.R": hind["hind.R"]}), (4.5, {"place": (0, -0.05, 0.03), "pitch": 6.0, "neck": (-14, -6), "hind.L": (0.04, 0.05, 0.1, 18), "hind.L.shank": 14.0}),
          (4.62, {"hind.L": (0, 0, 0, 0), "hind.R": hind["hind.R"], "fore.L": (0, 0, 0.04, 0)}), (4.75, {"hind.R": (0.04, 0.05, 0.1, 18), "hind.R.shank": 14.0, "fore.L": (0, 0.04, 0.02, 14)}),
          (4.95, {**STAND, **home})]
    return Act(keys + up, {"held": 1.35, "let go": 3.85}, rate=15)


def make_skid():
    """Stops short: throws its weight back and slides on all four paws, with its hind legs under it and its forelegs out ahead.
    Braced by 0.24 seconds, for as long as it slides, and then it rocks forward over its paws and stands up."""
    braced = {"place": (0, -0.2, -0.28), "pitch": 19.0, "arch": 14.0, "neck": (-14, -8), "head": -2.0, "jaw": 6.0, "tail": (4, 6, 4),
              "hind.L": (0.05, 0, 0.42, 0), "hind.R": (0.05, 0, 0.34, 0), "hind.L.shank": 62.0, "hind.R.shank": 58.0,
              "fore.L": (0.04, 0, 0.3, -4), "fore.R": (0.04, 0, 0.38, -4), "fore.L.shank": 34.0, "fore.R.shank": 38.0, "fore.L.blade": 12.0, "fore.R.blade": 15.0}
    home = {"hind.L": (0, 0, 0, 0), "hind.R": (0, 0, 0, 0), "hind.L.shank": 12.5, "hind.R.shank": 12.5, "fore.L": (0, 0, 0, 0), "fore.R": (0, 0, 0, 0),
            "fore.L.shank": 10.0, "fore.R.shank": 10.0, "fore.L.blade": 0.0, "fore.R.blade": 0.0}
    keys = [(0.0, {**home, "jaw": 0.0}), (0.07, {"hind.L": (0.03, 0.07, 0.2, 6), "hind.R": (0.03, 0.05, 0.12, 6), "fore.L": (0.02, 0.05, 0.14, 0), "fore.R": (0.02, 0.08, 0.2, -6)}),
            (0.17, {"hind.L": braced["hind.L"], "fore.R": braced["fore.R"], "place": (0, -0.14, -0.19), "pitch": 14.0}), (0.24, braced)]
    for i in range(1, 5):
        shake = 1 if i % 2 else -1
        keys.append((0.24 + 0.07 * i, {"place": (0, -0.2 + 0.008 * shake, -0.28), "head": -2.0 + 1.5 * shake}))
    keys[-1] = (0.52, braced)
    # Its paws stay where they've stopped, and the rest of it comes forward over them
    after = [(0.72, {"place": (0, -0.12, -0.08), "pitch": 6.0, "arch": 9.0, "neck": (-16, -6), "head": -8.0, "tail": (-10, 0, 2)}),
             (1.0, {"place": (0, -0.02, 0.03), "pitch": -2.0, "arch": 2.0}), (1.3, {**STAND, **home, "jaw": 0.0})]
    return Act(keys + after, {"held": 0.24, "let go": 0.52})


def make_jump():
    """Gathers its hind legs under it, rocks back, and throws itself off them. The front lifts first and lands first."""
    air = {"fore.L": (0, 0.42, -0.1, 70), "fore.R": (0, 0.44, -0.06, 70), "fore.L.shank": -75.0, "fore.R.shank": -70.0}
    keys = [(0.0, {"fore.L": (0, 0, 0, 0), "fore.R": (0, 0, 0, 0), "hind.L": (0, 0, 0, 0), "hind.R": (0, 0, 0, 0)}),
            (0.12, {"hind.L": (0, 0.06, 0.1, 18), "hind.L.shank": -10.0, "hind.R": (0, 0, 0, 0), "place": (0, -0.06, 0.02), "neck": (-18, -6), "head": -6.0}),
            (0.2, {"hind.L": (0, 0, 0.26, 0), "hind.L.shank": 38.0, "hind.R": (0, 0.06, 0.12, 18), "hind.R.shank": -10.0}),
            (0.3, {"hind.R": (0, 0, 0.3, 0), "hind.R.shank": 40.0, "place": (0, -0.25, -0.05), "pitch": 1.0, "arch": 17.0, "neck": (-27, -10), "head": -2.0, "tail": (14, 10, 6),
                   "fore.L": (0, 0, 0, 0), "fore.R": (0, 0, 0, 0)}),
            (0.41, {"place": (0, -0.1, 0.12), "pitch": 19.0, "arch": 6.0, "neck": (-13, -4), "head": 8.0, "fore.L": (0, 0.2, 0.02, 35), "fore.R": (0, 0.22, 0.05, 35),
                    "fore.L.shank": -42.0, "fore.R.shank": -38.0, "hind.L": (0, 0, 0.26, 8), "hind.R": (0, 0, 0.3, 8)}),
            (0.5, {"place": (0, 0.1, 0.26), "pitch": 24.0, "arch": -10.0, "neck": (-12, -4), "head": 9.0, "hind.L": (0, 0.02, 0.22, 55), "hind.R": (0, 0.02, 0.26, 55),
                   "hind.L.shank": -40.0, "hind.R.shank": -40.0, "tail": (-12, -8, -4), **air}),
            (0.62, {"place": (0, 0.06, 0.08), "pitch": 14.0, "arch": -7.0, "hind.L": (0, 0.14, -0.42, 80), "hind.R": (0, 0.16, -0.38, 80), "hind.L.shank": -72.0, "hind.R.shank": -70.0}),
            (0.76, {"place": (0, 0.03, 0), "pitch": 1.0, "arch": 6.0, "neck": (-12, -3), "head": -2.0, "hind.L": (0, 0.34, -0.14, 55), "hind.R": (0, 0.36, -0.1, 55), "hind.L.shank": -42.0,
                    "hind.R.shank": -40.0, "fore.L": (0, 0.36, 0.22, 25), "fore.R": (0, 0.34, 0.28, 25), "fore.L.shank": -8.0, "fore.R.shank": 0.0, "tail": (-24, -6, 0)}),
            (0.9, {"place": (0, 0, 0), "pitch": -13.0, "arch": 8.0, "neck": (2, 2), "head": -4.0, "fore.L": (0, 0, 0.28, 0), "fore.R": (0, 0, 0.36, 0), "fore.L.shank": 28.0, "fore.R.shank": 32.0,
                   "hind.L": (0, 0.36, 0.02, 30), "hind.R": (0, 0.38, 0.06, 30), "hind.L.shank": 0.0, "hind.R.shank": 4.0}),
            (1.03, {"place": (0, -0.16, 0.05), "pitch": -9.0, "arch": 15.0, "neck": (-9, -2), "head": -8.0, "fore.L": (0, 0, 0.1, 0), "fore.R": (0, 0, 0.18, 0), "fore.L.shank": 14.0,
                    "fore.R.shank": 18.0, "hind.L": (0, 0, 0.3, 0), "hind.R": (0, 0.04, 0.3, 0), "hind.L.shank": 34.0, "hind.R.shank": 30.0, "tail": (-30, -12, -6)}),
            (1.2, {"place": (0, -0.1, 0.02), "pitch": 2.0, "arch": 8.0, "neck": (-12, -4), "hind.R": (0, 0, 0.3, 0), "tail": (-10, 2, 4)}),
            (1.45, {**STAND, "fore.L": (0, 0, 0, 0), "fore.R": (0, 0, 0, 0), "hind.L": (0, 0, 0, 0), "hind.R": (0, 0, 0, 0), "fore.L.shank": 10.0, "fore.R.shank": 10.0,
                    "hind.L.shank": 12.5, "hind.R.shank": 12.5})]
    return Act(keys, {"leap": 0.3, "off": 0.5, "land": 0.9})


def make_running_jump():
    """Out of a gallop and back into it. Both hind paws come down together under its belly and throw it on, with the forelegs
    folded, and those reach out again for the landing. Its first stride afterwards starts with them."""
    keys = [(0.0, {"place": (0, 0, 0), "pitch": -5.0, "arch": 12.0, "neck": (-30, -9), "head": -4.0, "jaw": 8.0, "tail": (-18, 6, 8),
                   "fore.L": (0, 0.05, -0.35, 50), "fore.R": (0, 0.07, -0.3, 55), "fore.L.shank": -58.0, "fore.R.shank": -64.0, "fore.L.blade": -12.0, "fore.R.blade": -11.0,
                   "hind.L": (0, 0.22, -0.1, 22), "hind.R": (0, 0.24, -0.05, 22), "hind.L.shank": -12.0, "hind.R.shank": -10.0}),
            (0.12, {"pitch": -3.0, "arch": 17.0, "place": (0, -0.08, -0.01), "fore.L": (0, 0.16, -0.2, 78), "fore.R": (0, 0.2, -0.14, 78), "fore.L.shank": -76.0, "fore.R.shank": -76.0,
                    "fore.L.blade": -4.0, "fore.R.blade": -2.0, "hind.L": (0, 0.09, 0.4, -10), "hind.R": (0, 0.11, 0.46, -10), "hind.L.shank": 28.0, "hind.R.shank": 30.0}),
            (0.2, {"place": (0, -0.13, 0.0), "pitch": 4.0, "arch": 14.0, "neck": (-36, -10), "hind.L": (0, 0, 0.5, 0), "hind.R": (0, 0, 0.56, 0), "hind.L.shank": 38.0, "hind.R.shank": 40.0,
                   "fore.L": (0, 0.23, 0.0, 78), "fore.R": (0, 0.26, 0.07, 76), "fore.L.shank": -74.0, "fore.R.shank": -70.0, "tail": (-10, 2, 4)}),
            (0.29, {"place": (0, -0.04, 0.03), "pitch": 14.0, "arch": 0.0, "neck": (-40, -11), "hind.L": (0, 0, -0.05, 12), "hind.R": (0, 0, 0.01, 12), "hind.L.shank": 4.0, "hind.R.shank": 6.0,
                    "fore.L": (0, 0.36, 0.1, 72), "fore.R": (0, 0.39, 0.17, 68)}),
            (0.36, {"place": (0, 0.06, 0.06), "pitch": 18.0, "arch": -13.0, "neck": (-40, -11), "hind.L": (0, 0, -0.6, 58), "hind.R": (0, 0, -0.54, 58), "hind.L.shank": -48.0, "hind.R.shank": -48.0,
                    "fore.L": (0, 0.47, 0.17, 62), "fore.R": (0, 0.5, 0.25, 56), "fore.L.shank": -60.0, "fore.R.shank": -52.0, "tail": (-30, -8, -4)}),
            (0.48, {"pitch": 12.0, "arch": -12.0, "neck": (-34, -10), "hind.L": (0, 0.16, -0.7, 78), "hind.R": (0, 0.19, -0.64, 76), "hind.L.shank": -70.0, "hind.R.shank": -68.0,
                    "fore.L": (0, 0.5, 0.26, 38), "fore.R": (0, 0.52, 0.36, 30), "fore.L.shank": -34.0, "fore.R.shank": -24.0}),
            (0.63, {"place": (0, 0.03, 0.0), "pitch": 0.0, "arch": 1.0, "neck": (-26, -8), "hind.L": (0, 0.36, -0.46, 62), "hind.R": (0, 0.39, -0.4, 60), "hind.L.shank": -58.0, "hind.R.shank": -55.0,
                    "fore.L": (0, 0.38, 0.42, 8), "fore.R": (0, 0.34, 0.48, 2), "fore.L.shank": 6.0, "fore.R.shank": 16.0, "fore.L.blade": 14.0, "fore.R.blade": 17.0, "tail": (-34, -10, -2)}),
            (0.76, {"pitch": -8.0, "arch": 8.0, "neck": (-20, -7), "hind.L": (0, 0.42, -0.24, 46), "hind.R": (0, 0.45, -0.18, 44), "hind.L.shank": -44.0, "hind.R.shank": -42.0,
                    "fore.L": (0, 0.25, 0.49, -6), "fore.R": (0, 0.14, 0.48, -8), "fore.L.shank": 28.0, "fore.R.shank": 33.0}),
            (0.85, {"place": (0, 0.0, 0.0), "pitch": -9.0, "arch": 10.0, "neck": (-20, -7), "hind.L": (0, 0.42, -0.14, 38), "hind.R": (0, 0.45, -0.08, 36), "hind.L.shank": -36.0, "hind.R.shank": -34.0,
                    "fore.L": (0, 0.14, 0.5, -8), "fore.R": (0, 0, 0.38, 0), "fore.L.shank": 35.0, "fore.R.shank": 36.0, "tail": (-18, 2, 6)}),
            (1.0, {"place": (0, -0.07, 0.0), "pitch": -8.0, "arch": 15.0, "neck": (-24, -8), "fore.L": (0, 0, 0.2, 0), "fore.R": (0, 0, -0.1, 0), "fore.L.shank": 8.0, "fore.R.shank": -8.0}),
            (1.2, {"place": (0, 0.0, 0.0), "pitch": -4.0, "arch": 10.0})]
    return Act(keys, {"leap": 0.2, "off": 0.36, "land": 0.85})


def make_bite():
    """A lunge with its mouth open, which shuts as it gets there. Its legs carry on with what they were doing."""
    keys = [(0.0, {"jaw": 0.0}),
            (0.13, {"place": (0, -0.04, -0.07), "pitch": -1.5, "arch": 5.0, "neck": (2, 6), "head": -9.0, "jaw": 5.0, "tail": (-24, -6, 0)}),
            (0.21, {"jaw": 24.0, "neck": (-12, 0), "head": -4.0}),
            (0.3, {"place": (0, -0.05, 0.15), "pitch": -3.0, "arch": -4.0, "neck": (-46, -14), "head": 5.0, "jaw": 36.0, "head_tilt": 5.0, "tail": (-8, 2, 6)}),
            (0.345, {"place": (0, -0.05, 0.16), "jaw": 2.0, "neck": (-47, -13), "head": -6.0}),
            (0.44, {"neck": (-40, -8), "head": -14.0, "head_aside": 7.0, "head_tilt": 13.0, "place": (0, -0.05, 0.11)}),
            (0.55, {"neck": (-30, -5), "head": -11.0, "head_aside": -6.0, "head_tilt": -9.0, "place": (0, -0.03, 0.05)}),
            (0.9, {**STAND, "jaw": 0.0})]
    return Act(keys, {"hit": 0.33}, rate=60)


ACTS = {"idle": make_idle(), "sniff": make_sniff(), "shake": make_shake(), "stretch": make_stretch(), "sit": make_sit(), "jump": make_jump(), "running jump": make_running_jump(),
        "bite": make_bite(), "skid": make_skid()}


def get_parent(bone):
    """What a bone's turn is counted from in the file, or nothing for the spine's own."""
    name, side = bone.split(".")[0], bone[len(bone.split(".")[0]):]
    kind, number = name.rstrip("0123456789"), int(name[len(name.rstrip("0123456789")):])
    if kind == "spine":
        return None
    return f"{kind}{number - 1}{side}" if number > 1 else f"spine{min(LIMBS[kind][0], len(SPINE) - 2) + 1}"


def write_move(poses, seconds, extra):
    """Poses are (the middle's offset in metres, every bone's turn since rest in the model, every paw)."""
    move = {"seconds": round(seconds, 4), **extra, "place": [[round(x / HIPS, 4) for x in offset] for offset, _, _ in poses], "paws": {}, "bones": {}}
    for leg in poses[0][2]:
        # Outwards, up and ahead of where it stands, and how far it's tipped onto its toes
        move["paws"][leg] = [[*(round(x, 4) for x in paws[leg][0]), round(paws[leg][1], 1)] for _, _, paws in poses]
    for bone in poses[0][1]:
        parent = get_parent(bone)
        rows = [to_bend(times(undo(turns[parent]), turns[bone]) if parent else turns[bone]) for _, turns, _ in poses]
        move["bones"][bone] = [[round(x, 1) for x in row] for row in rows]
    return move


def make_poses(source, count):
    poses = []
    for i in range(count):
        pose = source(i)
        joints, bones = solve(pose)
        poses.append((sub(joints["spine"][MIDDLE], SPINE[MIDDLE]), bones, {name_leg(leg): pose.paws[leg] for leg in LEGS}))
    return poses


def name_leg(leg):
    return f"{leg[0]}.{'L' if leg[1] > 0 else 'R'}"


def make_all():
    """Every movement as (seconds, frames, what else goes in the file, the pose at a frame)."""
    made = {}
    for name, gait in GAITS.items():
        extra = {"loop": True, "speed": gait.speed, "down": {name_leg(leg): [round(gait.starts[leg], 4), gait.ground[leg[0]]] for leg in LEGS}}
        made[name] = (gait.seconds, FRAMES, extra, lambda i, gait=gait: gait.pose(i / FRAMES))
    for name, act in ACTS.items():
        count = max(int(round(act.seconds * act.rate)), 2)
        extra = {"loop": True} if act.is_loop else {}
        extra.update({"events": act.events} if act.events else {})
        frames = count if act.is_loop else count + 1
        made[name] = (act.seconds, frames, extra, lambda i, act=act, count=count: act.pose(act.seconds * i / count))
    return made


def write_file(path, moves):
    path.parent.mkdir(parents=True, exist_ok=True)
    text = json.dumps({"version": 1, "height": HIPS, "moves": moves}, separators=(",", ":"))
    path.write_text(text + "\n", encoding="utf8", newline="\n")
    print(f"{path.name}: {len(text) // 1024} KB, {len(moves)} movements")


def main():
    moves = {name: write_move(make_poses(pose, frames), seconds, extra) for name, (seconds, frames, extra, pose) in make_all().items()}
    write_file(MOVES, moves)


if __name__ == "__main__":
    main()
