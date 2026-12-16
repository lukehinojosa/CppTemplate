#!/usr/bin/env python3
"""Exports a Blender file as a level and works out its baked light, which the engine then loads by itself:

    blender --background level.blend --python tools/bake_light.py -- assets/level.glb [--size 1024] [--samples 512]

Next to the .glb it writes level.light.png, the light on everything that never moves, and level.light.bin, the light in
the air for what does, and for small round things. Baked light is what bounces around and what comes from the sky and from glowing things. Lights
still shine live unless they have the property "baked". Bake again after moving things or lights. Options:

    --size 1024     how many pixels the picture is each way
    --samples 512   more is smoother but slower
    --spacing 1.5   metres between the places where the light in the air is measured
    --export-only   the .glb on its own, such as to try a level out before baking it

Blender is used as it is, so this needs no add-ons. Only what the export leaves out is added: panel lights, which are
Blender's area lights, get properties the engine knows.
"""
import argparse
import math
import struct
import sys
from pathlib import Path

import bmesh
import bpy
import mathutils
import numpy as np
from bpy_extras import bmesh_utils

BAKED = "Baked"
PROBE_SIZE = 0.02
SMALL = 2.5  # Metres
PROBE_PIXELS = 4
MOVING = ("mass", "moves", "trigger", "hidden")
# Towards +x, -x, +y, -y, +z and -z as the engine has them, where y is up
FACES = [(1, 0, 0), (-1, 0, 0), (0, 0, 1), (0, 0, -1), (0, -1, 0), (0, 1, 0)]


def is_still(thing):
    """Whether it's scenery: the light on anything that moves would be wrong as soon as it did."""
    chain = [thing]
    while chain[-1].parent is not None:
        chain.append(chain[-1].parent)
    return thing.type == "MESH" and not any(each.get(name) for each in chain for name in MOVING) and not thing.get("live")


def is_pictured(thing):
    """Small round things would show seams, so they're lit from the air as moving ones are. "pictured" overrules that."""
    if "pictured" in thing:
        return bool(thing["pictured"])
    smooth = sum(face.use_smooth for face in thing.data.polygons)
    return smooth * 2 < len(thing.data.polygons) or max(thing.dimensions) > SMALL


def describe_lights():
    """Gives area lights the properties that the engine reads, as a .glb has no room for them otherwise."""
    for lamp in (each for each in bpy.context.scene.objects if each.type == "LIGHT" and each.data.type == "AREA"):
        data = lamp.data
        lamp["shape"] = "panel"
        lamp["width"] = data.size * lamp.scale.x
        lamp["height"] = (data.size_y if data.shape in ("RECTANGLE", "ELLIPSE") else data.size) * lamp.scale.y
        for name, part in zip(("red", "green", "blue"), data.color):
            lamp[name] = part
        if "intensity" not in lamp:
            lamp["intensity"] = data.energy / math.pi**2


def export(out):
    out.parent.mkdir(parents=True, exist_ok=True)
    bpy.ops.export_scene.gltf(filepath=str(out), export_format="GLB", export_extras=True, export_lights=True, export_apply=True)
    print(f"{out.name}: {out.stat().st_size // 1024} KB")


def use_graphics_card(scene):
    settings = bpy.context.preferences.addons["cycles"].preferences
    for kind in ("OPTIX", "CUDA", "HIP", "ONEAPI", "METAL"):
        try:
            settings.compute_device_type = kind
            settings.get_devices()
        except TypeError:
            continue
        found = [device for device in settings.devices if device.type == kind]
        if found:
            for device in settings.devices:
                device.use = device in found
            scene.cycles.device = "GPU"
            print(f"Baking on {found[0].name}")
            return
    print("Baking on the processor, which takes much longer")


