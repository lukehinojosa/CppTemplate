"""What make_dog.py and make_cat.py share: turning key poses for a four-legged body into the bone turns that
libs/creatures reads with loadMoves().

A Body says how long each part of the animal is. A Pose is everything it does at one moment, a Gait is a step that
repeats, and an Act is something it does once or on the spot. write_file() turns them all into a movements file.
"""
import json
import math

FRAMES = 24  # In each step
LEGS = (("hind", 1), ("hind", -1), ("fore", 1), ("fore", -1))
# A hind paw is highest early on, as it's pulled up and under. A forepaw folds first, and is highest as it reaches out.
LIFTS = {"hind": [(0, 0.0), (0.16, 0.5), (0.42, 1.0), (0.72, 0.55), (1, 0.0)], "fore": [(0, 0.0), (0.3, 0.6), (0.6, 1.0), (0.85, 0.64), (1, 0.0)]}


class Body:
    """The animal as libs/creatures makes it, as (aside, up, ahead) in metres. Limbs are {name: (spine point, joints)}. The
    paw is how long the last length of a leg is, and the middle is the spine point that everything else is counted from."""

    def __init__(self, spine, limbs, hips, paw, middle=2, shanks=None, lifts=None):
        self.spine, self.limbs, self.hips, self.paw, self.middle = spine, limbs, hips, paw, middle
        self.shanks = shanks or {"hind": 12.5, "fore": 10.0}  # Which way the length above a paw points when it stands
        self.lifts = lifts or LIFTS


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
        self.tail = (0.0, 0.0, 0.0)  # Each third up, from the one before
        self.tail_aside = (0.0, 0.0, 0.0)
        self.paws = {}  # (leg, side): (aside, up, ahead) from where it stands, how far it's tipped onto its toes
        self.blades = {}  # How far each shoulder blade has swung forward
        self.shanks = {}  # Which way the length above the paw points: 0 is straight down, more is paw forward


def place_spine(body, pose):
    """A frame for each spine point, and how each length between them is turned."""
    spine, middle = body.spine, body.middle
    whole = times(times(yaw(pose.yaw), pitch(pose.pitch)), roll(pose.roll))
    turns = []
    for i in range(len(spine) - 1):
        along = (i + 0.5) / (len(spine) - 1) * 2 - 1
        own = times(times(yaw(pose.bend * along), pitch(-pose.arch * along)), roll(pose.twist * along))
        turns.append(times(whole, own))
    places = [None] * len(spine)
    places[middle] = add(spine[middle], scale(pose.place, body.hips))
    for i in range(middle, len(spine) - 1):
        places[i + 1] = add(places[i], rotate(sub(spine[i + 1], spine[i]), turns[i]))
    for i in range(middle, 0, -1):
        places[i - 1] = sub(places[i], rotate(sub(spine[i], spine[i - 1]), turns[i - 1]))
    return places, turns


def hang(body, point, joint, places, turns):
    return add(places[point], rotate(sub(joint, body.spine[point]), turns[min(point, len(turns) - 1)]))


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


def place_leg(body, name, side, pose, places, turns):
    point, joints = body.limbs[name]
    joints = [(x * side, y, z) for x, y, z in joints]
    turn = turns[min(point, len(turns) - 1)]
    (aside, up, ahead), heel = pose.paws[(name, side)]
    # Tipped up over its toes, or with them held up
    pivot = body.paw * 0.65 if heel > 0 else body.paw * -0.2
    tipped = rotate((0, joints[-1][1], -pivot), about((1, 0, 0), heel))
    ankle = (joints[-1][0] + aside * body.hips * side, up * body.hips + tipped[1], joints[-1][2] + ahead * body.hips + pivot + tipped[2])
    sizes = [length(sub(b, a)) for a, b in zip(joints, joints[1:])]
    hip = hang(body, point, joints[0], places, turns)
    made = [hip]
    if name == "fore":
        blade = rotate(rotate(sub(joints[1], joints[0]), about((1, 0, 0), -pose.blades[(name, side)])), turn)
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
    result = [from_to(rotate(sub(b, a), turn), sub(q, p)) for a, b, p, q in zip(joints, joints[1:], made, made[1:])]
    result = [times(each, turn) for each in result]
    return made, result + [times(yaw(pose.yaw), about((1, 0, 0), heel))]


