"""
BASS-X2 — Procedural 3D Hardware UI Generator for Blender 4.x
Generates:
  - bg_panel.png          (2400x1440 @2x HiDPI 3D hardware faceplate with walnut wood cheeks,
                           brushed anodized aluminum chassis, recessed module bays, smoked-glass
                           OLED bezel, stereo meter well, and hex mounting screws)
  - knob_large_strip.png  (61-frame vertical filmstrip, 128x128 per frame: Moog-style fluted hero knob)
  - knob_medium_strip.png (61-frame vertical filmstrip, 96x96 per frame: precision knurled metal knob)
  - knob_fx_strip.png     (61-frame vertical filmstrip, 96x96 per frame: bronze/copper accented FX knob)
  - toggle_off.png / toggle_on.png (64x96: chrome bat-handle hardware toggle switch)
  - pad_<fx>_off.png / pad_<fx>_on.png (112x56: MPC-style backlit silicone rubber pads)
  - bass_x2_ui.blend      (Saved master Blender scene for future editing)

Usage:
  blender --background --python assets/blender/generate_ui.py
"""

import bpy
import bmesh
import math
import os
import sys
from mathutils import Vector, Euler

try:
    from PIL import Image
except ImportError:
    Image = None

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
OUT_DIR = os.path.abspath(os.path.join(SCRIPT_DIR, "..", "ui"))
TMP_DIR = os.path.join(OUT_DIR, "_frames_tmp")
os.makedirs(OUT_DIR, exist_ok=True)
os.makedirs(TMP_DIR, exist_ok=True)

# Logical UI dimensions: 1200 x 720 -> Blender world: 12.0 x 7.2 units (100 px = 1.0 unit)
UI_W = 1200.0
UI_H = 720.0
SCALE = 100.0


def px_to_world(x, y):
    return ((x - UI_W * 0.5) / SCALE, (UI_H * 0.5 - y) / SCALE)


def rect_to_world(x, y, w, h):
    cx, cy = px_to_world(x + w * 0.5, y + h * 0.5)
    return (cx, cy, w / SCALE, h / SCALE)


def clear_scene():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    scene.cycles.device = "CPU"
    scene.cycles.use_adaptive_sampling = True
    scene.cycles.adaptive_threshold = 0.02
    scene.cycles.max_bounces = 6
    scene.cycles.diffuse_bounces = 3
    scene.cycles.glossy_bounces = 4
    scene.cycles.transmission_bounces = 2
    scene.cycles.transparent_max_bounces = 4
    # Enable OpenImageDenoise if compiled into this Blender build
    try:
        scene.cycles.use_denoising = True
        scene.cycles.denoiser = "OPENIMAGEDENOISE"
    except Exception:
        scene.cycles.use_denoising = False

    scene.view_settings.view_transform = "AgX" if "AgX" in [
        i.identifier for i in scene.view_settings.bl_rna.properties["view_transform"].enum_items
    ] else "Filmic"
    try:
        scene.view_settings.look = "AgX - Medium High Contrast" if scene.view_settings.view_transform == "AgX" else "Medium High Contrast"
    except Exception:
        pass
    scene.view_settings.exposure = 0.15

    scene.render.image_settings.file_format = "PNG"
    scene.render.image_settings.color_mode = "RGBA"
    scene.render.image_settings.color_depth = "8"
    scene.render.image_settings.compression = 15
    return scene


def set_bsdf_input(bsdf, names, value):
    if isinstance(names, str):
        names = [names]
    for n in names:
        if n in bsdf.inputs:
            bsdf.inputs[n].default_value = value
            return bsdf.inputs[n]
    return None


def get_bsdf_input(bsdf, names):
    if isinstance(names, str):
        names = [names]
    for n in names:
        if n in bsdf.inputs:
            return bsdf.inputs[n]
    return None


def make_world(strength=0.35):
    world = bpy.data.worlds.new("StudioWorld")
    bpy.context.scene.world = world
    world.use_nodes = True
    nt = world.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputWorld")
    bg = nt.nodes.new("ShaderNodeBackground")
    bg.inputs["Color"].default_value = (0.18, 0.20, 0.24, 1.0)
    bg.inputs["Strength"].default_value = strength
    nt.links.new(bg.outputs["Background"], out.inputs["Surface"])


def add_area_light(name, loc, rot_deg, energy, size, size_y=None, color=(1.0, 1.0, 1.0)):
    ld = bpy.data.lights.new(name, type="AREA")
    ld.energy = energy
    ld.color = color
    ld.shape = "RECTANGLE" if size_y is not None else "SQUARE"
    ld.size = size
    if size_y is not None:
        ld.size_y = size_y
    obj = bpy.data.objects.new(name, ld)
    obj.location = loc
    obj.rotation_euler = tuple(math.radians(a) for a in rot_deg)
    bpy.context.collection.objects.link(obj)
    return obj


def add_ortho_camera(name, loc, ortho_scale):
    cd = bpy.data.cameras.new(name)
    cd.type = "ORTHO"
    cd.ortho_scale = ortho_scale
    cd.clip_start = 0.05
    cd.clip_end = 100.0
    obj = bpy.data.objects.new(name, cd)
    obj.location = loc
    obj.rotation_euler = (0.0, 0.0, 0.0)
    bpy.context.collection.objects.link(obj)
    bpy.context.scene.camera = obj
    return obj


# ============================================================================
# PROCEDURAL MATERIALS
# ============================================================================

