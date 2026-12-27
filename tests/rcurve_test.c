// RCurve (FUN_0013358e, FUN_001337c4) and the timing record text of RGeometry (FUN_0009f100).
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "../src/Engine/RCurve.h"
#include "../src/Engine/RGeometry.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
typedef struct {
    int n;
    short x[512], y[512], ex, ey;
} Path;
static void seg(void *ctx, short x0, short y0, short x1, short y1)
{
    Path *p = ctx;
    if (p->n && (p->ex != x0 || p->ey != y0)) p->n = -1000; // pieces must join (the truncation is of the same value)
    if (p->n >= 0 && p->n < 512) {
        p->x[p->n] = x1;
        p->y[p->n] = y1;
        p->n++;
    }
    p->ex = x1;
    p->ey = y1;
}

int main(void)
{
    static Path a, b;
    // a straight, flat piece (tangents under the tolerance) is one segment, truncated to 16 bit
    RCurveFlatten(1.9f, 2.9f, 10.5f, 4.5f, 0.1f, 0.1f, 0.1f, 0.1f, 1.0f, seg, &a);
    CHECK(a.n == 1 && a.x[0] == 10 && a.y[0] == 4);
    // a large tangent splits: more pieces, ending at the end point, every piece within the tolerance
    memset(&a, 0, sizeof a);
    RCurveFlatten(0, 0, 100, 0, 0, 80, 0, 80, 1.0f, seg, &a);
    CHECK(a.n > 4 && a.x[a.n - 1] == 100 && a.y[a.n - 1] == 0);
    int up = 0;
    for (int i = 0; i < a.n; i++)
        if (a.y[i] > 10) up = 1;
    CHECK(up); // it bulges away from the chord
    // a smaller tolerance gives at least as many pieces
    memset(&b, 0, sizeof b);
    RCurveFlatten(0, 0, 100, 0, 0, 80, 0, 80, 0.2f, seg, &b);
    CHECK(b.n >= a.n);
    // four collinear equally spaced points make a straight line from the first to the second point of the array
    float line[9] = {0, 0, 30, 30, 10, 10, 20, 20, 1.0f};
    memset(&a, 0, sizeof a);
    RCurveFromPoints(line, seg, &a);
    CHECK(a.n >= 1 && a.x[a.n - 1] == 30 && a.y[a.n - 1] == 30);
    for (int i = 0; i < a.n; i++)
        CHECK(abs(a.x[i] - a.y[i]) <= 1);

    RTimingRecord r = {7, 9, 30, 5, 12.34f, 3, 8};
    char s[96];
    int n = RFormatTimingRecord(&r, s, sizeof s);
    CHECK(strcmp(s, "7,9,12,3,4,5,8,12.3,30,5") == 0 && n == (int)strlen(s));
    RTimingRecord q = {1, 2, 20, 4, -3.0f, 0x1ff, 6};
    RFormatTimingRecord(&q, s, sizeof s);
    CHECK(strcmp(s, "1,2,1,255,20,4,6,-3.0,20,4") == 0);
    // the parser reads what the formatter wrote, and fills in the defaults
    RTimingRecord back;
    RFormatTimingRecord(&r, s, sizeof s);
    strcat(s, ",");
    CHECK(RParseTimingRecord(&back, s, 9) == 0 && back.a == 7 && back.b == 9 && back.c == 30 && back.d == 5 &&
          back.e == 3 && back.f == 8 && fabsf(back.rate - 12.3f) < 1e-4f);
    RParseTimingRecord(&back, "4,5,6",
                       9); // short text: rate takes the count, e the default, ninth and tenth the fifth and sixth (0)
    CHECK(back.a == 4 && back.b == 5 && back.rate == 6 && back.e == 9 && back.c == 0 && back.d == 0 && back.f == 0);
    RParseTimingRecord(&back, 0, 9);
    CHECK(back.a == 1 && back.b == 1 && back.rate == 0 && back.e == 9);
    RParseTimingRecord(&back, "1,2,3,4,20,7,8,2.5,0,0,", 0); // ninth and tenth zero: the fifth and sixth
    CHECK(back.c == 20 && back.d == 7 && back.rate == 2.5f && back.f == 8);

    float m[6];
    RAffineFromRects(m, 100, 200, 300, 600, 0, 0, 10, 20);
    CHECK(m[0] == 20 && m[3] == 20 && m[4] == 100 && m[5] == 200 && m[1] == 0 && m[2] == 0);
    RAffineFromRects(m, 5, 6, 50, 60, 3, 4, 3, 4); // a flat source: scale 1, only the shift
    CHECK(m[0] == 1 && m[3] == 1 && m[4] == 2 && m[5] == 2);
    // FUN_002076f4: the two part ramp through 1.0
    float rp[8];
    RRampFill(rp, 8, 0, 3, 2, 1.0f);
    CHECK(rp[0] == 0 && rp[1] == 0 && rp[2] == 0.5f && rp[4] == 1.0f && rp[6] == 2.0f);
    uint8_t col[3] = {0, 250, 100};
    RStepColor(col, 0);
    CHECK(col[0] == 8 && col[1] == 0xff && col[2] == 108);
    RStepColor(col, 1);
    CHECK(col[0] == 0 && col[1] == 247 && col[2] == 100);
    { // scrolling by pages: a 100 long list, page 10 (unit 5, count 2), position 30
        short pos = 30;
        int notify;
        CHECK(RScrollPage(100, &pos, 10, 0, 5, 2, &notify) == 1 && pos == 20 &&
              notify == 1); // before the position: one page back
        pos = 5;
        CHECK(RScrollPage(100, &pos, 3, 0, 5, 2, &notify) == 1 && pos == 0); // not below 0
        pos = 30;
        CHECK(RScrollPage(100, &pos, 35, 0, 5, 2, &notify) == 0 && pos == 30 &&
              notify == 1); // inside the first page: nothing
        pos = 30;
        CHECK(RScrollPage(100, &pos, 55, 0, 5, 2, &notify) == 1 && pos == 50); // the page that holds 55 (30, 40, 50)
        pos = 30;
        CHECK(RScrollPage(100, &pos, 99, 0, 5, 2, &notify) == 1 && pos == 90); // the last page ends at max
        pos = 30;
        CHECK(RScrollPage(100, &pos, 47, 1, 5, 2, &notify) == 0 &&
              pos == 45); // the other mode: the unit start of the click
        pos = 30;
        CHECK(RScrollPage(100, &pos, 95, 1, 5, 2, &notify) == 0 && pos == 90);
        pos = 30;
        CHECK(RScrollPage(100, &pos, 100, 0, 5, 2, &notify) == 0 && pos == 30 && notify == 0); // out of range
    }
    { // selection invert
        uint8_t sv[3];
        uint32_t px = (10u << 24) | (20u << 16) | (30u << 8) | 5u;
        RInvertUnlessKey(sv, 7, &px);
        CHECK(sv[0] == 30 && sv[1] == 20 && sv[2] == 10 && px == ((245u << 24) | (235u << 16) | (225u << 8) | 7u));
        uint32_t keep = px;
        RInvertUnlessKey(sv, 7, &keep);
        CHECK(keep == px); // already the key: untouched
        uint32_t dst = 7;
        RInvertOverKey(sv, 7, 9, (1u << 24) | (2u << 16) | (3u << 8), &dst);
        CHECK(sv[0] == 3 && sv[1] == 2 && sv[2] == 1 && dst == ((254u << 24) | (253u << 16) | (252u << 8) | 9u));
        dst = 8;
        RInvertOverKey(sv, 7, 9, 0, &dst);
        CHECK(dst == 8);
        CHECK(RBitmapStart(1000, 40, 10, 2, 3) == 1000 + 80 + 12);
        {
            unsigned short run;
            CHECK(RBitmapStartRun(1000, 40, 10, 2, 3, 0, 400, 10, 30, &run) == 1000 + 80 + (3 - 80) * 4 &&
                  run == 80); // (400 - 80) / 4 = 80
            CHECK(RBitmapStartRun(1000, -40, 10, 2, 3, 0, 400, 10, 30, &run) == 1000 - 440 - 80 + 12 &&
                  run == (unsigned short)((-80 - 400) >> 2));
        }
        CHECK(RBitmapStart(1000, -40, 10, 2, 3) == 1000 - 440 - 80 + 12);
    }
    printf(fails ? "%d failed\n" : "all passed\n", fails);
    return fails != 0;
}
