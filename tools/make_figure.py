#!/usr/bin/env python3
"""Makes figure.glb, a small person with bones for showing off animation, for the examples that have them in.

    python tools/make_figure.py

It's laid out as Blender saves the models people usually download: in centimetres, inside an armature that shrinks them
to metres. The hat has no bone weights of its own and simply hangs on the head.
"""
import json
import math
import struct
from pathlib import Path

EXAMPLES = Path(__file__).resolve().parent.parent / "examples"
OUTS = [EXAMPLES / name / "assets" / "figure.glb" for name in ("sandbox", "playground", "paths", "creatures")]
SIDES = 10
FRAMES = 24  # In each animation, which the engine fills in between

# Each bone's parent and where it is, in centimetres, facing +z
BONES = {
    "hips": (None, (0, 95, 0)),
    "spine": ("hips", (0, 115, 0)),
    "head": ("spine", (0, 150, 0)),
    "upper_arm_left": ("spine", (19, 140, 0)),
    "lower_arm_left": ("upper_arm_left", (21, 113, 0)),
    "upper_arm_right": ("spine", (-19, 140, 0)),
    "lower_arm_right": ("upper_arm_right", (-21, 113, 0)),
    "upper_leg_left": ("hips", (9, 90, 0)),
    "lower_leg_left": ("upper_leg_left", (10, 50, 0)),
    "upper_leg_right": ("hips", (-9, 90, 0)),
    "lower_leg_right": ("upper_leg_right", (-10, 50, 0)),
    "foot_left": ("lower_leg_left", (10, 9, 0)),
    "foot_right": ("lower_leg_right", (-10, 9, 0)),
}
NAMES = list(BONES)


def to_light(shown):
    """Files hold colours as amounts of light rather than as they look."""
    return shown / 12.92 if shown <= 0.04045 else ((shown + 0.055) / 1.055) ** 2.4


def blend(a, b, amount):
    return tuple(x + (y - x) * amount for x, y in zip(a, b))


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def normalize(v):
    size = math.sqrt(sum(x * x for x in v))
    return tuple(x / size for x in v)


class Shape:
    def __init__(self):
        self.positions, self.normals, self.joints, self.weights, self.indices = [], [], [], [], []

    def add_tube(self, rings, is_flat=False):
        """Round rings joined up, each (middle, radius, {bone: weight}), with the ends closed, rounded off unless flat."""
        rings = [(rings[0][0], 0.01, rings[0][2]), *rings, (rings[-1][0], 0.01, rings[-1][2])] if is_flat else self.round_ends(rings)
        along = normalize([b - a for a, b in zip(rings[0][0], rings[-1][0])])
        right = normalize(cross(along, (0, 1, 0) if abs(along[2]) > 0.9 else (0, 0, 1)))
        front = cross(right, along)
        first = len(self.positions)
        for i, (middle, radius, weights) in enumerate(rings):
            before, after = rings[max(i - 1, 0)], rings[min(i + 1, len(rings) - 1)]
            length = math.dist(before[0], after[0]) or 1.0
            slope = (before[1] - after[1]) / length
            names = sorted(weights, key=weights.get, reverse=True)[:4]
            for side in range(SIDES):
                angle = 2 * math.pi * side / SIDES
                out = [r * math.cos(angle) + f * math.sin(angle) for r, f in zip(right, front)]
                self.positions.append(tuple(m + o * radius for m, o in zip(middle, out)))
                self.normals.append(normalize([o + a * slope for o, a in zip(out, along)]))
                self.joints.append(tuple(NAMES.index(n) for n in names) + (0,) * (4 - len(names)))
                self.weights.append(tuple(weights[n] for n in names) + (0.0,) * (4 - len(names)))
        for i in range(len(rings) - 1):
            for side in range(SIDES):
                a, b = first + i * SIDES + side, first + i * SIDES + (side + 1) % SIDES
                self.indices += [a, a + SIDES, b, b, a + SIDES, b + SIDES]

    @staticmethod
    def round_ends(rings):
        def end(ring, other):
            middle, radius, weights = ring
            away = normalize([m - o for m, o in zip(middle, other[0])])
            return [(tuple(m + a * radius * math.sin(t) for m, a in zip(middle, away)), max(radius * math.cos(t), 0.01), weights)
                    for t in (math.radians(d) for d in (90, 65, 35))]
        return end(rings[0], rings[1]) + rings + end(rings[-1], rings[-2])[::-1]


