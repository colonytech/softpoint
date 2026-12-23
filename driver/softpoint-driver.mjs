// softpoint-driver.mjs: the glass's side of softpoint in a browser. the page writes where each finger is, as often as the browser
// tells it, and the world asks once a date. no event is queued, no handler knows what was hit, and no message passes.
export const SOFTPOINT_BYTES = 512, SOFTPOINT_PX = 256;
const HALF = 64;                                        // words of the glass's half: sixteen points of four

// the plane is 512 bytes of any buffer. a shared one is read by the world's own thread
export function createSoftPoint(buffer, at = 0) {
  const D = new Int32Array(buffer, at, 2 * HALF);
  const named = (name) => { for (let f = 0; f < HALF; f += 4) if (D[f + 3] & 1 && D[f + 2] === (name | 0)) return f; return -1; };
  const stand = (f, x, y, pad4, turn) => { D[f] = x; D[f + 1] = y; Atomics.store(D, f + 3, ((D[f + 3] + turn) & 15) | Math.min(pad4, 4095) << 4); return f / 4; };
  return {
    words: D,
    put(name, x, y, pad4 = 0) {                         // this finger is here now. returns its point, -1 when all sixteen are down
      let f = named(name);
      if (f >= 0) return stand(f, x, y, pad4, 0);
      for (f = 0; f < HALF && (D[f + 3] & 1 || (D[f + 3] ^ D[f + 3 + HALF]) & 15); f += 4);
      if (f === HALF) return -1;
      D[f + 2] = name;
      return stand(f, x, y, pad4, 1);
    },
    move(name, x, y, pad4 = 0) { const f = named(name); return f < 0 ? -1 : stand(f, x, y, pad4, 0); },
    off(name) {                                         // it has left the glass where it last was
      const f = named(name);
      if (f >= 0) Atomics.store(D, f + 3, (D[f + 3] & 0xfff0) | ((D[f + 3] + 1) & 15));
      return f < 0 ? -1 : f / 4;
    },
  };
}

// hangs it on an element. `scale` is the device pixels in a css pixel, and `on(point, event)` is called once when a finger comes
// down, so the page can say which of its controls that was. returns what takes it off again
export function attach(target, soft, { scale = () => devicePixelRatio, on } = {}) {
  const place = (e) => { const r = target.getBoundingClientRect(), d = scale() * SOFTPOINT_PX; return [(e.clientX - r.left) * d, (e.clientY - r.top) * d, e.width * d / 128]; };
  const ears = {
    pointerdown(e) { if (e.button > 0) return; target.setPointerCapture?.(e.pointerId); e.preventDefault(); const f = soft.put(e.pointerId, ...place(e)); if (f >= 0) on?.(f, e); },
    pointermove(e) { if (e.buttons) soft.move(e.pointerId, ...place(e)); },
    pointerup(e) { soft.off(e.pointerId); },
    pointercancel(e) { soft.off(e.pointerId); },
  };
  for (const k in ears) target.addEventListener(k, ears[k], { passive: false });
  return () => { for (const k in ears) target.removeEventListener(k, ears[k]); };
}
