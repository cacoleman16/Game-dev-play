#!/usr/bin/env python3
"""[QoL] Art for the Veiled Isles (docs/VEILED_ISLES.md), made from art that is
already in the repo: Team Umbra's violet palettes, the snow palettes for the
Frostveil maps, and the Rift Den sprite. Run it again after editing."""
import colorsys
import math
import os

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
P = lambda *a: os.path.join(ROOT, *a)


def read_pal(path):
    return [tuple(int(v) for v in l.split()[:3]) for l in open(P(path)).read().split('\n')[3:19]]


def write_pal(path, cols):
    os.makedirs(os.path.dirname(P(path)), exist_ok=True)
    with open(P(path), 'w', newline='') as f:
        f.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c) for c in cols))


def png_pal(path):
    p = Image.open(P(path)).getpalette()[:48]
    p += [0] * (48 - len(p))
    return [tuple(p[i * 3:i * 3 + 3]) for i in range(16)]


def umbra(c):
    """Uniform colours to violet; skin and near-white stay."""
    h, s, v = colorsys.rgb_to_hsv(*[x / 255 for x in c])
    if .02 < h < .13 and s > .15 and v > .55 or s < .25 and v > .72 or v < .1:
        return c
    s, v = (max(s * .8, .42), v * .85) if s > .25 else (.38, v * .95)
    return tuple(int(x * 255) for x in colorsys.hsv_to_rgb(.76, s, v))


def snow(c):
    """Grass and leaves to snow, sand to trodden snow; the rest a little colder."""
    r, g_, b = c
    if c in ((255, 0, 255), (255, 0, 0), (0, 0, 0), (255, 255, 0)):
        return c
    lum = .3 * r + .59 * g_ + .11 * b
    if g_ > r + 8 and g_ >= b:                      # green
        t = min(1, lum / 185)
        return tuple(int(a + (z - a) * t) for a, z in zip((40, 66, 104), (236, 243, 252)))
    if r > b + 60 and g_ > b + 40 and r > 180:      # sand and straw
        t = lum / 235
        return tuple(min(255, int(k * t)) for k in (196, 206, 226))
    return (int(r * .94), int(g_ * .97), min(255, int(b * 1.02)))


def den():
    """Rift Den: a ring of rock with violet light pouring out."""
    cols = [(115, 197, 164), (24, 16, 40), (66, 52, 82), (102, 86, 118), (142, 126, 158), (52, 16, 96), (96, 32, 160),
            (148, 60, 214), (196, 112, 246), (232, 176, 255), (255, 240, 255), (120, 220, 255), (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0)]
    im = Image.new('P', (32, 32), 0)
    im.putpalette([v for c in cols for v in c] + [0] * (768 - 48))
    px = im.load()
    for y in range(32):
        for x in range(32):
            dx, dy = (x - 15.5) / 14.5, (y - 23) / 7.5
            d = math.hypot(dx, dy)
            if d <= 1.0:
                a = math.atan2(dy, dx)
                if d > .74:                         # the rocks
                    k = (int((a + math.pi) * 14 / (2 * math.pi)) * 7) % 3
                    seam = ((a + math.pi) * 14 / (2 * math.pi)) % 1
                    px[x, y] = 1 if d > .95 or seam < .12 else (4 if d < .82 and dy < 0 else 3 - (k == 0))
                else:                               # the swirl
                    px[x, y] = 5 + int((a * 2 / math.pi + d * 5) % 2 + (1 - d) * 3.6) % 6
            elif y < 23 and abs(x - 15.5) < 9.5 - (23 - y) * .12:   # the light
                fade = (23 - y) / 23
                edge = abs(x - 15.5) / 9.5
                if (x * 3 + y * 5) % 7 / 7 > fade * .75 + edge * .45:
                    px[x, y] = 9 if edge < .3 else 8 if edge < .62 else 7
    for x, y in ((9, 5), (22, 9), (15, 1), (12, 12), (20, 3)):
        px[x, y] = 10
    px[23, 14] = px[8, 9] = 11
    im.save(P('graphics/object_events/pics/misc/qol_rift_den.png'))
    write_pal('graphics/object_events/palettes/qol_rift_den.pal', cols)


def main():
    write_pal('graphics/object_events/palettes/qol_umbra.pal', [umbra(c) if i else c for i, c in enumerate(read_pal('graphics/object_events/palettes/npc_white.pal'))])
    write_pal('graphics/object_events/palettes/qol_umbra_hood.pal', [umbra(c) if i else c for i, c in enumerate(read_pal(HOOD))])
    for n in ('rocket_grunt_m_frlg', 'rocket_grunt_f_frlg', 'elite_four_lorelei_frlg', 'magma_admin', 'magma_grunt_f'):
        write_pal('graphics/trainers/palettes/qol_umbra_%s.pal' % n,
                  [umbra(c) if i else c for i, c in enumerate(png_pal('graphics/trainers/front_pics/%s.png' % n))])
    for i in range(16):
        src = 'data/tilesets/primary/general_frlg/palettes/%02d.pal' % i
        write_pal('data/tilesets/primary/general_snow_frlg/palettes/%02d.pal' % i, [snow(c) for c in read_pal(src)])
    den()


HOOD = 'graphics/object_events/palettes/npc_2.pal'
if __name__ == '__main__':
    main()
