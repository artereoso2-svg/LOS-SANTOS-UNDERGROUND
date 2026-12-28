"""
SU-01 NIGHTRUN procedural blockout generator.
Run in Blender 3.6+ / 4.x: blender --background --python create_su01_blockout.py

Creates a scale-aware visual blockout and separate wheel objects.
This is NOT a production-ready Chaos Vehicles skeletal mesh. Bone orientation,
wheel pivots, collision, materials, UVs and FBX import settings require review
and testing in Blender and Unreal Engine.
"""
import bpy
import math
import os
from mathutils import Vector

# Dimensions in metres. Blender units are treated as metres.
CAR_LENGTH = 4.45
CAR_WIDTH = 1.92
CAR_HEIGHT = 1.28
WHEEL_RADIUS = 0.34
WHEEL_WIDTH = 0.24
FRONT_AXLE_X = 1.35
REAR_AXLE_X = -1.32
WHEEL_Z = 0.37
TRACK_HALF = 0.79

def clear_scene():
    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete(use_global=False)
    for datablocks in (bpy.data.meshes, bpy.data.curves, bpy.data.materials, bpy.data.armatures):
        for block in list(datablocks):
            if block.users == 0:
                datablocks.remove(block)

def material(name, color, metallic=0.0, roughness=0.45):
    mat = bpy.data.materials.new(name)
    mat.diffuse_color = (*color, 1.0)
    mat.use_nodes = True
    bsdf = mat.node_tree.nodes.get("Principled BSDF")
    if bsdf:
        bsdf.inputs["Base Color"].default_value = (*color, 1.0)
        bsdf.inputs["Metallic"].default_value = metallic
        bsdf.inputs["Roughness"].default_value = roughness
    return mat

def cube_obj(name, location, scale, mat, bevel=0.0):
    bpy.ops.mesh.primitive_cube_add(size=1, location=location)
    obj = bpy.context.object
    obj.name = name
    obj.dimensions = scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    if mat:
        obj.data.materials.append(mat)
    if bevel:
        mod = obj.modifiers.new("Soft_edges", "BEVEL")
        mod.width = bevel
        mod.segments = 3
        obj.modifiers.new("Weighted_normals", "WEIGHTED_NORMAL")
    return obj

def cylinder_wheel(name, x, y, z, tire_mat, rim_mat):
    # Cylinder's local axis is Z; rotate so its axle is parallel to vehicle Y.
    bpy.ops.mesh.primitive_cylinder_add(
        vertices=48, radius=WHEEL_RADIUS, depth=WHEEL_WIDTH,
        location=(x, y, z), rotation=(math.pi / 2.0, 0, 0)
    )
    tire = bpy.context.object
    tire.name = name
    tire.data.materials.append(tire_mat)
    bevel = tire.modifiers.new("Tire_edge_rounding", "BEVEL")
    bevel.width = 0.035
    bevel.segments = 3
    tire.modifiers.new("Tire_normals", "WEIGHTED_NORMAL")

    # Decorative rim disc on the outward-facing side.
    side = 1 if y > 0 else -1
    bpy.ops.mesh.primitive_cylinder_add(
        vertices=48, radius=WHEEL_RADIUS * 0.58, depth=0.025,
        location=(x, y + side * (WHEEL_WIDTH * 0.5 + 0.014), z),
        rotation=(math.pi / 2.0, 0, 0)
    )
    rim = bpy.context.object
    rim.name = name + "_Rim"
    rim.data.materials.append(rim_mat)
    return tire, rim

def make_body(body_mat, glass_mat, trim_mat):
    # Main lower shell, nose and rear deck; intentionally simple blockout forms.
    objects = []
    objects.append(cube_obj("SU01_Body_Main", (0, 0, 0.72),
                            (3.72, 1.76, 0.58), body_mat, 0.12))
    objects.append(cube_obj("SU01_Front_Nose", (1.78, 0, 0.72),
                            (0.72, 1.72, 0.36), body_mat, 0.12))
    objects.append(cube_obj("SU01_Rear_Deck", (-1.68, 0, 0.83),
                            (0.68, 1.70, 0.38), body_mat, 0.10))
    objects.append(cube_obj("SU01_Cabin", (-0.05, 0, 1.20),
                            (1.95, 1.48, 0.74), body_mat, 0.20))
    objects.append(cube_obj("SU01_Windshield_Blockout", (0.47, 0, 1.43),
                            (0.10, 1.38, 0.48), glass_mat, 0.04))
    objects.append(cube_obj("SU01_Rear_Glass_Blockout", (-0.77, 0, 1.42),
                            (0.10, 1.36, 0.42), glass_mat, 0.04))
    objects.append(cube_obj("SU01_Front_Splitter", (2.12, 0, 0.43),
                            (0.38, 1.78, 0.09), trim_mat, 0.025))
    objects.append(cube_obj("SU01_Rear_Diffuser", (-2.03, 0, 0.43),
                            (0.30, 1.70, 0.12), trim_mat, 0.025))
    return objects