def mat_walnut_wood():
    mat = bpy.data.materials.new("WalnutWood")
    mat.use_nodes = True
    nt = mat.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    bsdf = nt.nodes.new("ShaderNodeBsdfPrincipled")

    texcoord = nt.nodes.new("ShaderNodeTexCoord")
    mapping = nt.nodes.new("ShaderNodeMapping")
    mapping.inputs["Scale"].default_value = (14.0, 1.8, 3.0)

    noise1 = nt.nodes.new("ShaderNodeTexNoise")
    noise1.inputs["Scale"].default_value = 3.5
    noise1.inputs["Detail"].default_value = 8.0
    noise1.inputs["Roughness"].default_value = 0.65
    noise1.inputs["Distortion"].default_value = 1.6

    wave = nt.nodes.new("ShaderNodeTexWave")
    wave.wave_type = "BANDS"
    wave.bands_direction = "X"
    wave.wave_profile = "SIN"
    wave.inputs["Scale"].default_value = 2.6
    wave.inputs["Distortion"].default_value = 6.5
    wave.inputs["Detail"].default_value = 6.0
    wave.inputs["Detail Roughness"].default_value = 0.6

    mix_grain = nt.nodes.new("ShaderNodeMix")
    mix_grain.data_type = "FLOAT"
    mix_grain.inputs["Factor"].default_value = 0.45

    ramp = nt.nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.elements[0].position = 0.15
    ramp.color_ramp.elements[0].color = (0.045, 0.018, 0.008, 1.0)
    e1 = ramp.color_ramp.elements.new(0.52)
    e1.color = (0.145, 0.062, 0.025, 1.0)
    ramp.color_ramp.elements[1].position = 0.88
    ramp.color_ramp.elements[1].color = (0.24, 0.115, 0.048, 1.0)

    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.06
    bump.inputs["Distance"].default_value = 0.005

    nt.links.new(texcoord.outputs["Object"], mapping.inputs["Vector"])
    nt.links.new(mapping.outputs["Vector"], noise1.inputs["Vector"])
    nt.links.new(mapping.outputs["Vector"], wave.inputs["Vector"])
    nt.links.new(wave.outputs["Fac"], mix_grain.inputs["A"])
    nt.links.new(noise1.outputs["Fac"], mix_grain.inputs["B"])
    nt.links.new(mix_grain.outputs["Result"], ramp.inputs["Fac"])
    nt.links.new(ramp.outputs["Color"], bsdf.inputs["Base Color"])
    nt.links.new(mix_grain.outputs["Result"], bump.inputs["Height"])
    nt.links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])

    set_bsdf_input(bsdf, "Roughness", 0.34)
    set_bsdf_input(bsdf, ["Coat Weight", "Clearcoat"], 0.30)
    set_bsdf_input(bsdf, ["Coat Roughness", "Clearcoat Roughness"], 0.22)
    nt.links.new(bsdf.outputs["BSDF"], out.inputs["Surface"])
    return mat


def mat_brushed_metal(name, base_col=(0.055, 0.060, 0.072, 1.0), metallic=0.88,
                      rough_min=0.26, rough_max=0.38, brush_scale=(12.0, 220.0, 12.0), bump_str=0.035):
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    nt = mat.node_tree
    nt.nodes.clear()
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    bsdf = nt.nodes.new("ShaderNodeBsdfPrincipled")

    texcoord = nt.nodes.new("ShaderNodeTexCoord")
    mapping = nt.nodes.new("ShaderNodeMapping")
    mapping.inputs["Scale"].default_value = brush_scale

    noise = nt.nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value = 4.0
    noise.inputs["Detail"].default_value = 8.0
    noise.inputs["Roughness"].default_value = 0.6

    # Color variation subtle
    col_ramp = nt.nodes.new("ShaderNodeValToRGB")
    col_ramp.color_ramp.elements[0].color = tuple(c * 0.88 for c in base_col[:3]) + (1.0,)
    col_ramp.color_ramp.elements[1].color = tuple(min(1.0, c * 1.14) for c in base_col[:3]) + (1.0,)

    # Roughness variation
    r_map = nt.nodes.new("ShaderNodeMapRange")
    r_map.inputs["From Min"].default_value = 0.2
    r_map.inputs["From Max"].default_value = 0.8
    r_map.inputs["To Min"].default_value = rough_min
    r_map.inputs["To Max"].default_value = rough_max

    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = bump_str
    bump.inputs["Distance"].default_value = 0.002

    nt.links.new(texcoord.outputs["Object"], mapping.inputs["Vector"])
    nt.links.new(mapping.outputs["Vector"], noise.inputs["Vector"])
    nt.links.new(noise.outputs["Fac"], col_ramp.inputs["Fac"])
    nt.links.new(noise.outputs["Fac"], r_map.inputs["Value"])
    nt.links.new(noise.outputs["Fac"], bump.inputs["Height"])
    nt.links.new(col_ramp.outputs["Color"], bsdf.inputs["Base Color"])
    nt.links.new(r_map.outputs["Result"], bsdf.inputs["Roughness"])
    nt.links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])

    set_bsdf_input(bsdf, "Metallic", metallic)
    nt.links.new(bsdf.outputs["BSDF"], out.inputs["Surface"])
    return mat


def mat_solid_pbr(name, color, metallic=0.0, roughness=0.35, coat=0.0,
                  emission_color=None, emission_strength=0.0):
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    bsdf.inputs["Base Color"].default_value = color
    set_bsdf_input(bsdf, "Metallic", metallic)
    set_bsdf_input(bsdf, "Roughness", roughness)
    if coat > 0.0:
        set_bsdf_input(bsdf, ["Coat Weight", "Clearcoat"], coat)
        set_bsdf_input(bsdf, ["Coat Roughness", "Clearcoat Roughness"], 0.12)
    if emission_color is not None and emission_strength > 0.0:
        set_bsdf_input(bsdf, ["Emission Color", "Emission"], emission_color)
        set_bsdf_input(bsdf, "Emission Strength", emission_strength)
    return mat


def mat_smoked_glass():
    mat = bpy.data.materials.new("SmokedGlass")
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    bsdf.inputs["Base Color"].default_value = (0.008, 0.011, 0.014, 1.0)
    set_bsdf_input(bsdf, "Metallic", 0.05)
    set_bsdf_input(bsdf, "Roughness", 0.055)
    set_bsdf_input(bsdf, ["Specular IOR Level", "Specular"], 0.85)
    set_bsdf_input(bsdf, ["Coat Weight", "Clearcoat"], 1.0)
    set_bsdf_input(bsdf, ["Coat Roughness", "Clearcoat Roughness"], 0.03)
    return mat


# ============================================================================
# MESH BUILDERS
# ============================================================================