def unwrap(things, size):
    """Lays every face out flat on one picture without any overlaps."""
    bpy.ops.object.select_all(action="DESELECT")
    for thing in things:
        if thing.data.users > 1:
            thing.data = thing.data.copy()
        layers = thing.data.uv_layers
        if not layers:
            layers.new(name="UVMap")
        if BAKED not in layers:
            layers.new(name=BAKED)
        layers.active = layers[BAKED]
        thing.select_set(True)
    bpy.context.view_layer.objects.active = things[0]
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.smart_project(angle_limit=math.radians(60), island_margin=0.0, scale_to_bounds=False)
    bpy.ops.uv.select_all(action="SELECT")
    bpy.ops.uv.average_islands_scale()
    bpy.ops.object.mode_set(mode="OBJECT")
    pack(size)
    widen_slivers(things, size)
    pack(size)
    for thing in things:
        thing.data.uv_layers.active = thing.data.uv_layers[0]


def widen_slivers(things, size):
    """Faces thinner than a pixel of the picture would miss out on the light, so they get a few pixels of their own."""
    least = 2.5 / size
    for thing in things:
        shape = bmesh.new()
        shape.from_mesh(thing.data)
        layer = shape.loops.layers.uv[BAKED]
        for island in bmesh_utils.bmesh_linked_uv_islands(shape, layer):
            loops = [loop for face in island for loop in face.loops]
            places = np.array([loop[layer].uv for loop in loops])
            low, high = places.min(0), places.max(0)
            wide = np.maximum(high - low, 1e-7)
            if min(wide) < least:
                places = (places - low) * np.maximum(least / wide, 1.0) + low
                for loop, place in zip(loops, places):
                    loop[layer].uv = place
        shape.to_mesh(thing.data)
        shape.free()


def pack(size):
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.select_all(action="SELECT")
    bpy.ops.uv.pack_islands(margin_method="FRACTION", margin=3.0 / size, rotate=True, shape_method="AABB")
    bpy.ops.object.mode_set(mode="OBJECT")


def point_at(materials, picture):
    """Baking goes into whichever picture is selected in each material."""
    for each in materials:
        each.use_nodes = True
        # Bumps are much finer than the picture, so they'd only make it grainy, and Blender gives metal no light at all
        for link in [link for link in each.node_tree.links if link.to_socket.name in ("Normal", "Metallic")]:
            each.node_tree.links.remove(link)
        for shader in (each for each in each.node_tree.nodes if each.type == "BSDF_PRINCIPLED"):
            shader.inputs["Metallic"].default_value = 0.0
        node = each.node_tree.nodes.get("BakeInto") or each.node_tree.nodes.new("ShaderNodeTexImage")
        node.name = "BakeInto"
        node.image = picture
        each.node_tree.nodes.active = node


def bake(things, picture, layer, passes):
    bpy.ops.object.select_all(action="DESELECT")
    for thing in things:
        thing.data.uv_layers.active = thing.data.uv_layers[layer]
        thing.select_set(True)
    bpy.context.view_layer.objects.active = things[0]
    bpy.ops.object.bake(type="DIFFUSE", pass_filter=passes, margin=0, use_clear=True)
    return np.array(picture.pixels[:], dtype=np.float32).reshape(picture.size[1], picture.size[0], 4)


def bake_both(things, picture, layer):
    """What bounces from every light, and then what arrives straight from the sky, glowing things and baked lights."""
    lamps = [each for each in bpy.context.scene.objects if each.type == "LIGHT"]
    bounced = bake(things, picture, layer, {"INDIRECT"})
    live = [lamp for lamp in lamps if not lamp.get("baked") and not lamp.hide_render]
    for lamp in live:
        lamp.hide_render = True
    straight = bake(things, picture, layer, {"DIRECT"})
    for lamp in live:
        lamp.hide_render = False
    return bounced[:, :, :3] + straight[:, :, :3], bounced[:, :, 3] > 0.5


