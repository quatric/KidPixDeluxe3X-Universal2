#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RLeaf2.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static int lt(uint32_t a, uint32_t b)
{
    return a < b;
}
static int lessInt(const void *a, const void *b)
{
    return *(const int *)a < *(const int *)b;
}

static int released;
static void relBlock(void *ctx, RRefBlock *b)
{
    (void)b;
    ++*(int *)ctx;
}
int main(void)
{
    uint8_t be[6] = {0x12, 0x34, 0xde, 0xad, 0xbe, 0xef};
    uint16_t o2[2];
    uint32_t cons = 0;
    CHECK(RReadBE16x2Checked(be, 4, o2, &cons) && o2[0] == 0x1234 && cons == 4);
    uint8_t small[4] = {0x01, 0x00, 0, 0};
    CHECK(!RReadBE16x2Checked(small, 4, o2, &cons));
    uint16_t tag = 0, s;
    uint32_t av = 6, l;
    int tot = 0;
    CHECK(RReadBE16Then32Tagged(&tag, be, &av, &s, &l, &tot) && tag == 0xb && l == 0xdeadbeef && tot == 6);
    CHECK(RWalkNext(100, 4, 5, 2) == 104 && RWalkNext(100, -4, 5, 2) == 100 + 4 * -4 + 4);
    CHECK(RPointDistance(0, 0, 3, 4) == 5.0 && RPointDistance(1, 1, 1, 1) == 0.0001);
    float in[4] = {1, 2, 3, 4}, out[4];
    RMapRectF(2, 3, 10, 20, in, out);
    CHECK(out[0] == 12 && out[1] == 26 && out[2] == 6 && out[3] == 12);
    int16_t pt[2] = {5, 7};
    CHECK(RMapPointRound(1.5f, 0.5f, 0, 0, pt) == ((4u << 16) | 8));
    uint32_t a[8] = {1, 2, 3, 4, 5, 6, 7, 8}, d[8] = {0};
    CHECK(RCopyWords(a, a + 8, d, 4) == d + 8 && d[7] == 8);
    memset(d, 0, sizeof d);
    CHECK(RCopyWordsBack(a, a + 6, d + 6, 3) == d && d[5] == 6 && d[0] == 1);
    uint8_t hdr[20];
    for (int i = 0; i < 20; i++)
        hdr[i] = (uint8_t)i;
    uint8_t ho[20];
    CHECK(RSwapHeader20(hdr, ho, 20) == 0x14 && ho[0] == 3 && ho[3] == 0 && ho[16] == 17 && ho[17] == 16 &&
          ho[19] == 18 && !RSwapHeader20(hdr, ho, 19));
    uint32_t pi[6] = {1, 2, 3, 4, 5, 6}, po[6];
    RCopyPairs3(pi, po, -1);
    CHECK(po[0] == 5 && po[1] == 6 && po[2] == 3 && po[4] == 1);
    RCopyPairs3(pi, po, 0);
    CHECK(po[0] == 1 && po[5] == 6);
    uint8_t rgba[4] = {255, 0, 51, 255};
    float fo[4];
    CHECK(RColorBytesToFloat(rgba, fo, 1) == 3 && fo[0] == 1.0f && fo[2] > 0.19f && fo[2] < 0.21f);
    uint32_t sh[2];
    RSwapHalves2(0x00010002, 0xaaaabbbb, sh);
    CHECK(sh[0] == 0x00020001 && sh[1] == 0xbbbbaaaa);
    int16_t w, h;
    RSizeOrDefault(0, 0, 9, 4, &w, &h);
    CHECK(w == 10 && h == 5);
    RSizeOrDefault(5, 0, 4, 4, &w, &h);
    CHECK(w == 0x1a && h == 0x1a);
    CHECK(RSelectorCount(0, 0xff, 9) == 9 && RSelectorCount(0x10000, 0xf0f0, 9) == 8 &&
          RSelectorCount(0x30005, 0, 9) == 5);
    int16_t rect[4] = {0, 0, 10, 10}, p2[2] = {-5, 20};
    RPinInclusive(rect, p2);
    CHECK(p2[0] == 0 && p2[1] == 10);
    double id[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1}, m[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9}, r[9];
    RMatMul3(r, m, id);
    CHECK(memcmp(r, m, sizeof m) == 0);
    double sc[9] = {2, 0, 0, 0, 2, 0, 0, 0, 2};
    RMatMul3(r, m, sc);
    CHECK(r[4] == 10 && r[8] == 18);
    int iv[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    RScaleIntsStrided(iv, iv + 8, 1, 2.0f);
    CHECK(iv[0] == 2 && iv[7] == 16);
    uint32_t arr[6] = {5, 1, 9, 3, 7, 2};
    uint32_t *sp = RPartition32(arr, arr + 6, 5, lt);
    CHECK(sp >= arr && sp < arr + 6);
    for (uint32_t *q = arr; q < sp; q++)
        CHECK(*q <= 5);
    uint32_t sorted[5] = {1, 3, 3, 5, 8};
    CHECK(RLowerBoundCmp(sorted, sorted + 5, 3, lt) == sorted + 1 &&
          RUpperBoundCmp(sorted, sorted + 5, 3, lt) == sorted + 3);
    CHECK(RKeyClass(8, 0, 0, 0) == 1 && RKeyClass(0x1d, 0, 0, 0) == 2 && RKeyClass(0x7f, 0, 0, 0) == 3 &&
          RKeyClass(4, 0, 0, 0) == 3 && RKeyClass(1, 0, 0, 0) == 3 && RKeyClass(0xb, 0, 0, 0) == 3);
    CHECK(RKeyClass(0x100, 'a', 0, 0) == 0 && RKeyClass(0x100, 9, 0, 0) == 0 && RKeyClass(0x100, 0xd, 0, 0) == 0 &&
          RKeyClass(0x100, 2, 0, 0) == 6 && RKeyClass(2, 2, 0, 0) == 6);
    CHECK(RKeyClass(8, 0, 0x1000, 1) == 4 && RKeyClass(8, 0, 0x1000, 0) == 1);
    float sl2, ic2;
    RLineSlopeIntercept(1, 1, 3, 5, &sl2, &ic2);
    CHECK(sl2 == 2.0f && ic2 == -1.0f);
    RLineSlopeIntercept(2, 0, 2, 9, &sl2, &ic2);
    CHECK(sl2 == 1048576.0f && ic2 == -2097152.0f);
    int16_t rc[4] = {0, 0, 10, 20}, cp[2] = {100, 100};
    RRectCenterOn(rc, cp);
    CHECK(rc[0] == 95 && rc[2] == 105 && rc[1] == 90 && rc[3] == 110);
    CHECK(RMedian3(3, 1, 2, lt) == 2 && RMedian3(1, 2, 3, lt) == 2 && RMedian3(3, 2, 1, lt) == 2 &&
          RMedian3(2, 3, 1, lt) == 2);
    int16_t sv[4] = {10, 20, 30, 40};
    RScaleShortsStrided(sv, sv + 4, 1, 0.5f);
    CHECK(sv[0] == 5 && sv[3] == 20);
    uint16_t tbl[256];
    for (int i = 0; i < 256; i++)
        tbl[i] = (uint16_t)(i * 3);
    uint8_t pix[6] = {1, 2, 3, 4, 5, 6}, outp[16] = {0};
    RBlitIndexed16(outp, pix, 8, 3, 3, 2, tbl);
    CHECK(((uint16_t *)outp)[0] == 3 && ((uint16_t *)outp)[2] == 9 && ((uint16_t *)(outp + 8))[0] == 12 &&
          ((uint16_t *)(outp + 8))[2] == 18);
    RClockAcc ca = {0, 0, 0, 100, 90};
    RClockAccumulate(&ca, 25);
    CHECK(ca.accumulated == 15 && ca.last == 25);
    RClockAccumulate(&ca, 20);
    CHECK(ca.accumulated == 15);
    float vtx[9] = {0, 5, 0, 0, 9, 0, 0, 2, 0}, mn = 4, mx = 6;
    RUpdateYRange(vtx, 3, &mn, &mx);
    CHECK(mn == 2 && mx == 9);
    uint8_t atoms[] = {0,  0,   0,   12,  'f', 'r', 'm', 'a', 0x61, 0x62, 0x63, 0x64, 0, 0, 0,
                       10, 'e', 'n', 'd', 'a', 0,   1,   0,   0,    0,    8,    0,    0, 0, 0};
    uint32_t fr = 0;
    uint8_t en = 9;
    CHECK(RWalkSoundAtoms(atoms, sizeof atoms, &fr, &en) == 1 && fr == 0x61626364 && en == 1);
    uint8_t bad[] = {0, 0, 0, 4, 'f', 'r', 'm', 'a'};
    CHECK(RWalkSoundAtoms(bad, sizeof bad, &fr, &en) == 0);
    uint8_t h20[20];
    for (int i = 0; i < 20; i++)
        h20[i] = (uint8_t)(i + 1);
    uint8_t h20o[20];
    CHECK(RSwapHeader20Checked(h20, 20, h20o) == 1 && h20o[0] == 4);
    memset(h20, 0, 20);
    CHECK(RSwapHeader20Checked(h20, 20, h20o) == 0);
    RMemStream ms = {100, 100, 50};
    int er;
    CHECK(RMemSeek(&ms, 10, 0, &er) == 10 && ms.position == 110 && er == 0);
    CHECK(RMemSeek(&ms, 5, 1, &er) == 15 && RMemSeek(&ms, 0, 2, &er) == 50);
    CHECK(RMemSeek(&ms, 1, 2, &er) == -1 && er == 22 && RMemSeek(&ms, 0, 7, &er) == -1);
    int fw[7] = {5, 6, 7, 8, 9, 10, 11};
    CHECK(RFindWord(fw, fw + 7, 5) == fw && RFindWord(fw, fw + 7, 9) == fw + 4 && RFindWord(fw, fw + 7, 11) == fw + 6 &&
          RFindWord(fw, fw + 7, 1) == fw + 7);
    int fr24[18] = {0};
    fr24[0] = 3;
    fr24[6] = 4;
    fr24[12] = 5;
    CHECK(RFindRecord24(fr24, fr24 + 18, 5) == fr24 + 12 && RFindRecord24(fr24, fr24 + 18, 9) == fr24 + 18);
    CHECK(RPointLineDistance(0, 0, 10, 0, 5, 3) == 3.0f && RPointLineDistance(1, 1, 1, 1, 5, 5) == 0.0f);
    uint8_t shb[0x20];
    for (int i = 0; i < 0x20; i++)
        shb[i] = (uint8_t)i;
    RSoundHeaderFields sf;
    RParseSoundHeader(shb, &sf);
    CHECK(sf.rate == 0x0c0d && sf.f1c == 0x0e0f && sf.f34 == 0x1c1d && sf.f38 == 0 && sf.f30 == 0x1a1b);
    uint8_t pal[4 + 256 * 4];
    memset(pal, 0, sizeof pal);
    uint16_t p16[256];
    uint32_t p32[256];
    pal[2] = 16;
    pal[3] = 1;
    pal[4] = 0xff;
    pal[5] = 0x7f;
    pal[6] = 0x1f;
    pal[7] = 0x00;
    RPaletteTo1555(pal, p16);
    CHECK(p16[0] == 0x7fff && p16[1] == 0x001f && p16[2] == 0);
    RPaletteToARGB(pal, p32);
    CHECK(p32[0] == 0x00ffffff && p32[1] == 0x000000ff && p32[2] == 0);
    pal[2] = 32;
    pal[3] = 0;
    pal[4] = 0xff;
    pal[5] = 0x80;
    pal[6] = 0x08;
    pal[7] = 0xff;
    RPaletteTo1555(pal, p16);
    CHECK(p16[0] == ((1 << 15) | (0x08 >> 3 << 10) | (0x80 >> 3 << 5) | (0xff >> 3)));
    RPaletteToARGB(pal, p32);
    CHECK(p32[0] == 0xff0880ffu);
    pal[2] = 24;
    pal[3] = 0;
    pal[4] = 0x08;
    pal[5] = 0x10;
    pal[6] = 0x20;
    RPaletteTo1555(pal, p16);
    CHECK(p16[0] == ((0x20 >> 3) << 10 | (0x10 >> 3) << 5 | (0x08 >> 3)));
    uint8_t jpg[] = {0xff, 0xd8, 0xff, 0xdb, 0, 4, 0, 0, 0xff, 0xc0, 0, 0};
    size_t dq, sfo;
    CHECK(RFindJpegMarkers(jpg, sizeof jpg, &dq, &sfo) && dq == 2 && sfo == 8);
    uint8_t nojpg[] = {1, 2, 3};
    CHECK(!RFindJpegMarkers(nojpg, 3, &dq, &sfo));
    uint32_t mw[4] = {1, 2, 3, 4}, md[6] = {0};
    CHECK(RMoveBackWords(mw, mw + 3, md + 6) == md + 3 && md[3] == 1 && md[5] == 3);
    uint8_t mb[4] = {9, 8, 7, 6}, mbo[8] = {0};
    CHECK(RMoveForward(mb, mb + 4, mbo + 2) == mbo + 6 && mbo[2] == 9 && mbo[5] == 6);
    uint32_t ev[4] = {10, 20, 30, 40};
    RByteVec bv = {(uint8_t *)ev, (uint8_t *)(ev + 4)};
    CHECK(RVecErase(&bv, (uint8_t *)(ev + 1), 4) == (uint8_t *)(ev + 1) && ev[1] == 30 && ev[2] == 40 &&
          bv.end == (uint8_t *)(ev + 3));
    uint16_t ev2[3] = {1, 2, 3};
    RByteVec bv2 = {(uint8_t *)ev2, (uint8_t *)(ev2 + 3)};
    RVecErase(&bv2, (uint8_t *)ev2, 2);
    CHECK(ev2[0] == 2 && ev2[1] == 3 && bv2.end == (uint8_t *)(ev2 + 2));
    uint32_t erv[5] = {1, 2, 3, 4, 5};
    RByteVec bv3 = {(uint8_t *)erv, (uint8_t *)(erv + 5)};
    RVecEraseRange4(&bv3, (uint8_t *)(erv + 1), (uint8_t *)(erv + 3));
    CHECK(erv[1] == 4 && erv[2] == 5 && bv3.end == (uint8_t *)(erv + 3));
    uint32_t la[7] = {2, 1, 2, 3, 4, 5, 6}, lb[7] = {1, 9, 9, 9, 0, 0, 0};
    RCopyCountedList12(lb, la);
    CHECK(lb[0] == 2 && lb[1] == 1 && lb[3] == 3 && lb[4] == 0);
    {
        int h[7] = {9, 8, 7, 3, 4, 5, 6};
        int v = 10;
        RAdjustHeap((uint8_t *)h, sizeof(int), 0, 7, &v, lessInt);
        CHECK(h[0] == 10 && h[1] == 8 && h[2] == 7);
        /* a hole at a leaf: nothing above the initial index moves */
        int g[6] = {9, 8, 7, 3, 4, 0};
        int w = 8 + 0;
        RAdjustHeap((uint8_t *)g, sizeof(int), 5, 6, &w, lessInt);
        CHECK(g[2] == 7 && g[5] == 8); /* the sift up stops at the initial hole */
        int e[4] = {5, 4, 3, 0};       /* even length: one-child trailing hole */
        int x = 1;
        RAdjustHeap((uint8_t *)e, sizeof(int), 0, 4, &x, lessInt);
        CHECK(e[0] == 4 && e[1] == 1 && e[2] == 3 && e[3] == 0);
    }
    {
        uint32_t l[7] = {2, 7, 1, 2, 5, 0, 6}; /* second entry has a zero word */
        CHECK(RNormalizeCounted12(l) && l[2] == 1 && l[3] == 2 && l[4] == 5 && l[5] == 0 && l[6] == 0);
        uint32_t m[4] = {1, 9, 3, 4};
        CHECK(!RNormalizeCounted12(m));
        uint32_t z[1] = {0};
        CHECK(RNormalizeCounted12(z));
    }
    {
        RBuf r;
        memset(&r, 0, sizeof r);
        r.length = 5;
        r.c4 = 1;
        r.own = 1;
        r.data = (void *)&r;
        r.aux = malloc(4);
        RBufReset(&r); /* owned data is only disowned, not freed */
        CHECK(r.data == NULL && r.own == 0 && r.length == 0 && r.c4 == 0);
        r.data = malloc(8);
        r.aux = malloc(4);
        RBufReset(&r);
        CHECK(r.data == NULL);
    }
    {
        released = 0;
        RRefBlock b = {RREF_MAGIC, 2, relBlock, &released};
        CHECK(RRefBlockRelease(&b) == 0 && b.count == 1 && released == 0);
        CHECK(RRefBlockRelease(&b) == 0 && released == 1);
        RRefBlock c = {0, 1, relBlock, &released};
        CHECK(RRefBlockRelease(&c) == 2 && released == 2);
        CHECK(RRefBlockRelease(NULL) == 2);
    }
    printf("rleaf2 ok\n");
    return 0;
}