def add_beveled_box(name, loc, size, bevel_width=0.025, bevel_segments=4, mat=None):
    mesh = bpy.data.meshes.new(name)
    bm = bmesh.new()
    bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= size[0]
        v.co.y *= size[1]
        v.co.z *= size[2]
    bmesh.ops.bevel(
        bm,
        geom=bm.edges[:],
        offset=bevel_width,
        segments=bevel_segments,
        profile=0.5,
        affect="EDGES",
    )
    bm.to_mesh(mesh)
    bm.free()
    for p in mesh.polygons:
        p.use_smooth = True
    obj = bpy.data.objects.new(name, mesh)
    obj.location = loc
    if mat:
        obj.data.materials.append(mat)
    bpy.context.collection.objects.link(obj)
    return obj


def add_recessed_bay_frame(name, x, y, w, h, z_surface, recess_depth, frame_thick,
                           mat_frame, mat_inner, mat_accent=None, header_h=24.0):
    """Builds a real 3D recessed bay pocket with beveled surround frame, dark recessed
    inner backing, and a subtle brushed-bronze header strip accent."""
    cx, cy, bw, bh = rect_to_world(x, y, w, h)
    # Recessed inner backplate
    add_beveled_box(
        f"{name}_Inner",
        (cx, cy, z_surface - recess_depth - 0.015),
        (bw - frame_thick * 0.6, bh - frame_thick * 0.6, 0.03),
        bevel_width=0.008,
        bevel_segments=2,
        mat=mat_inner,
    )
    # 4 raised beveled border rails forming a crisp 3D pocket lip
    rail_z = z_surface - recess_depth * 0.45
    rail_h = recess_depth + 0.028
    # Top rail
    add_beveled_box(
        f"{name}_Top",
        (cx, cy + bh * 0.5 - frame_thick * 0.5, rail_z),
        (bw, frame_thick, rail_h),
        bevel_width=0.010,
        bevel_segments=3,
        mat=mat_frame,
    )
    # Bottom rail
    add_beveled_box(
        f"{name}_Bot",
        (cx, cy - bh * 0.5 + frame_thick * 0.5, rail_z),
        (bw, frame_thick, rail_h),
        bevel_width=0.010,
        bevel_segments=3,
        mat=mat_frame,
    )
    # Left rail
    add_beveled_box(
        f"{name}_Left",
        (cx - bw * 0.5 + frame_thick * 0.5, cy, rail_z),
        (frame_thick, bh - frame_thick * 1.6, rail_h),
        bevel_width=0.010,
        bevel_segments=3,
        mat=mat_frame,
    )
    # Right rail
    add_beveled_box(
        f"{name}_Right",
        (cx + bw * 0.5 - frame_thick * 0.5, cy, rail_z),
        (frame_thick, bh - frame_thick * 1.6, rail_h),
        bevel_width=0.010,
        bevel_segments=3,
        mat=mat_frame,
    )

    # Subtle header band inside the bay (for module title)
    if header_h > 0 and mat_accent is not None:
        hh = header_h / SCALE
        add_beveled_box(
            f"{name}_HeaderBar",
            (cx, cy + bh * 0.5 - frame_thick - hh * 0.5, z_surface - recess_depth + 0.004),
            (bw - frame_thick * 2.1, hh, 0.012),
            bevel_width=0.004,
            bevel_segments=2,
            mat=mat_frame,
        )
        # Thin gold/bronze hairline underneath header bar
        add_beveled_box(
            f"{name}_HeaderLine",
            (cx, cy + bh * 0.5 - frame_thick - hh - 0.006, z_surface - recess_depth + 0.006),
            (bw - frame_thick * 2.2, 0.014, 0.008),
            bevel_width=0.002,
            bevel_segments=2,
            mat=mat_accent,
        )


def add_hex_screw(name, px, py, z_surface, mat_steel, mat_dark):
    cx, cy = px_to_world(px, py)
    # Countersunk dark washer ring
    bpy.ops.mesh.primitive_cylinder_add(vertices=32, radius=0.072, depth=0.018, location=(cx, cy, z_surface + 0.006))
    washer = bpy.context.active_object
    washer.name = f"{name}_Washer"
    washer.data.materials.append(mat_dark)

    # Rounded button-head screw cap
    bpy.ops.mesh.primitive_uv_sphere_add(segments=28, ring_count=14, radius=0.058, location=(cx, cy, z_surface + 0.008))
    head = bpy.context.active_object
    head.name = f"{name}_Head"
    head.scale = (1.0, 1.0, 0.42)
    bpy.ops.object.shade_smooth()
    head.data.materials.append(mat_steel)

    # Recessed dark hex socket
    bpy.ops.mesh.primitive_cylinder_add(vertices=6, radius=0.028, depth=0.018, location=(cx, cy, z_surface + 0.026))
    sock = bpy.context.active_object
    sock.name = f"{name}_Hex"
    sock.rotation_euler = (0, 0, math.radians(15))
    sock.data.materials.append(mat_dark)


# ============================================================================
# 1. RENDER MAIN FACEPLATE (bg_panel.png)
# ============================================================================

