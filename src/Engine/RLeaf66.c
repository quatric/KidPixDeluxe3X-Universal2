#include "RLeaf66.h"
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void wr32(uint8_t *o, size_t off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static int16_t rd16(const uint8_t *o, size_t off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void wr16(uint8_t *o, size_t off, int16_t v)
{
    memcpy(o + off, &v, 2);
}

int RSetIdChecked(uint8_t *obj, int16_t id, uint32_t item, int16_t (*test)(uint32_t, int16_t))
{
    int16_t r;
    if (item == 0 || rd16(obj, 0x5a) == id)
        r = 0;
    else {
        r = test(item, id);
        if (r != 0) id = 0;
        wr16(obj, 0x5a, id);
    }
    return r;
}

void RSwapOwner(uint8_t *obj, uint32_t owner, void (*detach)(uint32_t, uint8_t *),
                void (*attach)(uint32_t, uint8_t *, int))
{
    uint32_t old = rd32(obj, 0x1b0);
    if (old) detach(old, obj);
    if (owner) attach(owner, obj, 1);
    wr32(obj, 0x1b0, owner);
}

int RStripExtUnless(char *s, int (*test)(const char *))
{
    if (test(s) != 0) return 0;
    char *dot = strrchr(s, '.');
    if (dot) *dot = '\0';
    return 1;
}

int RAnyActive(const uint8_t *obj, int16_t (*probe)(const uint8_t *))
{
    if (probe(obj + 4) == 0 && probe(obj + 0xe4) == 0 && rd16(obj, 0x36) == 0 && rd16(obj, 0x4e) == 0 &&
        rd16(obj, 0x66) == 0)
        return rd16(obj, 0x7e) != 0;
    return 1;
}

void RCallIfFlagBit(const int16_t *kind, const uint8_t *item, void (*call)(void))
{
    if (item != NULL && *kind == 1 && (item[0xc0] & 1) != 0) call();
}

void RClearShortAndCall(uint8_t *obj, void (*call)(uint32_t, int, int, int))
{
    wr16(obj, 0x230, 0);
    call(rd32(obj, 500), rd16(obj, 0x554), 0, 3);
}

int RCallThreeWords(const uint8_t *obj, void (*call)(uint32_t, uint32_t, uint32_t))
{
    call(rd32(obj, 0x248), rd32(obj, 0x24c), rd32(obj, 0x564));
    return 1;
}

void RStoreShortResult(uint8_t *obj, uint32_t item, int16_t (*call)(uint32_t, uint8_t *))
{
    wr16(obj, 0x9ec, call(item, obj + 0x86c));
}

void RCallWithLocalCopy(const uint8_t *obj, const uint32_t *p, void (*call)(uint32_t, int, uint32_t *))
{
    uint32_t local = *p;
    call(rd32(obj, 0x8c), rd16(obj, 0x90), &local);
}

void RStoreCallResult(uint8_t *obj, uint32_t a, uint32_t b, uint32_t (*call)(uint32_t, uint32_t, int, int, int))
{
    wr32(obj, 0x1a0, call(a, b, 0x20, 0, 0));
}

void RCallWordZeros(const uint8_t *obj, void (*call)(uint32_t, int, int, int))
{
    call(rd32(obj, 100), 0, 0, 0);
}

void RRunThenCopyWord(uint8_t *obj, void (*base)(uint8_t *))
{
    base(obj);
    wr32(obj, 100, rd32(obj, 0x60));
}
