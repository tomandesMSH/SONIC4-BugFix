"""Reader for the game's #AMB archives.  Usage: python tools/amb.py FILE.AMB"""
import struct
import sys


def amb(b):
    """Return [(name, data)] of one archive."""
    if b[:4] != b"#AMB":
        raise ValueError("not an #AMB archive")
    count, table, _, names = struct.unpack_from("<4I", b, 0x10)
    out = []
    for i in range(count):
        start, size = struct.unpack_from("<2I", b, table + 16 * i)
        name = b[names + 32 * i:names + 32 * i + 32].split(b"\0")[0].decode("latin1") if names else ""
        out.append((name, b[start:start + size]))
    return out


if __name__ == "__main__":
    with open(sys.argv[1], "rb") as f:
        for i, (name, data) in enumerate(amb(f.read())):
            print(i, name, len(data))
