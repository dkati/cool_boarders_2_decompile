#!/usr/bin/env python3
"""HD pictures for port/hd_pictures.c, made by an AI from the player's own discs (nothing of the game is in the repo):

    python tools/hd/make_hd.py [menus] [riders] [rivals] [courses] [dump]

Without a part it makes all of them. The discs are found by what is on them in original_rom (the American one is
needed, the Japanese one adds its menu). dump makes the pictures the game saved in textures\\dump while it was played
with the workshop's setting "Save the game's pictures" on: what the other parts cannot make from the disc. The pictures
go into textures\\ai, ai riders, ai menu riders, ai rivals, ai courses and ai dump;
one that is there already is not made again, so it can be stopped and run again. Needs Python with numpy, pillow,
opencv-python and torch (tools/hd/requirements.txt); the two AI models (about 85 MB) are downloaded on the first run.
Run it from the repo's folder; rivals also builds a small program with the GCC of port/build.sh."""
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import psx  # noqa: E402

PARTS = ['menus', 'riders', 'rivals', 'courses', 'dump']


def main():
    parts = [a for a in sys.argv[1:] if a in PARTS] or PARTS
    if any(a not in PARTS for a in sys.argv[1:]):
        raise SystemExit(__doc__)
    found = psx.find_discs()
    if 'usa' not in found:
        raise SystemExit('the American disc (SCUS_943.58) is not in original_rom')
    discs = {kind: psx.extracted(path, kind) for kind, path in found.items() if kind in ('usa', 'japan')}

    have = {}
    for top, _, files in os.walk('textures'):
        if os.path.basename(top) != 'dump':
            for f in files:  # a name may have several keys: key+key+... (pieces side by side)
                if f.lower().endswith('.png'):
                    keys = f[:-4].split(' ')[0].split('@')[0].split('+')
                    have.update((k[:16], top) for k in keys)
    count = {'made': 0, 'there': 0}
    start = time.time()

    def job(folder, key, name, make):
        """Make the picture key as textures/folder/name.png, if no picture of it is there"""
        if key in have:
            count['there'] += 1
            return
        out = os.path.join('textures', folder)
        os.makedirs(out, exist_ok=True)
        make().save(os.path.join(out, name + '.png'))
        have[key] = out
        count['made'] += 1
        if count['made'] % 25 == 0:
            print('  %d made, %d s' % (count['made'], time.time() - start), flush=True)

    for part in parts:
        print(part, flush=True)
        __import__(part).make(discs, job)
    print('%d made, %d were there already, %d s' % (count['made'], count['there'], time.time() - start))


if __name__ == '__main__':
    main()
