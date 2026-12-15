"""The game's files and its picture memory (VRAM), as make_hd.py needs them: the player's discs, colours, fingerprints
as port/video.c and port/own_clothes.c work them out, and which palette each point of a model's picture uses."""
import os
import struct
import sys
import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..'))
import extract_disc  # noqa: E402  tools/extract_disc.py

g2 = lambda b, o: struct.unpack_from('<H', b, o)[0]
g4 = lambda b, o: struct.unpack_from('<I', b, o)[0]
M = (1 << 64) - 1


# ---- the discs -------------------------------------------------------------------------------------------------
def _system_cnf(path):
    """The name of the program on a data track, or None"""
    try:
        with open(path, 'rb') as f:
            pvd = extract_disc.read_sector(f, 16)
            if pvd[1:6] != b'CD001':
                return None
            root = pvd[156:156 + 34]
            for name, lba, size, is_dir in extract_disc.parse_dir(f, g4(root, 2), g4(root, 10)):
                if name.upper().startswith('SYSTEM.CNF'):
                    return extract_disc.read_extent(f, lba, size).decode('latin-1')
    except OSError:
        pass
    return None


def find_discs(folder='original_rom'):
    """The discs in the folder, found by what is on them: {'usa': path, 'japan': path, ...}"""
    found = {}
    for top, _, files in os.walk(folder):
        for n in files:
            if not n.lower().endswith('.bin'):
                continue
            cnf = _system_cnf(os.path.join(top, n))
            if not cnf:
                continue
            kind = 'usa' if 'SCUS_943.58' in cnf else 'japan' if 'SLPS' in cnf else 'europe' if 'SCES' in cnf else None
            if kind and kind not in found:
                found[kind] = os.path.join(top, n)
    return found


def extracted(bin_path, kind):
    """The disc's files in build/hd/KIND/disc (taken out once)"""
    out = os.path.join('build', 'hd', kind, 'disc')
    done = os.path.join(out, '.done')
    if not os.path.exists(done):
        print('taking the files out of', bin_path)
        with open(bin_path, 'rb') as f:
            pvd = extract_disc.read_sector(f, 16)
            root = pvd[156:156 + 34]
            extract_disc.walk(f, g4(root, 2), g4(root, 10), out, [])
        open(done, 'w').close()
    return out + '/'


