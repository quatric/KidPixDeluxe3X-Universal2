#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RToolMove.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static RToolMove make(int wrap)
{
    RToolMove t;
    memset(&t, 0, sizeof t);
    t.enabled = 1;
    t.wrap = wrap;
    t.boundsLeft = 0;
    t.boundsTop = 0;
    t.boundsRight = 100;
    t.boundsBottom = 80;
    t.left = 40;
    t.top = 30;
    t.right = 50;
    t.bottom = 40;
    t.posX = 45;
    t.posY = 35;
    t.width = 10;
    return t;
}
int main(void)
{
    RToolMove t = make(0);
    RToolMoveBy(&t, 5, 5);
    CHECK(t.left == 45 && t.top == 35 && t.posX == 50 && t.posY == 40 && t.fx == 50.0f && t.moves == 1);
    t = make(0);
    RToolMoveBy(&t, -60, 0); /* pushed past the left edge: pinned to 0 */
    CHECK(t.left == 0 && t.right == 10);
    t = make(0);
    RToolMoveBy(&t, 70, 0); /* right edge pins at boundsRight-1 */
    CHECK(t.right == 99 && t.left == 89);
    t = make(0);
    RToolMoveBy(&t, 0, -50);
    CHECK(t.top == 0 && t.bottom == 10);
    t = make(0);
    RToolMoveBy(&t, 0, 60); /* bottom pins at boundsBottom-1 */
    CHECK(t.bottom == 79 && t.top == 69);
    t = make(0);
    t.enabled = 0;
    RToolMoveBy(&t, 5, 5);
    CHECK(t.left == 40 && t.moves == 0);
    t = make(1);
    RToolMoveBy(&t, 3, 4);
    CHECK(t.left == 43 && t.posX == 48 && t.posY == 39);
    t = make(1);
    RToolMoveBy(&t, -45, 0); /* wraps: moved by (right - left bound) - width */
    CHECK(t.left == -5 + 90);
    printf("rtoolmove ok\n");
    return 0;
}
