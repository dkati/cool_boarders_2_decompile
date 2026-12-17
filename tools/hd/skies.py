#!/usr/bin/env python3
"""The skies of the courses, each as one picture to make finer by hand or with an AI:

    python tools/hd/skies.py

The sky is one strip of 768 x 256 points (8-bit, palette 0x7FF0) at x 640-1023, y 0-255 of VRAM, in each course's
picture sheet (DATA/CRSFBD), laid round the dome in 16 slices (src/ovl/shared/Sky_Draw.c). Each sky that is on the
American disc goes into textures\\dump\\skies as "KEY sky SHEET.png", at its PS1 size; the game does not read that
folder. Its finer version goes anywhere else in textures, with a name that begins with the same KEY (the fingerprint of
the whole strip, port/video.c), as wide as it is high times 3: port/video.c then draws the sky with it.
Run it from the repo's folder."""
import os
import sys
import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import psx  # noqa: E402
import courses  # noqa: E402

PAGE, CLUT, W, H = 0x8A, 0x7FF0, 768, 256
OUT = os.path.join('textures', 'dump', 'skies')


def main():
    found = psx.find_discs()
    if 'usa' not in found:
        raise SystemExit('the American disc (SCUS_943.58) is not in original_rom')
    disc = psx.extracted(found['usa'], 'usa')
    os.makedirs(OUT, exist_ok=True)
    seen = {}
    for name in sorted({sheet for _, sheet in courses.pairs(disc)}):
        pts = psx.texels(courses.sheet(disc, name), PAGE, CLUT, 0, 0, W - 1, H - 1)
        if len(np.unique(pts)) < 4:  # no sky on this sheet
            continue
        key = '%016x' % psx.picture_key(W, H, 1, pts)
        if key in seen:
            seen[key].append(name)
            continue
        seen[key] = [name]
        Image.fromarray(psx.colours()[pts]).save(os.path.join(OUT, '%s sky %s.png' % (key, name)))
    for key, names in seen.items():
        print(key, ' '.join(names))
    print('%d skies in %s' % (len(seen), OUT))


if __name__ == '__main__':
    main()
