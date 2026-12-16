"""Makes examples/gallery/assets/gallery.glb and its baked light, the hall that the gallery example walks around. It
runs inside Blender:

    blender --background --python tools/make_gallery.py

Levels are usually made by hand in Blender; a script just shows how every material and light is set up. Add
"-- gallery.blend" to the end to save it for opening in Blender instead. In Blender z is up.
"""
import math
import sys
from pathlib import Path

import bmesh
import bpy
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bake_light  # noqa: E402

OUT = Path(__file__).resolve().parent.parent / "examples" / "gallery" / "assets" / "gallery.glb"
PIXELS = 512
HIGH = 4.6
RANDOM = np.random.default_rng(7)


def to_light(shown):
    """Blender keeps colours as amounts of light rather than as they look."""
    return shown / 12.92 if shown <= 0.04045 else ((shown + 0.055) / 1.055) ** 2.4


def cloud(size, softness, stretch=(1.0, 1.0)):
    """Noise from 0 to 1 that repeats without a seam. More softness has larger patches."""
    y = np.fft.fftfreq(size)[:, None] * size * stretch[1]
    x = np.fft.fftfreq(size)[None, :] * size * stretch[0]
    strength = 1.0 / np.maximum(np.hypot(x, y), 1.0) ** softness
    strength[0, 0] = 0.0
    waves = np.fft.ifft2(np.fft.fft2(RANDOM.standard_normal((size, size))) * strength).real
    low, high = np.percentile(waves, (1, 99))
    return np.clip((waves - low) / (high - low), 0.0, 1.0)


def slopes(height, depth):
    """A normal map from how high each pixel is, with green pointing up."""
    across = (np.roll(height, -1, 1) - np.roll(height, 1, 1)) * depth
    up = (np.roll(height, -1, 0) - np.roll(height, 1, 0)) * depth
    normal = np.dstack([-across, -up, np.ones_like(height)])
    return normal / np.linalg.norm(normal, axis=2, keepdims=True) * 0.5 + 0.5


def mix(a, b, amount):
    return np.asarray(a) * (1.0 - amount[..., None]) + np.asarray(b) * amount[..., None]


def make_picture(name, pixels, is_color):
    height, width = pixels.shape[:2]
    made = bpy.data.images.new(name, width, height, alpha=pixels.shape[2] == 4)
    made.colorspace_settings.name = "sRGB" if is_color else "Non-Color"
    whole = pixels if pixels.shape[2] == 4 else np.dstack([pixels, np.ones((height, width))])
    made.pixels = whole.astype(np.float32).ravel()
    made.pack()
    return made


def add_material(name, color=(0.8, 0.8, 0.8), metalness=0.0, roughness=0.5, glow=0.0, colors=None, bumps=None, numbers=None, cutout=False):
    """Colours are as they look. The pictures are numpy arrays; numbers holds roughness in green and metalness in blue."""
    made = bpy.data.materials.new(name)
    made.use_nodes = True
    nodes, links = made.node_tree.nodes, made.node_tree.links
    shader = nodes["Principled BSDF"]
    light = [to_light(part) for part in color]
    shader.inputs["Base Color"].default_value = (*light, 1.0)
    shader.inputs["Metallic"].default_value = metalness
    shader.inputs["Roughness"].default_value = roughness
    if glow > 0.0:
        shader.inputs["Emission Color"].default_value = (*light, 1.0)
        shader.inputs["Emission Strength"].default_value = glow

    def add_picture(suffix, pixels, is_color):
        node = nodes.new("ShaderNodeTexImage")
        node.image = make_picture(f"{name}_{suffix}", pixels, is_color)
        return node

    if colors is not None:
        node = add_picture("color", colors, True)
        links.new(node.outputs["Color"], shader.inputs["Base Color"])
        if cutout:
            sharp = nodes.new("ShaderNodeMath")
            sharp.operation = "GREATER_THAN"
            sharp.inputs[1].default_value = 0.5
            links.new(node.outputs["Alpha"], sharp.inputs[0])
            links.new(sharp.outputs[0], shader.inputs["Alpha"])
    if bumps is not None:
        turn = nodes.new("ShaderNodeNormalMap")
        links.new(add_picture("bumps", bumps, False).outputs["Color"], turn.inputs["Color"])
        links.new(turn.outputs["Normal"], shader.inputs["Normal"])
    if numbers is not None:
        split = nodes.new("ShaderNodeSeparateColor")
        links.new(add_picture("numbers", numbers, False).outputs["Color"], split.inputs["Color"])
        links.new(split.outputs["Green"], shader.inputs["Roughness"])
        links.new(split.outputs["Blue"], shader.inputs["Metallic"])
    return made


