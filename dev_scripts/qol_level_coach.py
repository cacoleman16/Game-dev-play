"""Puts the Level Coach (data/scripts/qol_leveling.inc) in every Kanto, Sevii and
Hoenn Pokemon Center that has the Shiny Painter. Idempotent. Picks the first free
spot that keeps every other person, sign and door reachable. Seika's Centers get
her from seika/common.py."""
import glob
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCRIPT = 'QoL_EventScript_LevelCoach'
SIDES = ((0, 1), (1, 0), (-1, 0), (0, -1))


def reach(free, start):
    seen, todo = {start}, [start]
    while todo:
        x, y = todo.pop()
        for dx, dy in SIDES:
            t = (x + dx, y + dy)
            if t in free and t not in seen:
                seen.add(t)
                todo.append(t)
    return seen


def met(seen, people, others):
    """People the player can talk to from the front or side; signs and doors from anywhere."""
    front = {(x, y) for x, y in people if {(x, y + 1), (x + 1, y), (x - 1, y)} & seen}
    return front | {('other', x, y) for x, y in others if {(x, y), (x, y + 1), (x + 1, y), (x - 1, y), (x, y - 1)} & seen}


def main():
    layouts = {l['id']: l for l in json.load(open(ROOT + '/data/layouts/layouts.json'))['layouts'] if l and 'id' in l}
    for f in sorted(glob.glob(ROOT + '/data/maps/*PokemonCenter_1F*/map.json')):
        name = f.split(os.sep)[-2]
        raw = open(f, encoding='utf-8').read()
        d = json.loads(raw)
        if name.startswith(('Seika_', 'Skyrift_')) or not any(o.get('script') == 'QoL_EventScript_ShinyPainter' for o in d.get('object_events') or ()):
            continue
        objs = [o for o in d['object_events'] if o['script'] != SCRIPT]
        l = layouts[d['layout']]
        w, h = l['width'], l['height']
        b = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
        people = {(o['x'], o['y']) for o in objs}
        warps = {(e['x'], e['y']) for e in d['warp_events']}
        free = {(x, y) for y in range(h) for x in range(w) if not int.from_bytes(b[(y * w + x) * 2:][:2], 'little') & 0xC00} - people
        out = max(warps, key=lambda p: p[1])
        start = out if out in free else (out[0], out[1] - 1)
        others = warps | {(e['x'], e['y']) for e in d.get('bg_events') or ()}
        before = reach(free, start)
        want = met(before, people, others)
        px, py = next((o['x'], o['y']) for o in objs if o['script'] == 'QoL_EventScript_ShinyPainter')
        # next to the painter first, then anywhere against the back wall, then nearby
        spots = sorted(before - warps, key=lambda p: (abs(p[0] - px) + 3 * abs(p[1] - py), p))
        for x, y in spots:
            after = reach(free - {(x, y)}, start)
            if (x, y + 1) in after and want <= met(after, people, others) and len(after) >= len(before) - 1 and (x, y - 1) not in people:
                break
        else:
            print('no room for the coach in', name)
            continue
        new = dict(next(o for o in objs if o['script'] == 'QoL_EventScript_ShinyPainter'))
        new.update(graphics_id='OBJ_EVENT_GFX_CRUSH_GIRL', x=x, y=y, script=SCRIPT)
        d['object_events'] = objs + [new]
        text = json.dumps(d, ensure_ascii=False, indent=2) + '\n'
        if text != raw:
            open(f, 'w', encoding='utf-8').write(text)
        print('%-36s %d,%d' % (name, x, y))


if __name__ == '__main__':
    main()
