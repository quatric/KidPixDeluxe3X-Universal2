#include "RLeaf11.h"
#include <string.h>

static uint32_t sw32(uint32_t v)
{
    return v >> 24 | (v & 0xff0000) >> 8 | (v & 0xff00) << 8 | v << 24;
}

int RBelowLimit(uint16_t cur, int16_t s20, int16_t s22, int extra, int16_t s3c)
{
    return (int)cur < (s20 - s22) + extra + s3c;
}

int RClearTen(uint8_t *owner, uint32_t w[10])
{
    for (int i = 0; i < 10; i++)
        w[i] = 0;
    memset(owner + 0x54, 0, 2);
    return 0;
}

void RCopy4Via(const uint32_t *s, uint32_t *d)
{
    for (int i = 0; i < 4; i++)
        d[i] = s[i];
}

uint8_t *RCopyBackward8(const uint8_t *first, const uint8_t *last, uint8_t *d)
{
    for (long n = (last - first) >> 3; n > 0; n--) {
        last -= 8;
        d -= 8;
        memcpy(d, last, 4);
        memcpy(d + 4, last + 4, 2);
    }
    return d;
}

uint8_t *RCopyBackward52(const uint8_t *first, const uint8_t *last, uint8_t *d)
{
    for (long n = (last - first) / 52; n > 0; n--) {
        last -= 52;
        d -= 52;
        memcpy(d, last, 52);
    }
    return d;
}

void RInitBlockA(uint32_t w[16], uint32_t v)
{
    memset(w, 0, 64);
    w[7] = 1;
    w[0] = v;
}
void RInitBlockB(uint32_t w[16], uint32_t a, uint32_t b)
{
    memset(w, 0, 64);
    w[0xe] = 2;
    w[2] = a;
    w[3] = b;
}

void RCopyWordsIfDst(uint32_t *d, const uint32_t *s, int n)
{
    if (d)
        for (int i = 0; i < n; i++)
            d[i] = s[i];
}
void RCopy16(uint32_t *d, const uint32_t *s)
{
    for (int i = 0; i < 16; i++)
        d[i] = s[i];
}

void RSwap4Shorts(uint16_t *p)
{
    for (int i = 0; i < 4; i++)
        p[i] = (uint16_t)(p[i] << 8 | p[i] >> 8);
}

void RSetThreeIfNonZero(uint8_t *o, uint32_t a, uint32_t b, uint32_t c)
{
    if (a) memcpy(o + 0x18, &a, 4);
    if (b) memcpy(o + 0x1c, &b, 4);
    if (c) memcpy(o + 0x28, &c, 4);
}

void RClearThreeIfFlag(uint8_t *o, int a, int b, int c)
{
    uint32_t z = 0;
    if (a) memcpy(o + 0x18, &z, 4);
    if (b) memcpy(o + 0x1c, &z, 4);
    if (c) memcpy(o + 0x28, &z, 4);
}

void RAttachObject(void **ownerSlot, uint8_t *obj, int mode)
{
    if (!obj) return;
    int16_t f = mode == 1;
    memcpy(obj + 0x148, &f, 2);
    *ownerSlot = mode == 1 ? obj : NULL;
}

int RAddToBEWords(const uint32_t *delta, uint8_t *t)
{
    uint32_t n;
    memcpy(&n, t + 0xc, 4);
    n = sw32(n);
    for (int i = 0; i < (int)n; i++) {
        uint32_t v;
        memcpy(&v, t + 0x10 + i * 4, 4);
        v = sw32(sw32(v) + *delta);
        memcpy(t + 0x10 + i * 4, &v, 4);
    }
    return 0;
}

void RInitListHeader(RListHeader *h)
{
    h->f0 = h->f1 = h->f7 = h->f3 = h->f4 = 0;
    h->end1 = &h->f3;
    h->end2 = &h->f3;
    h->b8 = 0;
    h->f9 = h->f10 = 0;
}

void RClearRecord1dbe5a(uint32_t w[10])
{
    w[0] &= 0xfffffff0u;
    w[1] = 0;
    w[2] = 0;
    uint8_t *b = (uint8_t *)w;
    memset(b + 0xc, 0, 2);
    memset(b + 0xe, 0, 2);
    memset(b + 0x10, 0, 2);
    w[5] = 0;
    memset(b + 0x18, 0, 2);
    w[7] = 0;
    memset(b + 0x20, 0, 2);
    w[9] = 0;
}

void RClearRecord2543c0(uint32_t w[13])
{
    w[0] = 0;
    memset((uint8_t *)w + 0xc, 0, 2);
    for (int i = 4; i <= 0xc; i++)
        w[i] = 0;
}