def place_neck(body, pose, places, turns):
    point, joints = body.limbs["neck"]
    turn = turns[-1]
    made, result = [hang(body, point, joints[0], places, turns)], []
    for i in range(3):
        if i < 2:
            each = times(turn, times(yaw(pose.neck_aside * (i + 1) / 2), pitch(sum(pose.neck[:i + 1]))))
        else:
            each = times(yaw(pose.yaw + pose.bend + pose.neck_aside + pose.head_aside), times(pitch(pose.head), roll(pose.head_tilt)))
        result.append(each)
        made.append(add(made[-1], rotate(sub(joints[i + 1], joints[i]), each)))
    return made, result + [times(result[-1], pitch(-pose.jaw))]


def share_out(thirds, count):
    """A curl given for three lengths, spread over however many the tail has."""
    if count == 3:
        return list(thirds)
    return [thirds[min(int(3 * (i + 0.5) / count), 2)] * 3 / count for i in range(count)]


def place_tail(body, pose, places, turns):
    point, joints = body.limbs["tail"]
    count = len(joints) - 1
    ups, asides = share_out(pose.tail, count), share_out(pose.tail_aside, count)
    made, result = [hang(body, point, joints[0], places, turns)], []
    turn = turns[0]
    for i in range(count):
        turn = times(turn, times(yaw(-asides[i]), pitch(-ups[i])))
        result.append(turn)
        made.append(add(made[-1], rotate(sub(joints[i + 1], joints[i]), turn)))
    return made, result


def solve(body, pose):
    """Every joint's place, and every bone's turn since rest, both in the model."""
    places, turns = place_spine(body, pose)
    joints, bones = {"spine": places}, {f"spine{i + 1}": turn for i, turn in enumerate(turns)}
    for name, side in LEGS:
        made, result = place_leg(body, name, side, pose, places, turns)
        joints[(name, side)] = made
        bones.update({f"{name}{i + 1}.{'L' if side > 0 else 'R'}": turn for i, turn in enumerate(result)})
    for name, place in (("neck", place_neck), ("tail", place_tail)):
        joints[name], result = place(body, pose, places, turns)
        bones.update({f"{name}{i + 1}": turn for i, turn in enumerate(result)})
    return joints, bones


class Gait:
    """Each paw comes down at its own time, stays down for a share of the step, and swings through. How far it goes is in
    hip heights, and so is how far the animal travels in a whole step."""

    def __init__(self, body, speed, seconds, starts, ground, fronts, lift, legs, shape, carry=None):
        self.body, self.speed, self.seconds, self.starts = body, speed, seconds, starts
        self.carry = carry or {"hind": (0.5, 0.3), "fore": (0.9, 0.6)}  # How much a paw keeps going the ground's way as it leaves and lands
        self.ground, self.lift = ground, lift  # For the hind legs and the forelegs
        self.fronts, self.legs, self.shape = fronts, legs, shape  # A front is how much of a paw's way lies ahead of where it stands

    def get_travel(self):
        return self.speed * self.seconds * math.sqrt(9.81 * self.body.hips) / self.body.hips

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
        leaving, landing = self.carry[name]
        ahead = ((2 * s ** 3 - 3 * s ** 2 + 1) * back + (s ** 3 - 2 * s ** 2 + s) * pace * leaving
                 + (3 * s ** 2 - 2 * s ** 3) * front + (s ** 3 - s ** 2) * pace * landing)
        up = self.lift[name] * smooth(self.body.lifts[name], s, False)
        aside = -0.02 * math.sin(math.pi * s) if name == "hind" else -0.035 * math.sin(math.pi * s)
        return (aside, up, ahead), heel, shank, blade

    def pose(self, t):
        pose = Pose()
        for leg in LEGS:
            place, heel, shank, blade = self.place_paw(leg, t)
            pose.paws[leg] = (place, heel)
            pose.shanks[leg] = shank
            pose.blades[leg] = blade
        self.shape(pose, t)
        return pose


def get_rise(gait, t, pushes=(0.36, 0.14)):
    """How high the body is, in hip heights. Each paw pushes while it's down, the hind ones hardest, and in between the body
    falls. The pushes are how much of the work the hind legs and the forelegs do."""
    rise = 0.0
    for leg in LEGS:
        part, share = (t - gait.starts[leg]) % 1.0, gait.ground[leg[0]]
        first = (share - 1) / 2
        middle = share ** 2 * (0.25 - 1 / math.pi ** 2) + (1 - share ** 2) / 2 - share * (1 - share) / 2 - 1 / 6 + first / 2
        pushed = part / 2 - share * math.sin(math.pi * part / share) / (2 * math.pi) if part < share else part - share / 2
        rise += (pushes[0] if leg[0] == "hind" else pushes[1]) * (pushed - part ** 2 / 2 + first * part - middle)
    return rise * 9.81 * gait.seconds ** 2 / gait.body.hips


