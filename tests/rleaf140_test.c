#include "../src/Engine/RLeaf140.h"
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
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static uint32_t openOk, vslot[4], nv;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vslot[nv++ & 3] = slot;
    return slot == 0x18 ? openOk : 0;
}
static uint32_t errs[32], ne;
static uint32_t seterr(A8)
{
    errs[ne++] = a;
    return 0;
}
static uint32_t errc(A8)
{
    return 0x55;
}
static int64_t curPos, seekRet;
static int nseek;
static int64_t lastOff;
static uint32_t lastWhence;
static int64_t lseekf(uint32_t fd, int64_t off, uint32_t w)
{
    nseek++;
    if (w == 1 && off == 0) return curPos;
    lastOff = off;
    lastWhence = w;
    return seekRet;
}
static uint32_t frontf(A8)
{
    return 0x1111;
}
static uint32_t portf(A8)
{
    w32(a, 0x2222);
    M[a + 4] = 1;
    return 0;
}
static uint32_t localf(A8)
{
    return 0;
}
static uint32_t swapped;
static uint32_t swapf(A8)
{
    swapped = a;
    return 0;
}
static uint32_t rectHit;
static uint32_t ptinf(A8)
{
    return b == rectHit;
}
static uint32_t objf(A8)
{
    return 0x3000;
}
static uint32_t deef(A8)
{
    return 0x3100;
}
static uint32_t ida(A8)
{
    return 7;
}
static uint32_t idb(A8)
{
    return 9;
}
static uint32_t sets[4][3], ns;
static uint32_t setf(A8)
{
    sets[ns][0] = a;
    sets[ns][1] = b;
    sets[ns][2] = c;
    ns++;
    return 0;
}
static uint32_t mk(A8)
{
    return b == 0 ? 0 : 0x4000;
}
static uint32_t relf, relArgs[3];
static uint32_t rel(A8)
{
    relf = 1;
    relArgs[0] = b;
    relArgs[1] = c;
    return 0;
}
static uint32_t fo(A8)
{
    return a ? 0x4100 : 0;
}
static uint32_t att;
static uint32_t attf(A8)
{
    return att;
}

int main(void)
{
    w32(0x104, 5);
    openOk = 0;
    CHECK(RStreamSeek140(&G, 0x100, 10, 0, vc, seterr, errc, lseekf) == -1 && errs[0] == 0x286f);
    openOk = 1;
    curPos = 10;
    CHECK(RStreamSeek140(&G, 0x100, 10, 0, vc, seterr, errc, lseekf) == 10 && nseek == 1);
    curPos = 3;
    seekRet = 10;
    CHECK(RStreamSeek140(&G, 0x100, 10, 0, vc, seterr, errc, lseekf) == 10 && lastWhence == 0);
    seekRet = -1;
    CHECK(RStreamSeek140(&G, 0x100, 4, 7, vc, seterr, errc, lseekf) == -1 && lastWhence == 4 && errs[ne - 1] == 0x55);
    RStreamSeek140(&G, 0x100, 4, 2, vc, seterr, errc, lseekf);
    CHECK(lastWhence == 2);
    /* hit toggle: floats 15.0 and 8.5 */
    w32(0x500 + 8, 1);
    w32(0x5a8, 3);
    w32(0x600 + 0x14, 0x700);
    float fx = 15.0f, fy = 8.5f;
    memcpy(M + 0x800, &fx, 4);
    memcpy(M + 0x804, &fy, 4);
    rectHit = 0x500 + 0x5c + 8;
    RToggleHitFlag(&G, 0x500, 0x600, 0x800, 0x900, frontf, portf, localf, swapf, ptinf, vc);
    CHECK(M[0x700 + 0x58] == 0 && M[0x700 + 0x59] == 1 && swapped == 0x2222);
    RToggleHitFlag(&G, 0x500, 0x600, 0x800, 0x900, frontf, portf, localf, swapf, ptinf, vc);
    CHECK(M[0x759] == 0);
    rectHit = 1;
    RToggleHitFlag(&G, 0x500, 0x600, 0x800, 0x900, frontf, portf, localf, swapf, ptinf, vc);
    CHECK(M[0x759] == 0 && M[0x758] == 0);
    /* two entries */
    w32(0x3010, 0x3200);
    w16(0x3210, 7);
    w16(0x3100 + 0xe, 0);
    w32(0x5bc, 0x66);
    RRefreshTwoEntries(&G, 0x500, objf, deef, ida, idb, setf);
    CHECK(sets[0][0] == 0x66 && sets[0][1] == 1 && sets[0][2] == 0 && sets[1][1] == 3 && sets[1][2] == 1);
    /* callback stream */
    w32(0x1000, 1);
    w32(0x1004, 9);
    w32(0x1010, 0x20);
    att = 1;
    CHECK(ROpenCallbackStream(&G, 0x1000, mk, rel, 5, 0x1200, 0x1300, fo, attf) == 1 && r32(0x1200) == 0x4000 && !relf);
    att = 0;
    CHECK(ROpenCallbackStream(&G, 0x1000, mk, rel, 5, 0x1200, 0x1300, fo, attf) == 0 && r32(0x1200) == 0 && relf &&
          relArgs[0] == 0x4000 && relArgs[1] == 0x20);
    w32(0x1004, 1);
    CHECK(ROpenCallbackStream(&G, 0x1000, mk, rel, 5, 0x1200, 0x1300, fo, attf) == 0);
    if (!fails) printf("rleaf140 OK\n");
    return fails != 0;
}