def make_planks():
    rows, boards = 8, 2
    y, x = np.mgrid[0:PIXELS, 0:PIXELS] / PIXELS
    row = np.floor(y * rows).astype(int)
    along = (x * boards + (row % 2) * 0.5 + (row % 4) * 0.17) % boards
    board = np.floor(along).astype(int) + row * boards
    shade = RANDOM.random(rows * boards)[board]
    grain = cloud(PIXELS, 1.1, (1.6, 0.12))
    side = np.abs((y * rows) % 1.0 - 0.5) * 2.0
    end = np.abs(along % 1.0 - 0.5) * 2.0
    groove = np.clip(np.clip((side - 0.955) / 0.03, 0.0, 1.0) + np.clip((end - 0.993) / 0.005, 0.0, 1.0), 0.0, 1.0)
    colors = mix((0.50, 0.34, 0.21), (0.72, 0.53, 0.35), np.clip(grain * 0.55 + shade * 0.45, 0, 1))
    colors = mix(colors, (0.16, 0.10, 0.06), groove * 0.8)
    roughness = np.clip(0.26 + 0.16 * grain + 0.1 * shade + groove * 0.5, 0, 1)
    numbers = np.dstack([np.ones_like(x), roughness, np.zeros_like(x)])
    return add_material("planks", colors=colors, bumps=slopes(grain * 0.12 - groove, 1.4), numbers=numbers)


def make_bricks():
    rows, across = 8, 4
    y, x = np.mgrid[0:PIXELS, 0:PIXELS] / PIXELS
    row = np.floor(y * rows).astype(int)
    along = (x * across + (row % 2) * 0.5) % across
    brick = np.floor(along).astype(int) + row * across
    tall = np.abs((y * rows) % 1.0 - 0.5) * 2.0
    wide = np.abs(along % 1.0 - 0.5) * 2.0
    rough = cloud(PIXELS, 1.0)
    edge = np.maximum((tall - 0.80) / 0.14, (wide - 0.90) / 0.07) + (rough - 0.5) * 0.35
    joint = np.clip(edge, 0.0, 1.0)
    shade = RANDOM.random(rows * across)[brick]
    colors = mix((0.50, 0.23, 0.17), (0.74, 0.40, 0.29), np.clip(shade * 0.7 + rough * 0.3, 0, 1))
    colors = mix(colors, (0.68, 0.64, 0.58), joint)
    height = (1.0 - joint) * (0.85 + 0.15 * shade) + cloud(PIXELS, 0.7) * 0.16
    numbers = np.dstack([np.ones_like(x), np.clip(0.75 + 0.2 * rough, 0, 1), np.zeros_like(x)])
    return add_material("bricks", colors=colors, bumps=slopes(height, 3.0), numbers=numbers)


def make_worn_metal():
    wear = np.clip((cloud(PIXELS, 1.5) - 0.52) * 7.0, 0.0, 1.0)
    fine = cloud(PIXELS, 0.8)
    colors = mix((0.74, 0.75, 0.77), mix((0.42, 0.20, 0.10), (0.62, 0.34, 0.16), fine), wear)
    roughness = 0.24 + 0.14 * fine + wear * 0.5
    numbers = np.dstack([np.ones_like(wear), np.clip(roughness, 0, 1), 1.0 - wear])
    return add_material("worn_metal", colors=colors, bumps=slopes(wear * 0.5 + fine * wear * 0.6, 2.0), numbers=numbers)


