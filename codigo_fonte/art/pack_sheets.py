#!/usr/bin/env python3
"""Junta os quadros de cada Uma em uma folha PNG + umas.json (índice lido pelo mod).
Uso: python3 -I pack_sheets.py <sprites do umacompanions (HK)> <pasta_saida>"""
import json, os, sys
from PIL import Image

HK, OUT = sys.argv[1:3]
COLS = 8
PIX = [("teio", "Tokai Teio"), ("spe", "Special Week"), ("suzuka", "Silence Suzuka"), ("mcqueen", "Mejiro McQueen"),
       ("oguri", "Oguri Cap"), ("golshi", "Gold Ship"), ("kitasan", "Kitasan Black"), ("tachyon", "Agnes Tachyon"),
       ("cafe", "Manhattan Cafe"), ("urara", "Haru Urara"), ("rice", "Rice Shower")]
# estado no mod: estado nos sprites do Hollow Knight
MAP = {"idle": "idle", "run": "run", "jump": "jump", "peak": "peak", "fall": "fall", "spin": "djump", "ball": "attackdown",
       "dash": "dash", "sit": "sit", "hurt": "hurt", "death": "death", "cheer": "cheer"}


def seq(pattern):
    out = []
    while os.path.exists(pattern % (len(out) + 1)):
        out.append(Image.open(pattern % (len(out) + 1)).convert("RGBA"))
    return out


def pack(id, name, states, pixel):
    frames, idx = [], {}
    for st, fr in states.items():
        if not fr: continue
        bb = fr[0].getbbox()
        idx[st] = {"start": len(frames), "count": len(fr), "cx": (bb[0] + bb[2]) / 2, "cy": fr[0].height - (bb[1] + bb[3]) / 2}
        frames += fr
    cell = frames[0].width
    boxes = [f.getbbox() for f in states["idle"]]
    top, bottom = min(b[1] for b in boxes), max(b[3] for b in boxes)
    sheet = Image.new("RGBA", (COLS * cell, -(-len(frames) // COLS) * cell))
    for i, f in enumerate(frames):
        assert f.size == (cell, cell), (id, i, f.size)
        sheet.paste(f, (i % COLS * cell, i // COLS * cell))
    sheet.save(os.path.join(OUT, id + ".png"), optimize=True)
    print(id, len(frames), sheet.size, "altura", bottom - top)
    return {"id": id, "name": name, "cell": cell, "cols": COLS, "base": cell - bottom, "height": bottom - top, "pixel": pixel, "states": idx}


def square(fr):
    """Quadros soltos (Urara e Rice só têm parada e corrida): centraliza em 64x64 com os pés embaixo."""
    out = []
    for f in fr:
        c = Image.new("RGBA", (64, 64)); c.paste(f, ((64 - f.width) // 2, 64 - f.height)); out.append(c)
    return out


index = []
for id, name in PIX:
    d = os.path.join(HK, "player", id)
    if os.path.isdir(d): st = {k: seq(os.path.join(d, v + "%d.png")) for k, v in MAP.items()}
    else: st = {k: square(seq(os.path.join(HK, id + "_" + k + "%d.png"))) for k in ("idle", "run")}
    index.append(pack(id, name, st, True))
json.dump(index, open(os.path.join(OUT, "umas.json"), "w"), ensure_ascii=False, indent=1)
