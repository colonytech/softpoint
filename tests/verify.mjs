// verify.mjs DIGEST: the module plays the hand of `test_softpoint digest` and leaves what the native build leaves, and the driver
// writes the bytes the core writes, event by event.
import { readFileSync } from "node:fs";
import { createSoftPoint, attach, SOFTPOINT_BYTES } from "../driver/softpoint-driver.mjs";
let fails = 0; const check = (name, ok) => { console.log(`${ok ? "pass" : "FAIL"} ${name}`); fails += !ok; };
const bytes = readFileSync(new URL("../wasm/softpoint.wasm", import.meta.url)), code = new WebAssembly.Module(bytes), c = new WebAssembly.Instance(code).exports;
check(`the module validates, ${bytes.length} bytes with 0 imports`, WebAssembly.Module.imports(code).length === 0);

const M = (1n << 64n) - 1n; let s = 77n;
const sm = () => { s = (s + 0x9E3779B97F4A7C15n) & M; let z = s; z = ((z ^ (z >> 30n)) * 0xBF58476D1CE4E5B9n) & M; z = ((z ^ (z >> 27n)) * 0x94D049BB133111EBn) & M; return z ^ (z >> 31n); };
const p = c.sp_plane(), mem = (at, n) => new Uint8Array(c.memory.buffer, at, n), page = new ArrayBuffer(SOFTPOINT_BYTES), soft = createSoftPoint(page), glass = new Uint8Array(page);
const X = Array(19).fill(0), Y = Array(19).fill(0), down = Array(19).fill(false), q = Array.from({ length: 16 }, () => [0n, 0n]);
const gear = (f) => [BigInt((f * 977) % 311 - 155), BigInt(1 + (f * f * 131) % 4093)], fold = (v) => { all = ((all ^ v) * 1099511628211n) & M; };
let all = 1469598103934665603n, met = 0, left = 0, apart = 0;
const key = c.sp_words(), seal = key + 16; new Uint32Array(c.memory.buffer, key, 4).set([11, 0xDEADBEEF, 5, 0x7FFFFFFF]);
for (let t = 0; t < 4000; t++) {
  for (let i = Number(sm() % 24n); i--;) {
    const r = sm(), k = Number(r % 19n), what = Number(r >> 8n & 0xffffffn) % 16, name = 1000 + k * 7, pad = Number(r >> 52n & 1023n); let told, wrote;
    if (!down[k]) { X[k] = Number(r >> 20n & 0xfffffn); Y[k] = Number(r >> 40n & 0xfffffn); down[k] = true; told = c.sp_put(p, name, X[k], Y[k], pad); wrote = soft.put(name, X[k], Y[k], pad); }
    else if (what < 13) { X[k] += Number(r >> 20n & 4095n) - 2047; Y[k] += Number(r >> 36n & 4095n) - 2047; told = c.sp_move(p, name, X[k], Y[k], pad); wrote = soft.move(name, X[k], Y[k], pad); }
    else { down[k] = false; told = c.sp_off(p, name); wrote = soft.off(name); }
    fold(BigInt(told >>> 0)); apart += told !== wrote || !!Buffer.compare(mem(p, 256), glass.subarray(0, 256));
  }
  for (let m = c.sp_awake(p) >>> 0; m; m &= m - 1) {
    const f = 31 - Math.clz32(m & -m), [num, den] = gear(f);
    if (c.sp_wake(p, f) === 1) { c.sp_meet(p, f, f * 3 + 1, t); met++; q[f] = [0n, 0n]; }
    const why = c.sp_wake(p, f);
    if (why !== 2 && why !== 3) continue;
    for (const a of [0, 1]) q[f][a] += c.sp_give(p, f, a, num, den);
    c.sp_take(p, f); left += why === 3;
  }
  glass.set(mem(p + 256, 256), 256);                    // the world's half comes back to the page
  c.sp_seal(p, key, seal); for (const v of new Uint32Array(c.memory.buffer, seal, 4)) fold(BigInt(v));
  for (const [a, b] of q) { fold(a & M); fold(b & M); }
}
const got = `${all.toString(16).padStart(16, "0")} ${met} ${left}`;
check(`the module leaves ${got}`, got === process.argv.slice(2).join(" "));
check("the driver writes the bytes the core writes", apart === 0);

// a page's own events: a press, a hundred moves and a release between two dates are one touch
const ears = {}, target = { addEventListener: (k, f) => { ears[k] = f; }, removeEventListener: (k) => { delete ears[k]; }, getBoundingClientRect: () => ({ left: 10, top: 20 }) };
const told = []; const undo = attach(target, soft, { scale: () => 3, on: (f) => told.push(f) }), e = (x, y) => ({ pointerId: 5, button: 0, buttons: 1, clientX: x, clientY: y, width: 12, preventDefault() {} });
soft.words.fill(0); ears.pointerdown(e(20, 30)); for (let i = 0; i <= 100; i++) ears.pointermove(e(20 + i, 30 + 2 * i)); ears.pointerup(e(0, 0));
const w = soft.words; check("the browser's events stand as one touch in one point", told.length === 1 && w[4 * told[0]] === (20 + 100 - 10) * 768 && w[4 * told[0] + 1] === (30 + 200 - 20) * 768 && (w[4 * told[0] + 3] & 15) === 2 && w[4 * told[0] + 3] >> 4 === 72);
undo(); check("and the page can take it off again", Object.keys(ears).length === 0);
console.log(fails ? "FAILED" : "all pass"); process.exit(fails ? 1 : 0);
