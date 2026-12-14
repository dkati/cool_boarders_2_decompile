"""Draws the icons of both programs: python tools/port/make_icons.py (needs Pillow). Writes port/cb2.ico and
editor/cb2workshop.ico. Each size is drawn for itself, the small ones with less in them."""
import math
from PIL import Image, ImageDraw, ImageFilter

SIZES = [16, 20, 24, 32, 40, 48, 64, 128, 256]
BIG = 1024


def gradient(top, bottom):
    strip = Image.new("RGB", (1, BIG))
    strip.putdata([tuple(round(a + (b - a) * y / BIG) for a, b in zip(top, bottom)) for y in range(BIG)])
    return strip.resize((BIG, BIG)).convert("RGBA")


def stick(draw, middle, angle, along, across, colour, round_end=True):
    """A thick line with round ends, around middle + along the direction"""
    dx, dy = math.cos(angle), math.sin(angle)
    a, b = [(middle[0] + dx * t, middle[1] + dy * t) for t in along]
    nx, ny = -dy * across / 2, dx * across / 2
    draw.polygon([(a[0] + nx, a[1] + ny), (b[0] + nx, b[1] + ny), (b[0] - nx, b[1] - ny), (a[0] - nx, a[1] - ny)], fill=colour)
    if round_end:
        for x, y in (a, b):
            draw.ellipse([x - across / 2, y - across / 2, x + across / 2, y + across / 2], fill=colour)


def board(picture, middle, angle, length, width, small):
    shadow = Image.new("RGBA", picture.size)
    stick(ImageDraw.Draw(shadow), (middle[0] + 14, middle[1] + 30), angle, (-length / 2, length / 2), width + 34, (6, 20, 60, 130))
    picture.alpha_composite(shadow.filter(ImageFilter.GaussianBlur(16)))
    d = ImageDraw.Draw(picture)
    stick(d, middle, angle, (-length / 2, length / 2), width + (64 if small else 40), (255, 255, 255, 255))
    stick(d, middle, angle, (-length / 2, length / 2), width, (235, 38, 60, 255))
    stick(d, middle, angle, (-length / 2 + width * .1, length / 2 - width * .1), width * (.34 if small else .26), (255, 202, 40, 255))
    if not small:
        for side in (-1, 1): # the bindings
            x, y = middle[0] + math.cos(angle) * length * .2 * side, middle[1] + math.sin(angle) * length * .2 * side
            stick(d, (x, y), angle + math.pi / 2, (-width * .3, width * .3), width * .34, (28, 32, 52, 255))


def frame(picture):
    """Round corners"""
    mask = Image.new("L", (BIG, BIG))
    ImageDraw.Draw(mask).rounded_rectangle([24, 24, BIG - 25, BIG - 25], 210, fill=255)
    out = Image.new("RGBA", (BIG, BIG))
    out.paste(picture, (0, 0), mask)
    return out


def game(small):
    p = gradient((18, 78, 190), (120, 205, 250))
    d = ImageDraw.Draw(p)
    d.polygon([(-60, 900), (330, 250), (520, 560), (690, 330), (1090, 900)], fill=(92, 130, 190, 255))
    d.polygon([(330, 250), (190, 483), (280, 450), (345, 530), (400, 440), (463, 468)], fill="white")
    d.polygon([(690, 330), (592, 462), (660, 440), (710, 510), (770, 445), (772, 447)], fill="white")
    d.polygon([(0, 800), (300, 700), (620, 760), (1024, 610), (1024, 1024), (0, 1024)], fill=(240, 248, 255, 255))
    d.polygon([(0, 900), (420, 830), (1024, 800), (1024, 1024), (0, 1024)], fill=(205, 226, 248, 255))
    if not small:
        for x, y, r in ((180, 640, 26), (120, 560, 16), (250, 740, 34), (150, 750, 20), (330, 850, 24), (820, 230, 14), (900, 330, 18)):
            d.ellipse([x - r, y - r, x + r, y + r], fill="white")
    board(p, (530, 520), -math.pi / 4, 620, 190 if small else 170, small)
    return frame(p)


def workshop(small):
    p = gradient((30, 42, 74), (58, 80, 130))
    d = ImageDraw.Draw(p)
    if not small: # squared paper, as in the editor
        for n in range(0, BIG, 128):
            d.line([(n, 0), (n, BIG)], fill=(74, 98, 150, 255), width=6)
            d.line([(0, n), (BIG, n)], fill=(74, 98, 150, 255), width=6)
    board(p, (500, 530), -math.pi / 4, 620, 190 if small else 170, small)
    # the pencil, across the board: its point is at the lower right
    angle, middle, width = math.pi / 4, (560, 560), 150 if small else 124
    shadow = Image.new("RGBA", p.size)
    stick(ImageDraw.Draw(shadow), (middle[0] + 10, middle[1] + 26), angle, (-390, 330), width + 20, (6, 14, 40, 140))
    p.alpha_composite(shadow.filter(ImageFilter.GaussianBlur(14)))
    d = ImageDraw.Draw(p)
    at = lambda t, n: (middle[0] + math.cos(angle) * t - math.sin(angle) * n, middle[1] + math.sin(angle) * t + math.cos(angle) * n)
    h, o = width / 2, 26 if small else 16
    d.polygon([at(-420 - o, -h - o), at(225, -h - o), at(400 + o * 2, 0), at(225, h + o), at(-420 - o, h + o)], fill="white")
    d.polygon([at(-420, -h), at(-330, -h), at(-330, h), at(-420, h)], fill=(250, 130, 150, 255))
    d.polygon([at(-330, -h), at(-280, -h), at(-280, h), at(-330, h)], fill=(190, 200, 214, 255))
    d.polygon([at(-280, -h), at(220, -h), at(220, h), at(-280, h)], fill=(38, 190, 160, 255))
    d.polygon([at(-280, h / 3), at(220, h / 3), at(220, h), at(-280, h)], fill=(22, 150, 128, 255))
    d.polygon([at(220, -h), at(400, 0), at(220, h)], fill=(250, 220, 170, 255))
    d.polygon([at(330, -h * .39), at(400, 0), at(330, h * .39)], fill=(28, 32, 52, 255))
    return frame(p)


for name, draw in (("port/cb2.ico", game), ("editor/cb2workshop.ico", workshop)):
    large, little = draw(False), draw(True)
    sizes = [(little if n <= 32 else large).resize((n, n), Image.LANCZOS) for n in SIZES]
    sizes[-1].save(name, sizes=[(n, n) for n in SIZES], append_images=sizes[:-1])
    print(name)
