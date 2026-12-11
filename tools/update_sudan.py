"""Split the single pre-2011 Sudan polygon of a shapefile into Sudan and South Sudan, with no gaps to the neighbours.
The two new polygons tile the OLD Sudan polygon exactly, so every border with Egypt, Libya, Chad, CAR, DRC, Uganda, Kenya,
Ethiopia and Eritrea stays as it was; only the new Sudan / South Sudan border is added (from tools/sudan.json, Natural Earth 1:50m, public domain).
usage: python3 tools/update_sudan.py "shapefiles/World countries_1.shp" out.shp     needs: pip install pyshp shapely"""
import sys, os, json
import shapefile
from shapely.geometry import Polygon
from shapely.geometry.polygon import orient
ne = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'sudan.json')))
src = shapefile.Reader(sys.argv[1]); shapes = src.shapes()
i = next(i for i, s in enumerate(shapes) if 21 < s.bbox[0] < 23 and 38 < s.bbox[2] < 39 and 3 < s.bbox[1] < 4)   # the old Sudan
old = Polygon(shapes[i].points).buffer(0)
core = old.intersection(Polygon(ne['Sudan']).buffer(0).buffer(.15))      # Sudan proper, a little generous
south = old.difference(core); south = max(south.geoms, key=lambda g: g.area) if south.geom_type == 'MultiPolygon' else south   # keep the big southern piece
sudan = old.difference(south)                                              # Sudan = everything else of the old polygon
rings = lambda g: [list(orient(p, -1.0).exterior.coords) for p in (g.geoms if g.geom_type == 'MultiPolygon' else [g])]   # clockwise outer rings, like the file
w = shapefile.Writer(shp=open(sys.argv[2], 'wb'), shx=open(sys.argv[2][:-4] + '.shx.tmp', 'wb'), shapeType=shapefile.POLYGON)
for k, s in enumerate(shapes):
    if k == i: w.poly(rings(sudan)); w.poly(rings(south))
    else: w.shape(s)
w.close(); os.remove(sys.argv[2][:-4] + '.shx.tmp')
print('sudan %.2f deg2, south sudan %.2f deg2, old %.2f deg2' % (sudan.area, south.area, old.area))