def make_tiles():
    y, x = np.mgrid[0:PIXELS, 0:PIXELS] / PIXELS
    u, v = (x * 4) % 1.0 - 0.5, (y * 4) % 1.0 - 0.5
    edge = np.maximum(np.abs(u), np.abs(v)) * 2.0
    joint = np.clip((edge - 0.95) / 0.03, 0.0, 1.0)
    checks = (np.floor(x * 4) + np.floor(y * 4)) % 2
    veins = np.clip(1.0 - np.abs(cloud(PIXELS, 1.6) - 0.5) * 14.0, 0.0, 1.0) * 0.35
    colors = mix((0.88, 0.87, 0.84), (0.13, 0.14, 0.16), checks)
    colors = mix(colors, (0.55, 0.56, 0.58), veins)
    colors = mix(colors, (0.35, 0.34, 0.32), joint)
    dome = -np.clip((edge - 0.88) / 0.12, 0.0, 1.0) ** 2
    numbers = np.dstack([np.ones_like(x), 0.12 + joint * 0.6 + veins * 0.15, np.zeros_like(x)])
    return add_material("tiles", colors=colors, bumps=slopes(dome, 2.0), numbers=numbers)


def make_fence():
    y, x = np.mgrid[0:PIXELS, 0:PIXELS] / PIXELS
    a, b = ((x + y) * 4) % 1.0, ((x - y) * 4) % 1.0
    wire = np.maximum(np.abs(a - 0.5), np.abs(b - 0.5)) * 2.0
    solid = np.clip((wire - 0.80) / 0.06, 0.0, 1.0)
    colors = np.dstack([np.full_like(x, 0.60), np.full_like(x, 0.61), np.full_like(x, 0.63), solid])
    return add_material("fence", colors=colors, metalness=1.0, roughness=0.4, cutout=True)


def make_materials():
    make_planks()
    make_bricks()
    make_worn_metal()
    make_tiles()
    make_fence()
    add_material("plaster", (0.86, 0.84, 0.80), roughness=0.92, bumps=slopes(cloud(PIXELS, 1.0), 0.9))
    add_material("dark", (0.22, 0.23, 0.26), roughness=0.85)
    add_material("stone", (0.70, 0.69, 0.66), roughness=0.75)
    add_material("gold", (1.0, 0.86, 0.57), metalness=1.0, roughness=0.18)
    add_material("copper", (0.98, 0.76, 0.64), metalness=1.0, roughness=0.38)
    add_material("mirror", (0.96, 0.96, 0.97), metalness=1.0, roughness=0.02)
    add_material("red", (0.80, 0.06, 0.05), roughness=0.12)
    add_material("clay", (0.28, 0.45, 0.72), roughness=0.95)
    add_material("white", (0.92, 0.92, 0.92), roughness=0.35)
    add_material("grass", (0.42, 0.56, 0.30), roughness=0.95)
    add_material("neon", (1.0, 0.18, 0.52), glow=7.0)
    add_material("lamp", (0.55, 0.78, 1.0), glow=4.0)
    add_material("ember", (1.0, 0.50, 0.14), glow=6.0)


def lay_texture(mesh, metres):
    """Textures keep their size however large a wall is, seen from whichever side it faces."""
    layer = mesh.uv_layers.new(name="UVMap")
    for face in mesh.polygons:
        x, y, z = (abs(part) for part in face.normal)
        first, second = ((1, 2) if x > y and x > z else (0, 2) if y > z else (0, 1))
        for index in face.loop_indices:
            place = mesh.vertices[mesh.loops[index].vertex_index].co
            layer.data[index].uv = (place[first] / metres, place[second] / metres)


