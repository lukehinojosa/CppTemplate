"""Makes the playground example's level, and models of the things in it that move. It runs inside Blender:

    blender --background --python tools/make_level.py

It writes them twice. tests/assets/level.glb has everything in one file, with properties saying what's loose, what moves
and what's a trigger, which is one way to make a level and what the tests are about. For the playground itself what never
moves is in examples/playground/assets/playground.glb, and each kind of thing that does is a model of its own beside it.
playground.scene puts those in place, and is made in the editor.

Levels are usually made by hand in Blender; a script just shows every property an object can have, and that the file
is nothing special. Add "-- level.blend" to the end to also save it for opening in Blender. In Blender z is up, and +y
here is the way the player faces at the start.
"""
import math
import sys
from pathlib import Path

import bmesh
import bpy
import mathutils

ROOT = Path(__file__).resolve().parent.parent
WHOLE = ROOT / "tests" / "assets" / "level.glb"
PLAYGROUND = ROOT / "examples" / "playground" / "assets"
# The file each kind of thing goes in, and one of them in the level
THINGS = {"crate": "crate_0_1", "barrel": "barrel_0", "bomb": "bomb_0", "coin": "coin_0", "door": "door", "ferry": "ferry", "lift": "lift", "rail": "lift_rail_0",
          "roundabout": "spinner", "bowl": "campfire_bowl"}
SIZE = 21.0  # From the middle to each wall

COLORS = {
    "grass": (0.45, 0.6, 0.33),
    "grass_dark": (0.40, 0.55, 0.30),
    "stone": (0.72, 0.69, 0.63),
    "stone_light": (0.82, 0.79, 0.72),
    "stone_dark": (0.5, 0.48, 0.46),
    "roof": (0.62, 0.32, 0.26),
    "wood": (0.66, 0.47, 0.3),
    "wood_dark": (0.45, 0.31, 0.2),
    "metal": (0.42, 0.46, 0.52),
    "gold": (0.98, 0.78, 0.22),
    "red": (0.8, 0.24, 0.2),
    "blue": (0.26, 0.5, 0.78),
    "cream": (0.93, 0.89, 0.8),
}


# How much of each is bare metal, with everything else left matte
METALS = {"gold": 0.9, "metal": 0.7}


def to_light(shown):
    """Blender keeps colours as amounts of light rather than as they look."""
    return shown / 12.92 if shown <= 0.04045 else ((shown + 0.055) / 1.055) ** 2.4


def material(name):
    if name not in bpy.data.materials:
        made = bpy.data.materials.new(name)
        made.use_nodes = True
        made.node_tree.nodes["Principled BSDF"].inputs["Base Color"].default_value = (*map(to_light, COLORS[name]), 1.0)
        shader = made.node_tree.nodes["Principled BSDF"]
        shader.inputs["Metallic"].default_value = METALS.get(name, 0.0)
        shader.inputs["Roughness"].default_value = 0.35 if name in METALS else 0.75
    return bpy.data.materials[name]


def add_object(name, data, place, turn=0.0, **properties):
    """Every keyword is a custom property, just as they're typed in under Object Properties in Blender."""
    made = bpy.data.objects.new(name, data)
    made.location = place
    made.rotation_euler = (0.0, 0.0, math.radians(turn))
    for key, value in properties.items():
        made[key] = value
    bpy.context.scene.collection.objects.link(made)
    return made


def add_shape(name, color, place, build, turn=0.0, bevel=0.0, **properties):
    shape = bmesh.new()
    build(shape)
    if bevel > 0.0:
        bmesh.ops.bevel(shape, geom=list(shape.edges), offset=bevel, segments=1, affect="EDGES")
    bmesh.ops.recalc_face_normals(shape, faces=shape.faces)
    data = bpy.data.meshes.new(name)
    shape.to_mesh(data)
    shape.free()
    data.materials.append(material(color))
    return add_object(name, data, place, turn, **properties)


def box(size, lift=0.5):
    """Standing on its place, or around it with a lift of 0."""
    def build(shape):
        bmesh.ops.create_cube(shape, size=1.0)
        bmesh.ops.scale(shape, vec=size, verts=shape.verts)
        bmesh.ops.translate(shape, vec=(0, 0, size[2] * lift), verts=shape.verts)
    return build


