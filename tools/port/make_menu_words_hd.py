"""The HD pictures of the words TIME and TRICK beside COMPETITION on the main menu. The game puts those words
together from the menu's own yellow letters (_menu_words in src/ovl/mode_sel.c); this does the same with the HD
pictures of those words in textures (CONTEST, MASTER and 1P, 4 times as large), makes them blue as the game makes
their palette, and puts the two words there with the fingerprints the game gives them.

    python tools/port/make_menu_words_hd.py [textures folder]

The pieces must stay as s_pieces and s_letters in mode_sel.c. Needs Pillow."""
import glob
import os
import sys
from PIL import Image, ImageChops, ImageFilter

SCALE = 4
FROM = ["e8b428a432cbbfff", "e81790bdbe33f6ab", "c038b2526971ffa5"]  # CONTEST, MASTER, 1P
PIECES = [(0, 0, 4, 58, 70, 0, 0), (0, 5, 16, 61, 68, 0, 0), (2, 0, 16, 0, 7, 0, 0), (1, 0, 16, 0, 15, 0, 0),
          (0, 0, 16, 42, 51, 0, 0), (1, 0, 16, 53, 64, 0, 0), (0, 0, 16, 0, 12, 0, 0),
          (1, 0, 16, 53, 58, 0, 0), (1, 9, 16, 57, 64, 0, 0), (1, 9, 16, 57, 64, -9, 1)]
WORDS = {"d70b4b849cbecb73 menu trick.png": [(0, 2), (5, 1), (2, 1), (6, 1), (7, 3)],
         "3e77b6c5c56a8897 menu time.png": [(0, 2), (2, 1), (3, 1), (4, 1)]}
W, H = 64, 20


def find(folder, key):
    names = glob.glob(os.path.join(folder, "**", key + " *.png"), recursive=True)
    if not names:
        sys.exit("no HD picture " + key + " in " + folder)
    return Image.open(names[0]).convert("RGBA")


def lighter(img):
    """The lower half's darker yellow as the upper half's lighter one (the K's arm is its leg turned up)"""
    r, g, b, a = img.split()
    r, g = (c.point(lambda v: min(255, int(v * 1.25))) for c in (r, g))
    b = b.point(lambda v: min(255, int(v * 1.6)))
    return Image.merge("RGBA", (r, g, b, a))


def blue(img):
    """Yellow to blue as the game does it: red and blue change places, less green"""
    r, g, b, a = img.split()
    return Image.merge("RGBA", (b.point(lambda v: v * 2 // 3), g.point(lambda v: v * 3 // 4), r, a))


def main():
    folder = sys.argv[1] if len(sys.argv) > 1 else "textures"
    src = [find(folder, k) for k in FROM]
    for name, letters in WORDS.items():
        out = Image.new("RGBA", (W * SCALE, H * SCALE), (0, 0, 0, 0))
        at = 1
        for first, count in letters:
            pieces = PIECES[first:first + count]
            left = min(p[3] for p in pieces)
            right = 0
            for f, y0, y1, x0, x1, dy, up in pieces:
                part = src[f].crop((x0 * SCALE, y0 * SCALE, (x1 + 1) * SCALE, (y1 + 1) * SCALE))
                if up:
                    part = lighter(part.transpose(Image.FLIP_TOP_BOTTOM))
                spot = ((at + x0 - left) * SCALE, (y0 + dy) * SCALE)
                under = out.crop((spot[0], spot[1], spot[0] + part.width, spot[1] + part.height))
                out.paste(Image.alpha_composite(under, part), spot)
                right = max(right, x1 - left)
            at += right
        # a dark edge where a cut has left a letter open
        edge = out.split()[3].filter(ImageFilter.MaxFilter(2 * SCALE - 1))
        back = Image.new("RGBA", out.size, (20, 20, 4, 0))
        back.putalpha(edge)
        out = blue(Image.alpha_composite(back, out))
        out.crop((0, 0, (W - 1) * SCALE, (H - 1) * SCALE)).save(os.path.join(folder, name))
        print("wrote", os.path.join(folder, name))


if __name__ == "__main__":
    main()