def soften(light, used):
    """Hides the last of the noise without mixing faces, then spreads each face's edge out over the gaps."""
    def average(source, mask, weights):
        total = np.zeros_like(source)
        count = np.zeros(mask.shape, np.float32)
        for (y, x), weight in weights.items():
            total += np.roll(source * mask[..., None], (y, x), (0, 1)) * weight
            count += np.roll(mask.astype(np.float32), (y, x), (0, 1)) * weight
        return total / np.maximum(count, 1e-6)[..., None], count > 0

    near = {(y, x): math.exp(-(x * x + y * y) / 2.0) for y in range(-1, 2) for x in range(-1, 2)}
    smooth, _ = average(np.log1p(light * 8.0), used, near)
    light = np.where(used[..., None], np.expm1(smooth) / 8.0, light)
    for _ in range(6):
        spread, reached = average(light, used, {key: 1.0 for key in near})
        light = np.where(used[..., None], light, spread)
        used = used | reached
    return light


def save_picture(light, used, out):
    """Squares keep the dark parts smooth in only 8 bits, and a little noise hides the steps."""
    brightest = max(float(np.percentile(light[used], 99.9)) * 1.05, 0.01)
    kept = np.sqrt(np.clip(light / brightest, 0.0, 1.0)) * 255.0
    noise = np.random.default_rng(1).random(kept.shape[:2])[..., None] - 0.5
    kept = np.round(np.clip(kept + noise * 0.8, 0.0, 255.0)) / 255.0
    picture = bpy.data.images.new("Saved", light.shape[1], light.shape[0], alpha=False)
    picture.colorspace_settings.name = "Non-Color"
    picture.pixels = np.dstack([kept, np.ones(kept.shape[:2])]).astype(np.float32).ravel()
    picture.filepath_raw = str(out)
    picture.file_format = "PNG"
    picture.save()
    print(f"{out.name}: {out.stat().st_size // 1024} KB, up to {brightest:.2f} bright")
    return brightest