def limb(shape, upper, lower, end, thick, thin):
    """Bends smoothly at its joint, where the two bones share the rings."""
    top, joint = BONES[upper][1], BONES[lower][1]
    rings = [(blend(top, joint, t), thick, {upper: 1.0}) for t in (0.0, 0.5)]
    for t, share in ((0.82, 0.1), (0.92, 0.3)):
        rings.append((blend(top, joint, t), (thick + thin) / 2, {upper: 1 - share, lower: share}))
    rings.append((joint, (thick + thin) / 2, {upper: 0.5, lower: 0.5}))
    for t, share in ((0.08, 0.7), (0.18, 0.9)):
        rings.append((blend(joint, end, t), (thick + thin) / 2, {upper: 1 - share, lower: share}))
    rings += [(blend(joint, end, t), thin, {lower: 1.0}) for t in (0.5, 1.0)]
    shape.add_tube(rings)


def make_shapes():
    clothes, skin, hat = Shape(), Shape(), Shape()
    clothes.add_tube([((0, 88, 0), 14, {"hips": 1.0}), ((0, 98, 0), 14.5, {"hips": 0.9, "spine": 0.1}),
                      ((0, 108, 0), 13.5, {"hips": 0.5, "spine": 0.5}), ((0, 118, 0), 14.5, {"hips": 0.1, "spine": 0.9}),
                      ((0, 134, 0), 16, {"spine": 1.0})])
    for side, way in (("left", 1), ("right", -1)):
        limb(clothes, f"upper_leg_{side}", f"lower_leg_{side}", (way * 10, 8, 0), 8, 6)
        limb(skin, f"upper_arm_{side}", f"lower_arm_{side}", (way * 22, 86, 0), 5, 4)
        skin.add_tube([((way * 10, 5, -3), 5, {f"foot_{side}": 1.0}), ((way * 10, 5, 12), 5, {f"foot_{side}": 1.0})])
    skin.add_tube([((0, 146, 0), 5, {"spine": 0.5, "head": 0.5}), ((0, 154, 0), 6, {"head": 1.0}),
                   ((0, 163, 0), 11.5, {"head": 1.0}), ((0, 168, 0), 11.5, {"head": 1.0})])
    # Counted from the head, as it hangs on that
    hat.add_tube([((0, 21, 0), 18, {}), ((0, 22.5, 0), 18, {}), ((0, 23.5, 0), 11, {}), ((0, 35, 0), 9.5, {}), ((0, 36.5, 0), 8, {})], True)
    return clothes, skin, hat


def turn(x=0.0, z=0.0):
    """Degrees about x and then z, as a quaternion."""
    sx, cx = math.sin(math.radians(x) / 2), math.cos(math.radians(x) / 2)
    sz, cz = math.sin(math.radians(z) / 2), math.cos(math.radians(z) / 2)
    return (sx * cz, sx * sz, cx * sz, cx * cz)


def walk(t):
    """A whole step with each leg. Limbs hang down, so turning one by less than 0 brings it forward."""
    swing = math.sin(2 * math.pi * t)
    pose = {"spine": turn(3, 2 * swing), "head": turn(-2)}
    for side, way in (("left", 1), ("right", -1)):
        lift = max(0.0, math.cos(2 * math.pi * t) * way)
        pose[f"upper_leg_{side}"] = turn(-26 * swing * way)
        pose[f"lower_leg_{side}"] = turn(8 + 45 * lift)
        pose[f"foot_{side}"] = turn(26 * swing * way - 8 - 30 * lift)
        pose[f"upper_arm_{side}"] = turn(24 * swing * way, 5 * way)
        pose[f"lower_arm_{side}"] = turn(-25 - 12 * swing * -way)
    return pose, -1.5 + 1.5 * math.cos(4 * math.pi * t)