def build_and_render_faceplate():
    print("[BASS-X2 Blender] Building 3D Hardware Faceplate...")
    scene = clear_scene()
    make_world(strength=0.30)

    # Materials
    m_wood = mat_walnut_wood()
    m_chassis = mat_brushed_metal(
        "BrushedChassis", base_col=(0.052, 0.056, 0.066, 1.0),
        metallic=0.86, rough_min=0.28, rough_max=0.40,
        brush_scale=(6.0, 180.0, 6.0), bump_str=0.032,
    )
    m_bay_inner = mat_brushed_metal(
        "BayInner", base_col=(0.017, 0.019, 0.025, 1.0),
        metallic=0.58, rough_min=0.44, rough_max=0.54,
        brush_scale=(10.0, 140.0, 10.0), bump_str=0.020,
    )
    m_bay_frame = mat_brushed_metal(
        "BayFrame", base_col=(0.075, 0.080, 0.094, 1.0),
        metallic=0.90, rough_min=0.22, rough_max=0.32,
        brush_scale=(14.0, 200.0, 14.0), bump_str=0.02,
    )
    m_header_bg = mat_brushed_metal(
        "HeaderPlate", base_col=(0.036, 0.039, 0.047, 1.0),
        metallic=0.85, rough_min=0.25, rough_max=0.34,
        brush_scale=(8.0, 220.0, 8.0), bump_str=0.025,
    )
    m_bronze = mat_brushed_metal(
        "BrushedBronze", base_col=(0.56, 0.35, 0.14, 1.0),
        metallic=0.95, rough_min=0.18, rough_max=0.26,
        brush_scale=(8.0, 120.0, 8.0), bump_str=0.015,
    )
    m_copper = mat_brushed_metal(
        "AccentCopper", base_col=(0.48, 0.24, 0.11, 1.0),
        metallic=0.94, rough_min=0.20, rough_max=0.28,
        brush_scale=(8.0, 120.0, 8.0), bump_str=0.015,
    )
    m_steel = mat_brushed_metal(
        "MachinedSteel", base_col=(0.52, 0.54, 0.58, 1.0),
        metallic=0.96, rough_min=0.16, rough_max=0.24,
        brush_scale=(20.0, 20.0, 20.0), bump_str=0.015,
    )
    m_dark_socket = mat_solid_pbr("DarkSocket", (0.012, 0.012, 0.015, 1.0), metallic=0.4, roughness=0.55)
    m_glass = mat_smoked_glass()

    # Main brushed aluminum faceplate slab sits BELOW recessed bay floors (top at z = 0.10)
    # Outer chassis surface around bays sits at z_top = 0.16 via raised frame + bay borders
    z_floor = 0.10
    z_top = 0.165
    add_beveled_box("ChassisBase", (0.0, 0.0, 0.0), (11.34, 7.20, z_floor * 2.0),
                    bevel_width=0.025, bevel_segments=3, mat=m_chassis)

    # Raised chassis deck strips (top/bottom margins and vertical gutters between bays)
    add_beveled_box("TopDeck", (0.0, 3.55, z_floor + 0.032), (11.30, 0.12, 0.068), bevel_width=0.012, bevel_segments=2, mat=m_chassis)
    add_beveled_box("BotDeck", (0.0, -3.49, z_floor + 0.032), (11.30, 0.24, 0.068), bevel_width=0.012, bevel_segments=2, mat=m_chassis)
    # Mid horizontal deck rails between Header/Row1 and Row1/Row2
    r1x, r1y, r1w, r1h = rect_to_world(34, 92, 1132, 14)
    add_beveled_box("HeaderDividerDeck", (r1x, r1y, z_floor + 0.032), (r1w, r1h, 0.068), bevel_width=0.010, bevel_segments=2, mat=m_chassis)
    r2x, r2y, r2w, r2h = rect_to_world(34, 410, 1132, 16)
    add_beveled_box("MidDividerDeck", (r2x, r2y, z_floor + 0.032), (r2w, r2h, 0.068), bevel_width=0.010, bevel_segments=2, mat=m_chassis)

    # Top header recessed channel (x=46..1154, y=10..94)
    hcx, hcy, hbw, hbh = rect_to_world(46, 10, 1108, 84)
    add_beveled_box("HeaderRecess", (hcx, hcy, z_floor + 0.016), (hbw, hbh, 0.032),
                    bevel_width=0.010, bevel_segments=3, mat=m_header_bg)

    # Warm bronze horizontal divider accent strip between Header and Row 1 (y=96..99)
    dcx, dcy, dbw, dbh = rect_to_world(44, 96.5, 1112, 4.0)
    add_beveled_box("HeaderAccentRail", (dcx, dcy, z_top + 0.012), (dbw, dbh, 0.022),
                    bevel_width=0.006, bevel_segments=2, mat=m_bronze)

    # Warm bronze subtle divider between Row 1 and Row 2 (y=416..419)
    dcx2, dcy2, dbw2, dbh2 = rect_to_world(44, 416.5, 1112, 3.5)
    add_beveled_box("MidAccentRail", (dcx2, dcy2, z_top + 0.010), (dbw2, dbh2, 0.018),
                    bevel_width=0.005, bevel_segments=2, mat=m_bronze)

    # Recessed Smoked-Glass OLED/LCD Screen Bezel (x=305..875, y=16..88)
    add_recessed_bay_frame(
        "OledScreen", 305, 16, 570, 72,
        z_surface=z_top + 0.022, recess_depth=0.055, frame_thick=0.052,
        mat_frame=m_bay_frame, mat_inner=m_glass, mat_accent=None, header_h=0.0,
    )

    # Left Brand Emblem Plate (x=54..294, y=16..88)
    bcx, bcy, bbw, bbh = rect_to_world(54, 16, 240, 72)
    add_beveled_box("BrandPlate", (bcx, bcy, z_floor + 0.044), (bbw, bbh, 0.045),
                    bevel_width=0.014, bevel_segments=3, mat=m_bay_inner)
    add_beveled_box("BrandTrimTop", (bcx, bcy + bbh * 0.43, z_floor + 0.068), (bbw - 0.14, 0.022, 0.010),
                    bevel_width=0.004, bevel_segments=2, mat=m_bronze)
    add_beveled_box("BrandTrimBot", (bcx, bcy - bbh * 0.43, z_floor + 0.068), (bbw - 0.14, 0.014, 0.008),
                    bevel_width=0.003, bevel_segments=2, mat=m_bronze)

    # Right Performance + Stereo Meter Bezel (x=886..1146, y=16..88)
    add_recessed_bay_frame(
        "TopRightBay", 886, 16, 260, 72,
        z_surface=z_top + 0.014, recess_depth=0.042, frame_thick=0.036,
        mat_frame=m_bay_frame, mat_inner=m_bay_inner, mat_accent=None, header_h=0.0,
    )
    # Meter glass well on far right of TopRightBay (x=1092..1138, y=22..82)
    add_recessed_bay_frame(
        "MeterWell", 1092, 22, 46, 60,
        z_surface=z_top + 0.018, recess_depth=0.032, frame_thick=0.026,
        mat_frame=m_bay_frame, mat_inner=m_glass, mat_accent=None, header_h=0.0,
    )

    # ---- ROW 1 MODULE BAYS (y=104..412, h=308) ----
    add_recessed_bay_frame(
        "Bay1_OscSub", 46, 104, 410, 308,
        z_surface=z_top + 0.015, recess_depth=0.048, frame_thick=0.044,
        mat_frame=m_bay_frame, mat_inner=m_bay_inner, mat_accent=m_bronze, header_h=24.0,
    )
    # Subtle internal horizontal divider grooves inside Bay 1 (separating OSC1, OSC2, SUB)
    for div_y in (222.0, 314.0):
        gx, gy, gw, gh = rect_to_world(56, div_y, 390, 2.2)
        add_beveled_box(f"Bay1_Div_{int(div_y)}", (gx, gy, z_top - 0.031), (gw, gh, 0.010),
                        bevel_width=0.002, bevel_segments=1, mat=m_bay_frame)

    add_recessed_bay_frame(
        "Bay2_Filter", 466, 104, 340, 308,
        z_surface=z_top + 0.015, recess_depth=0.048, frame_thick=0.044,
        mat_frame=m_bay_frame, mat_inner=m_bay_inner, mat_accent=m_bronze, header_h=24.0,
    )
    gx, gy, gw, gh = rect_to_world(476, 282, 320, 2.2)
    add_beveled_box("Bay2_Div", (gx, gy, z_top - 0.031), (gw, gh, 0.010),
                    bevel_width=0.002, bevel_segments=1, mat=m_bay_frame)

    add_recessed_bay_frame(
        "Bay3_EnvLfo", 816, 104, 338, 308,
        z_surface=z_top + 0.015, recess_depth=0.048, frame_thick=0.044,
        mat_frame=m_bay_frame, mat_inner=m_bay_inner, mat_accent=m_bronze, header_h=24.0,
    )
    for div_y in (222.0, 314.0):
        gx, gy, gw, gh = rect_to_world(826, div_y, 318, 2.2)
        add_beveled_box(f"Bay3_Div_{int(div_y)}", (gx, gy, z_top - 0.031), (gw, gh, 0.010),
                        bevel_width=0.002, bevel_segments=1, mat=m_bay_frame)

    # ---- ROW 2 FX & MASTER BAYS (y=424..698, h=274) ----
    fx_bays = [
        ("Bay4_Saturation", 46, 232, m_copper),
        ("Bay5_Distortion", 288, 232, m_copper),
        ("Bay6_Chorus", 530, 232, m_bronze),
        ("Bay7_Phaser", 772, 232, m_bronze),
        ("Bay8_Master", 1014, 140, m_bronze),
    ]
    for bname, bx, bw, accent_mat in fx_bays:
        add_recessed_bay_frame(
            bname, bx, 424, bw, 274,
            z_surface=z_top + 0.015, recess_depth=0.048, frame_thick=0.044,
            mat_frame=m_bay_frame, mat_inner=m_bay_inner, mat_accent=accent_mat, header_h=24.0,
        )

    # ---- WALNUT WOOD SIDE CHEEKS (proud of aluminum chassis -> real 3D cast shadows!) ----
    lw_cx, lw_cy, lw_w, lw_h = rect_to_world(0, 0, 35, 720)
    rw_cx, rw_cy, rw_w, rw_h = rect_to_world(1165, 0, 35, 720)
    add_beveled_box("WoodCheekLeft", (lw_cx, lw_cy, 0.08), (lw_w, lw_h + 0.04, 0.44),
                    bevel_width=0.055, bevel_segments=5, mat=m_wood)
    add_beveled_box("WoodCheekRight", (rw_cx, rw_cy, 0.08), (rw_w, rw_h + 0.04, 0.44),
                    bevel_width=0.055, bevel_segments=5, mat=m_wood)

    add_beveled_box("LeftWoodTrim", (lw_cx + lw_w * 0.5 + 0.015, 0.0, z_top + 0.012),
                    (0.028, 7.16, 0.025), bevel_width=0.005, bevel_segments=2, mat=m_bronze)
    add_beveled_box("RightWoodTrim", (rw_cx - rw_w * 0.5 - 0.015, 0.0, z_top + 0.012),
                    (0.028, 7.16, 0.025), bevel_width=0.005, bevel_segments=2, mat=m_bronze)

    # ---- CHASSIS HEX SCREWS ----
    screw_coords = [
        (46, 709), (282, 709), (600, 709), (918, 709), (1154, 709),
        (46, 5), (1154, 5),
    ]
    for idx, (sx, sy) in enumerate(screw_coords):
        add_hex_screw(f"Screw_{idx}", sx, sy, z_top, m_steel, m_dark_socket)

    # ---- BALANCED STUDIO 3-POINT LIGHTING (no specular hotspot glare on left bay!) ----
    add_area_light("KeyLight", (-4.8, 7.5, 9.5), (38, -26, 0), energy=1250.0, size=10.0, size_y=7.0,
                   color=(1.0, 0.94, 0.86))
    add_area_light("FillLight", (6.2, 4.5, 9.0), (26, 34, 0), energy=650.0, size=10.0, size_y=7.0,
                   color=(0.86, 0.92, 1.0))
    add_area_light("RimLight", (2.5, -7.8, 4.2), (-56, 15, 0), energy=420.0, size=11.0, size_y=2.5,
                   color=(1.0, 0.84, 0.65))
    add_area_light("GlassSheen", (-0.8, 5.2, 7.0), (30, -10, 12), energy=150.0, size=6.0, size_y=0.9,
                   color=(0.94, 0.97, 1.0))

    # Camera looking straight down at faceplate (ortho_scale = 12.0 covers full width 12.0 x 7.2)
    add_ortho_camera("FaceplateCam", (0.0, 0.0, 10.0), ortho_scale=12.0)

    # Save master .blend file before rendering
    blend_path = os.path.join(SCRIPT_DIR, "bass_x2_ui.blend")
    bpy.ops.wm.save_as_mainfile(filepath=blend_path)
    print(f"[BASS-X2 Blender] Saved scene to {blend_path}")

    # Render @2x HiDPI (2400 x 1440)
    scene.render.resolution_x = 2400
    scene.render.resolution_y = 1440
    scene.render.resolution_percentage = 100
    scene.render.film_transparent = False
    scene.cycles.samples = 48
    out_path = os.path.join(OUT_DIR, "bg_panel.png")
    scene.render.filepath = out_path
    bpy.ops.render.render(write_still=True)
    print(f"[BASS-X2 Blender] Rendered {out_path}")