def add_object(name, mesh, place, material, turn=(0.0, 0.0, 0.0), metres=2.0, smooth=False, **properties):
    mesh.materials.append(bpy.data.materials[material])
    if not mesh.uv_layers:
        lay_texture(mesh, metres)
    if smooth:
        mesh.shade_smooth()
    made = bpy.data.objects.new(name, mesh)
    made.location = place
    made.rotation_euler = [math.radians(part) for part in turn]
    for key, value in properties.items():
        made[key] = value
    bpy.context.scene.collection.objects.link(made)
    return made


def add_box(name, low, high, material, bevel=0.0, **properties):
    """From one corner to the other, with its middle as its own place."""
    middle = [(a + b) / 2 for a, b in zip(low, high)]
    shape = bmesh.new()
    bmesh.ops.create_cube(shape, size=1.0)
    bmesh.ops.scale(shape, vec=[b - a for a, b in zip(low, high)], verts=shape.verts)
    if bevel > 0.0:
        bmesh.ops.bevel(shape, geom=list(shape.edges), offset=bevel, segments=2, affect="EDGES")
    mesh = bpy.data.meshes.new(name)
    shape.to_mesh(mesh)
    shape.free()
    return add_object(name, mesh, middle, material, **properties)


def add_ball(name, place, radius, material, **properties):
    bpy.ops.mesh.primitive_uv_sphere_add(segments=48, ring_count=24, radius=radius, calc_uvs=True)
    source = bpy.context.object
    mesh = source.data.copy()
    bpy.data.objects.remove(source)
    for each in mesh.uv_layers[0].data:
        each.uv = (each.uv[0] * 4.0, each.uv[1] * 2.0)
    return add_object(name, mesh, place, material, smooth=True, **properties)


def add_light(name, kind, place, color, intensity, turn=(0.0, 0.0, 0.0), soft=0.05, settings=None, **properties):
    """Intensity is the engine's, where 1 makes white paper look white from a metre away."""
    data = bpy.data.lights.new(name, kind)
    data.color = [to_light(part) for part in color]
    data.energy = intensity * {"SUN": math.pi, "AREA": math.pi**2}.get(kind, 4.0 * math.pi**2)
    if kind in ("POINT", "SPOT"):
        data.shadow_soft_size = soft
    for key, value in (settings or {}).items():
        setattr(data, key, value)
    made = bpy.data.objects.new(name, data)
    made.location = place
    made.rotation_euler = [math.radians(part) for part in turn]
    made["intensity"] = intensity
    for key, value in properties.items():
        made[key] = value
    bpy.context.scene.collection.objects.link(made)
    return made


def make_hall():
    add_box("floor_day", (-8, -6, -0.3), (1.5, 6, 0), "planks", metres=2.4)
    add_box("floor_night", (1.5, -6, -0.3), (8, 6, 0), "tiles", metres=2.4)
    add_box("wall_north", (-8.3, 6, 0), (1.5, 6.3, HIGH), "bricks", metres=2.0)
    add_box("wall_north_dark", (1.5, 6, 0), (8.3, 6.3, HIGH), "dark")
    add_box("wall_west", (-8.3, -6, 0), (-8, 6, HIGH), "plaster")
    add_box("wall_east", (8, -6, 0), (8.3, 6, HIGH), "dark")
    add_box("wall_south", (-8.3, -6.3, 0), (4.2, -6, HIGH), "plaster")
    add_box("wall_south_end", (6.2, -6.3, 0), (8.3, -6, HIGH), "plaster")
    add_box("wall_south_top", (4.2, -6.3, 2.7), (6.2, -6, HIGH), "plaster")
    add_box("divider", (1.4, -2.2, 0), (1.6, 6, HIGH), "plaster")
    # Around the skylight
    add_box("roof_west", (-8.3, -6.3, HIGH), (-5.6, 6.3, HIGH + 0.3), "plaster")
    add_box("roof_east", (-1.2, -6.3, HIGH), (8.3, 6.3, HIGH + 0.3), "plaster")
    add_box("roof_south", (-5.6, -6.3, HIGH), (-1.2, -1.8, HIGH + 0.3), "plaster")
    add_box("roof_north", (-5.6, 2.4, HIGH), (-1.2, 6.3, HIGH + 0.3), "plaster")
    for i in range(3):
        x = -5.6 + 4.4 * (i + 1) / 4
        add_box(f"skylight_bar_{i}", (x - 0.06, -1.8, HIGH + 0.05), (x + 0.06, 2.4, HIGH + 0.2), "dark")
    add_box("skirting_north", (-8, 5.94, 0), (1.4, 6, 0.14), "white")
    add_box("skirting_west", (-8, -6, 0), (-7.94, 5.94, 0.14), "white")
    add_box("skirting_south", (-7.94, -6, 0), (4.2, -5.94, 0.14), "white")
    add_box("outside", (-14, -14, -0.6), (14, -6.3, -0.04), "grass")