def run(t):
    """The same steps, longer and leaning into them, with a moment in the air between."""
    swing = math.sin(2 * math.pi * t)
    pose = {"spine": turn(12, 4 * swing), "head": turn(-9)}
    for side, way in (("left", 1), ("right", -1)):
        lift = max(0.0, math.cos(2 * math.pi * t) * way)
        pose[f"upper_leg_{side}"] = turn(-14 - 42 * swing * way)
        pose[f"lower_leg_{side}"] = turn(22 + 85 * lift)
        pose[f"foot_{side}"] = turn(12 * swing * way - 4)
        pose[f"upper_arm_{side}"] = turn(8 + 42 * swing * way, 6 * way)
        pose[f"lower_arm_{side}"] = turn(-85)
    return pose, -3 + 3.5 * math.cos(4 * math.pi * t)


def idle(t):
    breath = math.sin(2 * math.pi * t)
    return {"spine": turn(1.5 * breath), "head": turn(-1.5 * breath), "upper_arm_left": turn(0, 6 + breath),
            "upper_arm_right": turn(0, -6 - breath), "lower_arm_left": turn(-10), "lower_arm_right": turn(-10)}, 0.4 * breath


def wave(t):
    pose, height = idle(t)
    pose["upper_arm_right"] = turn(0, -125)
    pose["lower_arm_right"] = turn(0, -25 + 28 * math.sin(6 * math.pi * t))
    pose["head"] = turn(0, 6)
    return pose, height


def jump(t):
    """In the air, with arms out and one knee up."""
    sway = 3 * math.sin(2 * math.pi * t)
    return {"spine": turn(6), "head": turn(-6), "upper_arm_left": turn(-10, 48 + sway), "upper_arm_right": turn(-10, -48 - sway),
            "lower_arm_left": turn(-30), "lower_arm_right": turn(-30), "upper_leg_left": turn(-48), "lower_leg_left": turn(62),
            "upper_leg_right": turn(8), "lower_leg_right": turn(28), "foot_left": turn(15), "foot_right": turn(30)}, 0.0


def nod(t):
    """For adding to what the rest of the body does."""
    return {"head": turn(14 * math.sin(math.pi * t) * abs(math.sin(3 * math.pi * t)))}, 0.0


class Glb:
    def __init__(self):
        self.data, self.views, self.accessors = bytearray(), [], []

    def add(self, rows, code, kind, component, with_range=False):
        self.data += b"\0" * (-len(self.data) % 4)
        start = len(self.data)
        for row in rows:
            self.data += struct.pack(f"<{len(row)}{code}", *row)
        self.views.append({"buffer": 0, "byteOffset": start, "byteLength": len(self.data) - start})
        accessor = {"bufferView": len(self.views) - 1, "componentType": component, "count": len(rows), "type": kind}
        if with_range:
            accessor["min"] = [min(column) for column in zip(*rows)]
            accessor["max"] = [max(column) for column in zip(*rows)]
        self.accessors.append(accessor)
        return len(self.accessors) - 1

    def add_shape(self, shape, material, has_bones):
        attributes = {"POSITION": self.add(shape.positions, "f", "VEC3", 5126, True), "NORMAL": self.add(shape.normals, "f", "VEC3", 5126)}
        if has_bones:
            attributes["JOINTS_0"] = self.add(shape.joints, "B", "VEC4", 5121)
            attributes["WEIGHTS_0"] = self.add(shape.weights, "f", "VEC4", 5126)
        return {"attributes": attributes, "indices": self.add([(i,) for i in shape.indices], "H", "SCALAR", 5123), "material": material}

    def add_animation(self, name, seconds, pose_at, events=""):
        times = self.add([(seconds * i / FRAMES,) for i in range(FRAMES + 1)], "f", "SCALAR", 5126, True)
        poses = [pose_at(i / FRAMES) for i in range(FRAMES + 1)]
        samplers, channels = [], []

        def add_channel(bone, path, rows, kind):
            samplers.append({"input": times, "output": self.add(rows, "f", kind, 5126), "interpolation": "LINEAR"})
            channels.append({"sampler": len(samplers) - 1, "target": {"node": 1 + NAMES.index(bone), "path": path}})

        for bone in NAMES:
            add_channel(bone, "rotation", [pose.get(bone, turn()) for pose, _ in poses], "VEC4")
        place = BONES["hips"][1]
        add_channel("hips", "translation", [(place[0], place[1] + height, place[2]) for _, height in poses], "VEC3")
        animation = {"name": name, "samplers": samplers, "channels": channels}
        if events:
            animation["extras"] = {"events": events}
        return animation