def prism(points, depth):
    """An outline seen from the front, in x and z, pulled back along y."""
    def build(shape):
        front = [shape.verts.new((x, 0.0, z)) for x, z in points]
        back = [shape.verts.new((x, depth, z)) for x, z in points]
        shape.faces.new(front)
        shape.faces.new(back[::-1])
        for i in range(len(points)):
            j = (i + 1) % len(points)
            shape.faces.new((front[j], front[i], back[i], back[j]))
    return build


def cylinder(radius, height, sides=16, top=None, lift=0.5):
    def build(shape):
        bmesh.ops.create_cone(shape, cap_ends=True, segments=sides, radius1=radius, radius2=radius if top is None else top, depth=height)
        bmesh.ops.translate(shape, vec=(0, 0, height * lift), verts=shape.verts)
    return build


def add_empty(name, place, size=(0.5, 0.5, 0.5), turn=0.0, **properties):
    made = add_object(name, None, place, turn, **properties)
    made.empty_display_type = "CUBE"
    made.scale = size
    return made


def add_light(name, kind, place, color, turn=(0.0, 0.0, 0.0), **properties):
    data = bpy.data.lights.new(name, kind)
    data.color = [to_light(part) for part in color]
    made = add_object(name, data, place, **properties)
    made.rotation_euler = [math.radians(part) for part in turn]
    return made


def make_ground():
    tile = SIZE / 4
    for i in range(8):
        for j in range(8):
            place = ((i - 3.5) * tile, (j - 3.5) * tile, 0)
            add_shape(f"ground_{i}_{j}", "grass" if (i + j) % 2 else "grass_dark", place, box((tile, tile, 1.0), -0.5))
    for i in range(4):
        long = 2 * SIZE + 1.2
        place = [(0, SIZE + 0.3), (SIZE + 0.3, 0), (0, -SIZE - 0.3), (-SIZE - 0.3, 0)][i]
        add_shape(f"wall_{i}", "stone", (*place, 0), box((long, 0.6, 2.6)), turn=90.0 * i, bevel=0.04)
        add_shape(f"wall_top_{i}", "stone_light", (*place, 2.6), box((long + 0.2, 0.9, 0.25)), turn=90.0 * i, bevel=0.04)


def make_terrace():
    """A raised place with stairs and a ramp up to it, and something to ride to the tower."""
    add_shape("terrace", "stone", (0, 13, 0), box((14, 8, 3)), bevel=0.05)
    add_shape("terrace_floor", "stone_light", (0, 13, 3), box((14.3, 8.3, 0.2)), bevel=0.04)
    steps, rise, run = 16, 0.2, 0.36
    outline = [(0.0, 0.0)]
    for i in range(steps):
        outline += [(i * run, (i + 1) * rise), ((i + 1) * run, (i + 1) * rise)]
    outline += [(steps * run, 0.0)]
    # Built rising along x, so it's turned to climb towards +y
    add_shape("stairs", "stone_light", (-3.0, 8.85 - steps * run, 0), prism(outline, 2.6), turn=90.0)
    add_shape("ramp", "stone", (5.4, 8.85 - 8.2, 0), prism([(0, 0), (8.2, 3.2), (8.2, 0)], 2.6), turn=90.0)
    add_shape("too_steep", "stone_dark", (-9.4, 15.5, 0), prism([(0, 0), (2.25, 3.2), (2.25, 0)], 3.0), turn=0.0)
    for i, x in enumerate((-6.6, 6.6)):
        add_shape(f"post_{i}", "stone_dark", (x, 9.4, 3.2), box((0.5, 0.5, 1.1)), bevel=0.05)
        add_shape(f"post_top_{i}", "stone_light", (x, 9.4, 4.3), box((0.7, 0.7, 0.18)), bevel=0.04)