RLNode *RListNth(RLNode *head, uint32_t n)
{
    uint32_t count = 0;
    RLNode *first = head->next;
    for (RLNode *p = first; p != head; p = p->next)
        count++;
    RLNode *r = head;
    if (n < count) {
        r = first;
        while (n--)
            r = r->next;
    }
    return r;
}

int RSwapCopy2(const uint32_t *s, uint32_t *d, uint32_t avail)
{
    if (!s || !d || avail < 8) return 0;
    d[0] = sw32(s[0]);
    d[1] = sw32(s[1]);
    return 8;
}

int RSwapCopy2b(const uint32_t *s, uint32_t avail, uint32_t *d)
{
    if (!s || avail < 8 || !d) return 0;
    d[0] = sw32(s[0]);
    d[1] = sw32(s[1]);
    return 1;
}

int RStreamSeek(RByteStream *s, uint32_t n)
{
    int e = (int)s->error;
    if (e == 0) {
        if (s->size < n) {
            e = 2;
            s->error = 2;
        } else {
            s->cursor = n + s->base;
            s->extra = 0;
        }
    }
    return e;
}

int RStreamTell(RByteStream *s, int32_t *out)
{
    int e = (int)s->error;
    if (e == 0) {
        *out = (int32_t)((s->extra ? s->cursor + 1 : s->cursor) - s->base);
        e = (int)s->error;
    }
    return e;
}

int RBoolToOut(int v, int *out)
{
    if (!out) return -1;
    if (v == 0)
        *out = 0;
    else if (v == 1)
        *out = 1;
    else
        return -1;
    return 0;
}

RRangeNode *RRangeNodeAt(RRangeNode *head, uint32_t pos)
{
    RRangeNode *end = (RRangeNode *)head;
    for (RRangeNode *p = head->next; p != end; p = p->next)
        if (p->start <= pos && (pos <= p->start + p->length || (p->start == pos && p->length == 0)))
            return (RRangeNode *)((uint8_t *)p + 8);
    return NULL;
}

void RBuildParts(uint32_t w[13], uint32_t a, uint16_t b, const uint32_t *p1, const uint32_t *p2)
{
    w[0] = a;
    memcpy((uint8_t *)w + 4, &b, 2);
    uint32_t f = w[12] & 0xfffffffcu;
    w[12] = f;
    if (p1) {
        for (int i = 0; i < 6; i++)
            w[2 + i] = p1[i];
        w[12] = f | 1;
    }
    if (p2) {
        w[8] = p2[0];
        w[9] = p2[1];
        w[10] = p2[2];
        w[11] = p2[3];
        w[12] |= 2;
    }
}

void RSkipToEndMarker(const uint8_t *d, uint32_t *cur)
{
    uint32_t start = *cur, i = start;
    char c;
    do {
        do {
            c = (char)d[i];
            i++;
        } while (c == -1);
        while (c == 0) {
            uint32_t j;
            do {
                j = i;
                c = (char)d[j];
                i = j + 1;
            } while (c != -1);
            c = (char)d[i];
            i = j + 2;
        }
    } while (c != -0x27);
    *cur = start;
}

int RIsDelimiter(int c)
{
    switch (c) {
    case 9:
    case 0x20:
    case 0x22:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x3a:
    case 0x3b:
    case 0x3d:
    case 0x3f:
    case 0x5b:
    case 0x5d:
    case 0x7b:
    case 0x7d:
        return 1;
    default:
        return 0;
    }
}

int RRecVecAppend(RRecVec *v, const uint32_t rec[5])
{
    if (v->capacity == v->count) return 2;
    memcpy(v->data + (size_t)v->count * 0x14, rec, 0x14);
    v->count++;
    return 0;
}

void RMediaExtent(const uint8_t *o, const uint8_t *mov, const uint8_t *a3d, const uint8_t *txt, uint32_t out[2])
{
    uint32_t kind;
    memcpy(&kind, o + 8, 4);
    const uint8_t *p = NULL;
    int off1 = 0, off2 = 0;
    if (kind == 0x744d4f56u) {
        p = mov;
        off1 = 0xc;
        off2 = 0x10;
    } else if (kind == 0x74334441u || kind == 0x74535746u) {
        p = a3d;
        off1 = 0x3e;
        off2 = 0x42;
    } else if (kind == 0x74545854u) {
        p = txt;
        off1 = 0xfa68;
        off2 = 0xfa6c;
    }
    out[0] = out[1] = 0;
    if (!p) return;
    memcpy(&out[0], p + off1, 4);
    memcpy(&out[1], p + off2, 4);
}
