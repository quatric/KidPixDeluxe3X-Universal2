#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RLeaf4.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
#define NEAR(a, b) (fabsf((a) - (b)) < 1e-3f)
static int moved = -1;
static void mv(void *c, int d)
{
    (void)c;
    moved = d;
}

int main(void)
{
    char buf[40];
    RFloatTuple t = {1.5f, 2.25f, 7, 0.5f};
    CHECK(RFormatFloatTuple(&t, buf, 40) == 16 && memcmp(buf, "1.50,2.25,7,0.50", 16) == 0);
    CHECK(RFormatFloatTuple(&t, buf, 5) == -1 && RFormatFloatTuple(&t, NULL, 40) == -1 &&
          RFormatFloatTuple(&t, buf, 0) == -1);

    RVelocity v = {0, 0, 1, 2, 0};
    RVelocityWobble(&v, 4, 0);
    float k = (8.0f / 4) * 3.1415927f, ex = cosf(2 / k) * 3.1415927f + 1;
    CHECK(NEAR(v.vx, ex) && NEAR(v.vy, 2 + sinf(ex / k) * 3.1415927f));
    RVelocity w = {0, 0, 1, 2, 0};
    RVelocityWobble(&w, 2, 1);
    CHECK(w.vx != 1 && w.vy != 2 && isfinite(w.vx) && isfinite(w.vy));
    RVelocity z = {0, 0, 0, 0, 0};
    RVelocityWobble(&z, 2, 1);
    CHECK(z.vx == 0 && z.vy == 0);

    CHECK(RPixelAddress(1000, 16, 3, 3, 2, 1) == 1000 + 16 + 8);
    CHECK(RPixelAddress(1000, -16, 5, 2, 0, 0) == 1000 + 4 * -16);

    RIdObj a = {0, 5}, b = {0, 9};
    RIdObj *l[4] = {&a, NULL, &b, NULL};
    CHECK(RFindById(l, 4, 9) == &b && RFindById(l, 4, 7) == NULL && RFindById(l, 4, 0) == NULL);
    CHECK(RFindSlotById(l, l + 4, 9) == &l[2] && RFindSlotById(l, l + 4, 3) == l + 4);

    int sel = -1;
    CHECK(RSelectIndex(&sel, 2, 3) == 0 && sel == 2 && RSelectIndex(&sel, 3, 3) == 1 &&
          RSelectIndex(&sel, -1, 3) == 1 && sel == 2);
    CHECK(RSpanLimit(10, 4, 20) == 6 && RSpanLimit(30, 4, 20) == 20 && RSpanLimit(4, 10, 20) == 20);
    CHECK(RSpanLimitScaled(10, 4, 20, 0x47b7) == 6 && RSpanLimitScaled(10, 4, 20, 1) == 18);
    RRect16 tab[2] = {{1, 2, 3, 4}, {5, 6, 7, 8}};
    CHECK(RRectFromTable(tab, 1, 1).right == 8 && RRectFromTable(tab, 2, 1).right == 0 &&
          RRectFromTable(tab, -1, 1).top == 0);
    CHECK(RArrowKey(1, '(', mv, NULL) == 1 && moved == 1 && RArrowKey(1, '&', mv, NULL) == 1 && moved == 0);
    CHECK(RArrowKey(0, '&', mv, NULL) == 0 && RArrowKey(1, 'x', mv, NULL) == 0);

    RRect16 r1 = {0, 0, 10, 10}, r2 = {20, 20, 30, 30}, r3 = {40, 40, 50, 50}, r4 = {60, 60, 70, 70};
    RHitGroup g = {{&r1, NULL, NULL, NULL}, {NULL, &r2, NULL, NULL, NULL}, &r3, NULL};
    int16_t p1[2] = {5, 5}, p2[2] = {25, 25}, p3[2] = {45, 45}, p4[2] = {65, 65};
    CHECK(RHitGroupTest(&g, p1) == 1 && RHitGroupTest(&g, p2) == 1 && RHitGroupTest(&g, p3) == 1 &&
          RHitGroupTest(&g, p4) == 0);
    g.extra2 = &r4;
    CHECK(RHitGroupTest(&g, p4) == 1);

    int16_t st = 0;
    CHECK(RMsgFlipTool(&st, 0x573) == 1 && st == 0 && RMsgFlipTool(&st, 0x574) == 1 && st == 0x574 &&
          RMsgFlipTool(&st, 1) == 0);
    st = 0;
    CHECK(RMsgStoreTool(&st, 0x6a7) == 1 && st == 0x6a7 && RMsgStoreTool(&st, 0x575) == 0 &&
          RMsgStoreTool(&st, 0x572) == 0);
    CHECK(RMsgStoreTool2(&st, 0x641) == 1 && st == 0x641 && RMsgStoreTool2(&st, 0x642) == 0 &&
          RMsgStoreTool2(&st, 0x573) == 1);
    int16_t tool = 0, fl[4] = {0, 0, 0, 0};
    CHECK(RMsgFlags(&tool, fl, 0x587) == 0 && fl[0] == 1 && RMsgFlags(&tool, fl, 0x588) == 0 && fl[1] == 1);
    CHECK(RMsgFlags(&tool, fl, 0x589) == 0 && fl[2] == 1 && RMsgFlags(&tool, fl, 0x5b6) == 0 && fl[3] == 1 &&
          RMsgFlags(&tool, fl, 0x587) == 0 && fl[0] == 0);
    CHECK(RMsgFlags(&tool, fl, 0x574) == 1 && tool == 0x574 && RMsgFlags(&tool, fl, 0x573) == 1 &&
          RMsgFlags(&tool, fl, 0x5b7) == 0);
    printf("rleaf4 ok\n");
    return 0;
}
