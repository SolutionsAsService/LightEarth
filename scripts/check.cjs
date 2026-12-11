// Loads site/earth.wasm and checks the pyEarth math (WGS84 equator / pole radii, rotation). Exit 1 on failure.
const fs = require('fs'), assert = require('assert'), near = (a, b) => assert.ok(Math.abs(a - b) < 1e-6, a + ' != ' + b);
WebAssembly.instantiate(fs.readFileSync(__dirname + '/../site/earth.wasm'), { env: { sin: Math.sin, cos: Math.cos, sqrt: Math.sqrt } }).then(({ instance: { exports: e } }) => {
  const I = new Float64Array(e.memory.buffer, e.I.value, 6), O = new Float64Array(e.memory.buffer, e.O.value, 9);
  I.set([0, 0, 90, 0, 0, 90]); e.ecef(3); e.rot(3, 0, 0, 0);   // (lon 0, lat 0), (lon 90, lat 0), (lon 0, lat 90)
  near(O[0], 6.378137); near(O[1], 0); near(O[3], 0); near(O[4], 6.378137); near(O[8], 6.35675231);
  e.rot(3, 90, 0, 0); near(O[8], 0); near(O[7], -6.35675231);   // glRotated(90, 1, 0, 0): pole goes from +z to -y
  const w = fs.readFileSync(__dirname + '/../site/world.bin'); assert.ok(w.readUInt32LE(0) > 500, 'world.bin rings');
  console.log('ok', w.readUInt32LE(0), 'rings');
}).catch(err => { console.error(err.message); process.exit(1); });