def make_armature():
    arm_data = bpy.data.armatures.new("SU01_VehicleRig")
    arm = bpy.data.objects.new("SU01_VehicleRig", arm_data)
    bpy.context.collection.objects.link(arm)
    bpy.context.view_layer.objects.active = arm
    arm.select_set(True)
    bpy.ops.object.mode_set(mode="EDIT")

    root = arm.data.edit_bones.new("Root")
    root.head = (0, 0, 0.55)
    root.tail = (0, 0, 0.95)

    wheel_specs = [
        ("Wheel_Front_Left", FRONT_AXLE_X, TRACK_HALF, WHEEL_Z),
        ("Wheel_Front_Right", FRONT_AXLE_X, -TRACK_HALF, WHEEL_Z),
        ("Wheel_Rear_Left", REAR_AXLE_X, TRACK_HALF, WHEEL_Z),
        ("Wheel_Rear_Right", REAR_AXLE_X, -TRACK_HALF, WHEEL_Z),
    ]
    for name, x, y, z in wheel_specs:
        bone = arm.data.edit_bones.new(name)
        bone.head = (x, y, z)
        # Axle runs across vehicle width (Y); validate roll after FBX import.
        bone.tail = (x, y + 0.22, z)
        bone.parent = root
    bpy.ops.object.mode_set(mode="OBJECT")
    arm.select_set(False)
    return arm

def bind_rigid_to_bone(obj, armature, bone_name):
    """Rigidly weight a blockout object to one named bone."""
    group = obj.vertex_groups.new(name=bone_name)
    if obj.data.vertices:
        group.add([v.index for v in obj.data.vertices], 1.0, "REPLACE")
    modifier = obj.modifiers.new("SU01_Armature", "ARMATURE")
    modifier.object = armature
    obj.parent = armature
    return obj

def export_fbx(armature, mesh_objects):
    """Export only the selected vehicle rig and its weighted meshes."""
    export_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "exports")
    os.makedirs(export_dir, exist_ok=True)
    filepath = os.path.join(export_dir, "SU01_NIGHTRUN_Blockout.fbx")

    bpy.ops.object.select_all(action="DESELECT")
    armature.select_set(True)
    for obj in mesh_objects:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = armature

    result = bpy.ops.export_scene.fbx(
        filepath=filepath, use_selection=True,
        object_types={"ARMATURE", "MESH"},
        apply_unit_scale=True, apply_scale_options="FBX_SCALE_UNITS",
        add_leaf_bones=False, use_armature_deform_only=False,
        bake_anim=False, use_mesh_modifiers=True,
        mesh_smooth_type="FACE", path_mode="AUTO",
    )
    if "FINISHED" not in result:
        raise RuntimeError("FBX export did not finish: " + str(result))
    print("SU-01 blockout FBX exported to: " + filepath)
    return filepath

def main():
    clear_scene()
    body_mat = material("SU01_Obsidian_Paint", (0.025, 0.035, 0.055), 0.72, 0.26)
    glass_mat = material("SU01_Tinted_Glass_Blockout", (0.025, 0.07, 0.10), 0.25, 0.18)
    tire_mat = material("SU01_Tire_Rubber", (0.012, 0.012, 0.014), 0.0, 0.82)
    rim_mat = material("SU01_Gunmetal_Rims", (0.18, 0.20, 0.23), 0.82, 0.24)
    trim_mat = material("SU01_Trim", (0.012, 0.016, 0.022), 0.45, 0.36)

    body_parts = make_body(body_mat, glass_mat, trim_mat)
    wheel_objects = []
    wheel_specs = [
        ("Wheel_Front_Left", FRONT_AXLE_X, TRACK_HALF),
        ("Wheel_Front_Right", FRONT_AXLE_X, -TRACK_HALF),
        ("Wheel_Rear_Left", REAR_AXLE_X, TRACK_HALF),
        ("Wheel_Rear_Right", REAR_AXLE_X, -TRACK_HALF),
    ]
    wheel_bindings = []
    for name, x, y in wheel_specs:
        tire, rim = cylinder_wheel(name, x, y, WHEEL_Z, tire_mat, rim_mat)
        wheel_bindings.extend([(tire, name), (rim, name)])

    # Rigid weights are an export starter, not a production suspension rig.
    armature = make_armature()
    for obj in body_parts:
        bind_rigid_to_bone(obj, armature, "Root")
    for obj, bone_name in wheel_bindings:
        bind_rigid_to_bone(obj, armature, bone_name)

    # Ground reference is separate and must not be exported with the car.
    cube_obj("SU01_Ground_Reference", (0, 0, -0.08),
             (CAR_LENGTH + 1.0, CAR_WIDTH + 1.0, 0.08), trim_mat, 0.0)

    bpy.ops.object.select_all(action="DESELECT")
    armature.select_set(True)
    for obj in body_parts + [item[0] for item in wheel_bindings]:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = armature
    export_fbx(armature, body_parts + [item[0] for item in wheel_bindings])
    print("SU-01 weighted blockout and FBX export created. Validate bone axes, pivots and import before Chaos setup.")

if __name__ == "__main__":
    main()
