#include "../src/Engine/RLeaf212.h"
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
static uint32_t fb(float f)
{
    uint32_t v;
    memcpy(&v, &f, 4);
    return v;
}
static float fv(uint32_t v)
{
    float f;
    memcpy(&f, &v, 4);
    return f;
}
static float lineYv = 0.0f;
static float liney(uint32_t s)
{
    return lineYv;
}
static float elen(uint32_t s, float x1, float y1, float x2, float y2)
{
    return 1.0f;
}
static float dist(uint32_t s, float x0, float y0, float ax, float ay, float x1, float y1)
{
    return x1;
}
/* push appends the 8-byte point at b to the vector at a (begin word +0, end word +4; storage at word +8 as a cap-less
 * region) */
static uint32_t pushf(A8)
{
    uint32_t end = r32(a + 4);
    memcpy(M + end, M + b, 8);
    w32(a + 4, end + 8);
    return 0;
}
static void initvec(uint32_t v, uint32_t store)
{
    w32(v, store);
    w32(v + 4, store);
}
static uint32_t cnt(uint32_t v)
{
    return (r32(v + 4) - r32(v)) / 8;
}
int main(void)
{
    uint32_t self = 0x100, out = 0x200;
    /* the self + 8 / +0xc words are the working vector */
    initvec(self + 8, 0x1000);
    initvec(out, 0x2000);
    w32(self + 0x14, fb(0.5f));
    lineYv = 0.0f;
    /* A far from the line, empty lists: A joins the working list */
    RFlattenFeedA(&G, self, fb(1), fb(10), fb(2), fb(20), out, 0x300, 0x310, pushf, liney, elen);
    CHECK(cnt(self + 8) == 1 && cnt(out) == 0 && fv(r32(0x1000)) == 1);
    /* now the out list holds a point and the working list is cleared: carry it over then B */
    initvec(self + 8, 0x1000);
    w32(0x2000, fb(7));
    w32(0x2004, fb(8));
    w32(out + 4, 0x2008);
    RFlattenFeedA(&G, self, fb(1), fb(10), fb(2), fb(20), out, 0x300, 0x310, pushf, liney, elen);
    CHECK(cnt(self + 8) == 2 && fv(r32(0x1000)) == 7 && fv(r32(0x1008)) == 2);
    /* three working points, straight line: measure 0 stays in range, nothing flushed */
    initvec(self + 8, 0x1000);
    for (int i = 0; i < 2; i++) {
        w32(0x1000 + i * 8, fb(i));
        w32(0x1004 + i * 8, fb(i));
    }
    w32(self + 0xc, 0x1010);
    w32(0x300, 0); /* nothing */
    RFlattenFeedA(&G, self, fb(1), fb(10), fb(2), fb(2), out, 0x300, 0x310, pushf, liney, elen);
    /* points (0,0), (1,1), B (2,2): collinear -> cross 0; 0 <= 0 < 0.5 -> return, working list has 3 points */
    CHECK(cnt(self + 8) == 3 && cnt(out) == 1);
    /* a bend flushes the middle point plus B and clears the working list */
    initvec(self + 8, 0x1000);
    initvec(out, 0x2000);
    w32(0x1000, fb(0));
    w32(0x1004, fb(0));
    w32(0x1008, fb(1));
    w32(0x100c, fb(0));
    w32(self + 0xc, 0x1010);
    RFlattenFeedA(&G, self, fb(1), fb(10), fb(1), fb(5), out, 0x300, 0x310, pushf, liney, elen);
    CHECK(cnt(out) == 1 && fv(r32(0x2000)) == 1 && fv(r32(0x2004)) == 0 && r32(self + 0xc) == r32(self + 8));
    /* a point close to the line flushes A and B */
    initvec(self + 8, 0x1000);
    initvec(out, 0x2000);
    RFlattenFeedA(&G, self, fb(3), fb(1), fb(4), fb(1), out, 0x300, 0x310, pushf, liney, elen);
    CHECK(cnt(out) == 2 && fv(r32(0x2000)) == 3 && fv(r32(0x2008)) == 4);
    /* feed B: working list with 3 points, dist returns x of the compared point (threshold .5) */
    initvec(self + 8, 0x1000);
    initvec(out, 0x2000);
    w32(0x1000, fb(0));
    w32(0x1004, fb(0));
    w32(0x1008, fb(0.25f));
    w32(0x100c, fb(0));
    w32(0x1010, fb(5));
    w32(0x1014, fb(0));
    w32(self + 8 + 4, 0x1018);
    RFlattenFeedB(&G, self, fb(9), fb(10), fb(11), fb(12), out, 0x300, 0x310, pushf, liney, dist);
    /* out got A first (it was empty), then the last working point (5, 0) as the matching one with B? no: pushes the
     * matching last point only */
    CHECK(cnt(out) == 2 && fv(r32(0x2000)) == 9 && fv(r32(0x2008)) == 5 && r32(self + 0xc) == r32(self + 8));
    /* a point on the line flushes the last working point, A and B */
    initvec(self + 8, 0x1000);
    initvec(out, 0x2000);
    w32(0x1000, fb(0));
    w32(0x1004, fb(0));
    w32(0x1008, fb(0.25f));
    w32(0x100c, fb(0));
    w32(self + 8 + 4, 0x1010);
    RFlattenFeedB(&G, self, fb(9), fb(1), fb(11), fb(12), out, 0x300, 0x310, pushf, liney, dist);
    CHECK(cnt(out) == 4 && fv(r32(0x2000)) == 9 && fv(r32(0x2008)) == 0.25f && fv(r32(0x2010)) == 9 &&
          fv(r32(0x2018)) == 11);
    /* no point matches: A joins the working list */
    initvec(self + 8, 0x1000);
    initvec(out, 0x2000);
    w32(0x1000, fb(0));
    w32(0x1004, fb(0));
    w32(0x1008, fb(0.25f));
    w32(0x100c, fb(0));
    w32(self + 8 + 4, 0x1010);
    RFlattenFeedB(&G, self, fb(9), fb(10), fb(11), fb(12), out, 0x300, 0x310, pushf, liney, dist);
    CHECK(cnt(self + 8) == 3 && fv(r32(0x1010)) == 9 && cnt(out) == 1);
    return fails != 0 ? 1 : (printf("rleaf212 OK\n"), 0);
}
