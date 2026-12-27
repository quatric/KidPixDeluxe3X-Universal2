#include "RLeaf4.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

int RFormatFloatTuple(const RFloatTuple *t, void *out, unsigned cap)
{
    char buf[41];
    if (out && cap) {
        memset(buf, 0, sizeof buf);
        int n = snprintf(buf, 0x1d, "%2.2f%c%2.2f%c%u%c%2.2f", (double)t->a, ',', (double)t->b, ',', (unsigned)t->n,
                         ',', (double)t->c);
        if (n > 0 && (unsigned)n <= cap) {
            memcpy(out, buf, (size_t)n);
            return n;
        }
    }
    return -1;
}

void RVelocityWobble(RVelocity *v, int16_t n, int16_t cw)
{
    float x = v->vx, y = v->vy, add;
    if (x == 0.0f && x == x && y == 0.0f) return;
    if (cw == 0) {
        float k = (8.0f / (float)n) * 3.1415927f;
        x = cosf(y / k) * 3.1415927f + x;
        v->vx = x;
        add = sinf(x / k) * 3.1415927f;
    } else {
        float k = (float)n * 5.0f, q = y / k;
        x = sinf(q) * k + cosf(q) * k + sinf(x / k) * k + cosf(x / k) * k + x;
        v->vx = x;
        float r = x / k;
        add = cosf(r) * k + sinf(q) * k + cosf(q) * k + sinf(r) * k;
    }
    v->vy = y + add;
}

intptr_t RPixelAddress(intptr_t base, int32_t stride, int16_t a, int16_t b, int16_t x, int16_t y)
{
    intptr_t p = base;
    if (stride < 0) p = base + (intptr_t)(((int)a - (int)b) + 1) * stride;
    return p + (intptr_t)y * stride + (intptr_t)x * 4;
}

RIdObj *RFindById(RIdObj *const *list, size_t count, uint32_t id)
{
    if (!id) return NULL;
    for (size_t i = 0; i < count; i++)
        if (list[i] && list[i]->id == id) return list[i];
    return NULL;
}

RIdObj *const *RFindSlotById(RIdObj *const *begin, RIdObj *const *end, uint32_t id)
{
    for (; begin != end; begin++)
        if (*begin && (*begin)->id == id) return begin;
    return end;
}

int RSelectIndex(int *sel, int16_t i, size_t count)
{
    if (i < 0 || count <= (size_t)(int)i) return 1;
    *sel = i;
    return 0;
}

int RSpanLimit(int16_t a, int16_t b, uint16_t max)
{
    unsigned span = (unsigned)((int)a - (int)b);
    if (max < span) return (int16_t)max;
    return (int)span;
}

int RSpanLimitScaled(int16_t a, int16_t b, uint16_t max, int16_t kind)
{
    return (int16_t)((kind != 0x47b7) * 2 + 1) * RSpanLimit(a, b, max);
}

RRect16 RRectFromTable(const RRect16 *table, int16_t i, int16_t max)
{
    RRect16 zero = {0, 0, 0, 0};
    if (i < 0 || max < i) return zero;
    return table[i];
}

int RArrowKey(int16_t enabled, char key, void (*move)(void *, int), void *ctx)
{
    if (!enabled || (key != '&' && key != '(')) return 0;
    move(ctx, key == '(');
    return 1;
}

static int inRect(const RRect16 *r, const int16_t pt[2])
{
    return r && RPointInRect16(r, pt);
}

int RHitGroupTest(const RHitGroup *g, const int16_t pt[2])
{
    for (int i = 0; i < 4; i++)
        if (inRect(g->fixed[i], pt)) return 1;
    int hit = 0;
    for (int i = 4; i >= 0; i--)
        if (inRect(g->slots[i], pt)) {
            hit = 1;
            break;
        }
    if (inRect(g->extra1, pt) || inRect(g->extra2, pt)) return 1;
    return hit;
}

int RMsgFlipTool(int16_t *state, int32_t msg)
{
    if (msg != 0x573) {
        if (msg != 0x574) return 0;
        *state = 0x574;
    }
    return 1;
}

int RMsgStoreTool(int16_t *state, int32_t msg)
{
    if (msg > 0x572 && (msg < 0x575 || (uint32_t)(msg - 0x6a6) < 2)) {
        *state = (int16_t)msg;
        return 1;
    }
    return 0;
}

int RMsgStoreTool2(int16_t *state, int32_t msg)
{
    if ((uint32_t)(msg - 0x640) < 2 || msg == 0x573) {
        *state = (int16_t)msg;
        return 1;
    }
    return 0;
}

int RMsgFlags(int16_t *tool, int16_t flags[4], int32_t msg)
{
    if (msg == 0x587) {
        flags[0] = flags[0] == 0;
        return 0;
    }
    if (msg < 0x588) {
        if (msg != 0x573) {
            if (msg != 0x574) return 0;
            *tool = 0x574;
        }
        return 1;
    }
    if (msg == 0x589) {
        flags[2] = flags[2] == 0;
        return 0;
    }
    if (msg < 0x589) {
        flags[1] = flags[1] == 0;
        return 0;
    }
    if (msg == 0x5b6) {
        flags[3] = flags[3] == 0;
        return 0;
    }
    return 0;
}
