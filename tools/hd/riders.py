"""The riders: their race pictures (DATA/CHR/FR/FBD*), the halves of the rider select menu (TITLE/CHR.DAT, CHR2.DAT;
the awards have the same), Boss, Gray and Snowman in the menu (TITLE/MAIN_SEL.FBD, ENDING/ENDING.FBD) and the riders
beside the player on the podium (ENDING/ENDING.FBD). Anime AI, 8 times as fine, for the sharp clothes layer of
port/video.c; the fingerprints are those of port/own_clothes.c."""
import os
import numpy as np
from PIL import Image
import psx


def race_sheet(disc, folder, name, standard=False):
    """A race picture (128 x 256, 4-bit) in its real colours, with the palettes of its model's faces. Some files
    have another place in their head than the one they are used at: standard puts them where the others are"""
    f = open(disc + 'DATA/CHR/FR/%s/%s' % (folder, name), 'rb').read()
    pmd = {'BOSS': 'BOSS', 'GRAY': 'GRAY', 'SNOW': 'SNOW'}.get(name[:4], name.split('_')[0])
    model = open(disc + 'DATA/CHR/FR/1P/%s.PMD' % pmd, 'rb').read()
    cx, cy, px = psx.g2(f, 4), psx.g2(f, 6), psx.g2(f, 12)
    if standard:
        cx, cy, px = 0x300, 0x1ED, 0x240
    v = psx.vram()
    v[cy:cy + 2, cx:cx + 256] = np.frombuffer(f, '<u2', 512, 20).reshape(2, 256)
    v[0:256, px:px + 32] = np.frombuffer(f, '<u2', 32 * 256, 20 + 1024).reshape(256, 32)
    clut = psx.pmd_palettes(model, lambda page: (page & 31) == px // 64 and not (page >> 7 & 3), 12)
    key = psx.fnv(np.concatenate([np.frombuffer(f, '<u2', 32 * 256, 20 + 1024), np.frombuffer(f, '<u2', 512, 20)]))
    return Image.fromarray(psx.rider_picture(v, clut, px), 'RGBA'), key


def _race(img):
    from ai import esrgan_rgba
    big = esrgan_rgba(img).resize((1024, 2048), Image.LANCZOS)
    a = np.asarray(big).astype(np.float32)
    solid = np.asarray(img.resize((1024, 2048), Image.NEAREST))[..., 3] > 0
    a[..., 3] = np.where(solid, np.maximum(a[..., 3], 1), 0)  # every point the game shows stays there
    return Image.fromarray(a.astype(np.uint8), 'RGBA')


def _indexed(words, palette):
    """An 8-bit picture (words, 2 points each) in the colours of its palette"""
    h, w = words.shape
    return Image.fromarray(psx.colours()[palette][words.astype(np.uint16).view(np.uint8).reshape(h, w * 2)], 'RGBA')


def make(discs, job):
    from ai import hd8
    disc = discs['usa']
    fr = disc + 'DATA/CHR/FR/'
    for folder in ('FBD', 'FBD2', 'FBD3'):
        for name in sorted(os.listdir(fr + folder)):
            img, key = race_sheet(disc, folder, name)
            if img.getbbox() is None:
                img = race_sheet(disc, folder, name, True)[0]
            job('ai riders', '%016x' % key, '%016x %s' % (key, name[:-4]), lambda i=img: _race(i))

    for fn in ('CHR.DAT', 'CHR2.DAT'):  # the menu: a top and a bottom half for each rider and clothes
        d = open(disc + 'TITLE/' + fn, 'rb').read()
        for cx, cy, clut, x, y, w, h, words, _ in psx.tims(d):
            key = '%016x' % psx.fnv(np.concatenate([words, clut]))
            img = _indexed(words.reshape(h, w), clut)
            job('ai menu riders', key, '%s menu %s %x %s' % (key, fn[:-4], x, 'top' if y == 0 else 'bottom'),
                lambda i=img: hd8(i))

    sheet_w, sheet_x = 0x2C0, 0x140  # MAIN_SEL.FBD and ENDING.FBD: 704 x 512 from x 320
    whole = [('TITLE/MAIN_SEL.FBD', 0x280, 256, 0x1E4, 'boss skin'), ('ENDING/ENDING.FBD', 0x2C0, 256, 0x1E4, 'boss skeleton'),
             ('TITLE/MAIN_SEL.FBD', 0x2C0, 256, 0x1E5, 'gray'), ('TITLE/MAIN_SEL.FBD', 0x1C0, 0, 0x1DA, 'snowman')]
    whole += [('ENDING/ENDING.FBD', x, 256, 0x1E4 + n, 'podium rider %d' % (n + 4))
              for n, x in enumerate((0x2C0, 0x200, 0x240, 0x280))]
    for f, x, y, line, name in whole:
        d = np.frombuffer(open(disc + f, 'rb').read(), '<u2', sheet_w * 512, 20).reshape(512, sheet_w)
        words = d[y:y + 256, x - sheet_x:x - sheet_x + 64]
        palette = d[line, 0x300 - sheet_x:0x400 - sheet_x]
        key = '%016x' % psx.fnv(np.concatenate([words.reshape(-1), palette]))
        img = _indexed(words, palette)
        job('ai menu riders', key, '%s menu %s' % (key, name), lambda i=img: hd8(i))
