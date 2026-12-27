#include "RLeaf40.h"
#include <string.h>

static uint32_t w32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static int16_t g16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void s32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}

int RVectorReserveDestroy(RVecD *v, size_t n, size_t stride, size_t max,
                          uint8_t *(*relocate)(RVecD *, size_t, uint8_t *, uint8_t *), void (*destroy)(uint8_t *),
                          void (*release)(uint8_t *))
{
    if (n > max) return -1;
    if ((size_t)(v->cap - v->begin) / stride < n) {
        uint8_t *ob = v->begin, *oe = v->end;
        uint8_t *nb = relocate(v, n, ob, oe);
        for (uint8_t *p = ob; p != oe; p += stride)
            destroy(p);
        if (ob != NULL) release(ob);
        v->begin = nb;
        v->end = nb + ((size_t)(oe - ob) & ~(size_t)3);
        v->cap = nb + n * stride;
    }
    return 0;
}

void RSetStringBuf(RStrBuf *b, const char *s, void (*release)(char *), char *(*alloc)(size_t))
{
    size_t len = strlen(s);
    if (b->cap < len) {
        release(b->data);
        b->cap = len + 1;
        b->data = alloc(len + 1);
    }
    strcpy(b->data, s);
}

RTreeBox *RTreeAssign(RTreeBox *d, const RTreeBox *s, void (*clear)(RTreeBox *),
                      RTNode *(*copyTree)(RTreeBox *, RTNode *, void *))
{
    if (d != s) {
        clear(d);
        if (s->root != NULL) {
            d->root = copyTree(d, s->root, d->header);
            RTNode *n = d->root;
            while (n->left != NULL)
                n = n->left;
            d->leftmost = n;
            n = d->root;
            while (n->right != NULL)
                n = n->right;
            d->rightmost = n;
            d->count = s->count;
        }
    }
    return d;
}

void RNotifyThenStore(uint8_t *o, size_t storeOff, uint32_t v, void (*notify)(uint32_t, uint32_t))
{
    if (g16(o, 0x38) != 0 && w32(o, 0x34) != 0) notify(w32(o, 0x34), v);
    s32(o, (int)storeOff, v);
}

void *RCreateWithField(uint32_t p1, uint32_t p2, void *(*alloc)(size_t), void (*ctor)(void *, uint32_t),
                       uint32_t vtableWord)
{
    if (p1 == 0) return NULL;
    uint8_t *o = alloc(100);
    ctor(o, p2);
    s32(o, 0, vtableWord);
    s32(o, 0x60, p1);
    return o;
}

void RCopyVectorInit(RVecD *dst, const RVecD *src, size_t stride, void (*init)(RVecD *, size_t, const RVecD *),
                     uint8_t *(*copy)(const uint8_t *, const uint8_t *, uint8_t *))
{
    init(dst, (size_t)(src->end - src->begin) / stride, src);
    dst->end = copy(src->begin, src->end, dst->begin);
}

void RResizeBlock8(uint8_t *o, void **block, uint32_t n, void *(*realloc_)(void *, size_t))
{
    n &= 0xfffffff8u;
    if (n != w32(o, 0x1c)) {
        s32(o, 0x1c, n);
        *block = realloc_(*block, (size_t)n << 2);
    }
}

void RCacheByKeyWord(uint32_t **slot, const uint32_t *key, uint32_t aux, uint32_t *(*make)(const uint32_t *, uint32_t))
{
    if (key == NULL)
        *slot = NULL;
    else if (*slot == NULL || **slot != key[1])
        *slot = make(key, aux);
}

uint32_t RGlobalWordOrZero(const uint8_t *g, size_t off)
{
    return g != NULL ? w32(g, (int)off) : 0;
}

void RSplitShortsCall(const uint8_t *o, uint32_t p, void (*call)(uint32_t, int, int), void (*tail)(void))
{
    call(w32(o, 0x18), (int16_t)p, (int16_t)(p >> 16));
    tail();
}

void RTwoWordsOf(const uint8_t *b, void (*call)(uint32_t, uint32_t))
{
    call(w32(b, 0x3a), w32(b, 0x3e));
}

void RIfWord30(const uint8_t *o, void (*flush)(uint32_t))
{
    if (w32(o, 0x30) != 0) flush(w32(o, 0x30));
}
