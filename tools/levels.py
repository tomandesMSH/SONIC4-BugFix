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