def make_exhibits():
    for i, name in enumerate(("gold", "copper", "worn_metal", "red", "clay")):
        x = -7.0 + i * 1.75
        add_box(f"stand_{name}", (x - 0.35, 4.2, 0), (x + 0.35, 4.9, 1.0), "stone", bevel=0.03)
        add_ball(f"ball_{name}", (x, 4.55, 1.4), 0.4, name, solid="ball")
    add_box("plinth", (-4.3, -0.6, 0), (-2.5, 1.2, 0.35), "stone", bevel=0.04)
    add_ball("ball_mirror", (-3.4, 0.3, 1.15), 0.8, "mirror", solid="ball", unreflected=True)
    add_box("panel_worn", (-7.98, -3.6, 0.9), (-7.9, -1.2, 3.1), "worn_metal", metres=2.4)
    add_box("fence", (-1.4, -3.43, 0), (0.6, -3.41, 2.0), "fence", metres=0.8, solid="box")
    for i, x in enumerate((-1.4, 0.6)):
        add_box(f"fence_post_{i}", (x - 0.04, -3.46, 0), (x + 0.04, -3.38, 2.1), "dark")


def make_statue():
    bpy.ops.mesh.primitive_monkey_add(size=1.5)
    head = bpy.context.object
    smoother = head.modifiers.new("Smooth", "SUBSURF")
    smoother.levels = 2
    bpy.ops.object.modifier_apply(modifier="Smooth")
    mesh = head.data.copy()
    bpy.data.objects.remove(head)
    add_box("stand_statue", (3.7, 3.3, 0), (4.7, 4.3, 0.9), "stone", bevel=0.03)
    add_object("statue", mesh, (4.2, 3.8, 1.62), "white", turn=(-8, 0, 20), smooth=True, solid="box")


def add_ring(shape, radius, thick, axis):
    start = len(shape.verts)
    for a in range(40):
        for b in range(10):
            around, across = a * math.tau / 40, b * math.tau / 10
            out = radius + thick * math.cos(across)
            place = [out * math.cos(around), out * math.sin(around), thick * math.sin(across)]
            shape.verts.new(place[-axis:] + place[:-axis] if axis else place)
    shape.verts.ensure_lookup_table()
    for a in range(40):
        for b in range(10):
            c, d = (a + 1) % 40, (b + 1) % 10
            shape.faces.new([shape.verts[start + p * 10 + q] for p, q in ((a, b), (c, b), (c, d), (a, d))])


