"""The pictures the game saved itself in textures\\dump, with the setting "Save the game's pictures" of the workshop:
everything the other parts do not make from the disc (the menus before a race, the pause menu, the words of the
tricks, the riders' faces, ...). Play with that setting on, then run this part; the more of the game was seen, the
more pictures it makes. Words and drawn pictures (see-through parts or few colours) get the anime AI, photos (the sky,
the mountains) the photo AI, as the courses do. 4 times as fine."""
import os
import numpy as np
from PIL import Image

DUMP = os.path.join('textures', 'dump')


def kind_of(points):
    """'anime' or 'photo' for RGBA points"""
    if (points[:, :, 3] == 0).any():
        return 'anime'
    colours = len(np.unique(points[:, :, :3].reshape(-1, 3), axis=0))
    return 'anime' if colours <= 16 else 'photo'


def make(discs, job):
    from ai import esrgan_rgba
    if not os.path.isdir(DUMP):
        print('  textures\\dump is not there: play with "Save the game\'s pictures" on first')
        return
    for name in sorted(os.listdir(DUMP)):
        key, _, size = name[:-4].partition('_')
        try:
            w, h = (int(n) for n in size.split('x'))
        except ValueError:
            continue
        if len(key) != 16 or min(w, h) < 4:  # a line of a picture: nothing for the AI to do
            continue
        path = os.path.join(DUMP, name)

        def picture(path=path):
            img = Image.open(path).convert('RGBA')
            return esrgan_rgba(img, kind_of(np.asarray(img)))
        job('ai dump', key, '%s dump' % key, picture)
