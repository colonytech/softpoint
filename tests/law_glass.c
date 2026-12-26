#include <inttypes.h>
#include <stdio.h>
#include <string.h>

/* the core held to the law of the glass. glass.inc is what glean prints for laws/glass.glean (make laws): each law out and its
   way back. the glass is written by the core's own functions, a finger put, moved and lifted, as a device writes it. at every
   date it is brought into the law's register as the touch port brings it, as it stands and as it stood. the glass as it stood is
   where the core's world took each point from, and the law and the core agree on what every point gives. the planes are also
   written out, so the machine can go on the journey with them. */
#include "glass.inc"
#include "../native/softpoint.c"

enum { DATES = 64, FINGERS = 12 };
_Static_assert(sizeof(((SpPlane *)0)->glass) == sizeof(((sp_glass *)0)->glass[0]), "the glass of the core is a plane of the law's register, byte for byte");

static uint64_t fnv64(uint64_t h, uint64_t v) {
    for (int i = 0; i < 8; i++) {
        h ^= (v >> (i * 8)) & 0xFFu;
        h *= 1099511628211ULL;
    }
    return h;
}

/* finger n comes down at date 2n, moves for 20 + n dates and lifts. five dates later it comes down again and stays. it starts left
   of the glass, where its place is counted below nothing, and its pad widens and narrows as it goes */
static void device(SpPlane *p, int d) {
    for (int n = 0; n < FINGERS; n++) {
        const int from = 2 * n, to = from + 20 + n, again = to + 5, t = d - from;
        const int32_t x = (9 * t - 60 - 7 * n) * 256 + 13 * n + 3 * t, y = (30 + 11 * n + 4 * t) * 256 - 37 * t;
        const uint32_t name = 100u + (uint32_t)n, pad = 24u + (uint32_t)((t * 5 + n) % 40);
        if (d == from || d == again) sp_put(p, name, x, y, pad);
        else if ((d > from && d < to) || d > again) sp_move(p, name, x, y, pad);
        else if (d == to) sp_off(p, name);
    }
}

int main(int argc, char **argv) {
    static SpPlane p;
    static sp_glass w, nothing;
    static int32_t plane[DATES + 1][16][4];                              /* plane[d + 1] is the glass at date d, and plane[0] is nothing */
    FILE *out = argc > 1 ? fopen(argv[1], "wb") : NULL;
    if (argc > 1 && !out) return 1;
    uint64_t digest = 1469598103934665603ULL;
    int64_t moved = 0;

    for (int d = 0; d < DATES; d++) {
        device(&p, d);
        memcpy(plane[d + 1], p.glass, sizeof plane[d + 1]);
        if (out && fwrite(plane[d + 1], 1, sizeof plane[d + 1], out) != sizeof plane[d + 1]) return 1;
        memcpy(w.glass[0], plane[d + 1], sizeof w.glass[0]);             /* the port: the glass as it stands, and as it stood */
        memcpy(w.glass[1], plane[d], sizeof w.glass[1]);
        for (uint32_t f = 0; f < SP_POINTS; f++) {
            if (w.glass[1][f][0] != p.world[f].x || w.glass[1][f][1] != p.world[f].y) {
                fprintf(stderr, "date %d point %u: the glass as it stood is not where the core's world took the point from\n", d, f);
                return 3;
            }
            const int64_t across = w.given[f][0], down = w.given[f][1];
            give(&w, f, 3, 7);
            if (w.given[f][0] - across != sp_give(&p, f, 0, 3, 7) || w.given[f][1] - down != sp_give(&p, f, 1, 3, 7)) {
                fprintf(stderr, "date %d point %u: the law and the core give differently\n", d, f);
                return 2;
            }
            moved += (w.given[f][0] != across) + (w.given[f][1] != down);
            if (sp_wake(&p, f) == SP_MEET) sp_meet(&p, f, 7000u + f, (uint32_t)d); else sp_take(&p, f);
            digest = fnv64(fnv64(digest, (uint64_t)w.given[f][0]), (uint64_t)w.given[f][1]);
        }
        for (uint32_t f = 0; f < SP_POINTS; f++)                       /* along a path the differences add up to the two ends */
            if (w.given[f][0] != sp_gear(p.world[f].x, 3, 7) || w.given[f][1] != sp_gear(p.world[f].y, 3, 7)) return 4;
    }
    if (out && fclose(out)) return 1;

    for (int d = DATES - 1; d >= 0; d--) {                              /* read from its end, the journey takes all of it back */
        for (int f = SP_POINTS - 1; f >= 0; f--) give_back(&w, f, 3, 7);
        memcpy(w.glass[0], plane[d], sizeof w.glass[0]);
        if (d) memcpy(w.glass[1], plane[d - 1], sizeof w.glass[1]); else memset(w.glass[1], 0, sizeof w.glass[1]);
    }
    if (memcmp(&w, &nothing, sizeof w) != 0) return 6;

    printf("%zu bytes, softpoint glass on the touch port: %d dates, %" PRId64 " gifts, the law and the core give the same, %016" PRIx64 ", returned\n",
           sizeof(sp_glass), DATES, moved, digest);
    return 0;
}
