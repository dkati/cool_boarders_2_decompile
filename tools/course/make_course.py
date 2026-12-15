"""Makes a course of the player's own from a route: courses/NAME.json into courses/NAME.cb2c (course_file.py says
what is in that file, port/own_course.c reads it).

    python tools/course/make_course.py NAME      courses/NAME.json, or tools/course/NAME.json

The route is a list of segments, one after the other, from the top:
    {"base": "SS1",
     "segments": [{"length": 30000, "turn": 0, "steep": 0.3, "width": 7000}, ...]}
length  how long, in the game's units (a piece of course is 5000; a rider at 100 km/h goes about 1700 a second)
turn    degrees the course turns over the segment: + one way, - the other
steep   how far down for each unit forward (0.3 is a good slope, 0.6 steep)
width   from one edge to the other
base    the course whose sky, lights, music and texture sheet it borrows (SS1: the one with nothing else in its code)

What it makes: the snow, with edges that rise a little; the course pieces, linked one after the other; the lines of
the two sections and of the finish, a short way on after the finish; where a rider who fell is put back; the times
of the sections and the start places; no announcer at the base course's places and no replay cameras. The rest of
the base course's file (its arrow and other models) is copied.
"""
import json
import math
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import course_file  # noqa: E402

PIECE = 5000             # length of a piece of course
ROWS = 4                 # rows of ground in a piece
ACROSS = [-1, -0.85, -0.55, -0.2, 0.2, 0.55, 0.85, 1]  # where the corners are, from edge to edge
BANK = 700               # how much the edges rise
STEP = 50                # the route is followed in steps of this
START_RUN = 2 * PIECE    # straight, gentle start before the route
END_RUN = 5 * PIECE      # gentle run-out after the finish
TILE_PAGE, TILE_CLUT = 0x18, 0x7030  # SS1's groomed snow: u, v 0 to 126 on this page
SPOTS = 58
MS_PER_PIECE = 3000      # time given for each piece of a section

# kinds of line (src/ovl/shared/lines_crossed.h)
SECTION1, SECTION2, FINISH = 0x31, 0x32, 0x34


class Route:
    """The middle of the course at every distance s from the top: x, y, z, the angle it heads at, its width"""

    def __init__(self, segments):
        segs = [{'length': START_RUN, 'turn': 0, 'steep': 0.15, 'width': segments[0]['width']}] + segments
        segs.append({'length': END_RUN, 'turn': 0, 'steep': 0.06, 'width': segments[-1]['width']})
        a = 0.0
        steep, width = segs[0]['steep'], segs[0]['width']
        self.points = []
        s0 = -PIECE / 2  # the first piece starts half a piece before its middle
        self.finish = s0 + sum(g['length'] for g in segs[:-1])  # where the run-out begins
        x, y, z = 0.0, s0 * steep, -s0  # half a piece back up from the middle of piece 0, (0, 0, 0): it goes to -z
        s = s0
        for seg in segs:
            n = max(1, int(round(seg['length'] / STEP)))
            turn = math.radians(seg.get('turn', 0)) / n
            for i in range(n):
                f = min(1.0, (i + 1) * STEP / 2000)  # steepness and width change over the first 2000
                st = steep + (seg['steep'] - steep) * f
                wd = width + (seg['width'] - width) * f
                self.points.append((s, x, y, z, a, wd))
                a += turn
                x += -math.sin(a) * STEP
                z += -math.cos(a) * STEP
                y += st * STEP
                s += STEP
            steep, width = seg['steep'], seg['width']
        self.points.append((s, x, y, z, a, width))
        self.end = s

    def at(self, s):
        i = min(max(0, int((s - self.points[0][0]) / STEP)), len(self.points) - 2)
        p, q = self.points[i], self.points[i + 1]
        f = (s - p[0]) / STEP
        return [p[k] + (q[k] - p[k]) * f for k in range(1, 6)]


def side(a):
    """the way across the course, heading at angle a"""
    return math.cos(a), -math.sin(a)


def game_angle(a):
    """the game's angle (4096 to a turn) of heading a: the game heads (-sin, -cos) too"""
    v = int(round(a * 4096 / (2 * math.pi))) & 4095
    return v - 4096 if v >= 2048 else v


