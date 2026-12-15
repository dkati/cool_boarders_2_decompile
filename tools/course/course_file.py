"""Course files of the player's own (port/own_course.c reads them): courses/NAME.cb2c.

    python tools/course/course_file.py export AS3 [NAME]   an original course, from the player's own disc, into a
                                                         course file (to check that the game takes one): NAME
                                                         defaults to the course's
    python tools/course/course_file.py show NAME           what is in a course file

The game then rides it with CB2_COURSE=NAME, in place of the course it is made from (its base).

The file, numbers little-endian: "CB2C", u32 version 1, u32 base course, u32 number of parts, then the parts:
name (4 letters), u32 size, the bytes, made up to a multiple of 4. GEOM the course (as DATA/CRS), TEXR its texture
sheet (as DATA/CRSFBD), STRT start places s32 x[3] z[3], SPOT where a rider who fell is put back (0x2B8 bytes),
TIME the times of the sections (12 bytes), PROG how far along: s32 last piece, s32 divisor.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'hd'))
import psx  # noqa: E402
from courses import NAMES  # noqa: E402

# where the game keeps its tables for each course: the free ride overlay, loaded at 0x8005AB68
LOAD = 0x8005AB68
START_X, START_Z = 0x80096400, 0x800964C0  # s32 [16][3]
SPOTS = 0x800987F4                        # ShPoint[58] (12 bytes) [10]
TIMES = 0x8009A324                        # 12 bytes [10]
PROGRESS = 0x8009A404                     # {s32 last, divisor} [10]
SPOT_SIZE, TIME_SIZE = 0x2B8, 12


def disc_files():
    discs = psx.find_discs()
    if 'usa' not in discs:
        sys.exit('no Cool Boarders 2 disc (USA) in original_rom')
    return psx.extracted(discs['usa'], 'usa')


def write(path, base, parts):
    out = bytearray(b'CB2C' + struct.pack('<III', 1, base, len(parts)))
    for tag, data in parts:
        out += tag.encode() + struct.pack('<I', len(data)) + data + b'\0' * (-len(data) % 4)
    os.makedirs(os.path.dirname(path) or '.', exist_ok=True)
    open(path, 'wb').write(out)


def read(path):
    d = open(path, 'rb').read()
    if d[:4] != b'CB2C':
        sys.exit(path + ' is not a course file')
    version, base, count = struct.unpack_from('<III', d, 4)
    at, parts = 16, []
    for _ in range(count):
        tag, size = d[at:at + 4].decode(), struct.unpack_from('<I', d, at + 4)[0]
        parts.append((tag, d[at + 8:at + 8 + size]))
        at += 8 + size + (-size % 4)
    return version, base, parts


def export(name, out_name=None):
    c = NAMES.index(name.upper())
    disc = disc_files()
    ovl = open(disc + 'FREE.BIN', 'rb').read()

    def at(addr, size):
        return ovl[addr - LOAD:addr - LOAD + size]

    parts = [('GEOM', open(disc + 'DATA/CRS/CRS_%s.DAT' % NAMES[c], 'rb').read()),
             ('TEXR', open(disc + 'DATA/CRSFBD/%s.FBD' % NAMES[c], 'rb').read())]
    if c < 16:
        parts.append(('STRT', at(START_X + 12 * c, 12) + at(START_Z + 12 * c, 12)))
    if c < 10:
        parts += [('SPOT', at(SPOTS + SPOT_SIZE * c, SPOT_SIZE)), ('TIME', at(TIMES + TIME_SIZE * c, TIME_SIZE)),
                  ('PROG', at(PROGRESS + 8 * c, 8))]
    path = os.path.join('courses', (out_name or NAMES[c]) + '.cb2c')
    write(path, c, parts)
    print('wrote', path, 'from', NAMES[c])


def show(name):
    version, base, parts = read(os.path.join('courses', name + '.cb2c'))
    print('version', version, 'in place of', NAMES[base] if base < len(NAMES) else base)
    for tag, data in parts:
        print(' ', tag, len(data), 'bytes')


if __name__ == '__main__':
    if len(sys.argv) >= 3 and sys.argv[1] == 'export':
        export(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
    elif len(sys.argv) == 3 and sys.argv[1] == 'show':
        show(sys.argv[2])
    else:
        sys.exit(__doc__)
