#include "../src/Engine/RLeaf131.h"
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
static uint8_t M[0x20000];
static uint32_t r32(uint32_t a)
{
    uint32_t v;
    memcpy(&v, M + a, 4);
    return v;
}
static int16_t r16(uint32_t a)
{
    int16_t v;
    memcpy(&v, M + a, 2);
    return v;
}
static void w32(uint32_t a, uint32_t v)
{
    memcpy(M + a, &v, 4);
}
static void w16(uint32_t a, int16_t v)
{
    memcpy(M + a, &v, 2);
}
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
static uint32_t L[64], B[64], nL, vecSize, pushed[16], np;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        B[nL] = b;
    }
    nL++;
    return a + 1;
}
static uint32_t sizef(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return vecSize;
}
static uint32_t growf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    cb(a, b, 0, 0, 0, 0, 0, 0);
    return 0;
}
static uint32_t pushf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    pushed[np++] = r32(b);
    vecSize++;
    return 0;
}
static uint32_t backf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    vecSize--;
    return 0x700 + vecSize * 4;
}
static uint32_t mk(uint32_t fn, uint32_t a, uint32_t b, uint32_t c)
{
    return fn * 1000 + c;
}
static uint32_t vcn, vself[8], vslot[8];
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcn < 8) {
        vself[vcn] = self;
        vslot[vcn] = slot;
    }
    vcn++;
    return self == 0xc9 ? 1 : 0;
}
static uint32_t lt(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return r32(a) < r32(b);
}
static uint32_t shiftf(uint32_t first, uint32_t it, uint32_t end, uint32_t d, uint32_t e, uint32_t f, uint32_t g,
                       uint32_t h)
{
    for (uint32_t a = it; a > first; a -= 4)
        w32(a, r32(a - 4));
    return 0;
}
static char logs[4][80];
static int nlog;
static void logf_(const char *m)
{
    strcpy(logs[nlog++], m);
}
static uint32_t allocOk = 1, allocDataOk = 1, nalloc;
static uint32_t alloc(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    nalloc++;
    if (nalloc == 1) return allocOk ? 0x1000 : 0;
    return allocDataOk ? 0x2000 : 0;
}
static uint32_t lock(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return a == 0x1000 ? 0x3000 : 0x4000;
}
static uint32_t dsz(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 16;
}
static uint32_t fetchn;
static uint32_t chunks[4];
static uint32_t fetchTb(uint32_t p, uint32_t tag, uint32_t n, uint32_t slot, uint32_t e, uint32_t f, uint32_t g,
                        uint32_t h)
{
    w32(slot, 0xb0);
    return 0;
}
static uint32_t fetch(uint32_t p, uint32_t s, uint32_t out, uint32_t tag, uint32_t e, uint32_t f, uint32_t g,
                      uint32_t h)
{
    w32(out, chunks[fetchn]);
    return chunks[fetchn++] != 0;
}

int main(void)
{
    memset(M, 0, sizeof M);
    w32(0x100, 0x200);
    w32(0x200, 0x300);
    w32(0x300, 7);
    w32(0x104, 0x55); /* fn = word(word(word p)) = 7 */
    vecSize = 1;
    np = 0;
    nL = 0;
    RResizeObjects(&G, 0x100, 3, 0x800, sizef, growf, pushf, backf, mk, vc);
    CHECK(nL == 1 && L[0] == 0x108 && B[0] == 3 && np == 2 && pushed[0] == 7 * 1000 + 1 && pushed[1] == 7 * 1000 + 2);
    /* shrink to 1: two objects released */
    vecSize = 3;
    vcn = 0;
    w32(0x700 + 8, 0x70);
    w32(0x700 + 4, 0x71);
    w32(0x100 + 12, 40);
    RResizeObjects(&G, 0x100, 1, 0x800, sizef, growf, pushf, backf, mk, vc);
    CHECK(vecSize == 1 && vcn == 2 && vself[0] == 0x70 && vself[1] == 0x71 && vslot[0] == 4 && r32(0x100 + 12) == 32);
    /* insertion sort */
    memset(M, 0, sizeof M);
    uint32_t v[] = {5, 2, 9, 1, 7};
    for (int i = 0; i < 5; i++)
        w32(0x400 + i * 4, v[i]);
    RInsertionSort(&G, 0x400, 0x400 + 20, 0x800, lt, shiftf);
    CHECK(r32(0x400) == 1 && r32(0x404) == 2 && r32(0x408) == 5 && r32(0x40c) == 7 && r32(0x410) == 9);
    RInsertionSort(&G, 0x400, 0x400, 0x800, lt, shiftf);
    /* audio buffer */
    memset(M, 0, sizeof M);
    nalloc = 0;
    nL = 0;
    nlog = 0;
    for (int i = 0; i < 16; i++)
        M[0x4000 + i] = 0xaa;
    CHECK(RGetAudioBuffer(&G, 0x100, 16, 0x800, alloc, lock, dsz, logf_, cb, cb, cb, cb, cb) == 0);
    CHECK(r32(0x3000) == 0x4000 && r32(0x3004) == 16 && M[0x4000] == 0 && M[0x400f] == 0 && r32(0x800) == 0x3000 &&
          nlog == 0);
    CHECK(nL == 3 && L[0] == 0x100 && B[0] == 0x3000 && L[2] == 0x100 + 0x28 && B[2] == 0x800);
    nalloc = 0;
    allocDataOk = 0;
    nL = 0;
    CHECK(RGetAudioBuffer(&G, 0x100, 16, 0x800, alloc, lock, dsz, logf_, cb, cb, cb, cb, cb) == 1 && nlog == 1 &&
          nL == 2 && L[0] == 0x1000 && strstr(logs[0], "data"));
    nalloc = 0;
    allocOk = 0;
    nlog = 0;
    CHECK(RGetAudioBuffer(&G, 0x100, 16, 0x800, alloc, lock, dsz, logf_, cb, cb, cb, cb, cb) == 1 &&
          strstr(logs[0], "WAVEHDR"));
    /* scan other chunks */
    memset(M, 0, sizeof M);
    w16(0x100 + 0x88, 1);
    w16(0x100 + 0x2a2, 0);
    chunks[0] = 0xb0;
    chunks[1] = 0xa1;
    chunks[2] = 0xc9;
    chunks[3] = 0;
    fetchn = 0;
    vcn = 0;
    w16(0xa1 + 0x34, 1); /* skipped */
    CHECK(RScanOtherChunks(&G, 0x100, 0x800, fetchTb, fetch, vc) == 1);
    CHECK(vcn == 2 && vself[0] == 0xb0 &&
          vself[1] == 0xc9); /* the first chunk's vcall, then the scan skips it and 0xa1 and stops at 0xc9 */
    w16(0x100 + 0x88, 0);
    CHECK(RScanOtherChunks(&G, 0x100, 0x800, fetchTb, fetch, vc) == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