def start(along, across, is_crossed=False):
    """When each paw comes down, as the creatures count it."""
    return {("hind", 1): 0.0, ("hind", -1): across, ("fore", 1): along + (across if is_crossed else 0.0),
            ("fore", -1): (along + (0.0 if is_crossed else across)) % 1.0}


def make_fronts(hind, fore, other_hind=None, other_fore=None):
    return {("hind", 1): hind, ("hind", -1): other_hind or hind, ("fore", 1): fore, ("fore", -1): other_fore or fore}


class Act:
    """Key poses through time. Each is (seconds, {what: value}), and whatever a key leaves out stays as it was. Paws are
    given by leg, such as "fore.L", and the rest by what a Pose calls them."""

    def __init__(self, body, keys, events=None, is_loop=False, rate=30):
        self.body, self.keys, self.events, self.is_loop, self.rate = body, keys, events or {}, is_loop, rate  # Frames a second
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
            pose.shanks[leg] = self.get(key + ".shank", self.body.shanks[leg[0]], t)
            pose.blades[leg] = self.get(key + ".blade", 0.0, t)
        return pose


STAND = {"place": (0, 0, 0), "pitch": 0.0, "roll": 0.0, "bend": 0.0, "arch": 0.0, "neck": (0, 0), "head": 0.0, "neck_aside": 0.0, "head_aside": 0.0,
         "head_tilt": 0.0, "tail": (0, 0, 0), "tail_aside": (0, 0, 0)}


def get_parent(body, bone):
    """What a bone's turn is counted from in the file, or nothing for the spine's own."""
    name, side = bone.split(".")[0], bone[len(bone.split(".")[0]):]
    kind, number = name.rstrip("0123456789"), int(name[len(name.rstrip("0123456789")):])
    if kind == "spine":
        return None
    return f"{kind}{number - 1}{side}" if number > 1 else f"spine{min(body.limbs[kind][0], len(body.spine) - 2) + 1}"


def write_move(body, poses, seconds, extra):
    """Poses are (the middle's offset in metres, every bone's turn since rest in the model, every paw)."""
    move = {"seconds": round(seconds, 4), **extra, "place": [[round(x / body.hips, 4) for x in offset] for offset, _, _ in poses], "paws": {}, "bones": {}}
    for leg in poses[0][2]:
        # Outwards, up and ahead of where it stands, and how far it's tipped onto its toes
        move["paws"][leg] = [[*(round(x, 4) for x in paws[leg][0]), round(paws[leg][1], 1)] for _, _, paws in poses]
    for bone in poses[0][1]:
        parent = get_parent(body, bone)
        rows = [to_bend(times(undo(turns[parent]), turns[bone]) if parent else turns[bone]) for _, turns, _ in poses]
        move["bones"][bone] = [[round(x, 1) for x in row] for row in rows]
    return move


def name_leg(leg):
    return f"{leg[0]}.{'L' if leg[1] > 0 else 'R'}"


def make_poses(body, source, count):
    poses = []
    for i in range(count):
        pose = source(i)
        joints, bones = solve(body, pose)
        poses.append((sub(joints["spine"][body.middle], body.spine[body.middle]), bones, {name_leg(leg): pose.paws[leg] for leg in LEGS}))
    return poses


def make_all(gaits, acts):
    """Every movement as (seconds, frames, what else goes in the file, the pose at a frame)."""
    made = {}
    for name, gait in gaits.items():
        extra = {"loop": True, "speed": gait.speed, "down": {name_leg(leg): [round(gait.starts[leg], 4), gait.ground[leg[0]]] for leg in LEGS}}
        made[name] = (gait.seconds, FRAMES, extra, lambda i, gait=gait: gait.pose(i / FRAMES))
    for name, act in acts.items():
        count = max(int(round(act.seconds * act.rate)), 2)
        extra = {"loop": True} if act.is_loop else {}
        extra.update({"events": act.events} if act.events else {})
        frames = count if act.is_loop else count + 1
        made[name] = (act.seconds, frames, extra, lambda i, act=act, count=count: act.pose(act.seconds * i / count))
    return made


def write_file(path, body, gaits, acts):
    moves = {name: write_move(body, make_poses(body, pose, frames), seconds, extra) for name, (seconds, frames, extra, pose) in make_all(gaits, acts).items()}
    path.parent.mkdir(parents=True, exist_ok=True)
    text = json.dumps({"version": 1, "height": body.hips, "moves": moves}, separators=(",", ":"))
    path.write_text(text + "\n", encoding="utf8", newline="\n")
    print(f"{path.name}: {len(text) // 1024} KB, {len(moves)} movements")
