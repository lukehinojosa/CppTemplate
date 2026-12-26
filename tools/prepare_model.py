#!/usr/bin/env python3
"""Makes a .glb that games can read out of a file that only Blender can, such as a .blend or an .fbx:

    blender --background --factory-startup --python tools/prepare_model.py -- chest.blend chest.blend.glb

The editor runs this by itself whenever such a file in a project is saved. It leaves out what's hidden in the scene, and
applies modifiers, so the model looks as it does in Blender. Its own properties, animations and lights come along, so it can
also be a level.
"""
import os
import sys
from pathlib import Path

import bpy


def read(path):
    ending = path.suffix.lower()
    if ending == ".blend":
        bpy.ops.wm.open_mainfile(filepath=str(path), load_ui=False)
    elif ending == ".fbx":
        bpy.ops.wm.read_factory_settings(use_empty=True)
        bpy.ops.import_scene.fbx(filepath=str(path))
        name_moves(path.stem)
    else:
        sys.exit(f"Error: {path.name} isn't something this can prepare")


def name_moves(name):
    """An .fbx has them as "Armature|walk|BaseLayer", and some programs call every one the same, so the file's name says more,
    such as "person@walk"."""
    for action in bpy.data.actions:
        parts = [part for part in action.name.split("|") if part not in ("Layer0", "BaseLayer", "Base Layer")]
        move = parts[-1] if parts else name
        action.name = name.split("@")[-1] if move in ("mixamo.com", "Take 001", "Scene") else move


def has_shapes():
    return any(each.type in ("MESH", "CURVE", "SURFACE", "FONT", "META") and each.visible_get() for each in bpy.context.scene.objects)


def draw_bones():
    """A file with only animations gets a stick figure, as games need something that's moved. The editor knows it by the
    material's name."""
    for armature in [each for each in bpy.context.scene.objects if each.type == "ARMATURE"]:
        corners, faces, parts = [], [], []
        for bone in armature.data.bones:
            way = bone.tail_local - bone.head_local
            side = way.orthogonal().normalized() * way.length * 0.1
            other = way.cross(side).normalized() * side.length
            first = len(corners)
            middle = bone.head_local + way * 0.2
            corners += [bone.head_local, middle + side, middle + other, middle - side, middle - other, bone.tail_local]
            for a, b in ((1, 2), (2, 3), (3, 4), (4, 1)):
                faces += [(first, first + b, first + a), (first + 5, first + a, first + b)]
            parts.append((bone.name, range(first, first + 6)))
        mesh = bpy.data.meshes.new("bones")
        mesh.from_pydata(corners, [], faces)
        mesh.materials.append(bpy.data.materials.new("only moves"))
        figure = bpy.data.objects.new("bones", mesh)
        for name, numbers in parts:
            figure.vertex_groups.new(name=name).add(list(numbers), 1.0, "REPLACE")
        figure.modifiers.new("bones", "ARMATURE").object = armature
        figure.parent = armature
        bpy.context.scene.collection.objects.link(figure)


def describe_lights():
    """Panel lights have no room in a .glb, so they bring along properties that the engine knows, as in bake_light.py."""
    for lamp in (each for each in bpy.context.scene.objects if each.type == "LIGHT" and each.data.type == "AREA"):
        data = lamp.data
        lamp["shape"] = "panel"
        lamp["width"] = data.size * lamp.scale.x
        lamp["height"] = (data.size_y if data.shape in ("RECTANGLE", "ELLIPSE") else data.size) * lamp.scale.y
        for name, part in zip(("red", "green", "blue"), data.color):
            lamp[name] = part


def write(path):
    wanted = {
        "export_format": "GLB",
        "export_extras": True,
        "export_lights": True,
        "export_apply": True,
        "use_visible": True,
        "export_cameras": False,
    }
    known = bpy.ops.export_scene.gltf.get_rna_type().properties.keys()  # Older ones lack some
    bpy.ops.export_scene.gltf(filepath=str(path), **{name: value for name, value in wanted.items() if name in known})


def main():
    source, out = (Path(each).resolve() for each in sys.argv[sys.argv.index("--") + 1:][:2])
    read(source)
    if not has_shapes() and bpy.data.actions:
        draw_bones()
    if not has_shapes():
        sys.exit(f"Error: there's nothing to see in {source.name}")
    describe_lights()
    # Written beside where it goes and then put there at once, so that nothing reads half of it
    part = out.with_name(out.stem + ".part.glb")
    write(part)
    os.replace(part, out)
    print(f"Prepared {out.name}")


if __name__ == "__main__":
    try:
        main()
    except Exception as problem:  # Blender would otherwise say that all went well
        print(f"Error: {problem}")
        sys.exit(1)
