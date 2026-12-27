#include "RLeaf5.h"
#include <stdlib.h>
#include <string.h>

void RScanFill(uint32_t *cells, uint16_t w, uint16_t h, int16_t x, int16_t y, uint32_t target, uint32_t fill)
{
    if (fill == target || x < 0 || x >= w || y < 0 || y >= h) return;
    uint32_t *row = cells + (size_t)y * w;
    if (row[x] != target) return;
    row[x] = fill;
    int right = w;
    for (int i = x + 1; i < w; i++) {
        right = i;
        if (row[i] != target) break;
        row[i] = fill;
        right = w;
    }
    int left = x;
    while (left != 0) {
        if (row[left - 1] != target) break;
        row[left - 1] = fill;
        left--;
    }
    if (y + 1 < h)
        for (int i = left; i < right; i++)
            RScanFill(cells, w, h, (int16_t)i, (int16_t)(y + 1), target, fill);
    if (y != 0)
        for (int i = left; i < right; i++)
            RScanFill(cells, w, h, (int16_t)i, (int16_t)(y - 1), target, fill);
}

int RMenuSelect(int *sel, int16_t i, size_t count, void (*check)(void *, int, int), void *ctx)
{
    if (i < -1 || (int16_t)count <= i) return 1;
    check(ctx, (int16_t)(*sel + 1), 0);
    *sel = i;
    check(ctx, (uint16_t)(i + 1), 1);
    return 0;
}

int RPickInArea(const RRect16 *area, const int16_t pt[2], int16_t cur, int16_t (*pick)(void *, const int16_t[2]),
                int16_t (*keep)(void *, int16_t), void *ctx, int *out)
{
    *out = RPointInRect16(area, pt) ? pick(ctx, pt) : keep(ctx, cur);
    return 1;
}

void RClearShorts(int16_t *a, size_t n, int16_t *marker)
{
    for (size_t i = 0; i < n; i++)
        a[i] = 0;
    *marker = -1;
}

int RKeyOrEscape(char key, void (*post)(void *, uint32_t, int16_t), int16_t arg, void (*forward)(void *, char),
                 void *ctx)
{
    if (key == 0x1b)
        post(ctx, 0xd80, arg);
    else
        forward(ctx, key);
    return 1;
}

int RFirstNonZero(void *const *items, size_t n, int (*f)(void *, void *), void *ctx)
{
    for (size_t i = 0; i < n; i++) {
        int r = f(ctx, items[i]);
        if (r) return r;
    }
    return 0;
}

size_t RReleaseAll(RRefItem **items, size_t n, void (*destroy)(RRefItem *))
{
    for (size_t i = 0; i < n; i++)
        if (--items[i]->refs == 0) destroy(items[i]);
    return 0;
}

int RLessByKey(const int16_t *keyA, const int16_t *keyB)
{
    return keyA && keyB && *keyA < *keyB;
}

int RCaptureDefaults(int present, int32_t *a, int16_t *b)
{
    if (!present) return 0;
    if (a) *a = 10;
    if (b) *b = 1000;
    return 1;
}

int RIsActive(int16_t flag, const int16_t *inner)
{
    if (flag) return 1;
    return inner ? *inner != 0 : 0;
}

uint8_t RAllZeroOrSelected(const uint8_t *bytes, int count, uint16_t sel)
{
    uint8_t ok = 1;
    for (int i = 0; ok && i < count; i++)
        ok = bytes[i] == 0;
    if (!ok) ok = bytes[sel - 1];
    return ok;
}

void RStoreRanges(int32_t *a, int32_t *b, int32_t v)
{
    if ((uint32_t)(v - 1) < 3) *a = v;
    if ((uint32_t)(v - 4) < 4) *b = v;
}

int16_t RPenSize(int16_t v, int16_t def)
{
    return v == 0 || v > 0x7f ? def : v;
}

uint32_t RDListNthW1(const RDNode *head, int n)
{
    const RDNode *p = head->next;
    for (int i = 1; p != head; p = p->next, i++)
        if (i == n) return p->w1;
    return 0;
}

RDNode *RDListFindW1(RDNode *head, uint32_t key)
{
    for (RDNode *p = head->next; p != head; p = p->next)
        if (p->w1 == key) return p;
    return NULL;
}

RDNode *RDListNth(RDNode *head, int n)
{
    int i = 1;
    for (RDNode *p = head->next; p != head; p = p->next, i++)
        if (i == n) return p;
    return NULL;
}

void RDListCopyShorts(const RDNode *head, int16_t *out, int16_t max, int16_t *count, int useBias, const int16_t *bias)
{
    const RDNode *p = head->next;
    int i = 0;
    if (!out) {
        if (count) {
            int16_t n = 0;
            for (; p != head; p = p->next)
                n++;
            *count = n;
        }
        return;
    }
    for (; p != head && (int16_t)i < max; i++, p = p->next)
        out[i] = useBias && bias ? (int16_t)((int16_t)p->w0 + bias[1]) : (int16_t)p->w0;
    if (count) *count = (int16_t)i;
}

