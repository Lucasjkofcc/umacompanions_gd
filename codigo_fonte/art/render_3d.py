"""Renderiza os modelos 3D como folhas de sprites (visão lateral 3/4, virada para a DIREITA).
Uso: blender -b --factory-startup modelo.blend -P render_3d.py -- <id> <pasta_saida> [estado,estado...]
Saída: <pasta_saida>/<id>/<estado><n>.png (CELL x CELL, fundo transparente).
As poses são FK simples: cada rotação é dada no eixo da armadura, então serve para qualquer orientação de osso."""
import bpy, sys, math, os
from mathutils import Matrix, Vector

argv = sys.argv[sys.argv.index("--") + 1:]
ID, OUT = argv[0], argv[1]
ONLY = argv[2].split(",") if len(argv) > 2 else None
CELL = 192
SS = 2  # superamostragem

arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
for o in list(bpy.data.objects):
    if o is not arm and not (o.type == "MESH" and any(m.type == "ARMATURE" for m in o.modifiers)):
        bpy.data.objects.remove(o)
meshes = [o for o in bpy.data.objects if o.type == "MESH"]
PB = arm.pose.bones
for b in PB:
    while b.constraints: b.constraints.remove(b.constraints[0])
    b.matrix_basis = Matrix()

VROID = {"Hip": "Hips", "Thigh": "leg", "Knee": "knee", "Ankle_offset": "ankle", "Arm": "arm", "Elbow": "elbow", "Wrist": "wrist"}
def bone(n):
    if n in PB: return PB[n]
    base, side = (n[:-2], n[-1]) if n[-2:] in ("_L", "_R") else (n, "")
    v = VROID.get(base, base)
    if side: v = ("Left " if side == "L" else "Right ") + v
    return PB.get(v)

bpy.context.view_layer.update()
dg = bpy.context.evaluated_depsgraph_get()
zs = [(o.matrix_world @ v.co).z for o in meshes for v in o.evaluated_get(dg).data.vertices]
H = max(zs) - min(zs); Z0 = min(zs)

# ---------- material: textura chapada com duas faixas de sombra (estilo anime) ----------
for m in bpy.data.materials:
    if not m.use_nodes: continue
    nt = m.node_tree
    tex = [n for n in nt.nodes if n.type == "TEX_IMAGE" and n.image]
    if not tex: continue
    named = [n for n in tex if not any(k in n.image.name.lower() for k in ("bump", "spec", "normal", "shad", "ctrl", "base"))]
    img = (named or tex)[0].image
    useA = m.blend_method != "OPAQUE" if hasattr(m, "blend_method") else False
    alpha_linked = any(l.from_socket.name == "Alpha" and l.from_node.type == "TEX_IMAGE" for l in nt.links)
    nt.nodes.clear()
    N = nt.nodes.new; L = nt.links.new
    t = N("ShaderNodeTexImage"); t.image = img
    out = N("ShaderNodeOutputMaterial"); em = N("ShaderNodeEmission")
    geo = N("ShaderNodeNewGeometry"); dot = N("ShaderNodeVectorMath"); dot.operation = "DOT_PRODUCT"
    dot.inputs[1].default_value = Vector((-0.45, -0.55, 0.7)).normalized()
    ramp = N("ShaderNodeValToRGB"); ramp.color_ramp.interpolation = "CONSTANT"
    ramp.color_ramp.elements[0].color = (.62, .58, .72, 1); ramp.color_ramp.elements[1].color = (1, 1, 1, 1)
    ramp.color_ramp.elements[1].position = .02
    face = any(k in m.name.lower() for k in ("face", "eye", "mayu", "iris"))
    mul = N("ShaderNodeMix"); mul.data_type = "RGBA"; mul.blend_type = "MULTIPLY"; mul.inputs[0].default_value = 0 if face else 1
    L(geo.outputs["Normal"], dot.inputs[0]); L(dot.outputs["Value"], ramp.inputs[0])
    L(t.outputs["Color"], mul.inputs[6]); L(ramp.outputs["Color"], mul.inputs[7])
    L(mul.outputs[2], em.inputs["Color"])
    if alpha_linked:
        tr = N("ShaderNodeBsdfTransparent"); mx = N("ShaderNodeMixShader")
        L(t.outputs["Alpha"], mx.inputs[0]); L(tr.outputs[0], mx.inputs[1]); L(em.outputs[0], mx.inputs[2]); L(mx.outputs[0], out.inputs[0])
    else:
        L(em.outputs[0], out.inputs[0])