def make_moving_things():
    shape = bmesh.new()
    for axis, radius in enumerate((0.62, 0.46, 0.30)):
        add_ring(shape, radius, 0.05, axis)
    rings = bpy.data.meshes.new("rings")
    shape.to_mesh(rings)
    shape.free()
    add_object("spinner", rings, (4.6, -1.0, 1.5), "gold", smooth=True, kind="spin", solid="none", moves=True)
    for i, (x, y, name) in enumerate(((-1.0, -1.2, "red"), (-0.4, -0.6, "clay"), (6.6, -2.6, "copper"), (6.2, -3.3, "red"))):
        add_ball(f"loose_{i}", (x, y, 0.26), 0.25, name, mass=6.0, solid="ball")
    for i, (x, y, z) in enumerate(((-6.8, -5.0, 0.01), (-6.1, -4.9, 0.01), (-6.45, -4.95, 0.62))):
        add_box(f"crate_{i}", (x - 0.3, y - 0.3, z), (x + 0.3, y + 0.3, z + 0.6), "planks", bevel=0.02, mass=12.0, metres=1.2, solid="box")


def make_lights():
    world = bpy.data.worlds.new("sky")
    bpy.context.scene.world = world
    world.use_nodes = True
    world.node_tree.nodes["Background"].inputs[0].default_value = (0.30, 0.46, 0.80, 1.0)
    world.node_tree.nodes["Background"].inputs[1].default_value = 1.8
    add_light("sun", "SUN", (0, 0, 20), (1.0, 0.95, 0.85), 7.0, (38.0, 0.0, 152.0))
    beam = {"spot_size": math.radians(46), "spot_blend": 0.35}
    add_light("spot", "SPOT", (2.4, 0.6, 4.3), (1.0, 0.93, 0.82), 16.0, (41.0, 0.0, -29.4), settings=beam, shadows=True, range=12.0)
    board = {"shape": "RECTANGLE", "size": 1.6, "size_y": 2.4}
    add_light("panel", "AREA", (6.9, 5.88, 2.3), (0.55, 0.78, 1.0), 2.6, (-90.0, 0.0, 0.0), settings=board, shadows=True, range=9.0)
    add_box("panel_front", (6.1, 5.90, 1.1), (7.7, 5.96, 3.5), "lamp", solid="none", live=True)
    add_light("lantern", "POINT", (4.6, -1.0, 1.5), (1.0, 0.62, 0.30), 2.6, shadows=True, range=7.0)
    # Blender has no tubes, so there the glowing bar does the work and this one only adds its shine in the game
    tube = add_light("neon_light", "POINT", (7.88, -1.4, 2.6), (1.0, 0.18, 0.52), 1.5, (0.0, 0.0, 90.0), shape="tube", width=3.0, size=0.03, range=7.0, baked=True)
    tube.hide_render = True
    add_box("neon", (7.9, -2.9, 2.57), (7.96, 0.1, 2.63), "neon", solid="none")
    add_ball("ember", (4.6, -1.0, 1.5), 0.09, "ember", solid="none", live=True)


def add_room(name, low, high):
    """An empty as large as a room, from whose middle its reflections are seen."""
    room = bpy.data.objects.new(name, None)
    room.empty_display_type = "CUBE"
    room.location = [(a + b) / 2 for a, b in zip(low, high)]
    room.scale = [(b - a) / 2 for a, b in zip(low, high)]
    room["room"] = True
    bpy.context.scene.collection.objects.link(room)


def add_start():
    start = bpy.data.objects.new("start", None)
    start.location = (-1.6, -5.0, 0.02)
    start["kind"] = "start"
    bpy.context.scene.collection.objects.link(start)


def main():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    make_materials()
    make_hall()
    make_exhibits()
    make_statue()
    make_moving_things()
    make_lights()
    add_room("room_day", (-8, -6, 0), (1.4, 6, HIGH))
    add_room("room_night", (1.6, -6, 0), (8, 6, HIGH))
    add_start()
    if "--" in sys.argv:
        bpy.ops.wm.save_as_mainfile(filepath=str(Path(sys.argv[sys.argv.index("--") + 1]).resolve()))
        return
    bake_light.bake_level(OUT, size=1024, samples=1024, spacing=1.4)


main()