# ============================================================================
# 2. RENDER 3D ROTARY KNOB FILMSTRIPS (61 FRAMES EACH, SHADOW CATCHER)
# ============================================================================

def create_shadow_catcher_plane(size=6.0):
    bpy.ops.mesh.primitive_plane_add(size=size, location=(0, 0, 0))
    plane = bpy.context.active_object
    plane.name = "ShadowCatcher"
    plane.is_shadow_catcher = True
    mat = mat_solid_pbr("CatcherMat", (0.04, 0.04, 0.05, 1.0), roughness=0.5)
    plane.data.materials.append(mat)
    return plane


def make_fluted_hero_knob():
    """Moog-inspired sculpted fluted Bakelite hero knob with brushed silver aluminum top cap,
    brass skirt collar, and glowing warm-amber indicator bar."""
    root = bpy.data.objects.new("KnobRoot", None)
    bpy.context.collection.objects.link(root)

    m_bakelite = mat_solid_pbr("Bakelite", (0.022, 0.023, 0.027, 1.0), metallic=0.05, roughness=0.22, coat=0.45)
    m_silver = mat_brushed_metal("SilverCap", (0.68, 0.70, 0.74, 1.0), metallic=0.96, rough_min=0.14, rough_max=0.22,
                                 brush_scale=(60.0, 60.0, 60.0), bump_str=0.015)
    m_brass = mat_brushed_metal("BrassCollar", (0.66, 0.45, 0.16, 1.0), metallic=0.96, rough_min=0.16, rough_max=0.24)
    m_pointer = mat_solid_pbr("AmberPointer", (1.0, 0.65, 0.12, 1.0), metallic=0.0, roughness=0.2,
                              emission_color=(1.0, 0.56, 0.10, 1.0), emission_strength=2.6)

    # Flared skirt base
    bpy.ops.mesh.primitive_cone_add(vertices=64, radius1=0.76, radius2=0.66, depth=0.14, location=(0, 0, 0.07))
    skirt = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    skirt.data.materials.append(m_bakelite)
    skirt.parent = root

    # Machined brass collar ring
    bpy.ops.mesh.primitive_torus_add(major_segments=64, minor_segments=16, major_radius=0.665, minor_radius=0.028,
                                     location=(0, 0, 0.14))
    collar = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    collar.data.materials.append(m_brass)
    collar.parent = root

    # Main fluted knob body (12 sculpted grip flutes built procedurally via bmesh)
    mesh = bpy.data.meshes.new("FlutedBody")
    bm = bmesh.new()
    segs = 96
    rings = [
        (0.14, 0.63, 0.045),
        (0.32, 0.60, 0.055),
        (0.54, 0.56, 0.052),
        (0.64, 0.52, 0.028),
        (0.68, 0.48, 0.000),
    ]
    ring_verts = []
    for z, r_base, flute_amp in rings:
        verts = []
        for i in range(segs):
            ang = 2.0 * math.pi * i / segs
            flute = flute_amp * math.cos(10.0 * ang)
            r = r_base + flute
            verts.append(bm.verts.new((r * math.cos(ang), r * math.sin(ang), z)))
        ring_verts.append(verts)
    for ri in range(len(ring_verts) - 1):
        r0, r1 = ring_verts[ri], ring_verts[ri + 1]
        for i in range(segs):
            ni = (i + 1) % segs
            bm.faces.new((r0[i], r0[ni], r1[ni], r1[i]))
    bm.faces.new(ring_verts[-1])
    bm.to_mesh(mesh)
    bm.free()
    for p in mesh.polygons:
        p.use_smooth = True
    body = bpy.data.objects.new("FlutedBody", mesh)
    body.data.materials.append(m_bakelite)
    bpy.context.collection.objects.link(body)
    body.parent = root

    # Brushed aluminum top disc cap
    bpy.ops.mesh.primitive_cylinder_add(vertices=64, radius=0.45, depth=0.06, location=(0, 0, 0.68))
    cap = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    mod = cap.modifiers.new("Bevel", "BEVEL")
    mod.width = 0.025
    mod.segments = 4
    cap.data.materials.append(m_silver)
    cap.parent = root

    # Pointer bar aligned to +Y (12 o'clock = 0 deg)
    ptr = add_beveled_box("PointerBar", (0.0, 0.30, 0.715), (0.072, 0.42, 0.042),
                          bevel_width=0.012, bevel_segments=3, mat=m_pointer)
    ptr.parent = root

    # Outer skirt indicator tick on the flared base too
    tick = add_beveled_box("SkirtTick", (0.0, 0.65, 0.145), (0.055, 0.14, 0.045),
                           bevel_width=0.008, bevel_segments=2, mat=m_pointer)
    tick.parent = root

    return root


