/* test_softpoint.c: the law of touch on random hands, its pad, its passage and its seal. the transcript is the same at every
 * optimisation level. `test_softpoint digest` plays one hand and prints what it leaves, which the module has to leave too. */
#include "../native/softpoint.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef __int128 wide;

static uint64_t sm(uint64_t *s) { uint64_t z = (*s += UINT64_C(0x9E3779B97F4A7C15)); z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9); z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB); return z ^ (z >> 31); }
static int fails;
static void check(const char *name, int ok) { printf("%s %s\n", ok ? "pass" : "FAIL", name); if (!ok) fails++; }

/* what a host tells: 0 this finger is here now, 1 it has moved, 2 it has left */
typedef struct { uint32_t kind, name, pad; int32_t x, y; } Event;
static int32_t tell(SpPlane *p, const Event *e) { return e->kind == 0 ? sp_put(p, e->name, e->x, e->y, e->pad) : e->kind == 1 ? sp_move(p, e->name, e->x, e->y, e->pad) : sp_off(p, e->name); }
/* a hand of nineteen names, more than there are points */
enum { NAMES = 19, MOST = 24 };
typedef struct { uint64_t s; int32_t x[NAMES], y[NAMES]; uint8_t down[NAMES]; } Hand;
static uint32_t gesture(Hand *h, Event *e) {
    const uint32_t n = (uint32_t)(sm(&h->s) % MOST);
    for (uint32_t i = 0; i < n; i++) {
        const uint64_t r = sm(&h->s); const uint32_t k = (uint32_t)(r % NAMES), what = (uint32_t)(r >> 8) % 16u;
        if (!h->down[k]) { h->x[k] = (int32_t)(r >> 20 & 0xfffff); h->y[k] = (int32_t)(r >> 40 & 0xfffff); h->down[k] = 1; e[i].kind = 0; }
        else if (what < 13) { h->x[k] += (int32_t)(r >> 20 & 4095) - 2047; h->y[k] += (int32_t)(r >> 36 & 4095) - 2047; e[i].kind = 1; }
        else { h->down[k] = 0; e[i].kind = 2; }
        e[i].name = 1000u + k * 7u; e[i].x = h->x[k]; e[i].y = h->y[k]; e[i].pad = (uint32_t)(r >> 52 & 1023);
    }
    return n;
}
/* the world's side of a date: every point that wakes is asked, and what it gives is added to what it holds */
typedef struct { int64_t q[SP_POINTS][2], was[SP_POINTS][2]; uint32_t met, left, wrong; } World;
static void gear_of(uint32_t f, int64_t *num, int64_t *den) { *num = (int64_t)(f * 977u % 311u) - 155; *den = 1 + (int64_t)(f * f * 131u % 4093u); }
static void date(SpPlane *p, World *w, uint32_t at) {
    for (uint32_t m = sp_awake(p); m; m &= m - 1u) {
        const uint32_t f = (uint32_t)__builtin_ctz(m); int64_t num, den; gear_of(f, &num, &den);
        if (sp_wake(p, f) == SP_MEET) { sp_meet(p, f, f * 3u + 1u, at); w->met++; for (uint32_t a = 0; a < 2; a++) { w->q[f][a] = 0; w->was[f][a] = sp_gear(a ? p->world[f].y : p->world[f].x, num, den); } }
        const uint32_t why = sp_wake(p, f);
        if (why != SP_MOVE && why != SP_LEAVE) continue;
        for (uint32_t a = 0; a < 2; a++) w->q[f][a] += sp_give(p, f, a, num, den);
        sp_take(p, f);
        for (uint32_t a = 0; a < 2; a++) w->wrong += w->q[f][a] != sp_gear(a ? p->world[f].y : p->world[f].x, num, den) - w->was[f][a];      /* a path is its ends */
        w->left += why == SP_LEAVE;
    }
}
static int digest(void) {
    SpPlane p; World w; Hand h; Event e[MOST]; memset(&p, 0, sizeof p); memset(&w, 0, sizeof w); memset(&h, 0, sizeof h); h.s = 77;
    const uint32_t key[4] = { 11u, 0xDEADBEEFu, 5u, 0x7FFFFFFFu }; uint32_t seal[4]; uint64_t all = UINT64_C(1469598103934665603);
    for (uint32_t t = 0; t < 4000; t++) {
        const uint32_t n = gesture(&h, e);
        for (uint32_t i = 0; i < n; i++) all = (all ^ (uint32_t)tell(&p, &e[i])) * UINT64_C(1099511628211);
        date(&p, &w, t); sp_seal(&p, key, seal);
        for (int k = 0; k < 4; k++) all = (all ^ seal[k]) * UINT64_C(1099511628211);
        for (int f = 0; f < SP_POINTS; f++) for (int a = 0; a < 2; a++) all = (all ^ (uint64_t)w.q[f][a]) * UINT64_C(1099511628211);
    }
    printf("%016llx %u %u\n", (unsigned long long)all, w.met, w.left);
    return 0;
}