void RSlideRecCopy(RSlideRec *d, const RSlideRec *s, int full)
{
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
    d->e = s->e;
    d->f = s->f;
    d->g = s->g;
    d->h = s->h;
    d->e++;
    if (full) {
        d->j = s->j;
        d->i = s->i;
        d->k = s->k;
    }
}

void RFloatTupleSet(RFloatTuple *t, float a, float b, uint16_t n, float c)
{
    t->a = a;
    t->b = b;
    t->n = n;
    t->c = c;
}
void RFloatTupleCopy(RFloatTuple *dst, const RFloatTuple *src)
{
    *dst = *src;
}
void RFloatTupleDefault(RFloatTuple *t)
{
    t->a = 0;
    t->b = 1.0f;
    t->c = 1.0f;
    t->n = 1;
}

void RColorCopyMasked(uint8_t dst[4], const uint8_t src[4])
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    if (dst[3] != 0xff) dst[3] &= 0x7f;
}

void RShortQuadSet(RShortQuad *q, int16_t a, int16_t b, int16_t c, uint32_t tag)
{
    q->tag = tag;
    q->a = a;
    q->b = b;
    q->c = c;
    q->d = 0;
}

void RPrioInsert(RPrioNode **head, RPrioNode *node, void *value, int priority)
{
    node->value = value;
    node->priority = priority;
    RPrioNode **link = head;
    RPrioNode *cur = *link;
    while (cur && cur->priority < priority) {
        link = &cur->next;
        cur = *link;
    }
    node->next = cur;
    *link = node;
}

void RVec4Push(RVec4 *v, const uint32_t *value, void (*grow)(RVec4 *, const uint32_t *))
{
    if (v->end == v->cap) {
        grow(v, value);
        return;
    }
    if (v->end) *v->end = *value;
    v->end++;
}

const char *RStringOrEmpty(const char *s)
{
    return s ? s : "";
}

int16_t RExchangeShort(int16_t *slot, int16_t v)
{
    int16_t old = *slot;
    *slot = v;
    return old;
}

void *RLazyZeroed(void **slot, size_t size)
{
    if (!*slot) *slot = calloc(1, size);
    return *slot;
}

void RInitSettingsRecord(uint8_t *rec, const char *name)
{
    int16_t s[8] = {1, 0, 1, 1, 1, 1, 0, 0};
    memcpy(rec, s, sizeof s);
    memset(rec + 0x10, 0, 4);
    memset(rec + 0x416, 0, 2);
    strcpy((char *)rec + 0x14, name);
    memset(rec + 0x214, 0, 0x100);
    memset(rec + 0x314, 0, 0x100);
    memset(rec + 0x414, 0, 2);
}

void RInsetWindow(RRect16 *out, const RRect16 *screen, const RRect16 *win)
{
    int16_t dv = (int16_t)(win->top + 10 - win->bottom), dh = (int16_t)(win->left + 10 - win->right);
    *out = *screen;
    out->top += dv;
    out->bottom -= dv;
    out->left += dh;
    out->right -= dh;
}

void RInsetWindow10(RRect16 *out, const RRect16 *screen, const RRect16 *win)
{
    RInsetWindow(out, screen, win);
    out->top += 10;
    out->bottom -= 10;
    out->left += 10;
    out->right -= 10;
}

void RInsetWindowFlip(RRect16 *out, const RRect16 *screen, const RRect16 *win, int16_t flip)
{
    RInsetWindow(out, screen, win);
    if (flip == 0)
        out->left += 10;
    else
        out->left = (int16_t)((win->right + out->left - 10) - win->left);
    out->right -= 10;
}

int32_t RClampToolKind(int32_t kind)
{
    return (uint32_t)(kind - 3) < 4 ? kind : 7;
}

void RSetFlagAt(int16_t *flags, size_t n, int16_t i)
{
    if (i >= 0 && (size_t)i < n) flags[i] = 1;
}

int16_t RCountNonZero(const int16_t *flags, int16_t n)
{
    int16_t c = 0;
    for (int16_t i = 0; i < n; i++)
        c += flags[i] != 0;
    return c;
}

const char *RSkipStrings(const char *p, int16_t count)
{
    for (; count != 0; count--)
        p = (const char *)memchr(p, 0, 0xffff) + 1;
    return p;
}

uint8_t RColorByte(const uint8_t *color, int index)
{
    return color ? color[index] : 0;
}

int RSpanLimitSigned(int16_t a, int16_t b, int16_t max)
{
    unsigned span = (unsigned)((int)a - (int)b);
    return (unsigned)(int)max < span ? (int)max : (int)span;
}
