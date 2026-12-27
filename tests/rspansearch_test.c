#include <stdio.h>
#include <stdlib.h>
#include "../src/Engine/RSpanSearch.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL %s:%d\n", __FILE__, __LINE__);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    RSpan r0[] = {{0, 5, 0}, {10, 20, 1}, {30, 40, 0}};
    RSpan r1[] = {{12, 14, 0}, {15, 50, 0}, {18, 19, 0}};
    RSpanRow rows[] = {{r0, 3}, {r1, 3}};
    int32_t rg[2] = {13, 16};
    int idx = -9;
    unsigned row = 99;
    CHECK(RSpanSearch(rows, 2, rg, 0, -1, &idx, &row, 0) == 1);
    CHECK(row == 1 && idx == 0); /* smallest start among overlaps */
    CHECK(RSpanSearch(rows, 2, rg, 1, 1, &idx, &row, 1) == 1);
    CHECK(row == 0 && idx == 1); /* only {10,20} overlaps */
    CHECK(RSpanSearch(rows, 2, rg, 1, -1, &idx, &row, 0) == 0 && row == 2);
    CHECK(RSpanSearch(rows, 2, rg, 0, 1, &idx, &row, 0) == 0);
    CHECK(RSpanSearch(rows, 2, rg, 0, 0, &idx, &row, 0) == 0);
    int32_t none[2] = {100, 200};
    CHECK(RSpanSearch(rows, 2, none, 0, -1, &idx, &row, 0) == 0);
    {
        RSpan q[] = {{0, 4, 0}, {6, 9, 0x100}, {12, 15, 0x100}, {20, 30, 1}, {40, 50, 1}};
        RSpanRow qr[] = {{q, 5}};
        int oi = -1, orow = -1;
        /* ref = span 3 {20,30}; self = span 3: before it with flag byte 1 */
        CHECK(RSpanNeighbour(qr, 3, 0, 3, 0, &oi, &orow, 2) == 0);
        /* ref = {10,13}: overlaps {12,15} (flag set), which ends before self {20,30} */
        RSpan ref[] = {{10, 13, 0}};
        RSpanRow rr[] = {{q, 5}, {ref, 1}};
        CHECK(RSpanNeighbour(rr, 3, 0, 0, 1, &oi, &orow, 2) == 1 && oi == 2 && orow == 0);
        /* mode -2: after self {0,4}, flag 0 set, overlapping {45,60} */
        RSpan ref2[] = {{45, 60, 0}};
        RSpanRow r2[] = {{q, 5}, {ref2, 1}};
        CHECK(RSpanNeighbour(r2, 0, 0, 0, 1, &oi, &orow, -2) == 1 && oi == 3 + 1 && orow == 0);
        CHECK(RSpanNeighbour(r2, 0, 0, 0, 1, &oi, &orow, 3) == 0);
    }
    printf("rspansearch ok\n");
    return 0;
}
