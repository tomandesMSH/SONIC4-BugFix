"""Lists homing chains over deep drops in every level.

Usage: python tools/levels.py GAME_DIR EVENT_TABLE.cs

GAME_DIR is your own installed game, it is only read. EVENT_TABLE.cs is AppMain.cctor.cs
from the WanKerr/Sonic4Episode1 decompilation, used only for the names of event ids.
The result is a list of places to try, not proof that a place is blocked.
"""
import os
import re
import struct
import sys

from amb import amb

LEVELS = [(z, z + a) for z in "1234" for a in ("1", "2", "3", "BOSS")] + [("F", "FB")]
DEEP = 200   # px, about twice the jump height


def event_names(path):
    src = open(path, encoding="utf-8-sig").read()
    start = src.index("g_gm_event_tbl = new")
    body = src[start:src.index("};", start)]
    return [(m[1] or "null").replace("Gm", "", 1).replace("Init", "")
            for m in re.finditer(r"new Del__\((\w+)\)|\bnull\b", body)]


def load(game, zone, level):
    """Return (solid 8 px cells, events) of one level."""
    def read(name):
        with open(os.path.join(game, "G_ZONE" + zone, "MAP", name), "rb") as f:
            return amb(f.read())
    files = {n.split("\\")[-1]: b for n, b in read("ZONE%s_MAP.AMB" % level)}
    heights = {n.split(".")[-1]: b for n, b in read("ZONE%s_ATTR.AMB" % zone)}["DF"]

    solid = None
    for layer in "AB":
        b = files["ZONE%s_ATTR_%s.MP" % (level, layer)]
        w, h = struct.unpack_from("<HH", b)
        if solid is None:
            solid = [bytearray(w * 8) for _ in range(h * 8)]
        for i in range(w * h):
            v = struct.unpack_from("<H", b, 4 + 2 * i)[0]
            block, rot, flip_h, flip_v = v & 4095, v >> 12 & 3, v >> 14 & 1, v >> 15
            if not block:
                continue
            for cy in range(8):
                for cx in range(8):
                    x, y = 7 - cx if flip_h else cx, 7 - cy if flip_v else cy
                    for _ in range(rot):
                        x, y = y, 7 - x
                    cell = 4 + block * 512 + (y * 8 + x) * 8
                    if any(heights[cell:cell + 8]):
                        solid[i // w * 8 + cy][i % w * 8 + cx] = 1

    b = files["ZONE%s.EV" % level]
    w, h = struct.unpack_from("<HH", b)
    events = []
    for i in range(w * h):
        o = struct.unpack_from("<I", b, 4 + 4 * i)[0]
        for r in range(struct.unpack_from("<H", b, o)[0]):
            px, py, event = struct.unpack_from("<BBH", b, o + 2 + 12 * r)
            events.append((i % w * 256 + px, i // w * 256 + py, event))
    return solid, events


def drop(solid, x, y):
    """Distance to the ground below, None when there is none."""
    col = min(len(solid[0]) - 1, x // 8)
    return next((r * 8 - y for r in range(max(0, y // 8), len(solid)) if solid[r][col]), None)


def chains(solid, events, names):
    """Group enemies that hang over a deep drop."""
    out = []
    for x, y, event in sorted(events):
        # Gabu is the fish that jumps out of the water, not a stepping stone.
        if event >= 60 or not names[event].startswith("Ene") or names[event] == "EneGabu":
            continue
        d = drop(solid, x, y)
        if d is not None and d <= DEEP:
            continue
        for c in out:
            if any(abs(x - q[0]) <= 200 and abs(y - q[1]) <= 200 for q in c):
                c.append((x, y, event, d))
                break
        else:
            out.append([(x, y, event, d)])
    return out


def main():
    names = event_names(sys.argv[2])
    for zone, level in LEVELS:
        solid, events = load(sys.argv[1], zone, level)
        found = chains(solid, events, names)
        print("%s: %d events, %d chains" % (level, len(events), len(found)))
        for c in found:
            print("   x %d-%d  y %d  %d x %s%s" % (c[0][0], c[-1][0], c[0][1], len(c), names[c[0][2]][3:],
                                                  "  bottomless" if any(q[3] is None for q in c) else ""))


if __name__ == "__main__":
    main()