def lay_out_cubes(places):
    """Every side of every tiny cube gets a square of its own on the picture."""
    across = math.ceil(math.sqrt(len(places) * 6))
    square = [(-1, -1), (1, -1), (1, 1), (-1, 1)]
    corners, faces, layout = [], [], []
    for place in places:
        for way in (np.array(each, float) for each in FACES):
            side = np.roll(np.abs(way), 1)
            other = np.cross(way, side)
            cell = len(faces)
            faces.append(tuple(range(len(corners), len(corners) + 4)))
            corners += [tuple(place + (way + side * a + other * b) * PROBE_SIZE / 2) for a, b in square]
            layout += [(((cell % across) + (a + 1) / 2) / across, ((cell // across) + (b + 1) / 2) / across) for a, b in square]
    mesh = bpy.data.meshes.new("Air")
    mesh.from_pydata(corners, [], faces)
    mesh.uv_layers.new(name=BAKED).data.foreach_set("uv", np.array(layout, np.float32).ravel())
    return mesh, across


def measure_air(things, spacing):
    """Fills the level's box with tiny cubes, and gives the light on each of their sides."""
    corners = np.array([thing.matrix_world @ mathutils.Vector(corner) for thing in things for corner in thing.bound_box])
    lowest, highest = corners.min(0) + 0.15, corners.max(0) - 0.15
    counts = np.maximum(np.ceil((highest - lowest) / spacing).astype(int) + 1, 2)
    step = (highest - lowest) / (counts - 1)
    places = [lowest + step * (x, y, z) for z in range(counts[2]) for y in range(counts[1]) for x in range(counts[0])]
    good = find_open(places)
    mesh, across = lay_out_cubes(places)
    air = bpy.data.objects.new("Air", mesh)
    bpy.context.scene.collection.objects.link(air)
    # So the cubes don't shade each other or the level
    air.visible_diffuse = air.visible_glossy = air.visible_shadow = False
    white = bpy.data.materials.new("Air")
    mesh.materials.append(white)
    size = across * PROBE_PIXELS
    picture = bpy.data.images.new("Air", size, size, float_buffer=True)
    point_at([white], picture)
    light, _ = bake_both([air], picture, BAKED)
    cells = light.reshape(across, PROBE_PIXELS, across, PROBE_PIXELS, 3).mean((1, 3)).reshape(-1, 3)[: len(places) * 6]
    grid = cells.reshape(counts[2], counts[1], counts[0], 6, 3)
    bpy.data.objects.remove(air)
    return lowest, step, counts, fill_buried(grid, good.reshape(counts[2], counts[1], counts[0]))


def find_open(places):
    """Inside something solid, rays mostly meet the backs of faces."""
    scene, graph = bpy.context.scene, bpy.context.evaluated_depsgraph_get()
    good = []
    for place in places:
        backs = 0
        for way in map(mathutils.Vector, FACES):
            hit, _, normal, _, _, _ = scene.ray_cast(graph, mathutils.Vector(place), way)
            backs += hit and normal.dot(way) > 0.0
        good.append(backs < 3)
    return np.array(good)


def fill_buried(grid, good):
    """Places inside walls are dark, and would darken whatever comes near, so they copy their neighbours."""
    for _ in range(max(good.shape)):
        if good.all():
            break
        total, weight = np.zeros_like(grid), np.zeros(good.shape, np.float32)
        padded, known = np.pad(grid * good[..., None, None], ((1, 1),) * 3 + ((0, 0),) * 2), np.pad(good.astype(np.float32), 1)
        for axis in range(3):
            for way in (-1, 1):
                total += np.roll(padded, way, axis)[1:-1, 1:-1, 1:-1]
                weight += np.roll(known, way, axis)[1:-1, 1:-1, 1:-1]
        fillable = ~good & (weight > 0)
        grid[fillable] = (total / np.maximum(weight, 1)[..., None, None])[fillable]
        good = good | fillable
    return grid


def save_air(out, brightest, lowest, step, counts, grid):
    """In the engine's directions, where y is up: x, then z the other way round, then y."""
    grid = grid[:, ::-1]
    start = (lowest[0], lowest[2], -(lowest[1] + step[1] * (counts[1] - 1)))
    with open(out, "wb") as file:
        file.write(b"LGT1" + struct.pack("<f", brightest))
        file.write(struct.pack("<3f", *start) + struct.pack("<3f", step[0], step[2], step[1]))
        file.write(struct.pack("<3i", counts[0], counts[2], counts[1]))
        file.write(grid.astype("<f4").tobytes())
    print(f"{out.name}: {out.stat().st_size // 1024} KB, {counts[0]} x {counts[1]} x {counts[2]} places")


def bake_level(out, size=1024, samples=512, spacing=1.5):
    scene = bpy.context.scene
    describe_lights()
    still = [thing for thing in scene.objects if is_still(thing)]
    if not still:
        sys.exit("There's nothing in this file that stays put, so there's nothing to bake")
    pictured = [thing for thing in still if is_pictured(thing)] or still
    unwrap(pictured, size)
    export(out)
    scene.render.engine = "CYCLES"
    use_graphics_card(scene)
    scene.cycles.samples = samples
    scene.cycles.max_bounces = scene.cycles.diffuse_bounces = 8
    # Moving things would leave their shadows behind
    for thing in scene.objects:
        thing.hide_render = thing.hide_render or (thing.type == "MESH" and thing not in still)
    picture = bpy.data.images.new("Light", size, size, alpha=True, float_buffer=True)
    for thing in pictured:
        if not thing.data.materials:
            thing.data.materials.append(bpy.data.materials.new("Plain"))
    point_at({slot.material for thing in pictured for slot in thing.material_slots if slot.material}, picture)
    light, used = bake_both(pictured, picture, BAKED)
    print(f"{used.mean():.0%} of the picture is in use")
    brightest = save_picture(soften(light, used), used, out.with_suffix(".light.png"))
    save_air(out.with_suffix(".light.bin"), brightest, *measure_air(still, spacing))


def main():
    parser = argparse.ArgumentParser(prog="bake_light.py")
    parser.add_argument("out", type=Path)
    parser.add_argument("--size", type=int, default=1024)
    parser.add_argument("--samples", type=int, default=512)
    parser.add_argument("--spacing", type=float, default=1.5)
    parser.add_argument("--export-only", action="store_true")
    options = parser.parse_args(sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else ["--help"])
    out = options.out.resolve()
    if options.export_only:
        describe_lights()
        export(out)
    else:
        bake_level(out, options.size, options.samples, options.spacing)


if __name__ == "__main__":
    main()
