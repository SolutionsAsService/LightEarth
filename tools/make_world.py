"""Convert a world shapefile to site/world.bin: u32 ring count, then per ring u32 n and n x (int16 lon*90, int16 lat*90).
Only outer rings are kept, as pyEarth.py draws only polygon.exterior.  usage: python3 tools/make_world.py "shapefiles/World countries_1.shp" site/world.bin
needs: pip install pyshp"""
import sys, struct, shapefile
rings = []
for sh in shapefile.Reader(sys.argv[1]).shapes():
    p, parts = sh.points, list(sh.parts) + [len(sh.points)]
    for a, b in zip(parts, parts[1:]):
        r = p[a:b]
        if len(r) > 3 and sum(x0*y1 - x1*y0 for (x0, y0), (x1, y1) in zip(r, r[1:] + r[:1])) < 0:   # clockwise = outer ring
            rings.append(r)
out = bytearray(struct.pack("<I", len(rings)))
for r in rings:
    out += struct.pack("<I", len(r)) + b"".join(struct.pack("<hh", round(x*90), round(y*90)) for x, y in r)
open(sys.argv[2], "wb").write(out); print(len(rings), "rings", sum(map(len, rings)), "points", len(out), "bytes")
