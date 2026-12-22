"""Importa um modelo MMD (.pmx) para .blend com malha, ossos, pesos e texturas (sem física nem morphs).
Uso: blender -b --factory-startup -P import_pmx.py -- modelo.pmx saida.blend"""
import bpy, sys, os, struct
from mathutils import Vector
src, dst = sys.argv[sys.argv.index("--") + 1:]
D = open(src, "rb").read(); p = 4
def rd(f):
    global p
    v = struct.unpack_from("<" + f, D, p); p += struct.calcsize("<" + f); return v if len(v) > 1 else v[0]
assert D[:4] == b"PMX "
rd("f"); g = [rd("B") for _ in range(rd("B"))]
enc = "utf-8" if g[0] else "utf-16-le"; nuv, vs, ts, ms, bs, mos, rs = g[1:8]
def tx():
    global p
    n = rd("i"); s = D[p:p + n].decode(enc, "replace"); p += n; return s
I = lambda s: rd({1: "b", 2: "h", 4: "i"}[s]); VI = lambda: rd({1: "B", 2: "H", 4: "i"}[vs])
for _ in range(4): tx()
SC = .08; cv = lambda v: Vector((v[0], v[2], v[1])) * SC   # MMD: Y para cima, olha para -Z -> Blender olha para -Y
V, N, UV, W = [], [], [], []
for _ in range(rd("i")):
    V.append(cv(rd("3f"))); N.append(cv(rd("3f")).normalized()); u = rd("2f"); UV.append((u[0], 1 - u[1])); rd("%df" % (4 * nuv)) if nuv else 0
    t = rd("B")
    if t == 0: w = [(I(bs), 1.)]
    elif t in (1, 3):
        a, b = I(bs), I(bs); k = rd("f"); w = [(a, k), (b, 1 - k)]
        if t == 3: rd("9f")
    else:
        b = [I(bs) for _ in range(4)]; w = list(zip(b, rd("4f")))
    W.append(w); rd("f")
idx = [VI() for _ in range(rd("i"))]
F = [(idx[i], idx[i + 2], idx[i + 1]) for i in range(0, len(idx), 3)]
T = [tx().replace("\\", "/") for _ in range(rd("i"))]
M = []
for _ in range(rd("i")):
    n = tx(); tx(); dif = rd("4f"); rd("3f"); rd("f"); rd("3f"); rd("B"); rd("4f"); rd("f"); ti = I(ts); I(ts); rd("B")
    I(ts) if rd("B") == 0 else rd("B")
    tx(); M.append((n, dif, ti, rd("i") // 3))
B = []
for _ in range(rd("i")):
    n = tx(); tx(); pos = cv(rd("3f")); par = I(bs); rd("i"); fl = rd("H")
    tail = I(bs) if fl & 1 else cv(rd("3f"))
    if fl & 0x300: I(bs); rd("f")
    if fl & 0x400: rd("3f")
    if fl & 0x800: rd("6f")
    if fl & 0x2000: rd("i")
    if fl & 0x20:
        I(bs); rd("i"); rd("f")
        for _ in range(rd("i")):
            I(bs)
            if rd("B"): rd("6f")
    B.append((n, pos, par, tail))
REN = {"下半身": "Hip", "上半身": "Spine", "頭": "Head"}
for j, e in (("左", "L"), ("右", "R")):
    REN.update({j + "足": "Thigh_" + e, j + "ひざ": "Knee_" + e, j + "足首": "Ankle_offset_" + e, j + "腕": "Arm_" + e, j + "ひじ": "Elbow_" + e})
    for f, k in (("人指", "Index"), ("中指", "Middle"), ("薬指", "Ring"), ("小指", "Pinky")):
        for d in "１２３": REN[j + f + d] = k + "_" + d + "_" + e
# Ossos "D" (cópias que carregam os pesos das pernas): junta com o osso principal
DUP = {}
for j in "左右":
    for x, y in (("足D", "足"), ("ひざD", "ひざ"), ("足首D", "足首"), ("足先EX", "足首")): DUP[j + x] = j + y
_ix = {b[0]: k for k, b in enumerate(B)}
SAME = {k: _ix.get(DUP[b[0]], k) for k, b in enumerate(B) if b[0] in DUP}
names = [REN.get(b[0], b[0]) for b in B]
for o in list(bpy.data.objects): bpy.data.objects.remove(o)
ad = bpy.data.armatures.new("arm"); ao = bpy.data.objects.new("arm", ad); bpy.context.collection.objects.link(ao)
bpy.context.view_layer.objects.active = ao; bpy.ops.object.mode_set(mode="EDIT")
eb = []
for (n, pos, par, tail), nm in zip(B, names):
    b = ad.edit_bones.new(nm); b.head = pos; e = B[tail][1] if isinstance(tail, int) and tail >= 0 else pos + tail if not isinstance(tail, int) else pos
    b.tail = e if (e - pos).length > .005 else pos + Vector((0, 0, .04)); eb.append(b)
for b, x in zip(eb, B):
    if x[2] >= 0: b.parent = eb[x[2]]
real = [b.name for b in eb]
# "Hip" (下半身) e "Spine" (上半身) são irmãos no MMD: cria uma raiz comum de quadril
hip = ad.edit_bones["Hip"]; hip.name = "Hip_lower"; real[names.index("Hip")] = "Hip_lower"
r = ad.edit_bones.new("Hip"); r.head = hip.head; r.tail = hip.head + Vector((0, 0, .08)); r.parent = hip.parent
hip.parent = r; ad.edit_bones["Spine"].parent = r
bpy.ops.object.mode_set(mode="OBJECT")
me = bpy.data.meshes.new("mesh"); me.from_pydata(V, [], F); mo = bpy.data.objects.new("mesh", me); bpy.context.collection.objects.link(mo)
uv = me.uv_layers.new()
for l in me.loops: uv.data[l.index].uv = UV[l.vertex_index]
i = 0
for k, (n, dif, ti, cnt) in enumerate(M):
    m = bpy.data.materials.new(n + (" face" if ti >= 0 and "face" in T[ti].lower() else "")); m.use_nodes = True; me.materials.append(m)
    f = os.path.join(os.path.dirname(src), T[ti]) if ti >= 0 else ""
    if os.path.exists(f):
        t = m.node_tree.nodes.new("ShaderNodeTexImage"); t.image = bpy.data.images.load(f); t.image.pack()
        bs_ = m.node_tree.nodes["Principled BSDF"]; m.node_tree.links.new(t.outputs[0], bs_.inputs["Base Color"])
        m.node_tree.links.new(t.outputs["Alpha"], bs_.inputs["Alpha"])
    print("## mat", n, round(dif[3], 2), T[ti] if ti >= 0 else None, cnt, os.path.exists(f))
    if dif[3] < .05: m["hide"] = 1
    for q in range(i, i + cnt): me.polygons[q].material_index = k; me.polygons[q].use_smooth = True
    i += cnt
me.normals_split_custom_set_from_vertices(N)
vg = {}
for vi, w in enumerate(W):
    for b, k in w:
        b = SAME.get(b, b)
        if b >= 0 and k > 0:
            if b not in vg: vg[b] = mo.vertex_groups.new(name=real[b])
            vg[b].add([vi], k, "ADD")
md = mo.modifiers.new("arm", "ARMATURE"); md.object = ao; mo.parent = ao
print("## bones", real[:400])
bpy.ops.wm.save_as_mainfile(filepath=dst)
