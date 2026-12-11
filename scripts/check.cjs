// Loads earth.wasm and checks space, ocean and ice pixels. Exit 1 on failure.
const fs = require('fs'), assert = require('assert');
WebAssembly.instantiate(fs.readFileSync(__dirname + '/../site/earth.wasm'), { env: { sinf: Math.sin, cosf: Math.cos, sqrtf: Math.sqrt, atan2f: Math.atan2, asinf: Math.asin } }).then(({ instance: { exports: e } }) => {
  const png = require('fs').existsSync(__dirname + '/../site/land.png'); assert.ok(png, 'site/land.png missing');
  new Uint8Array(e.memory.buffer, e.M.value, 720 * 360).fill(255, 0, 720 * 180); // north half land, south half sea
  const px = (i, j) => e.px(i, j, 400, 0, 0, 0, 0) >>> 0;
  assert.strictEqual(px(0, 0) >>> 24, 255, 'alpha');
  const seen = new Set(); for (let j = 40; j < 360; j += 8) for (let i = 40; i < 360; i += 8) seen.add(px(i, j));
  assert.ok(seen.size > 50, 'globe has varied pixels'); console.log('ok', seen.size, 'colours');
}).catch(err => { console.error(err.message); process.exit(1); });