# ---------- câmera ----------
sc = bpy.context.scene
cam = bpy.data.objects.new("cam", bpy.data.cameras.new("cam")); sc.collection.objects.link(cam); sc.camera = cam
cam.data.type = "ORTHO"; W = H * 1.5; cam.data.ortho_scale = W
a = math.radians(28); d = Vector((math.cos(a), math.sin(a), 0))
sc.render.engine = "BLENDER_EEVEE"; sc.render.film_transparent = True
sc.render.resolution_x = sc.render.resolution_y = CELL * SS; sc.render.resolution_percentage = 100
sc.view_settings.view_transform = "Standard"
sc.render.image_settings.file_format = "PNG"; sc.render.image_settings.color_mode = "RGBA"
sc.eevee.taa_render_samples = 8

# ---------- poses ----------
# Modelos em pose A (MMD): rotação que leva cada braço à horizontal, base das poses abaixo
ARM0 = {}
for _s, _x in (("L", 1), ("R", -1)):
    _a, _e = bone("Arm_" + _s), bone("Elbow_" + _s)
    _v = _e.bone.head_local - _a.bone.head_local
    ARM0[_s] = Vector(_v).rotation_difference(Vector((_x, 0, 0))).to_matrix() if abs(_v.z) > .12 * _v.length else Matrix.Identity(3)
R = lambda ax, g: Matrix.Rotation(math.radians(g), 3, ax)
def rot(name, m):
    b = bone(name)
    if not b: return
    L3 = b.bone.matrix_local.to_3x3()
    b.matrix_basis = (L3.inverted() @ m @ L3).to_4x4() @ Matrix.Translation(b.matrix_basis.to_translation())

def pose(thigh=(0, 0), knee=(0, 0), foot=(0, 0), arm_=(0, 0), elbow=(20, 20), spread=(14, 14), lean=0, spine=0, head=0, dy=0, tail=25, hair=0, pitch=0, raise_=(None, None)):
    """Ângulos em graus. Positivo = para a frente (coxa/braço), dobrar (joelho/cotovelo), inclinar para a frente (lean)."""
    for b in PB: b.matrix_basis = Matrix()
    # Modelo olha para -Y: girar em +X leva o que aponta para cima na direção -Y (frente)
    rot("Hip", R("X", lean + pitch))
    rot("Spine", R("X", spine)); rot("Head", R("X", head))
    for i, s in enumerate("LR"):
        sg = 1 if s == "L" else -1
        T0 = ARM0[s]; T1 = T0.inverted()
        rot("Thigh_" + s, R("X", -thigh[i] ))
        rot("Knee_" + s, R("X", knee[i]))
        rot("Ankle_offset_" + s, R("X", foot[i]))
        if raise_[i] is not None:
            rot("Arm_" + s, R("X", -arm_[i]) @ R("Y", -sg * raise_[i]) @ T0)
        else:
            rot("Arm_" + s, R("X", -arm_[i]) @ R("Y", sg * (90 - spread[i])) @ T0)
        rot("Elbow_" + s, T1 @ R("Z", -sg * elbow[i]) @ T0)
        # mão fechada
        for b in PB:
            if b.name.endswith("_" + s) and any(k in b.name for k in ("Index", "Middle", "Ring", "Pinky")) and "Handle" not in b.name:
                rot(b.name, T1 @ R("Y", sg * 50) @ T0)
    for b in PB:
        if b.name in ("Tail_Ctrl", "Sp_Hi_Tail0_B_00"): rot(b.name, R("X", tail))
        elif hair and b.name.startswith("Sp_He_Hair4") and b.name[-1].isdigit():
            rot(b.name, R("X", hair / (1 + int(b.name[-1]))))
    bpy.context.view_layer.update()
    return dy