# ---- colours and fingerprints ----------------------------------------------------------------------------------
def colour(q):
    """A 16-bit colour as RGBA; 0 is see-through"""
    return [(q & 31) * 255 // 31, (q >> 5 & 31) * 255 // 31, (q >> 10 & 31) * 255 // 31, 255 if q else 0]


COLOURS = None


def colours():
    """colour() of every 16-bit value, as a table"""
    global COLOURS
    if COLOURS is None:
        q = np.arange(65536)
        COLOURS = np.stack([(q & 31) * 255 // 31, (q >> 5 & 31) * 255 // 31, (q >> 10 & 31) * 255 // 31,
                            np.where(q != 0, 255, 0)], -1).astype(np.uint8)
    return COLOURS


def fnv(words):
    """FNV-1a 64 over 16-bit words, as port/own_clothes.c fingerprint()"""
    k = 14695981039346656037
    for c in np.asarray(words).reshape(-1).tolist():
        k = ((k ^ int(c)) * 1099511628211) & M
    return k


def picture_key(w, h, depth, points):
    """port/video.c picture_key: the size and depth, then each point's colour"""
    k = ((14695981039346656037 ^ (w | h << 12 | depth << 24)) * 1099511628211) & M
    for c in np.asarray(points).reshape(-1).tolist():
        k = ((k ^ int(c)) * 1099511628211) & M
    return k


# ---- picture memory --------------------------------------------------------------------------------------------
def vram():
    return np.zeros((512, 1024), np.uint16)


def fbd_into(v, path):
    """An FBD file ("FB", palette block, picture block) into VRAM"""
    b = open(path, 'rb').read()
    cx, cy, cw, ch, px, py, pw, ph = struct.unpack_from('<8H', b, 4)
    if cw:
        v[cy:cy + ch, cx:cx + cw] = np.frombuffer(b, '<u2', cw * ch, 20).reshape(ch, cw)
    v[py:py + ph, px:px + pw] = np.frombuffer(b, '<u2', pw * ph, 20 + cw * ch * 2).reshape(ph, pw)


def texels(v, page, clut, u0, v0, u1, v1):
    """The colours between the corners (inclusive) of a texture page with a palette, as the GPU reads them"""
    tx, ty, depth = (page & 15) * 64, (page >> 4 & 1) * 256, page >> 7 & 3
    cx, cy = (clut & 63) * 16, clut >> 6
    us = np.arange(u0, u1 + 1)
    rows = v[(ty + np.arange(v0, v1 + 1)) & 511]
    if depth == 2:
        return rows[:, (tx + us) & 1023]
    per = 4 if depth == 0 else 2
    bits = 16 // per
    w = rows[:, (tx + us // per) & 1023]
    i = (w >> ((us % per) * bits)) & ((1 << bits) - 1)
    return v[cy][(cx + i) & 1023]


def tims(d):
    """The 8-bit TIM pictures in a file: (palette x, y, palette words, picture x, y, w, h, picture words, offset)"""
    o = d.find(b'\x10\0\0\0')
    while o >= 0:
        if d[o + 4] in (8, 9):
            size, cx, cy, cw, ch = struct.unpack_from('<IHHHH', d, o + 8)
            if size == 12 + cw * ch * 2 and cw == 256:
                clut = np.frombuffer(d, '<u2', 256, o + 20)
                p = o + 8 + size
                m, x, y, w, h = struct.unpack_from('<IHHHH', d, p)
                yield cx, cy, clut, x, y, w, h, np.frombuffer(d, '<u2', w * h, p + 12), p + 12
                o = d.find(b'\x10\0\0\0', p + m)
                continue
        o = d.find(b'\x10\0\0\0', o + 1)


# ---- models ----------------------------------------------------------------------------------------------------
PMD_BYTES = [32, 40, 40, 52, 20, 24, 28, 36]
PMD_STEP = [8, 8, 12, 12, 4, 4, 8, 8]


def pmd_palettes(model, wanted, parts, offset=0):
    """Which palette each point of a 128 x 256 rider picture uses, from the faces of a PMD model that use it
    (wanted(page) says which). -1: no face uses it. offset: how far right the picture is in its page, in points"""
    import cv2
    clut = np.full((256, 128), -1, np.int32)
    lst = 16
    for _ in range(min(parts, g4(model, 12))):
        groups = g4(model, lst)
        if groups > 64:
            break
        for g in range(1, groups + 1):
            o = g4(model, lst + 4 * g) & ~3
            kind = g2(model, o + 2) & 7
            corners = 4 if kind & 1 else 3
            count = g2(model, o)
            o += 4
            for _ in range(count):
                if kind < 4:
                    st = PMD_STEP[kind]
                    uv = [(model[o + 12 + st * i] - offset, model[o + 13 + st * i]) for i in range(corners)]
                    c = g2(model, o + 14)
                    page = g2(model, o + 14 + st)
                    if wanted(page):
                        for t in [uv[:3]] + ([[uv[1], uv[3], uv[2]]] if corners == 4 else []):
                            cv2.fillConvexPoly(clut, np.int32(t), int(c))
                            cv2.polylines(clut, [np.int32(t)], True, int(c))
                o += 2 * PMD_BYTES[kind] + 8 * corners
        lst += 4 + 4 * groups
    return clut


def rider_picture(v, clut, x):
    """The 4-bit rider picture at x, 0 in VRAM in its real colours: each point with the palette clut[] gives it"""
    out = np.zeros((256, 128, 4), np.uint8)
    u = np.arange(128)
    n = (v[0:256, x + u // 4] >> (u % 4 * 4)) & 15
    c = np.maximum(clut, 0)
    q = v[(c >> 6) & 511, (c & 63) * 16 + n]
    rgba = colours()[q]
    out[clut >= 0] = rgba[clut >= 0]
    return out


def tmd_faces(d):
    """Every textured face of every TMD model in a file: (page, palette, smallest u, v, largest u, v)"""
    out = []
    for o in range(0, len(d) - 12, 4):
        a, b, c = struct.unpack_from('<III', d, o)
        if a != 0x41 or b not in (0, 1) or not 0 < c < 4096:
            continue
        base = o + 12
        try:
            got = []
            for i in range(c):
                _, _, _, _, pt, count, _ = struct.unpack_from('<IIIIIIi', d, base + 28 * i)
                if count > 100000 or base + pt > len(d):
                    raise ValueError
                p = base + pt
                for _ in range(count):
                    _, ilen, _, mode = struct.unpack_from('<BBBB', d, p)
                    if ilen == 0 or mode >> 5 not in (1, 2, 3):
                        raise ValueError
                    if mode & 4:
                        n = 4 if mode & 8 else 3
                        us = [d[p + 4 + 4 * k] for k in range(n)]
                        vs = [d[p + 5 + 4 * k] for k in range(n)]
                        got.append((g2(d, p + 10) & 0x19F, g2(d, p + 6), min(us), min(vs), max(us), max(vs)))
                    p += 4 + ilen * 4
            out += got
        except (ValueError, struct.error):
            pass
    return out
