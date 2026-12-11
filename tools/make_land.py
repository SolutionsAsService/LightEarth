"""Rasterize a world shapefile into site/land.png: 720x360 land mask (white = land), row 0 = 90N, column 0 = 180W.
usage: python3 tools/make_land.py "path/to/World countries_1.shp"   (needs: pip install pyshp pillow)"""
import sys, shapefile
from PIL import Image, ImageDraw
S = 4; W, H = 720 * S, 360 * S
im = Image.new("L", (W, H), 0); d = ImageDraw.Draw(im)
for sh in shapefile.Reader(sys.argv[1]).shapes():
    pts, parts = sh.points, list(sh.parts) + [len(sh.points)]
    for a, b in zip(parts, parts[1:]):
        for dx in (0, -360, 360):                      # wrap polygons that cross the antimeridian
            d.polygon([((x + dx + 180) / 360 * W, (90 - y) / 180 * H) for x, y in pts[a:b]], fill=255)
im.resize((720, 360), Image.BOX).save(sys.argv[2] if len(sys.argv) > 2 else "site/land.png", optimize=True)