int main(int argc, char **argv) {
    if (argc > 1 && !strcmp(argv[1], "digest")) return digest();
    uint64_t s = 20261223u;
    check("a point is 16 bytes and the plane is 512", sizeof(SpPoint) == 16 && sizeof(SpPlane) == 512);
    {   /* one hand told three ways: every event, the last ones before each date, and every event three times */
        SpPlane p[3]; World w[3]; Hand h; Event e[MOST]; memset(p, 0, sizeof p); memset(w, 0, sizeof w); memset(&h, 0, sizeof h); h.s = 5;
        uint32_t put = 0, refused = 0, told = 0; size_t differ = 0; int full = 1;
        for (uint32_t t = 0; t < 40000; t++) {
            const uint32_t n = gesture(&h, e);
            for (uint32_t i = 0; i < n; i++) {
                SpPlane was = p[0]; const int32_t f = tell(&p[0], &e[i]); told++;
                if (e[i].kind == 0) { put += f >= 0; if (f < 0) { refused++; full &= !memcmp(&was, &p[0], sizeof was); } }
                if (e[i].kind == 0 && f < 0) { for (uint32_t k = 0; k < NAMES; k++) if (1000u + k * 7u == e[i].name) h.down[k] = 0; }
                int last = 1; for (uint32_t j = i + 1; j < n && e[i].kind == 1; j++) if (e[j].name == e[i].name) { last = e[j].kind != 1; break; }
                if (last) tell(&p[1], &e[i]);
                tell(&p[2], &e[i]); if (e[i].kind == 1) { tell(&p[2], &e[i]); tell(&p[2], &e[i]); }
            }
            for (int k = 0; k < 3; k++) date(&p[k], &w[k], t);
            differ += memcmp(&p[0], &p[1], sizeof p[0]) || memcmp(&p[0], &p[2], sizeof p[0]) || memcmp(w[0].q, w[1].q, sizeof w[0].q) || memcmp(w[0].q, w[2].q, sizeof w[0].q);
        }
        for (uint32_t k = 0; k < NAMES; k++) sp_off(&p[0], 1000u + k * 7u);
        for (uint32_t t = 0; t < 2; t++) date(&p[0], &w[0], 40000 + t);
        printf("     %u events, %u touches, %u dates\n", told, w[0].met, 40000u);
        check("a path gives what its two ends give, through every gear", !w[0].wrong && !w[1].wrong && !w[2].wrong);
        check("the events between the ends may come late, together or never", !differ);
        check("every touch is met once and left once, however short", w[0].met == put && w[0].left == put);
        check("the seventeenth finger is refused and nothing is written", refused > 0 && full);
        check("with every finger gone nothing wakes", sp_awake(&p[0]) == 0);
    }
    {   /* out along one path and back along another */
        int bad = 0; SpPlane p; memset(&p, 0, sizeof p);
        for (int k = 0; k < 2000; k++) {
            const int64_t num = (int64_t)(sm(&s) % 8191u) - 4095, den = 1 + (int64_t)(sm(&s) % 65535u); int64_t q = 0; int32_t x = (int32_t)(sm(&s) & 0xfffff); const int32_t from = x;
            const int32_t f = sp_put(&p, 3, x, 0, 40); sp_meet(&p, (uint32_t)f, 1, 0);
            for (int i = 0; i < 100; i++) { x = i == 99 ? from : x + (int32_t)(sm(&s) & 2047) - 1023; sp_move(&p, 3, x, 0, 40); q += sp_give(&p, (uint32_t)f, 0, num, den); sp_take(&p, (uint32_t)f); }
            bad += q != 0; sp_off(&p, 3); sp_take(&p, (uint32_t)f);
        }
        check("the way back takes all of it back", !bad);
    }
    {   int bad = 0;
        for (int i = 0; i < 1000000; i++) { const int64_t x = (int32_t)sm(&s), num = (int32_t)(sm(&s) & 0xffffff) - 0x7fffff, den = 1 + (int64_t)(sm(&s) & 0xffffff), g = sp_gear(x, num, den), rest = x * num - g * den; bad += rest < 0 || rest >= den; }
        check("what a gear has not given is less than one of its steps", !bad);
        bad = 0;
        for (int i = 0; i < 1000000; i++) { uint64_t v = sm(&s) >> (sm(&s) & 63u); if (i & 1) { const uint64_t r = v & 0xffffffffu; v = r * r - (uint64_t)(i >> 1 & 1); } const wide r = sp_root(v); bad += r * r > (wide)v || (r + 1) * (r + 1) <= (wide)v; }
        check("the root is the floor of the root", !bad); }
    {   int bad = 0; static uint32_t w[4096]; static int64_t part[4096];
        for (int k = 0; k < 20000; k++) {
            const uint32_t n = 1u + (uint32_t)(sm(&s) % 300u); const int64_t whole = (int64_t)(sm(&s) >> 23) - (INT64_C(1) << 40); uint64_t all = 0;
            for (uint32_t i = 0; i < n; i++) { w[i] = (uint32_t)(sm(&s) >> 42) >> (sm(&s) % 23u); all += w[i]; }
            const uint64_t got = sp_share(whole, w, n, part); int64_t sum = 0; bad += got != all;
            for (uint32_t i = 0; i < n; i++) { sum += part[i]; const wide off = (wide)all * part[i] - (wide)whole * w[i]; bad += off >= (wide)all + !all || -off >= (wide)all + !all; }
            bad += sum != (all ? whole : 0);
        }
        check("the parts of a push add up to it, each within one of its due", !bad);
        /* a pad of radius 200 on grains 32 apart, the pressure of hertz over it, a push of 65,536 */
        uint32_t n = 0; for (int32_t y = -240; y <= 240; y += 32) for (int32_t x = -240; x <= 240; x += 32) w[n++] = sp_dome(200u << 8, (uint64_t)((int64_t)x * x + (int64_t)y * y) << 16);
        sp_share(65536, w, n, part); int64_t sum = 0, most = 0; uint32_t under = 0; for (uint32_t i = 0; i < n; i++) { sum += part[i]; under += part[i] > 0; if (part[i] > most) most = part[i]; }
        printf("     a push of 65,536 on %u grains under the pad, at most %lld on one, %lld in all\n", under, (long long)most, (long long)sum);
        check("the pad gives the whole push", sum == 65536); }
    {   int bad = 0; SpPlane p; memset(&p, 0, sizeof p);
        for (int i = 0; i < 200000; i++) {
            for (int e = 0; e < 32; e++) ((SpPoint *)(void *)&p)[e] = (SpPoint){ (int32_t)sm(&s) >> 2, (int32_t)sm(&s) >> 2, 0, 0 };
            int64_t q[8]; const uint32_t a = (uint32_t)(i & 15), b = (uint32_t)(i >> 4 & 15); sp_pair(&p, a, b, q);
            for (int e = 0; e < 2; e++) { const SpPoint *u = e ? p.world : p.glass; bad += (q[4 * e] - q[4 * e + 2]) / 2 != u[a].x || (q[4 * e] + q[4 * e + 2]) / 2 != u[b].x || (q[4 * e + 1] - q[4 * e + 3]) / 2 != u[a].y || (q[4 * e + 1] + q[4 * e + 3]) / 2 != u[b].y; }
        }
        check("the sum and the difference of two fingers hold both", !bad);
        bad = 0;
        for (int i = 0; i < 1000000; i++) { uint32_t a[4], b[4], a0[4], b0[4]; for (int e = 0; e < 4; e++) { a[e] = a0[e] = (uint32_t)sm(&s); b[e] = b0[e] = (uint32_t)sm(&s); } sp_pass(a, b); bad += memcmp(a, b0, 16) || memcmp(b, a0, 16); sp_pass(a, b); bad += memcmp(a, a0, 16) || memcmp(b, b0, 16); }
        check("a point and a site change places, and twice is nothing at all", !bad); }
    {   SpPlane p, a, b; memset(&a, 0, sizeof a); memset(&b, 0, sizeof b); for (size_t i = 0; i < sizeof p; i++) ((uint8_t *)&p)[i] = (uint8_t)sm(&s);
        memcpy(a.glass, p.glass, sizeof a.glass); memcpy(b.world, p.world, sizeof b.world);
        uint32_t key[4], whole[4], x[4], y[4]; for (int e = 0; e < 4; e++) key[e] = (uint32_t)sm(&s);
        sp_seal(&p, key, whole); sp_seal(&a, key, x); sp_seal(&b, key, y); int bad = 0;
        for (int e = 0; e < 4; e++) bad += ((uint64_t)x[e] + y[e]) % UINT64_C(2147483647) != whole[e];
        check("the seals of the two halves add up to the seal of the whole", !bad);
        uint32_t caught = 0; for (int i = 0; i < SP_BYTES * 8; i++) { ((uint8_t *)&p)[i >> 3] ^= (uint8_t)(1u << (i & 7)); sp_seal(&p, key, x); caught += memcmp(x, whole, 16) != 0; ((uint8_t *)&p)[i >> 3] ^= (uint8_t)(1u << (i & 7)); }
        check("fault: each of the 4,096 single flipped bits is another seal", caught == SP_BYTES * 8); }
    printf("%s\n", fails ? "FAILED" : "all pass");
    return fails ? 1 : 0;
}