def ground(route, s, f):
    """the world place of the snow at distance s, f across (-1 to 1)"""
    x, y, z, a, w = route.at(s)
    cx, cz = side(a)
    edge = max(0.0, (abs(f) - 0.55) / 0.45)
    return (int(round(x + cx * f * w / 2)), int(round(y - BANK * edge * edge)), int(round(z + cz * f * w / 2)))


def normal(a, b, c):
    """the way a triangle faces, 4096 long; up is -y"""
    u = [b[k] - a[k] for k in range(3)]
    v = [c[k] - a[k] for k in range(3)]
    n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
    if n[1] > 0:
        n = [-k for k in n]
    m = math.sqrt(sum(k * k for k in n)) or 1
    return [k / m for k in n]


def turned_right(a, b, c):
    """the game finds the ground in triangles whose corners go this way round, seen from above"""
    return (b[0] - a[0]) * (c[2] - a[2]) - (b[2] - a[2]) * (c[0] - a[0]) <= 0


def piece_model(route, i, centre):
    """the snow of piece i: corners (as the piece sees them), their normals, triangles (corner, u, v)"""
    rows = [i * PIECE - PIECE / 2 + r * PIECE / ROWS for r in range(ROWS + 1)]
    world = [[ground(route, s, f) for f in ACROSS] for s in rows]
    cols = len(ACROSS)
    tris = []
    for r in range(ROWS):
        for c in range(cols - 1):
            A, B, C, D = (r, c), (r, c + 1), (r + 1, c), (r + 1, c + 1)
            uv = {A: (0, 0), B: (126, 0), C: (0, 126), D: (126, 126)}
            for t in ((A, B, C), (B, D, C)):
                p = [world[k[0]][k[1]] for k in t]
                if not turned_right(*p):
                    t = (t[0], t[2], t[1])
                tris.append([(k[0] * cols + k[1], uv[k][0], uv[k][1]) for k in t])
    flat = [w for row in world for w in row]
    norms = [[0.0, 0.0, 0.0] for _ in flat]
    for t in tris:
        n = normal(*[flat[k[0]] for k in t])
        for k in t:
            norms[k[0]] = [norms[k[0]][j] + n[j] for j in range(3)]
    out_n = []
    for n in norms:
        m = math.sqrt(sum(k * k for k in n)) or 1
        out_n.append([int(round(k / m * 4096)) for k in n])
    local = [[w[k] - centre[k] for k in range(3)] for w in flat]
    for v in local:
        if max(abs(k) for k in v) > 16000:
            sys.exit('piece %d is too large: the course turns too sharply or is too wide' % i)
    return local, out_n, tris


def tmd(models):
    """one TMD with an object for each model"""
    head = struct.pack('<III', 0x41, 0, len(models))
    table, data = b'', b''
    at = 28 * len(models)
    for verts, norms, tris in models:
        prims = b''
        for t in tris:
            (v0, u0, w0), (v1, u1, w1), (v2, u2, w2) = t
            prims += struct.pack('<BBBB', 9, 6, 0, 0x34)
            prims += struct.pack('<BBHBBHBBH', u0, w0, TILE_CLUT, u1, w1, TILE_PAGE, u2, w2, 0)
            prims += struct.pack('<HHHHHH', v0, v0, v1, v1, v2, v2)
        vb = b''.join(struct.pack('<hhhh', *v, 0) for v in verts)
        nb = b''.join(struct.pack('<hhhh', *n, 0) for n in norms)
        p_at, v_at, n_at = at, at + len(prims), at + len(prims) + len(vb)
        table += struct.pack('<IIIIIIi', v_at, len(verts), n_at, len(norms), p_at, len(tris), 8)
        data += prims + vb + nb
        at += len(prims) + len(vb) + len(nb)
    return head + table + data