def make_tower():
    add_shape("tower", "stone_dark", (16, 13, 0), box((5, 5, 6)), bevel=0.06)
    add_shape("tower_floor", "stone_light", (16, 13, 6), box((5.4, 5.4, 0.2)), bevel=0.04)
    # moves needs the game to carry it: to is how far, and seconds how long each way takes
    add_shape("ferry", "wood", (8.9, 13, 3.0), box((2.6, 2.6, 0.2)), bevel=0.03, kind="platform", moves=True, to=(3.0, 0.0, 0.0), seconds=3.0, wait=1.0)
    lift = add_shape("lift", "metal", (16, 8.9, 0.02), box((2.6, 2.6, 0.18)), bevel=0.03, kind="platform", moves=True, to=(0.0, 0.0, 6.0), seconds=4.0,
                     wait=1.5, sound="lift")
    # Fixed to the lift, so it goes along with it
    for i, x in enumerate((-1.2, 1.2)):
        rail = add_shape(f"lift_rail_{i}", "gold", (x, 0, 0.18), box((0.08, 2.4, 0.9)), bevel=0.02)
        rail.parent = lift
    for i, (x, y) in enumerate(((14.0, 11.0), (18.0, 11.0), (14.0, 15.0), (18.0, 15.0))):
        add_shape(f"tower_post_{i}", "stone", (x, y, 6.2), box((0.45, 0.45, 1.0)), bevel=0.04)


def make_house():
    """Somewhere indoors, with a door that opens, for what walls do to the camera and to sounds."""
    x, y = -14.0, 2.0
    wide, deep, high = 8.0, 8.0, 3.2
    add_shape("house_back", "cream", (x - wide / 2, y, 0), box((0.3, deep, high)))
    for i, side in enumerate((-1, 1)):
        add_shape(f"house_side_{i}", "cream", (x, y + side * deep / 2, 0), box((wide + 0.3, 0.3, high)))
        add_shape(f"house_front_{i}", "cream", (x + wide / 2, y + side * 2.35, 0), box((0.3, 3.3, high)))
    add_shape("house_lintel", "cream", (x + wide / 2, y, 2.5), box((0.3, 1.4, high - 2.5)))
    add_shape("house_floor", "wood_dark", (x, y, -0.06), box((wide, deep, 0.1)))
    add_shape("house_roof", "roof", (x - wide / 2 - 0.5, y - deep / 2 - 0.5, high),
              prism([(0, 0), (wide / 2 + 0.5, 1.8), (wide + 1.0, 0)], deep + 1.0))
    add_shape("door", "wood", (x + wide / 2, y, 0), box((0.14, 1.38, 2.48)), bevel=0.02, kind="door", moves=True, to=(0.0, 1.35, 0.0), seconds=0.6)
    add_empty("door_area", (x + wide / 2, y, 1.2), (2.4, 1.2, 1.2), kind="opens", opens="door", trigger=True)
    add_shape("table", "wood", (x - 1.5, y + 2.0, 0.72), box((1.8, 1.0, 0.08)), bevel=0.02)
    for i, (dx, dy) in enumerate(((-0.8, -0.4), (0.8, -0.4), (-0.8, 0.4), (0.8, 0.4))):
        add_shape(f"table_leg_{i}", "wood_dark", (x - 1.5 + dx, y + 2.0 + dy, 0.04), box((0.1, 0.1, 0.68)))
    add_light("house_light", "POINT", (x, y, 2.7), (1.0, 0.8, 0.55), intensity=2.5, range=9.0)


def make_fire(name, place):
    add_shape(f"{name}_bowl", "metal", place, cylinder(0.32, 0.5, 10, 0.5), bevel=0.02)
    add_empty(name, (place[0], place[1], place[2] + 0.5), kind="fire")
    add_light(f"{name}_light", "POINT", (place[0], place[1], place[2] + 1.2), (1.0, 0.58, 0.25), intensity=3.5, range=9.0, flickers=True)


def make_loose_things():
    for row, count in enumerate((4, 3, 2, 1)):
        for i in range(count):
            place = (9.0 + (i - (count - 1) / 2) * 0.95, -6.0, 0.005 + row * 0.82)
            add_shape(f"crate_{row}_{i}", "wood" if (row + i) % 2 else "wood_dark", place, box((0.8, 0.8, 0.8)), bevel=0.03, mass=12.0, solid="box")
    for i in range(3):
        add_shape(f"barrel_{i}", "blue", (13.5 + (i % 2) * 0.9, -3.5 + i * 0.8, 0.005), cylinder(0.35, 1.0, 12), bevel=0.03, mass=20.0, kind="barrel")
    for i, place in enumerate(((6.0, -12.0), (13.0, -11.5), (9.5, -14.5))):
        add_shape(f"bomb_{i}", "red", (*place, 0.005), cylinder(0.38, 1.0, 12), bevel=0.04, mass=15.0, kind="bomb")
    for i, color in enumerate(("gold", "blue", "red")):
        def ball(shape):
            bmesh.ops.create_icosphere(shape, subdivisions=3, radius=0.4)
        made = add_shape(f"ball_{i}", color, (3.0 + i * 1.2, -9.0, 0.41), ball, mass=4.0, solid="ball")
        for side in made.data.polygons:
            side.use_smooth = True


