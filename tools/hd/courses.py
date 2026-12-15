"""The courses: the pieces of each course's picture sheet (DATA/CRSFBD) that its models (DATA/CRS) use, each piece the
box round the faces that use one page with one palette. A course and its sheet go together as src/game/race_files.c
and the start-up's tables pair them. Photo AI, 4 times as fine. The file name says where the piece is (@page_palette_
u0_v0_u1_v1, port/hd_pictures.c); its fingerprint is port/video.c picture_key of the whole piece."""
import glob
import os
import numpy as np
from PIL import Image
import psx

# the courses by number, and the sheet each has outside the competition
NAMES = ['AS3', 'SS1', 'KS1', 'CS1', 'SS2', 'CS2', 'AS2', 'AS4', 'AS1', 'AS5', 'OS2', 'OS1', 'OS3', 'TS', 'HS', 'BS', 'OS2S', 'OS2N']
OTHER = NAMES[:10] + ['SBC00', 'SBC02', 'SBC05', 'TS', 'HS', 'BS', 'SBC01', 'SBC03']
BIG_AIR = [0, 0, 1, 1, 0, 2, 0, 1, 2, 2]  # g_StageEvents: the big air of each stage of the competition, from course 10


def pairs(disc):
    """(course file, sheet) as the game loads them"""
    out = set()
    for c in range(18):
        out.add(('CRS/CRS_' + NAMES[c], OTHER[c]))
    for s in range(10):  # the competition: stage s has sheet SBC0s, its race and its big air
        out.add(('CRS/CRS_' + NAMES[s], 'SBC%02d' % s))
        out.add(('CRS/CRS_' + NAMES[16 if s == 1 else 17 if s == 6 else BIG_AIR[s] + 10], 'SBC%02d' % s))
    for f in glob.glob(disc + 'DATA/CRS/VS/*.DAT'):  # two players
        n = os.path.basename(f)[3:-4]
        out.add(('CRS/VS/VS_' + n, 'VSAS5' if n == 'AS5' else n))
    return sorted(out)


def pieces(faces):
    """The boxes round the faces of each page and palette, those that touch or overlap made one. Their edges as
    port/video.c works them out: the last row and column are not reached"""
    by = {}
    for page, clut, u0, v0, u1, v1 in set(faces):
        clut = clut if (page >> 7 & 3) < 2 else 0
        by.setdefault((page, clut), []).append([u0, v0, u1 - 1 if u1 > u0 else u1, v1 - 1 if v1 > v0 else v1])
    out = []
    for (page, clut), boxes in by.items():
        boxes.sort()
        merged = True
        while merged:
            merged = False
            res = []
            for b in boxes:
                for r in res:
                    if b[0] <= r[2] + 1 and r[0] <= b[2] + 1 and b[1] <= r[3] + 1 and r[1] <= b[3] + 1:
                        r[:] = [min(r[0], b[0]), min(r[1], b[1]), max(r[2], b[2]), max(r[3], b[3])]
                        merged = True
                        break
                else:
                    res.append(b)
            boxes = res
        out += [(page, clut, *b) for b in boxes]
    return out


def sheet(disc, name):
    v = psx.vram()
    raw = open(disc + 'DATA/CRSFBD/' + ('OM/' if name.startswith('SBC') else '') + name + '.FBD', 'rb').read()
    v[:, 512:] = np.frombuffer(raw, '<u2', 512 * 512, 20).reshape(512, 512)
    return v


def make(discs, job):
    from ai import esrgan_rgba
    disc = discs['usa']
    sheets, seen = {}, set()
    for dat, name in pairs(disc):
        v = sheets.setdefault(name, sheet(disc, name))
        for r in pieces(psx.tmd_faces(open(disc + 'DATA/' + dat + '.DAT', 'rb').read())):
            pts = psx.texels(v, *r)
            if (pts != 0).mean() < 0.05:
                continue
            page = r[0]
            key = '%016x' % psx.picture_key(r[4] - r[2] + 1, r[5] - r[3] + 1, page >> 7 & 3, pts)
            if key in seen:
                continue
            seen.add(key)
            rgba = psx.colours()[pts]
            job('ai courses', key, '%s course %s %s @%x_%x_%x_%x_%x_%x' % (key, os.path.basename(dat), name, *r),
                lambda p=rgba: esrgan_rgba(Image.fromarray(p, 'RGBA'), 'photo') if p[..., 3].any()
                else Image.fromarray(p, 'RGBA').resize((p.shape[1] * 4, p.shape[0] * 4)))
