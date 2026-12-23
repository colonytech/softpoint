/* bench.c: what a date of touch costs. five runs each, the median. */
#include "../native/softpoint.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double)t.tv_sec * 1e9 + (double)t.tv_nsec; }
static int up(const void *a, const void *b) { const double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static SpPlane p; static int64_t sink;
static void keep(void) { __asm__ volatile("" : : : "memory"); }
static double run(int what) {
    enum { N = 2000000 }; const double t = now();
    for (int i = 0; i < N; i++) {
        keep();
        if (what == 0) { sink += sp_awake(&p); continue; }
        for (uint32_t f = 0; f < 16; f++) { p.glass[f].x += 3; p.glass[f].y -= 5; }
        if (what == 1) { sp_move(&p, 7u + (uint32_t)i % 16u, i & 0xfffff, i & 0xffff, 40); continue; }
        for (uint32_t m = sp_awake(&p); m; m &= m - 1u) { const uint32_t f = (uint32_t)__builtin_ctz(m); sink += sp_give(&p, f, 0, 1312, 12288) + sp_give(&p, f, 1, 1312, 12288); sp_take(&p, f); }
    }
    return (now() - t) / N;
}
int main(void) {
    static const char *name[3] = { "sixteen fingers that rest, a date", "one event of the host", "sixteen fingers that move, a date" };
    for (uint32_t f = 0; f < 16; f++) { sp_put(&p, 7u + f, (int32_t)f * 1000, 5000, 40); sp_meet(&p, f, f, 0); }
    for (int k = 0; k < 3; k++) { double r[5]; for (int i = 0; i < 5; i++) r[i] = run(k); qsort(r, 5, sizeof r[0], up); printf("%-36s %6.1f ns\n", name[k], r[2]); if (!k) sp_take(&p, 0); }
    return sink == 42;
}
