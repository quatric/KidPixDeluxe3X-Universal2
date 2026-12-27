#include "RToolMove.h"

/* FUN_0024289a: pins a point into [left, right-1] x [top, bottom-1]. */
static void pin(const RToolMove *t, int16_t *x, int16_t *y)
{
    if (*x < t->boundsLeft)
        *x = t->boundsLeft;
    else if (*x >= t->boundsRight)
        *x = (int16_t)(t->boundsRight - 1);
    if (*y < t->boundsTop)
        *y = t->boundsTop;
    else if (*y >= t->boundsBottom)
        *y = (int16_t)(t->boundsBottom - 1);
}

void RToolMoveBy(RToolMove *t, int16_t dx, int16_t dy)
{
    if (!t->enabled) return;
    t->moves++;
    t->left += dx;
    t->right += dx;
    t->top += dy;
    t->bottom += dy;
    if (!t->wrap) {
        t->posX += dx;
        t->posY += dy;
        int16_t px, py, d;
        if (t->left < t->boundsLeft) {
            px = t->left;
            py = t->top;
            pin(t, &px, &py);
            t->posX += px - t->left;
            d = px - t->left;
            t->left = px;
            t->right += d;
        } else if (t->boundsRight < t->right) {
            px = t->right;
            py = t->bottom;
            pin(t, &px, &py);
            t->posX += px - t->right;
            d = px - t->right;
            t->left += d;
            t->right += d;
        }
        py = t->top;
        if (py < t->boundsTop) {
            px = t->left;
            pin(t, &px, &py);
            t->posY += py - t->top;
            d = py - t->top;
            t->top += d;
            t->bottom += d;
        } else {
            py = t->bottom;
            if (py > t->boundsBottom) {
                px = t->right;
                pin(t, &px, &py);
                t->posY += py - t->bottom;
                d = py - t->bottom;
                t->top += d;
                t->bottom += d;
            }
        }
    } else {
        int16_t d;
        if (t->left < t->boundsLeft) {
            d = (int16_t)((t->boundsRight - t->boundsLeft) - t->width);
            t->left += d;
            t->right += d;
            t->posX += d;
        } else if (t->boundsRight < t->right) {
            int16_t w = (int16_t)(t->boundsRight - t->boundsLeft);
            d = (int16_t)((t->right - t->left) - w);
            t->left += d;
            t->right += d;
            t->posX -= (int16_t)((w - t->right) + t->left);
        } else {
            t->posX += dx;
        }
        if (t->top < t->boundsTop) {
            d = (int16_t)(t->boundsBottom - t->boundsTop);
            t->top += d;
            t->bottom += d;
            t->posY += d;
        } else if (t->boundsBottom < t->top) {
            d = (int16_t)(t->boundsTop - t->boundsBottom);
            t->top += d;
            t->bottom += d;
            t->posY -= (int16_t)(t->boundsBottom - t->boundsTop);
        } else {
            t->posY += dy;
        }
    }
    t->fx = (float)t->posX;
    t->fy = (float)t->posY;
}
