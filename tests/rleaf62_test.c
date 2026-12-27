#include "../src/Engine/RLeaf62.h"
#include <stdio.h>
#include <string.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int32_t log_[16][3];
static int nlog;
static uint32_t mg(int32_t a, int32_t m, int32_t l, uint32_t b)
{
    log_[nlog][0] = a;
    log_[nlog][1] = m;
    log_[nlog][2] = l;
    nlog++;
    return b + 1;
}
static void con(uint8_t *s, void *a)
{
    s[0] = *(uint8_t *)a;
}
static int grown;
static void gr(RVec55 *v, uint8_t *e, void *a)
{
    (void)v;
    (void)e;
    (void)a;
    grown++;
}
static uint8_t store[0x100];
static uint8_t *al(int n)
{
    (void)n;
    return store;
}
static void ini(RVec55 *d, int n)
{
    d->begin = d->end = store + 0x80;
    d->cap = d->begin + n * 0x18;
}
int main(void)
{
    /* 20 words, chunk 4: merges at 0 and 32, then 4 words left at 64 */
    nlog = 0;
    CHECK(RMergeChunks(0, 80, 5, 4, mg) == 7);
    CHECK(nlog == 3 && log_[0][0] == 0 && log_[0][1] == 16 && log_[0][2] == 32 && log_[1][0] == 32 &&
          log_[2][0] == 64 && log_[2][1] == 80 && log_[2][2] == 80);
    nlog = 0;
    RMergeChunks(0, 8, 0, 4, mg);
    CHECK(nlog == 1 && log_[0][1] == 8 && log_[0][2] == 8);
    uint8_t d[0x200] = {0}, s[0x40] = {0};
    uint32_t out;
    int32_t st = -8, base = 100;
    int16_t top = 2, bot = 5;
    memcpy(s + 0x1c, &st, 4);
    memcpy(s + 0x18, &base, 4);
    memcpy(s + 2, &top, 2);
    memcpy(s + 6, &bot, 2);
    RRowBaseStore(d, s, &out);
    int32_t v;
    memcpy(&v, d + 0x108, 4);
    CHECK(v == 100 + (2 - 5 + 1) * -8 && out == (uint32_t)v);
    memcpy(&v, d + 0x104, 4);
    CHECK(v == -8);
    RRowBasePoint(d, s, (3u << 16) | 2u, &out);
    CHECK((int32_t)out == 116 + 3 * -8 + 8);
    memcpy(&v, d + 0x10c, 4);
    CHECK(v == (int32_t)out);
    memcpy(&v, d + 0x100, 4);
    CHECK(v == -8);
    st = 4;
    memcpy(s + 0x1c, &st, 4);
    RRowBaseStore(d, s, &out);
    CHECK(out == 100);
    uint8_t o[0x200] = {0};
    int16_t a = 7, b2 = 2, c = 10, e = 1;
    uint16_t m1 = 3, m2 = 4;
    memcpy(o + 0x122, &a, 2);
    memcpy(o + 0x13a, &b2, 2);
    memcpy(o + 0x120, &c, 2);
    memcpy(o + 0x138, &e, 2);
    memcpy(o + 0x17a, &m1, 2);
    memcpy(o + 0x178, &m2, 2);
    CHECK(RRowBaseTiled(o, s, &out) == 9 / 4 && out == 100 + (5 % 3) * 4 + 9 % 4);
    uint8_t buf[0x40] = {0};
    RVec55 vec = {buf, buf, buf + 0x30};
    uint8_t arg = 9;
    RPushBackCtor(&vec, &arg, con, gr);
    CHECK(vec.end == buf + 0x18 && buf[0] == 9 && grown == 0);
    RPushBackCtor(&vec, &arg, con, gr);
    RPushBackCtor(&vec, &arg, con, gr);
    CHECK(grown == 1 && vec.end == buf + 0x30);
    RVec55 w;
    RVecInit24(&w, 0, al);
    CHECK(w.begin == NULL && w.end == NULL && w.cap == NULL);
    RVecInit24(&w, 2, al);
    CHECK(w.begin == store && w.end == store && w.cap == store + 0x30);
    RVec55 src = {buf, buf + 0x30, buf + 0x30}, dst;
    buf[0x18] = 5;
    RVecCopy24(&dst, &src, ini);
    CHECK(dst.end == dst.begin + 0x30 && dst.begin[0] == 9 && dst.begin[0x18] == 5);
    if (!fails) printf("rleaf62 ok\n");
    return fails != 0;
}