def make(name):
    path = os.path.join('courses', name + '.json')
    if not os.path.exists(path):
        path = os.path.join(os.path.dirname(os.path.abspath(__file__)), name + '.json')
    spec = json.load(open(path))
    base = course_file.NAMES.index(spec.get('base', 'SS1').upper())
    route = Route(spec['segments'])
    count = int((route.end + PIECE / 2) // PIECE)
    finish = int(round(route.finish / PIECE))
    count = max(count, finish + 3)
    centres = [ground(route, i * PIECE, 0) for i in range(count)]
    centres[0] = (0, 0, 0)
    models = [piece_model(route, i, centres[i]) for i in range(count)]

    # the lines: the two sections and the finish, across the middle of their pieces
    points, lines, piece_lines = [], [], [[] for _ in range(count)]
    for kind, k in ((SECTION1, max(2, finish // 3)), (SECTION2, max(3, finish * 2 // 3)), (FINISH, finish)):
        x, y, z, a, w = route.at(k * PIECE)
        cx, cz = side(a)
        dx, dz = -math.sin(a), -math.cos(a)
        ends = [(int(x + cx * w * 0.7), int(z + cz * w * 0.7)), (int(x - cx * w * 0.7), int(z - cz * w * 0.7))]
        # the rider crosses it the right way when (b - a) x heading > 0 (as on the game's courses)
        bx, bz = ends[1][0] - ends[0][0], ends[1][1] - ends[0][1]
        if bx * dz - bz * dx < 0:
            ends.reverse()
        points += ends
        lines.append((len(points) - 2, len(points) - 1, kind))
        for j in (k - 1, k, k + 1):
            if 0 <= j < count:
                piece_lines[j].append(len(lines) - 1)

    # the course head: pieces of 0x38 bytes, then the lists of their lines
    lists = b''
    pieces = b''
    list_at = 8 + 0x38 * count
    for i in range(count):
        nxt = (1, -1, -1) if i == 0 else (i - 1, i + 1 if i + 1 < count else -1, -1)
        here = 8 + 0x38 * i
        offset = list_at + len(lists) - here if piece_lines[i] else 0
        lists += b''.join(struct.pack('<H', k) for k in piece_lines[i])
        pieces += struct.pack('<3i3hhHHii6i', *centres[i], *nxt, -1, 0, len(piece_lines[i]), 0, offset,
                              i + 1, 0, 0, 0, 0, 0)
    head = struct.pack('<HHHH', 0x4A43, 1, count, 0) + pieces + lists
    walls = struct.pack('<4sHHii', b'JV\x01\x00', len(points), len(lines), 16, 16 + 8 * len(points))
    walls += b''.join(struct.pack('<ii', *p) for p in points) + b''.join(struct.pack('<HHH', *l) for l in lines)

    # the base course's other parts, as they are
    disc = course_file.disc_files()
    old = open(disc + 'DATA/CRS/CRS_%s.DAT' % course_file.NAMES[base], 'rb').read()
    offs = [struct.unpack_from('<i', old, 4 + 4 * k)[0] * 4 for k in range(old[3])] + [len(old)]
    extra = [old[offs[k]:offs[k + 1]] for k in (3, 4, 5)]

    entries = [tmd(models), head, walls] + extra
    pack = bytearray(b'OWN' + bytes([len(entries)]))
    at = 4 + 4 * len(entries)
    body = b''
    for e in entries:
        e = e + b'\0' * (-len(e) % 4)
        pack += struct.pack('<i', (at + len(body)) // 4)
        body += e
    pack += body

    # where a rider who fell is put back: in the middle of his piece, heading down the course
    spots = b''
    for i in range(1, min(count, SPOTS)):
        spots += struct.pack('<6h', i, i, -256, game_angle(route.at(i * PIECE)[3]), 0, 0)
    spots += struct.pack('<6h', -1, -1, 0, 0, 0, 0)
    spots = (spots + b'\0' * (12 * SPOTS))[:12 * SPOTS]
    s1, s2 = max(2, finish // 3), max(3, finish * 2 // 3)
    times = struct.pack('<3i', s1 * MS_PER_PIECE, (s2 - s1) * MS_PER_PIECE, (finish - s2) * MS_PER_PIECE)
    parts = [('GEOM', bytes(pack)), ('STRT', struct.pack('<6i', 280, 0, -260, 0, 0, 0)), ('SPOT', spots),
             ('TIME', times), ('PROG', struct.pack('<2i', finish, finish)),
             ('TALK', struct.pack('<30h', *([-1, 0, 0] * 10))), ('CAMS', struct.pack('<i', 0))]
    out = os.path.join('courses', name + '.cb2c')
    course_file.write(out, base, parts)
    print('wrote %s: %d pieces, the finish at %d, in place of %s' % (out, count, finish, course_file.NAMES[base]))


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    make(sys.argv[1])