def make_knurled_knob(style="medium"):
    """Precision knurled dark aluminum encoder knob (style='medium') or copper/bronze
    accented studio FX knob (style='fx')."""
    root = bpy.data.objects.new(f"KnobRoot_{style}", None)
    bpy.context.collection.objects.link(root)

    if style == "fx":
        m_body = mat_brushed_metal("FxKnobBody", (0.085, 0.052, 0.036, 1.0), metallic=0.88,
                                   rough_min=0.24, rough_max=0.34, brush_scale=(30, 30, 30))
        m_chamfer = mat_brushed_metal("FxKnobRing", (0.72, 0.42, 0.16, 1.0), metallic=0.96,
                                      rough_min=0.14, rough_max=0.22)
        m_top = mat_brushed_metal("FxKnobTop", (0.055, 0.036, 0.028, 1.0), metallic=0.78,
                                  rough_min=0.28, rough_max=0.38)
        m_ptr = mat_solid_pbr("FxPointer", (1.0, 0.74, 0.25, 1.0), roughness=0.2,
                              emission_color=(1.0, 0.68, 0.18, 1.0), emission_strength=2.2)
    else:
        m_body = mat_brushed_metal("MedKnobBody", (0.042, 0.045, 0.052, 1.0), metallic=0.86,
                                   rough_min=0.26, rough_max=0.36, brush_scale=(30, 30, 30))
        m_chamfer = mat_brushed_metal("MedKnobRing", (0.58, 0.60, 0.65, 1.0), metallic=0.96,
                                      rough_min=0.14, rough_max=0.22)
        m_top = mat_brushed_metal("MedKnobTop", (0.032, 0.035, 0.042, 1.0), metallic=0.80,
                                  rough_min=0.30, rough_max=0.40)
        m_ptr = mat_solid_pbr("MedPointer", (0.96, 0.91, 0.82, 1.0), roughness=0.18,
                              emission_color=(1.0, 0.92, 0.76, 1.0), emission_strength=1.4)

    # Base shadow skirt
    bpy.ops.mesh.primitive_cylinder_add(vertices=64, radius=0.72, depth=0.09, location=(0, 0, 0.045))
    base = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    base.data.materials.append(m_body)
    base.parent = root

    # Knurled grip cylinder (32 fine knurl ridges)
    mesh = bpy.data.meshes.new("KnurledGrip")
    bm = bmesh.new()
    segs = 128
    rings = [
        (0.08, 0.67, 0.022),
        (0.46, 0.65, 0.024),
        (0.54, 0.62, 0.010),
    ]
    rv = []
    for z, rb, amp in rings:
        verts = []
        for i in range(segs):
            ang = 2.0 * math.pi * i / segs
            r = rb + amp * math.cos(32.0 * ang)
            verts.append(bm.verts.new((r * math.cos(ang), r * math.sin(ang), z)))
        rv.append(verts)
    for ri in range(len(rv) - 1):
        r0, r1 = rv[ri], rv[ri + 1]
        for i in range(segs):
            ni = (i + 1) % segs
            bm.faces.new((r0[i], r0[ni], r1[ni], r1[i]))
    bm.faces.new(rv[-1])
    bm.to_mesh(mesh)
    bm.free()
    for p in mesh.polygons:
        p.use_smooth = True
    grip = bpy.data.objects.new("KnurledGrip", mesh)
    grip.data.materials.append(m_body)
    bpy.context.collection.objects.link(grip)
    grip.parent = root

    # Machined chamfer accent torus ring
    bpy.ops.mesh.primitive_torus_add(major_segments=64, minor_segments=16, major_radius=0.585, minor_radius=0.040,
                                     location=(0, 0, 0.545))
    ring = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    ring.data.materials.append(m_chamfer)
    ring.parent = root

    # Recessed satin top cap
    bpy.ops.mesh.primitive_cylinder_add(vertices=64, radius=0.54, depth=0.05, location=(0, 0, 0.56))
    top = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    top.data.materials.append(m_top)
    top.parent = root

    # Crisp indicator bar
    ptr = add_beveled_box("Indicator", (0.0, 0.31, 0.595), (0.088, 0.44, 0.040),
                          bevel_width=0.012, bevel_segments=3, mat=m_ptr)
    ptr.parent = root

    return root


