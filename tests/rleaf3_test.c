#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RLeaf3.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
#define NEAR(a, b) (fabsf((a) - (b)) < 1e-4f)
static int lt(uint32_t a, uint32_t b)
{
    return a < b;
}
static int hits;
static void bump(void *ctx)
{
    (void)ctx;
    ++hits;
}
static uint32_t gotCode, gotEnd;
static int16_t gotMinus1;
static void grab(void *ctx, const RCodeEvent *ev)
{
    (void)ctx;
    gotCode = ev->code;
    gotEnd = ev->codeEnd;
    gotMinus1 = ev->minus1;
}

static int selA, selB, refreshes, visits;
static void sel(void *c, int16_t a, int16_t b)
{
    (void)c;
    selA = a;
    selB = b;
}
static void refr(void *c)
{
    (void)c;
    refreshes++;
}
static uint16_t fb(void *c, const int16_t p[2])
{
    (void)c;
    (void)p;
    return 0x77;
}
static void playObj(void *c, RTypedObj *o)
{
    (void)c;
    (void)o;
    visits++;
}
static void visit(void *c, void *ch)
{
    (void)c;
    (void)ch;
    visits++;
}
static int picked;
static void pick(void *c, int col)
{
    (void)c;
    picked = col;
}
static int rnd47(void)
{
    return 47;
}
static void bump2(void *o)
{
    (void)o;
    ++hits;
}
int main(void)
{
    RShortRef *r = malloc(sizeof *r);
    r->count = 2;
    r->data = malloc(4);
    RShortRef *keep = r;
    RShortRefRelease(&r);
    CHECK(r == keep && r->count == 1);
    RShortRefRelease(&r);
    CHECK(r == NULL);
    RShortRef *none = NULL;
    RShortRefRelease(&none);

    RFloatTuple t = {9, 9, 9, 9};
    CHECK(RParseFloatTuple(&t, "1.5,2.5,7,0.25,") == 0 && t.a == 1.5f && t.b == 2.5f && t.n == 7 && t.c == 0.25f);
    RParseFloatTuple(&t, "1,2,3");
    CHECK(t.n == 7); /* three values: untouched */
    RParseFloatTuple(&t, NULL);

    RVelocity v = {0, 0, 3, 4, 20};
    RVelocityLimitSqrt(&v); /* speed 5 -> sqrt(100) = 10 < 20 */
    CHECK(NEAR(v.speed, 10) && NEAR(v.vx, 6) && NEAR(v.vy, 8) && NEAR(v.angle, atan2f(4, 3)));
    RVelocity w = {0, 0, 3, 4, 20};
    RVelocityLimitSquare(&w); /* 25 / 20 = 1.25 */
    CHECK(NEAR(w.speed, 1.25f) && NEAR(w.vx, 0.75f) && NEAR(w.vy, 1.0f));
    RVelocity big = {0, 0, 30, 40, 20};
    RVelocityLimitSquare(&big);
    CHECK(NEAR(big.vx, 30) && NEAR(big.speed, 50));
    RVelocity bs = {0, 0, 30, 40, 20};
    RVelocityLimitSqrt(&bs);
    CHECK(NEAR(bs.speed, sqrtf(1000)) && NEAR(bs.vx, 30)); /* sqrt(50*20)=31.6 >= 20: vector kept */
    RVelocity z = {1, 2, 0, 0, 5};
    RVelocityLimitSqrt(&z);
    CHECK(z.angle == 1 && z.speed == 2);
    RVelocity tn = {0, 0, 3, 4, 5}; /* sqrt(25)/5 = 1, turn = pi / (6/3) */
    RVelocityTurn(&tn, 3, 0);
    CHECK(NEAR(tn.angle, atan2f(4, 3) + 3.1415927f / 2) && NEAR(tn.speed, 5));
    RVelocity tc = {0, 0, 3, 4, 5};
    RVelocityTurn(&tc, 3, 1);
    CHECK(NEAR(tc.angle, atan2f(4, 3) - 3.1415927f / 2));

    uint8_t f = 0;
    CHECK(RToggleFlag(&f, -1, bump, NULL) == 0x81 && f == 1 && hits == 1);
    CHECK(RToggleFlag(&f, 5, bump, NULL) == 0x81 && hits == 1);
    CHECK(RToggleFlag(&f, 0, bump, NULL) == 0 && f == 0 && hits == 2);
    CHECK(RToggleFlag(&f, 0, bump, NULL) == 0 && hits == 2);
    CHECK(RToggleFlag(&f, -2, bump, NULL) == 0x81 && hits == 3);

    uint32_t a = 1, b = 5, c = 3;
    CHECK(RMedianOf3(&a, &b, &c, lt) == &c);
    CHECK(RMedianOf3(&b, &a, &c, lt) == &c);
    CHECK(RMedianOf3(&a, &c, &b, lt) == &c);
    CHECK(RMedianOf3(&c, &b, &a, lt) == &c);
    CHECK(RMedianOf3(&b, &c, &a, lt) == &c);
    CHECK(RMedianOf3(&c, &a, &b, lt) == &c);

    RSendCodeEvent(0xf2, grab, NULL);
    CHECK(gotCode == 0xf2 && gotEnd == 0xf2 && gotMinus1 == -1);
    {
        RRect16 r1 = {0, 0, 10, 10}, r2 = {20, 20, 30, 30};
        int16_t in1[2] = {5, 5}, in2[2] = {25, 25}, out[2] = {10, 10};
        CHECK(RPointInRect16(&r1, in1) && !RPointInRect16(&r1, out));
        RTwoButtons tb = {1, 0, &r1, &r2};
        selA = selB = refreshes = 0;
        CHECK(RTwoButtonsHit(&tb, in1, sel, refr, NULL) == 4 && refreshes == 0);
        CHECK(RTwoButtonsHit(&tb, in2, sel, refr, NULL) == 5 && selA == 1 && selB == 3 && refreshes == 1);
        tb.mode = 1;
        RTwoButtonsHit(&tb, in2, sel, refr, NULL);
        CHECK(selB == 2);
        CHECK(RTwoButtonsHit(&tb, out, sel, refr, NULL) == 0);
        tb.enabled = 0;
        CHECK(RTwoButtonsHit(&tb, in1, sel, refr, NULL) == 0);
    }
    {
        int16_t p[2] = {5, 5}, q[2] = {50, 5};
        RBoxCtl b = {0, 0, 0, 0, 0, 0, {0, 0, 10, 10}};
        CHECK(RBoxCtlHit(&b, p, fb, NULL) == 1 && RBoxCtlHit(&b, q, fb, NULL) == 0);
        b.idx = -1;
        CHECK(RBoxCtlHit(&b, p, fb, NULL) == 0);
        b.idx = 0;
        b.has = 1;
        b.ownerShow = 0;
        CHECK(RBoxCtlHit(&b, p, fb, NULL) == 0); /* open, owner hidden */
        b.ownerShow = 1;
        CHECK(RBoxCtlHit(&b, p, fb, NULL) == 1);
        b.flagA = 1;
        b.flagB = 0;
        b.ownerKind = 1;
        CHECK(RBoxCtlHit(&b, p, fb, NULL) == 0); /* closed, wrong kind */
        b.ownerKind = 2;
        CHECK(RBoxCtlHit(&b, p, fb, NULL) == 1);
        b.has = 0;
        CHECK(RBoxCtlHit(&b, p, fb, NULL) == 0);
        RBoxCtl z = {0, 0, 0, 0, 0, 0, {0, 0, 0, 0}};
        CHECK(RBoxCtlHit(&z, p, fb, NULL) == 0x77);
    }
    {
        int x = 0, y = 0;
        void *l1[3] = {&x, NULL, &x}, *l2[1] = {&y};
        RChildList a = {l1, 3}, b = {l2, 1};
        visits = 0;
        CHECK(RBroadcast(0, &a, &b, visit, NULL) == 1 && visits == 2);
        visits = 0;
        CHECK(RBroadcast(1, &a, &b, visit, NULL) == 1 && visits == 1);
        visits = 0;
        RBroadcast(1, &a, NULL, visit, NULL);
        CHECK(visits == 0);
    }
    {
        char s1[16] = "  ab c  ", s2[8] = "   ", s3[8] = "x", s4[8] = " y";
        CHECK(RTrimSpaces(s1) == 1 && strcmp(s1, "ab c") == 0);
        CHECK(RTrimSpaces(s2) == 0 && strcmp(s2, "   ") == 0);
        CHECK(RTrimSpaces(s3) == 1 && strcmp(s3, "x") == 0);
        CHECK(RTrimSpaces(s4) == 1 && strcmp(s4, "y") == 0);
    }
    {
        uint8_t mem[64];
        RCellIter it = {NULL, mem, 0, 0, 16, 0, 2};
        CHECK(RCellIterNext(&it, 2) == 0 + 1 && it.cur == mem); /* start */
        it.cellsLeft = 1;
        it.rowsLeft = 1;
        CHECK(RCellIterNext(&it, 2) == 1 && it.cur == mem + 4 && it.cellsLeft == 0);
        CHECK(RCellIterNext(&it, 2) == 1 && it.cur == mem + 16 && it.cellsLeft == 1 &&
              it.rowsLeft == 0); /* row end: next row */
        CHECK(RCellIterNext(&it, 2) == 1 && it.cur == mem + 20 && it.cellsLeft == 0);
        CHECK(RCellIterNext(&it, 2) == 0 && it.cur == NULL && it.first == NULL); /* no row left */
        CHECK(RCellIterNext(&it, 2) == 0);
    }
    {
        picked = -1;
        CHECK(RColumnFromPoint(130, 100, 10, 5, pick, NULL) == 3 && picked == 3);
        picked = -1;
        CHECK(RColumnFromPoint(150, 100, 10, 5, pick, NULL) == -1 && picked == -1);
        CHECK(RColumnFromPoint(95, 100, 10, 5, pick, NULL) == 0); /* -5 / 10 truncates to 0 */
        CHECK(RColumnFromPoint(80, 100, 10, 5, pick, NULL) == -1);
    }
    {
        RRect16 obj = {10, 100, 20, 120}, dst, target = {0, 0, 100, 40};
        RRecenterColumn(&obj, &dst, &target, 50, 20, 2);
        CHECK(obj.top == 45 && obj.bottom == 55 && obj.left == 10 && obj.right == 30);
        CHECK(dst.top == 45 && dst.left == 10 && dst.bottom == 55 && dst.right == 30);
    }
    {
        uint32_t rate = 7;
        uint16_t ch = 0;
        CHECK(RAudioFormatInfo(2048, 2, &rate, &ch) == 1 && rate == 32000 && ch == 2);
        CHECK(RAudioFormatInfo(0, 1, &rate, NULL) == 0 && rate == 0);
        RRect16 r = {1, 2, 3, 4};
        CHECK(RRectOrZero(&r, 1).bottom == 3 && RRectOrZero(&r, 0).bottom == 0 && RRectOrZero(NULL, 1).left == 0);
    }
    {
        RTypedObj a = {RTAG('t', 'B', 'M', 'P'), 3}, b = {RTAG_MOV, 7}, c2 = {RTAG('t', 'B', 'M', 'P'), 9},
                  mv = {RTAG_MOV, 12};
        RTypedObj *items[3] = {&a, &b, &c2};
        RObjList l = {items, 3, &mv};
        CHECK(RNextObjectId(&l, RTAG('t', 'B', 'M', 'P')) == 10 && RNextObjectId(&l, RTAG_MOV) == 13);
        CHECK(RNextObjectId(&l, RTAG('t', 'T', 'X', 'T')) == 1);
        RTypedObj *o;
        int16_t pos = 0;
        CHECK(RNextObjectOfType(&l, &pos, &o, RTAG('t', 'B', 'M', 'P')) == 1 && o == &a && pos == 1);
        CHECK(RNextObjectOfType(&l, &pos, &o, RTAG('t', 'B', 'M', 'P')) == 1 && o == &c2 && pos == 3);
        CHECK(RNextObjectOfType(&l, &pos, &o, RTAG('t', 'B', 'M', 'P')) == 0 && o == NULL);
        pos = 1;
        CHECK(RNextObjectOfType(&l, &pos, &o, RTAG_ANY) == 1 && o == &b);
        visits = 0;
        CHECK(RPlayIfMedia(&a, playObj, NULL) == 1 && visits == 1);
        RTypedObj other = {RTAG('t', 'S', 'T', 'L'), 0};
        CHECK(RPlayIfMedia(&other, playObj, NULL) == 0 && visits == 1);
    }
    {
        char b[300] = "abc";
        RCToPascal(b);
        CHECK(b[0] == 3 && memcmp(b + 1, "abc", 3) == 0);
        char e[4] = "";
        RCToPascal(e);
        CHECK(e[0] == 0);
        char big[300];
        memset(big, 'x', 299);
        big[299] = 0;
        RCToPascal(big);
        CHECK((unsigned char)big[0] == 0xfe && big[1] == 'x');
        CHECK(RCToPascal(NULL) == NULL);
        CHECK(RStripStep(100, 50) == 0x10000 && RStripStep(100, 135) == 0x10000);
        CHECK(RStripStep(100, 100) == 0x5000 && RStripStep(100, 110) == 10 * 0x500 + 0x5000);
        CHECK(RStripStep(100, 136) == 0x10800 && RStripStep(100, 135 + 0x23) == 0x23 * 0x800 + 0x10000 &&
              RStripStep(100, 135 + 0x24) == 0x10000);
    }
    {
        char n1[16] = "Pic.KPP", n2[16] = ".kpp", n3[16] = "a.kpx";
        CHECK(RStripKppSuffix(n1) == 1 && strcmp(n1, "Pic") == 0);
        CHECK(RStripKppSuffix(n2) == 0 && RStripKppSuffix(n3) == 0 && strcmp(n3, "a.kpx") == 0);
        CHECK(RClampOrRandom30(30, rnd47) == 30 && RClampOrRandom30(31, rnd47) == 47 % 30 &&
              RClampOrRandom30(0, rnd47) == 0);
        int16_t a[2] = {0, 0}, b[2] = {0, 0};
        RChildShorts k[2] = {{&a[0], &b[0]}, {&a[1], &b[1]}};
        RSetChildShorts(k, 2, 5);
        CHECK(a[0] == 5 && b[1] == 5);
        int one = 1, two = 2;
        void *slot = &one;
        hits = 0;
        RSwapOwned(&slot, &one, bump2);
        CHECK(hits == 0 && slot == &one);
        RSwapOwned(&slot, &two, bump2);
        CHECK(hits == 1 && slot == &two);
        slot = NULL;
        RSwapOwned(&slot, &one, bump2);
        CHECK(hits == 1 && slot == &one);
    }
    printf("rleaf3 ok\n");
    return 0;
}
