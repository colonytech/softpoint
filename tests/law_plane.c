#include <inttypes.h>
#include <stdio.h>
#include <string.h>

/* the core held to the law. plane.inc is what glean prints for laws/plane.glean (make laws): each law out and its way
   back. the same numbers go through the law and through the core's own functions, and the two agree on every one. */
#include "plane.inc"
#include "../native/softpoint.c"

static uint64_t fnv64(uint64_t h, uint64_t v) {
    for (int i = 0; i < 8; i++) {
        h ^= (v >> (i * 8)) & 0xFFu;
        h *= 1099511628211ULL;
    }
    return h;
}

int main(void) {
    SpPlane p;
    memset(&p, 0, sizeof(p));
    sp_world w;
    memset(&w, 0, sizeof(w));
    const sp_world init_snap = w;

    uint64_t digest = 1469598103934665603ULL;

    int32_t f0 = sp_put(&p, 101u, 120, -340, 77u);
    int32_t f1 = sp_put(&p, 202u, -480, 910, 155u);
    if (f0 < 0 || f1 < 0) return 1;

    law_glass_delta(&w, f0, (int64_t)p.glass[f0].word, p.glass[f0].x, p.glass[f0].y, (int64_t)p.glass[f0].held);
    law_glass_delta(&w, f1, (int64_t)p.glass[f1].word, p.glass[f1].x, p.glass[f1].y, (int64_t)p.glass[f1].held);

    sp_meet(&p, (uint32_t)f0, 7001u, 19u);
    sp_meet(&p, (uint32_t)f1, 7002u, 20u);
    law_scene_delta(&w, f0, (int64_t)p.world[f0].word, p.world[f0].x, p.world[f0].y, (int64_t)p.world[f0].held);
    law_scene_delta(&w, f1, (int64_t)p.world[f1].word, p.world[f1].x, p.world[f1].y, (int64_t)p.world[f1].held);

    int64_t ref_pair[8];
    sp_pair(&p, (uint32_t)f0, (uint32_t)f1, ref_pair);
    law_pair_witness(&w, f0, f1);
    for (int i = 0; i < 8; i++) {
        if (w.pair[i] != ref_pair[i]) {
            fprintf(stderr, "pair mismatch at %d: %" PRId64 " vs %" PRId64 "\n", i, w.pair[i], ref_pair[i]);
            return 2;
        }
        digest = fnv64(digest, (uint64_t)w.pair[i]);
    }
    law_pair_witness_back(&w, f0, f1);

    uint32_t a[4] = { (uint32_t)w.glass[f0][0], (uint32_t)w.glass[f0][1], (uint32_t)w.glass[f0][2], (uint32_t)w.glass[f0][3] };
    uint32_t b[4] = { (uint32_t)w.scene[f1][0], (uint32_t)w.scene[f1][1], (uint32_t)w.scene[f1][2], (uint32_t)w.scene[f1][3] };
    sp_pass(a, b);
    law_pass(&w, f0, f1);
    for (int k = 0; k < 4; k++) {
        if ((uint32_t)w.glass[f0][k] != a[k] || (uint32_t)w.scene[f1][k] != b[k]) return 3;
        digest = fnv64(digest, ((uint64_t)(uint32_t)w.glass[f0][k] << 32) | (uint32_t)w.scene[f1][k]);
    }
    law_pass_back(&w, f0, f1);

    law_scene_delta_back(&w, f1, (int64_t)p.world[f1].word, p.world[f1].x, p.world[f1].y, (int64_t)p.world[f1].held);
    law_scene_delta_back(&w, f0, (int64_t)p.world[f0].word, p.world[f0].x, p.world[f0].y, (int64_t)p.world[f0].held);
    law_glass_delta_back(&w, f1, (int64_t)p.glass[f1].word, p.glass[f1].x, p.glass[f1].y, (int64_t)p.glass[f1].held);
    law_glass_delta_back(&w, f0, (int64_t)p.glass[f0].word, p.glass[f0].x, p.glass[f0].y, (int64_t)p.glass[f0].held);
    if (memcmp(&w, &init_snap, sizeof(w)) != 0) return 4;

    printf("%zu bytes, softpoint plane/pass/pair parity, %016" PRIx64 ", returned\n",
           sizeof(sp_world), digest);
    return 0;
}
