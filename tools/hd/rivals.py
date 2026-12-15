"""The rivals: the eight riders of the competition as the race has them (DATA/CHR/ENEMY1.FBD, ENEMY2.FBD with the
models of PLAYER0/1.DAT), and Jicchi, Nick and Kelly in every jacket and trousers, as port/rivals.c puts them
together (tools/hd/rival_sheets.c runs that code). Anime AI, 8 times as fine."""
import glob
import os
import subprocess
import numpy as np
from PIL import Image
import psx

SKIN_X = [0x200, 0x220, 0x240, 0x260, 0x180, 0x1A0, 0x1C0, 0x1E0]
SKIN_C = [0x1ED, 0x1EF, 0x1F1, 0x1F3, 0x1F7, 0x1F9, 0x1FB, 0x1F5]
NAMES = {4: 'jicchi', 5: 'nick', 6: 'kelly'}


def rider(v, files, k):
    """Rider k of the competition in its real colours, and its fingerprint"""
    f = files[k == 0]
    model = f[4 * psx.g4(f, 4 * (k + 1)):]
    sx = SKIN_X[k]

    def wanted(page):
        x = (page & 15) * 64
        return not (page >> 7 & 3) and x <= sx < x + 64 and not (page >> 4 & 1)

    clut = psx.pmd_palettes(model, wanted, 16, (sx & 63) * 4)
    words = v[0:256, sx:sx + 32].reshape(-1)
    palette = v[SKIN_C[k]:SKIN_C[k] + 2, 0x300:0x400].reshape(-1)
    return Image.fromarray(psx.rider_picture(v, clut, sx), 'RGBA'), psx.fnv(np.concatenate([words, palette]))


def _sheets(disc):
    """Every rival's pictures from rival_sheets.c, built and run once: build/hd/rivals/*.bin"""
    out = os.path.abspath('build/hd/rivals')
    if len(glob.glob(out + '/*.bin')) == 48:
        return out
    os.makedirs(out, exist_ok=True)
    gcc = os.path.join(os.environ.get('CB2_GCC_DIR', os.path.expanduser('~/.local/share/winlibs-gcc-16.2.0')), 'mingw64/bin/gcc')
    exe = os.path.abspath('build/hd/rival_sheets.exe')
    subprocess.run([gcc, '-O2', '-w', '-Iport', 'tools/hd/rival_sheets.c', 'port/clothes.c', 'port/cloth_picture.c', '-o', exe,
                    '-Wl,--image-base=0x60200000', '-Wl,--disable-dynamicbase'], check=True)
    run_in = os.path.dirname(os.path.abspath(disc.rstrip('/')))  # it reads disc/... from where it runs
    link = os.path.join(run_in, 'disc')
    if os.path.abspath(link) != os.path.abspath(disc.rstrip('/')):
        raise SystemExit('rival_sheets needs the files in a folder named disc')
    subprocess.run([exe, out], cwd=run_in, check=True)
    return out


def make(discs, job):
    from ai import hd8
    disc = discs['usa']
    files = [open(disc + 'DATA/CHR/PLAYER%d.DAT' % i, 'rb').read() for i in (0, 1)]
    v = psx.vram()
    psx.fbd_into(v, disc + 'DATA/CHR/ENEMY1.FBD')
    psx.fbd_into(v, disc + 'DATA/CHR/ENEMY2.FBD')
    for k in range(8):
        img, key = rider(v, files, k)
        if img.getbbox():
            job('ai rivals', '%016x' % key, '%016x competition rider %d' % (key, k), lambda i=img: hd8(i))
    for path in sorted(glob.glob(_sheets(disc) + '/*.bin')):
        n = os.path.basename(path)
        k, j, t = int(n[5]), int(n[7]), int(n[8])
        d = np.fromfile(path, '<u2')
        v = psx.vram()
        v[0:256, SKIN_X[k]:SKIN_X[k] + 32] = d[:32 * 256].reshape(256, 32)
        v[SKIN_C[k]:SKIN_C[k] + 2, 0x300:0x400] = d[32 * 256:].reshape(2, 256)
        img, key = rider(v, files, k)
        job('ai rivals', '%016x' % key, '%016x %s jacket %d trousers %d' % (key, NAMES.get(k, k), j, t), lambda i=img: hd8(i))
