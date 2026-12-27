#include "../src/Engine/RLeaf185.h"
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
static uint8_t M[0x4000];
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
/* a tree: root has entries [file(ro), folder], the folder one file; script: flags / error per bulk call */
static uint32_t script[16][2], ns, nsets, ndel, nopen, nclose;
static uint32_t openf(A8)
{
    nopen++;
    w32(a, 0x77);
    return 0;
}
static uint32_t bulkf(A8)
{
    if (ns >= 16) return 0xfa77;
    uint32_t fl = script[ns][0], er = script[ns][1];
    ns++;
    if (er) return er;
    w32(b + 0x90, 1);
    w16(b + 0, (int16_t)fl);
    return 0;
}
static uint32_t setf(A8)
{
    nsets++;
    return 0;
}
static uint32_t delf(A8)
{
    ndel++;
    return 0;
}
static uint32_t closef(A8)
{
    nclose++;
    return 0;
}

static uint32_t imageV = 5, titleLen;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "menuItem")) return 0x40;
    if (!strcmp(s, "image")) return imageV;
    if (!strcmp(s, "title")) return 0x50;
    if (!strcmp(s, "length")) return titleLen;
    if (!strcmp(s, "controlView")) return 0x60;
    return 0;
}
static uint32_t stretf(A8)
{
    float v[4] = {0, 0, 100, 20};
    memcpy(M + a, v, 16);
    return 0;
}
static uint64_t sizef(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    float v[2] = {16, 24};
    uint64_t u;
    memcpy(&u, v, 8);
    return u;
}
static uint32_t supN;
static uint32_t superf(A8)
{
    supN++;
    w32(a, 0x1234);
    return 0;
}

int main(void)
{
    /* ctx: flags at +0 (short), count word at +0x90, error short at +0x94 */
    script[0][0] = 1;
    script[1][0] = 0x10;
    script[2][0] = 0; /* file(ro), folder -> recursion: its entry then no more */
    script[3][0] = 0;
    script[3][1] = 0xfa77;
    script[4][0] = 0;
    script[4][1] = 0xfa77;
    RDeleteFolderTree(&G, 0x100, 0x94, 0x90, 0, 0x300, openf, bulkf, setf, delf, closef);
    /* order: root: file (script0) -> setInfo + del; folder (script1) -> recurse: script2 file -> del, script3 end;
     * folder del; script4 end */
    CHECK(nsets == 1 && ndel == 3 && nopen == 2 && nclose == 2 && r16(0x194) == 0);
    /* an error stops it */
    ns = 0;
    nsets = 0;
    ndel = 0;
    script[0][1] = 5;
    script[0][0] = 0;
    RDeleteFolderTree(&G, 0x100, 0x94, 0x90, 0, 0x300, openf, bulkf, setf, delf, closef);
    CHECK(r16(0x194) == 5 && ndel == 0);
    /* deque: dest iterator cur 0x1000 first 0x1000 last 0x1020 node 0x2000; src 3 elements across buffer */
    for (int i = 0; i < 4; i++)
        w32(0x3000 + i * 16, 0x100 + i);
    w32(0x2004, 0x1100); /* next dest buffer */
    w32(0x2800, 0x3000);
    w32(0x2804, 0x3400); /* src nodes */
    w32(0x3400, 0x555);
    w32(0x3410, 0x556);
    w32(0x500, 0x1000);
    w32(0x504, 0x1000);
    w32(0x508, 0x1020);
    w32(0x50c, 0x2000);
    /* src from 0x3000, buffer end 0x3020 (two elements per buffer), end at the second element of the next buffer */
    uint32_t o = RDequeCopy16(&G, 0x600, 0x3000, 0x3020, 0x2800, 0x3410, 0x500);
    CHECK(o == 0x600 && r32(0x1000) == 0x100 && r32(0x1010) == 0x101 && r32(0x1100) == 0x555 && r32(0x600) == 0x1110 &&
          r32(0x60c) == 0x2004);
    /* popup rect */
    uint32_t f[4] = {1, 2, 3, 4};
    RPopUpImageRect(&G, 0x700, 0x10, f, 0x800, msgf, stretf, sizef, superf);
    float rr[4];
    memcpy(rr, M + 0x700, 16);
    CHECK(rr[0] == 9 && rr[1] == (24 - 20) * -0.5f && rr[2] == 16 && rr[3] == 24 && supN == 0);
    titleLen = 1;
    RPopUpImageRect(&G, 0x700, 0x10, f, 0x800, msgf, stretf, sizef, superf);
    CHECK(supN == 1 && r32(0x700) == 0x1234);
    return fails != 0 ? 1 : (printf("rleaf185 OK\n"), 0);
}
