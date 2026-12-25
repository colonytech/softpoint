import glean.speak
open glean

/-! closed-world 512-byte integer pointer plane and passage law for softpoint.
    glass[16,4] and scene[16,4] match SpPlane (512 bytes exact);
    law_pass swaps two 4-word points, law_glass_delta and law_scene_delta update
    glass/world states reversibly, and law_pair_witness computes the exact two-finger sum/diff. -/

world sp_world closed where
  registers
    glass[f < 16, k < 4] : i32
    scene[f < 16, k < 4] : i32
    pair[k < 8]          : i64

/-- reversible 4-word exchange matching sp_pass -/
law law_pass(a, b) of sp_world {
  each k < 4 { glass[a, k] <-> scene[b, k] }
}

/-- reversible glass slot update via delta from old to new coordinates -/
law law_glass_delta(f, dw, dx, dy, dh) of sp_world {
  glass[f, 0] ^= dw
  glass[f, 1] += dx
  glass[f, 2] += dy
  glass[f, 3] ^= dh
}

/-- reversible world slot transition matching sp_meet/sp_take -/
law law_scene_delta(f, dw, dx, dy, dh) of sp_world {
  scene[f, 0] ^= dw
  scene[f, 1] += dx
  scene[f, 2] += dy
  scene[f, 3] ^= dh
}

/-- exact two-finger sum/difference readout witness matching sp_pair -/
law law_pair_witness(a, b) of sp_world {
  pair[0] += glass[a, 1] + glass[b, 1]
  pair[1] += glass[a, 2] + glass[b, 2]
  pair[2] += glass[b, 1] - glass[a, 1]
  pair[3] += glass[b, 2] - glass[a, 2]
  pair[4] += scene[a, 1] + scene[b, 1]
  pair[5] += scene[a, 2] + scene[b, 2]
  pair[6] += scene[b, 1] - scene[a, 1]
  pair[7] += scene[b, 2] - scene[a, 2]
}

def main : IO Unit := speak "" sp_world [law_pass.c, law_glass_delta.c, law_scene_delta.c, law_pair_witness.c]
