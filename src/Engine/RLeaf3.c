#include "RLeaf3.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

void RShortRefRelease(RShortRef **slot)
{
    RShortRef *r = *slot;
    if (r && --r->count == 0) {
        if (r->data) free(r->data);
        free(r);
        *slot = NULL;
    }
}

int RParseFloatTuple(RFloatTuple *out, const char *text)
{
    if (text) {
        float a = 0, b = 1, c = 1;
        unsigned n = 1;
        if (sscanf(text, "%f,%f,%u,%f,", &a, &b, &n, &c) == 4) {
            out->a = a;
            out->b = b;
            out->n = (uint16_t)n;
            out->c = c;
        }
    }
    return 0;
}

static int hasVelocity(const RVelocity *v)
{
    return v->vx != 0.0f || v->vx != v->vx || v->vy != 0.0f;
}

void RVelocityLimitSqrt(RVelocity *v)
{
    if (!hasVelocity(v)) return;
    float speed = sqrtf(v->vx * v->vx + v->vy * v->vy);
    v->angle = atan2f(v->vy, v->vx);
    speed = sqrtf(speed * v->max);
    v->speed = speed;
    if (speed < v->max) {
        v->vx = cosf(v->angle) * speed;
        v->vy = speed * sinf(v->angle);
    }
}

void RVelocityLimitSquare(RVelocity *v)
{
    if (!hasVelocity(v)) return;
    float speed = sqrtf(v->vx * v->vx + v->vy * v->vy);
    v->speed = speed;
    v->angle = atan2f(v->vy, v->vx);
    if (speed < v->max) {
        speed = speed * speed / v->max;
        v->speed = speed;
        v->vx = cosf(v->angle) * speed;
        v->vy = speed * sinf(v->angle);
    }
}

void RVelocityTurn(RVelocity *v, int16_t n, int16_t cw)
{
    if (!hasVelocity(v)) return;
    float speed = sqrtf(v->vx * v->vx + v->vy * v->vy);
    v->speed = speed;
    float angle = atan2f(v->vy, v->vx);
    float turn = ((sqrtf(speed * v->max) / speed) * 3.1415927f) / (6.0f / (float)n);
    v->angle = cw == 0 ? turn + angle : angle - turn;
    v->vx = cosf(v->angle) * v->speed;
    v->vy = v->speed * sinf(v->angle);
}

uint8_t RToggleFlag(uint8_t *flag, int16_t command, void (*changed)(void *ctx), void *ctx)
{
    uint8_t before = *flag;
    if (command == 0)
        *flag = 0;
    else if ((uint16_t)(command + 2) < 2)
        *flag = before == 0;
    else
        return *flag ? 0x81 : 0;
    if (*flag != before && changed) changed(ctx);
    return *flag ? 0x81 : 0;
}

uint32_t *RMedianOf3(uint32_t *a, uint32_t *b, uint32_t *c, RLessValue less)
{
    if (!less(*a, *b)) {
        if (less(*a, *c)) return a;
        return less(*b, *c) ? c : b;
    }
    if (less(*b, *c)) return b;
    return less(*a, *c) ? c : a;
}

void RSendCodeEvent(uint32_t code, void (*send)(void *ctx, const RCodeEvent *ev), void *ctx)
{
    RCodeEvent ev;
    memset(&ev, 0, sizeof ev);
    ev.minus1 = -1;
    ev.code = code;
    ev.codeEnd = code;
    send(ctx, &ev);
}

int RPointInRect16(const RRect16 *r, const int16_t pt[2])
{
    return r->top <= pt[0] && pt[0] < r->bottom && r->left <= pt[1] && pt[1] < r->right;
}

int16_t RTwoButtonsHit(const RTwoButtons *c, const int16_t pt[2], void (*select)(void *, int16_t, int16_t),
                       void (*refresh)(void *), void *ctx)
{
    if (!c->enabled) return 0;
    if (RPointInRect16(c->first, pt)) return 4;
    if (RPointInRect16(c->second, pt)) {
        select(ctx, 1, c->mode == 0 ? 3 : 2);
        refresh(ctx);
        return 5;
    }
    return 0;
}

uint16_t RBoxCtlHit(const RBoxCtl *c, const int16_t pt[2], uint16_t (*fallback)(void *, const int16_t[2]), void *ctx)
{
    if (c->idx == -1) return 0;
    int open = c->flagA == 0 || c->flagB != 0;
    if (open) {
        if (c->has && (c->ownerShow == 0 || !(open || c->ownerKind == 2))) return 0;
    } else {
        if (!c->has) return 0;
        if (c->ownerShow == 0 || c->ownerKind != 2) return 0;
    }
    if (c->box.top == 0 && c->box.bottom == 0 && c->box.left == 0 && c->box.right == 0) return fallback(ctx, pt);
    if (c->box.top <= pt[0] && pt[0] < c->box.bottom && c->box.left <= pt[1]) return pt[1] < c->box.right;
    return 0;
}

int RBroadcast(int mode, const RChildList *primary, const RChildList *alt, void (*visit)(void *, void *), void *ctx)
{
    const RChildList *l = mode == 0 ? primary : alt;
    if (l && l->items)
        for (int16_t i = 0; i < l->count; i++)
            if (l->items[i]) visit(ctx, l->items[i]);
    return 1;
}