def render_knob_filmstrip(knob_name, build_fn, frame_size, num_frames=61, samples=28):
    print(f"[BASS-X2 Blender] Rendering {knob_name} filmstrip ({num_frames} frames @ {frame_size}x{frame_size})...")
    scene = clear_scene()
    make_world(strength=0.42)
    scene.render.film_transparent = True
    scene.render.resolution_x = frame_size
    scene.render.resolution_y = frame_size
    scene.cycles.samples = samples

    create_shadow_catcher_plane(size=5.0)
    root = build_fn()

    # Dedicated studio lights matching the faceplate lighting direction (top-left key!)
    add_area_light("KKey", (-2.6, 2.8, 3.8), (36, -34, 0), energy=260.0, size=2.4, color=(1.0, 0.95, 0.88))
    add_area_light("KFill", (3.0, 1.2, 3.2), (18, 42, 0), energy=105.0, size=3.0, color=(0.82, 0.90, 1.0))
    add_area_light("KRim", (1.6, -3.0, 1.6), (-56, 22, 0), energy=85.0, size=2.6, color=(1.0, 0.85, 0.68))

    # Ortho scale 1.90 leaves generous room around radius ~0.76 for soft directional shadow!
    add_ortho_camera("KnobCam", (0.06, -0.06, 5.0), ortho_scale=1.94)

    frame_paths = []
    for i in range(num_frames):
        t = i / float(num_frames - 1)
        # Rotate from +135 deg (7:30 o'clock, min) to -135 deg (4:30 o'clock, max) around Z
        angle_deg = 135.0 - t * 270.0
        root.rotation_euler = (0.0, 0.0, math.radians(angle_deg))
        fp = os.path.join(TMP_DIR, f"{knob_name}_{i:03d}.png")
        scene.render.filepath = fp
        bpy.ops.render.render(write_still=True)
        frame_paths.append(fp)

    # Stitch vertical filmstrip with PIL
    strip = Image.new("RGBA", (frame_size, frame_size * num_frames), (0, 0, 0, 0))
    for i, fp in enumerate(frame_paths):
        im = Image.open(fp).convert("RGBA")
        strip.paste(im, (0, i * frame_size))
        os.remove(fp)

    out_path = os.path.join(OUT_DIR, f"{knob_name}_strip.png")
    strip.save(out_path, optimize=True)
    print(f"[BASS-X2 Blender] Saved filmstrip {out_path} ({strip.size[0]}x{strip.size[1]})")


# ============================================================================
# 3. RENDER 3D CHROME HARDWARE TOGGLE SWITCHES (toggle_off.png, toggle_on.png)
# ============================================================================