def make_nodes():
    nodes = [{"name": "armature", "scale": [0.01, 0.01, 0.01], "children": [1, len(NAMES) + 1]}]
    for name in NAMES:
        parent, place = BONES[name]
        start = BONES[parent][1] if parent else (0, 0, 0)
        children = [1 + NAMES.index(n) for n in NAMES if BONES[n][0] == name]
        nodes.append({"name": name, "translation": [a - b for a, b in zip(place, start)]})
        if children:
            nodes[-1]["children"] = children
    nodes[1 + NAMES.index("head")]["children"] = [len(NAMES) + 2]
    return nodes + [{"name": "body", "mesh": 0, "skin": 0}, {"name": "hat", "mesh": 1}]


def main():
    glb = Glb()
    clothes, skin, hat = make_shapes()
    meshes = [{"primitives": [glb.add_shape(clothes, 0, True), glb.add_shape(skin, 1, True)]}, {"primitives": [glb.add_shape(hat, 2, False)]}]
    undo = glb.add([(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, *(-x for x in BONES[name][1]), 1) for name in NAMES], "f", "MAT4", 5126)
    animations = [glb.add_animation("walk", 1.0, walk, "footstep 0.25, footstep 0.75"),
                  glb.add_animation("run", 0.7, run, "footstep 0.2, footstep 0.55"), glb.add_animation("nod", 1.2, nod),
                  glb.add_animation("idle", 3.0, idle), glb.add_animation("wave", 2.0, wave),
                  glb.add_animation("jump", 0.6, jump)]
    colors = {"clothes": (0.22, 0.4, 0.72), "skin": (0.95, 0.72, 0.55), "hat": (0.8, 0.22, 0.2)}
    text = json.dumps({
        "asset": {"version": "2.0", "generator": "CppTemplate tools/make_figure.py"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": make_nodes(),
        "meshes": meshes,
        "skins": [{"joints": [1 + i for i in range(len(NAMES))], "inverseBindMatrices": undo, "skeleton": 1}],
        "materials": [{"name": n, "pbrMetallicRoughness": {"baseColorFactor": [*map(to_light, c), 1.0], "metallicFactor": 0.0}} for n, c in colors.items()],
        "animations": animations,
        "accessors": glb.accessors,
        "bufferViews": glb.views,
        "buffers": [{"byteLength": len(glb.data)}],
    }, separators=(",", ":")).encode()
    text += b" " * (-len(text) % 4)
    data = bytes(glb.data) + b"\0" * (-len(glb.data) % 4)
    whole = (struct.pack("<4sII", b"glTF", 2, 28 + len(text) + len(data)) + struct.pack("<I4s", len(text), b"JSON") + text
             + struct.pack("<I4s", len(data), b"BIN\0") + data)
    for out in OUTS:
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(whole)
    print(f"figure.glb: {len(whole) // 1024} KB, {sum(len(s.positions) for s in (clothes, skin, hat))} corners")


if __name__ == "__main__":
    main()
