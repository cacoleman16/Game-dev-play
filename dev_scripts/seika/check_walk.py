#!/usr/bin/env python3
"""Checks that every object, sign and warp on the newest maps can be reached on
foot:  python3 dev_scripts/seika/check_walk.py [map name prefix]"""
import importlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import common as c  # noqa: E402
import qol_maptools as mt  # noqa: E402

prefix = sys.argv[1] if len(sys.argv) > 1 else 'Veiled_'
for name in build.MODULES:
    importlib.import_module(name).build()
bad = 0
STEPS = ((0, 1), (0, -1), (1, 0), (-1, 0))
for m in c.MAPS:
    if not m.name.startswith(prefix):
        continue
    if isinstance(m.layout, str):
        L = mt.layouts()[m.layout]
        grid = mt.read_blocks(L['blockdata_filepath'], L['width'], L['height'])
        pair = mt.TilesetPair(L['primary_tileset'], L['secondary_tileset'])
    else:
        grid = m.layout.resolve()
        prim = getattr(m.layout, 'primary', 'gTileset_General_Frlg')
        pair = mt.TilesetPair('gTileset_General_Frlg' if 'Snow' in prim else prim, m.layout.secondary)
    H, W = len(grid), len(grid[0])
    warps = {(w['x'], w['y']) for w in m.warps}
    solid = {(o['x'], o['y']) for o in m.objects if o['flag'] == '0' and 'WANDER' not in o['movement_type']}

    def free(x, y):
        return 0 <= x < W and 0 <= y < H and (x, y) not in solid and ((grid[y][x] >> 10) & 3 == 0 or (x, y) in warps)

    def water(x, y):
        return 0x10 <= pair.behavior(grid[y][x] & 0x3FF) <= 0x1B
    start = next(iter(sorted(warps)), None) or {'ICE': (9, 14), 'GRAVES': (7, 16), 'RUINS': (11, 14), 'LAB': (11, 13), 'GLADE': (12, 16), 'DREAM': (22, 33)}.get(m.name.split('_')[-1].upper(), None)
    if start is None:
        start = (1, 20)
    seen, todo = {start}, [start]
    while todo:
        x, y = todo.pop()
        for dx, dy in STEPS:
            q = (x + dx, y + dy)
            if q not in seen and free(*q) and not water(*q):
                seen.add(q)
                todo.append(q)

    def near(x, y):
        return (x, y) in seen or any((x + dx, y + dy) in seen for dx, dy in STEPS)
    for kind, things in (('object', m.objects), ('sign', m.bgs), ('warp', m.warps)):
        for o in things:
            x, y = o['x'], o['y']
            on_wall = kind == 'object' and (grid[y][x] >> 10) & 3
            if not near(x, y) or on_wall:
                bad += 1
                print('%s: %s at (%d,%d) %s %s' % (m.name, kind, x, y, 'stands in a wall' if on_wall else 'cannot be reached', o.get('script') or o.get('dest_map')))
            if kind == 'warp':
                b = pair.behavior(grid[y][x] & 0x3FF)
                if b not in (0x60, 0x61, 0x65, 0x69, 0x0F, 0xEB, 0xEC, 0xED, 0xEE):
                    bad += 1
                    print('%s: warp (%d,%d) tile behaviour %#x does nothing' % (m.name, x, y, b))
    print('%-28s %dx%d, %d tiles walkable' % (m.name, W, H, len(seen)))
sys.exit(bool(bad))