def render_toggle_switches():
    print("[BASS-X2 Blender] Rendering 3D Chrome Toggle Switches...")
    scene = clear_scene()
    make_world(strength=0.45)
    scene.render.film_transparent = True
    scene.render.resolution_x = 64
    scene.render.resolution_y = 96
    scene.cycles.samples = 36

    create_shadow_catcher_plane(size=5.0)

    m_chrome = mat_brushed_metal("Chrome", (0.78, 0.80, 0.84, 1.0), metallic=0.98,
                                 rough_min=0.06, rough_max=0.12, brush_scale=(40, 40, 40), bump_str=0.008)
    m_nut = mat_brushed_metal("HexNut", (0.64, 0.66, 0.70, 1.0), metallic=0.95,
                              rough_min=0.16, rough_max=0.22)
    m_cavity = mat_solid_pbr("Cavity", (0.01, 0.01, 0.012, 1.0), metallic=0.3, roughness=0.5)

    # Base washer
    bpy.ops.mesh.primitive_cylinder_add(vertices=48, radius=0.44, depth=0.05, location=(0, 0, 0.025))
    w = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    w.data.materials.append(m_nut)

    # Hex mounting nut
    bpy.ops.mesh.primitive_cylinder_add(vertices=6, radius=0.38, depth=0.14, location=(0, 0, 0.11))
    nut = bpy.context.active_object
    mod = nut.modifiers.new("Bevel", "BEVEL")
    mod.width = 0.02
    mod.segments = 3
    nut.data.materials.append(m_nut)

    # Threaded collar & dark inner cavity
    bpy.ops.mesh.primitive_cylinder_add(vertices=36, radius=0.25, depth=0.12, location=(0, 0, 0.21))
    col = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    col.data.materials.append(m_chrome)

    bpy.ops.mesh.primitive_cylinder_add(vertices=32, radius=0.19, depth=0.06, location=(0, 0, 0.255))
    cav = bpy.context.active_object
    cav.data.materials.append(m_cavity)

    # Pivot empty for bat handle
    pivot = bpy.data.objects.new("BatPivot", None)
    pivot.location = (0, 0, 0.22)
    bpy.context.collection.objects.link(pivot)

    # Bat handle shaft + rounded tip
    bpy.ops.mesh.primitive_cone_add(vertices=36, radius1=0.08, radius2=0.16, depth=0.68, location=(0, 0, 0.34))
    shaft = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    shaft.data.materials.append(m_chrome)
    shaft.parent = pivot

    bpy.ops.mesh.primitive_uv_sphere_add(segments=32, ring_count=16, radius=0.16, location=(0, 0, 0.68))
    tip = bpy.context.active_object
    bpy.ops.object.shade_smooth()
    tip.data.materials.append(m_chrome)
    tip.parent = pivot

    add_area_light("TKey", (-2.2, 2.5, 3.6), (36, -34, 0), energy=260.0, size=2.4, color=(1.0, 0.96, 0.90))
    add_area_light("TFill", (2.6, -1.5, 3.2), (-20, 42, 0), energy=120.0, size=3.0, color=(0.82, 0.90, 1.0))

    add_ortho_camera("ToggleCam", (0.04, 0.0, 5.0), ortho_scale=1.65)

    for state, tilt_x in [("off", 36.0), ("on", -36.0)]:
        pivot.rotation_euler = (math.radians(tilt_x), 0.0, 0.0)
        out_path = os.path.join(OUT_DIR, f"toggle_{state}.png")
        scene.render.filepath = out_path
        bpy.ops.render.render(write_still=True)
        print(f"[BASS-X2 Blender] Rendered {out_path}")


# ============================================================================
# 4. RENDER 3D MPC-STYLE BACKLIT RUBBER PADS (SAT / DIST / CHORUS / PHASER)
# ============================================================================

def render_fx_pads():
    print("[BASS-X2 Blender] Rendering 3D MPC-style Backlit FX Pads...")
    pad_specs = [
        ("sat", (1.0, 0.42, 0.02, 1.0)),      # Deep Vintage Amber
        ("dist", (1.0, 0.07, 0.02, 1.0)),     # Deep Crimson-Red
        ("chorus", (0.02, 0.72, 0.66, 1.0)),  # Rich Juno Teal
        ("phaser", (0.62, 0.10, 1.0, 1.0)),   # Rich Funk Violet
    ]

    for pad_id, glow_col in pad_specs:
        for state in ("off", "on"):
            scene = clear_scene()
            make_world(strength=0.35)
            scene.render.film_transparent = True
            scene.render.resolution_x = 128
            scene.render.resolution_y = 64
            scene.cycles.samples = 32

            create_shadow_catcher_plane(size=5.0)
            m_bezel = mat_brushed_metal("PadBezel", (0.03, 0.032, 0.038, 1.0), metallic=0.85,
                                        rough_min=0.26, rough_max=0.34)
            if state == "on":
                base = (glow_col[0] * 0.28, glow_col[1] * 0.28, glow_col[2] * 0.28, 1.0)
                m_pad = mat_solid_pbr(
                    f"Pad_{pad_id}_On", base, metallic=0.0, roughness=0.36, coat=0.25,
                    emission_color=glow_col, emission_strength=1.05,
                )
            else:
                m_pad = mat_solid_pbr(
                    f"Pad_{pad_id}_Off", (0.045, 0.048, 0.056, 1.0), metallic=0.0, roughness=0.46, coat=0.08,
                )

            # Outer recessed metal bezel
            add_beveled_box("Bezel", (0, 0, 0.05), (1.82, 0.82, 0.10),
                            bevel_width=0.035, bevel_segments=3, mat=m_bezel)
            # Soft rubber pad sticking slightly proud (depressed slightly when ON!)
            pad_z = 0.12 if state == "off" else 0.10
            add_beveled_box("RubberPad", (0, 0, pad_z), (1.64, 0.64, 0.14),
                            bevel_width=0.055, bevel_segments=4, mat=m_pad)

            add_area_light("PKey", (-2.0, 2.2, 3.4), (35, -35, 0), energy=220.0, size=2.4, color=(1.0, 0.96, 0.90))
            add_area_light("PFill", (2.2, -1.6, 2.8), (-25, 38, 0), energy=90.0, size=2.6, color=(0.82, 0.90, 1.0))

            add_ortho_camera("PadCam", (0.0, 0.0, 4.5), ortho_scale=2.04)

            out_path = os.path.join(OUT_DIR, f"pad_{pad_id}_{state}.png")
            scene.render.filepath = out_path
            bpy.ops.render.render(write_still=True)
            print(f"[BASS-X2 Blender] Rendered {out_path}")


def main():
    argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    only = set(argv) if argv else {"faceplate", "knobs", "toggles", "pads"}

    if "faceplate" in only:
        build_and_render_faceplate()
    if "knobs" in only:
        render_knob_filmstrip("knob_large", make_fluted_hero_knob, frame_size=128, num_frames=61, samples=24)
        render_knob_filmstrip("knob_medium", lambda: make_knurled_knob("medium"), frame_size=96, num_frames=61, samples=22)
        render_knob_filmstrip("knob_fx", lambda: make_knurled_knob("fx"), frame_size=96, num_frames=61, samples=22)
    if "toggles" in only:
        render_toggle_switches()
    if "pads" in only:
        render_fx_pads()
    try:
        os.rmdir(TMP_DIR)
    except OSError:
        pass
    print("[BASS-X2 Blender] Selected 3D UI assets rendered successfully!")


if __name__ == "__main__":
    main()