int16_t RTrimSpaces(char *s)
{
    char *end = s;
    int16_t any = 0;
    for (; *end; end++)
        if (*end != ' ') any = 1;
    if (!any) return 0;
    char *start = s;
    while (*start == ' ')
        start++;
    char *last = end;
    while (*--last == ' ')
        ;
    size_t len = (size_t)(int16_t)(((int16_t)strlen(s) - (int16_t)(start - s)) - (int16_t)(end - (last + 1)));
    strncpy(s, start, len);
    s[len] = '\0';
    return 1;
}

int RCellIterNext(RCellIter *it, int cellsPerRow)
{
    if (!it->cur) {
        if (!it->first) return 0;
        it->cur = it->first;
        return 1;
    }
    if (--it->cellsLeft >= 0) {
        it->cur += 4;
        return 1;
    }
    if (--it->rowsLeft < 0) {
        it->first = NULL;
        it->cur = NULL;
        return 0;
    }
    it->cellsLeft = (int16_t)cellsPerRow - 1;
    it->first += it->rowBytes;
    it->cur = it->first;
    return 1;
}

int RColumnFromPoint(int16_t h, int16_t left, int16_t width, uint32_t count, void (*select)(void *, int), void *ctx)
{
    int16_t col = (int16_t)(((int)h - (int)left) / (int)width);
    if (col < 0 || count <= (uint16_t)col) return -1;
    select(ctx, col);
    return col;
}

void RRecenterColumn(RRect16 *obj, RRect16 *dst, const RRect16 *target, int16_t selfLeft, int16_t width, int16_t col)
{
    int16_t dx = selfLeft - obj->left;
    int16_t dy =
        (int16_t)(((int)target->top + (int)target->bottom) / 2) - (int16_t)(((int)obj->top + (int)obj->bottom) / 2);
    obj->top += dy;
    obj->bottom += dy;
    obj->left += dx;
    obj->right += dx;
    int16_t shift = (int16_t)(-width * col);
    obj->left += shift;
    obj->right += shift;
    *dst = *obj;
    dst->right = dst->left + width;
}

int RAudioFormatInfo(int32_t frames, uint16_t channels, uint32_t *rate, uint16_t *channelsOut)
{
    if (rate) *rate = frames ? (uint32_t)(0x3e80000LL / frames) : 0;
    if (channelsOut) *channelsOut = channels;
    return channels > 1;
}

RRect16 RRectOrZero(const RRect16 *r, int present)
{
    RRect16 zero = {0, 0, 0, 0};
    return present && r ? *r : zero;
}

int16_t RNextObjectId(const RObjList *l, uint32_t type)
{
    uint16_t best = 0;
    for (size_t i = 0; i < l->count; i++)
        if (l->items[i]->type == type && l->items[i]->id > best) best = l->items[i]->id;
    if (type == RTAG_MOV && l->primary && l->primary->id > best) best = l->primary->id;
    return (int16_t)(best + 1);
}

int RPlayIfMedia(RTypedObj *o, void (*play)(void *, RTypedObj *), void *ctx)
{
    switch (o->type) {
    case RTAG('t', 'M', 'O', 'V'):
    case RTAG('t', 'B', 'M', 'P'):
    case RTAG('t', 'M', 'B', 'M'):
    case RTAG('t', '3', 'D', 'A'):
    case RTAG('t', 'T', 'X', 'T'):
    case RTAG('t', 'W', 'A', 'V'):
    case RTAG('t', 'S', 'W', 'F'):
        play(ctx, o);
        return 1;
    }
    return 0;
}

int RNextObjectOfType(const RObjList *l, int16_t *pos, RTypedObj **out, uint32_t type)
{
    RTypedObj *o;
    do {
        if ((int)l->count <= *pos) {
            *out = NULL;
            return 0;
        }
        o = l->items[(*pos)++];
        *out = o;
    } while (type != RTAG_ANY && o && type != o->type);
    return 1;
}

char *RCToPascal(char *s)
{
    if (!s) return NULL;
    size_t n = strlen(s);
    if (n >= 0xfe) n = 0xfe;
    if (n) memmove(s + 1, s, n);
    *s = (char)n;
    return s;
}

int32_t RStripStep(int16_t base, int16_t pos)
{
    int16_t split = (int16_t)(base + 0x23);
    if (split < pos) {
        int16_t p = (int16_t)(pos - split);
        if (p < 0 || p > 0x23) return 0x10000;
        return p * 0x800 + 0x10000;
    }
    if (split <= pos) return 0x10000;
    int16_t p = (int16_t)(pos - base);
    if (p < 0 || p > 0x23) return 0x10000;
    return p * 0x500 + 0x5000;
}

int RStripKppSuffix(char *name)
{
    size_t n = strlen(name);
    if (n > 4 && strcasecmp(name + n - 4, ".kpp") == 0) {
        name[n - 4] = '\0';
        return 1;
    }
    return 0;
}

uint16_t RClampOrRandom30(uint16_t v, int (*rnd)(void))
{
    return v > 0x1e ? (uint16_t)(rnd() % 0x1e) : v;
}

void RSetChildShorts(RChildShorts *kids, int16_t count, int16_t value)
{
    for (int16_t i = 0; i < count; i++)
        *kids[i].a = *kids[i].b = value;
}

void RSwapOwned(void **slot, void *obj, void (*release)(void *))
{
    if (*slot != obj) {
        if (*slot) release(*slot);
        *slot = obj;
    }
}