def run(k, n=8):
    t = 2 * math.pi * k / n
    s = math.sin(t); c = math.cos(t)
    th = lambda s: 12 + 48 * s
    kn = lambda c: 28 + 62 * max(0, c) # dobra quando a coxa vem para a frente
    return dict(thigh=(th(s), th(-s)), knee=(kn(c), kn(-c)), foot=(-8, -8), arm_=(-52 * s, 52 * s), elbow=(88, 88),
                lean=22, head=-16, tail=48 + 8 * c, hair=26 + 6 * c, dy=None, air=.035 * abs(s))

STATES = {
    "idle": [dict(arm_=(0, 0), spine=v, head=-v, tail=18 + 2 * v, dy=None) for v in (0, 1, 2, 1)],
    "run": [run(k) for k in range(8)],
    "jump": [dict(thigh=(78, -18), knee=(80, 38), foot=(20, 35), arm_=(150, -45), elbow=(25, 60), lean=8, head=-14, tail=35, hair=10)],
    "peak": [dict(thigh=(58, -28), knee=(72, 58), foot=(20, 30), arm_=(70, -60), elbow=(35, 45), spread=(35, 35), lean=14, head=-8, tail=55, hair=30)],
    "fall": [dict(thigh=(40, -8), knee=(48, 42), foot=(10, 20), arm_=(35, -20), spread=(80, 80), elbow=(25, 25), lean=6, head=4, tail=85, hair=60)],
    "ball": [dict(thigh=(128, 124), knee=(138, 134), arm_=(60, 60), elbow=(95, 95), spread=(5, 5), lean=20, spine=34, head=34, tail=-30)],
    "dash": [dict(thigh=(12 + 10 * s, 12 - 10 * s), knee=(14 + 8 * s, 14 - 8 * s), foot=(40, 40), arm_=(168, 168), elbow=(8, 8), spread=(12, 12), lean=74, head=-55, tail=6 + 6 * s, hair=6 + 8 * s) for s in (1, 0, -1, 0)],
    "sit": [dict(thigh=(88, 84), knee=(82, 78), arm_=(42, 42), elbow=(38, 38), lean=0, head=2, tail=40)],
    "hurt": [dict(thigh=(40, 12), knee=(50, 70), arm_=(60, 40), spread=(75, 75), elbow=(30, 30), lean=-34, head=-14, tail=30)],
    "cheer": [dict(thigh=(0, 0), knee=(0, 0), raise_=(62, 62), elbow=(15, 15), dy=None),
              dict(thigh=(14, 60), knee=(16, 88), raise_=(74, 74), elbow=(8, 8), dy=None, air=.05)],
}

os.makedirs(os.path.join(OUT, ID), exist_ok=True)
for st, seq in STATES.items():
    if ONLY and st not in ONLY: continue
    for i, p in enumerate(seq, 1):
        p = dict(p); air = p.pop("air", 0)
        dy = pose(**p)
        dg = bpy.context.evaluated_depsgraph_get()
        pts = [o.matrix_world @ v.co for o in meshes for v in o.evaluated_get(dg).data.vertices]
        z0 = min(v.z for v in pts); z1 = max(v.z for v in pts); y = (min(v.y for v in pts) + max(v.y for v in pts)) / 2
        if st not in ("ball", "dash"): cz = z0 + W / 2 - H * .04 - air * H; y = 0     # pés a 4% de H da borda de baixo
        else: cz = (z0 + z1) / 2                                    # no ar: centralizada
        cam.location = Vector((0, y, cz)) - d * 10; cam.rotation_euler = d.to_track_quat("-Z", "Y").to_euler()
        sc.render.filepath = os.path.join(OUT, ID, "%s%d.png" % (st, i))
        bpy.ops.render.render(write_still=True)
print("## ok", ID, "H", round(H, 2))
