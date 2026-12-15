"""Menus and the race screen: every flat picture of the main menu (TITLE/MODE_SEL.FBD, as src/ovl/mode_sel.c cuts
it; also the Japanese one if that disc is there) and of the race screen (DATA/EFFECT/EFCT_FR.FBD), each known by the
fingerprint of port/video.c picture_key. Anime AI, 4 times as fine."""
import re
import numpy as np
from PIL import Image
import psx

# kept as the game draws them: backgrounds and pictures the AI does not make better (chosen by eye)
KEEP = set('''01f094e5cb04be99 0a06afede27ec7ea 13257cc949407e16 22ab5033914a1b1b 2b48de66b03870ce 2ce4f4c7aea562fc
2e711c228e43ebf6 376e2e3a805960e1 3c5eaaf4beaea103 3ce4edf44cad3712 407a5fe0568df8aa 459d5b728f45969f 45e69ae1f5f4fdcc
49f32fe659b74e5c 4b5d1f79b7a7e476 58e0c8e0fc806433 62d04310cb180e25 62ff5d9ff54460b3 664f859553fd4539 67f25f0d66c9689d
6ce39d5f393d7ced 7b1729be504984d0 7b6dad90bc8ef09f 7cbf46f96bf802a3 7eff96d560e29e9e 9aacecac736839aa 9be5ba894f1e2659
9d2cf5c46ffe326d 9f54bcdb2aac9ca3 ab2b3f5e2bf5173c be2cee80fc70461d c3010cb67b0e6bb7 c429f0c96abcb012 c9c11ae5fdfe3172
d256dec8ec506560 d5c817f58ca16b2e dbf72d833d5233dd df50d1fdf9b3211e f72d018507475f64 f90f05df423d2166'''.split())

# the race screen's pictures: x, y of the points in VRAM (16-bit words), palette x, y, width, height
RACE = [(0x16A, 0x190, 0x310, 0x1CC, 0x18, 0x10), (0x174, 0x190, 0x370, 0x1CC, 0x10, 0x10), (0x178, 0x190, 0x370, 0x1CC, 0x10, 0x10),
        (0x1AC, 0x190, 0x3D0, 0x1CC, 0x10, 0x10), (0x1A4, 0x100, 0x3B0, 0x1CC, 0x30, 0xC), (0x1AA, 0x124, 0x3C0, 0x1CC, 0x18, 8),
        (0x1AA, 0x12C, 0x3C0, 0x1CC, 0x18, 8), (0x1AA, 0x134, 0x3C0, 0x1CC, 0x18, 8), (0x19C, 0x134, 0x3C0, 0x1CC, 0x18, 8),
        (0x1A4, 0x124, 0x3C0, 0x1CC, 0x18, 8), (0x194, 0x130, 0x350, 0x1CC, 0x20, 0xC), (0x190, 0x184, 0x390, 0x1CC, 0x40, 0xC),
        (0x140, 0xB0, 0x350, 0x1D3, 0x40, 0xC), (0x140, 0xE4, 0x390, 0x1D3, 0x40, 0xC), (0x160, 0x190, 0x340, 0x1D0, 0x28, 0xC),
        (0x140, 0, 0x300, 0x1D2, 0x28, 0xC), (0x14A, 0, 0x310, 0x1D2, 0x40, 0xC), (0x14A, 0x70, 0x3B0, 0x1D2, 0x58, 0x18),
        (0x140, 0x30, 0x310, 0x1D2, 0x58, 0x18), (0x140, 0xD8, 0x3E0, 0x1D2, 0x58, 0x18), (0x150, 0xE4, 0x3A0, 0x1D3, 0x6C, 0x14)]
# rows of ten digits: x, y of the first, palette x, y, width and height of one
DIGITS = [(0x194, 0x13C, 0x360, 0x1CD, 8, 0x10), (0x140, 0x1D0, 0x330, 0x1CC, 0x18, 0x18), (0x140, 0x1E8, 0x360, 0x1CC, 0x18, 0x18),
          (0x194, 0x14C, 0x340, 0x1CC, 8, 0xC), (0x180, 0x150, 0x3A0, 0x1CC, 8, 0x10), (0x1AC, 0x14C, 0x3A0, 0x1CC, 8, 0x10),
          (0x140, 0x190, 0x3B0, 0x1D0, 0x10, 0x10), (0x168, 0x1A0, 0x3A0, 0x1D0, 8, 8)]


def _take(out, v, depth, tx, ty, cx, cy, u0, v0, u1, v1, what):
    if u1 < u0 or v1 < v0:
        return
    page = tx // 64 | (ty // 256) << 4 | depth << 7
    pts = psx.texels(v, page, cx // 16 | cy << 6, u0, v0, u1, v1)
    if len(np.unique(pts)) < 2:  # empty, or one colour
        return
    key = psx.picture_key(u1 - u0 + 1, v1 - v0 + 1, depth, pts)
    out.setdefault('%016x' % key, (what, psx.colours()[pts]))


def pictures(discs):
    """{fingerprint: (what, RGBA points)}"""
    out = {}
    num = r'-?(?:0x[0-9A-Fa-f]+|\d+)'
    menu = open('src/ovl/mode_sel.c', encoding='utf-8').read()
    table = [[int(x, 0) for x in m.group(1).split(',')]
             for m in re.finditer(r'\{\s*(%s(?:\s*,\s*%s){13})\s*\}' % (num, num), menu)]
    for kind, what in (('usa', 'menu'), ('japan', 'menu jp')):
        if kind not in discs:
            continue
        v = psx.vram()
        psx.fbd_into(v, discs[kind] + 'TITLE/MODE_SEL.FBD')
        for p in table:
            deep, _, px, py, cx, cy, u0, v0, u1, v1 = p[:10]
            if deep <= 2:
                _take(out, v, deep, px & ~63, py & 256, cx, cy, u0, v0, u1 - 1, v1 - 1, what)
    v = psx.vram()
    psx.fbd_into(v, discs['usa'] + 'DATA/EFFECT/EFCT_FR.FBD')
    for vx, vy, cx, cy, w, h in RACE:
        tx = vx & ~63
        u0 = (vx - tx) * 4
        _take(out, v, 0, tx, vy & 0x100, cx, cy, u0, vy & 255, u0 + w - 1, (vy & 255) + h - 1, 'race')
    for vx, vy, cx, cy, w, h in DIGITS:
        tx = vx & ~63
        for d in range(10):
            u0 = (vx - tx) * 4 + d * w
            if u0 + w <= 256:
                _take(out, v, 0, tx, vy & 0x100, cx, cy, u0, vy & 255, u0 + w - 1, (vy & 255) + h - 1, 'race')
    return {k: p for k, p in out.items() if k not in KEEP}


def make(discs, job):
    from ai import esrgan_rgba
    for key, (what, points) in sorted(pictures(discs).items()):
        job('ai', key, '%s %s' % (key, what), lambda p=points: esrgan_rgba(Image.fromarray(p, 'RGBA')))