def make_climbing():
    for i, height in enumerate((0.25, 0.5, 0.9, 1.4)):
        add_shape(f"block_{i}", "stone_light" if i % 2 else "stone", (-4.0 - i * 2.0, -8.0, 0), box((1.8, 1.8, height)), bevel=0.04)
    add_shape("spinner", "wood", (-12.0, -13.0, 0.02), cylinder(2.6, 0.22, 24), bevel=0.02, kind="spinner", moves=True, seconds=9.0)
    add_shape("jump_pad", "gold", (-17.0, -8.0, 0), cylinder(0.9, 0.12, 20), bevel=0.02)
    add_empty("jump_pad_area", (-17.0, -8.0, 0.5), (0.7, 0.7, 0.4), kind="jump_pad", trigger=True, up=13.0)


def make_coins():
    places = [(-1.7, 6.0, 2.6), (0.0, 14.0, 4.1), (10.4, 13.0, 4.2), (16.0, 14.5, 7.1), (-16.0, 2.0, 0.9), (-10.0, -8.0, 2.4), (-17.0, -8.0, 4.4),
              (9.0, -9.5, 0.9), (4.1, 4.5, 2.6), (-12.0, -13.0, 1.2)]

    def coin(shape):
        bmesh.ops.create_cone(shape, cap_ends=True, segments=20, radius1=0.32, radius2=0.32, depth=0.09)
        bmesh.ops.rotate(shape, matrix=mathutils.Matrix.Rotation(math.pi / 2, 3, "X"), verts=shape.verts)
    for i, place in enumerate(places):
        add_shape(f"coin_{i}", "gold", place, coin, bevel=0.02, kind="coin", trigger=True)


def export(path, chosen_only=False):
    path.parent.mkdir(parents=True, exist_ok=True)
    # extras is what keeps the custom properties
    bpy.ops.export_scene.gltf(filepath=str(path), export_format="GLB", export_extras=not chosen_only, export_lights=True, export_texcoords=False,
                              use_selection=chosen_only)
    print(f"{path.name}: {path.stat().st_size // 1024} KB")


def is_scenery(thing):
    is_part = thing.name.endswith("_bowl") or thing.parent is not None
    return thing.type == "MESH" and not thing.keys() and not is_part


def split():
    """Leaves only what never moves, with one of each other thing in a file of its own."""
    for file, name in THINGS.items():
        thing = bpy.data.objects[name].copy()
        bpy.context.scene.collection.objects.link(thing)
        thing.parent = None
        thing.location = (0.0, 0.0, 0.0)
        thing.name = file
        for key in list(thing.keys()):
            del thing[key]
        bpy.ops.object.select_all(action="DESELECT")
        thing.select_set(True)
        export(PLAYGROUND / f"{file}.glb", chosen_only=True)
        bpy.data.objects.remove(thing)
    for thing in [each for each in bpy.data.objects if not is_scenery(each)]:
        bpy.data.objects.remove(thing)
    export(PLAYGROUND / "playground.glb")


def main():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    make_ground()
    make_terrace()
    make_tower()
    make_house()
    make_fire("fire_left", (-6.6, 9.4, 4.48))
    make_fire("fire_right", (6.6, 9.4, 4.48))
    make_fire("campfire", (-4.0, -3.5, 0.0))
    make_loose_things()
    make_climbing()
    make_coins()
    add_empty("start", (0.0, -16.0, 0.02), kind="start")
    add_light("sun", "SUN", (0, 0, 20), (1.0, 0.95, 0.85), (48.0, 0.0, 130.0), intensity=0.95)

    export(WHOLE)
    if "--" in sys.argv:
        bpy.ops.wm.save_as_mainfile(filepath=str(Path(sys.argv[sys.argv.index("--") + 1]).resolve()))
    split()


main()
