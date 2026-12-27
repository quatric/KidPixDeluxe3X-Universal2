#include "RLeaf38.h"
#include <string.h>

void RCallIfSet(void (*cb)(void))
{
    if (cb != NULL) cb();
}

void RSpliceGuard(RSNode *p2, RSNode *p4, void (*transfer)(RSNode *, RSNode *))
{
    if (p4 != p2 && p4->next != p2) transfer(p2, p4);
}

void RUnregisterAll(uint32_t a, uint32_t b, uint32_t c, uint32_t (*findNext)(uint32_t, const uint32_t[5]),
                    void (*unregister_)(uint32_t))
{
    const uint32_t rec[5] = {a, b, c, 0, 0};
    uint32_t id = 0;
    while ((id = findNext(id, rec)) != 0)
        unregister_(id);
}

uint32_t RRegisterDefault(uint32_t a, uint32_t b, uint32_t c, void (*clear)(uint32_t, uint32_t, uint32_t),
                          uint32_t (*reg)(const uint32_t[5], int, int, int, int), void (*setDefault)(uint32_t, int))
{
    const uint32_t rec[5] = {a, b, c, 0, 0};
    clear(a, b, c);
    uint32_t id = reg(rec, 1, 0, 0, 0);
    if (id != 0) setDefault(id, 7);
    return id;
}

void RSwapRetained(uint8_t *o, const uint8_t *ownerBlock, size_t oldOff, size_t storedOff, void (*retain)(uint32_t),
                   void (*apply)(uint32_t, uint32_t), void (*release)(uint32_t))
{
    uint32_t owner, old, stored;
    memcpy(&owner, o + 0x14, 4);
    memcpy(&old, ownerBlock + oldOff, 4);
    memcpy(&stored, o + storedOff, 4);
    if (old != stored) {
        retain(old);
        apply(owner, stored);
        release(stored);
        memcpy(o + storedOff, &old, 4);
    }
}

uint8_t RGetByteAttr(uint32_t style, int tag, int (*get)(uint32_t, int, int, uint8_t *, uint32_t *))
{
    uint8_t buf[9] = {0};
    uint32_t len = 0;
    if (style != 0) get(style, tag, 1, buf, &len);
    return buf[0];
}

void RClearPairIf(uint8_t *o, size_t condOff, int16_t a, int16_t b, void (*call)(uint32_t))
{
    int16_t s38, sc;
    memcpy(&s38, o + 0x38, 2);
    memcpy(&sc, o + condOff, 2);
    if (s38 != 0 && sc != 0) {
        uint32_t h;
        memcpy(&h, o + 0x34, 4);
        call(h);
        memcpy(o + 0xc, &a, 2);
        memcpy(o + 0xe, &b, 2);
    }
}

void RChooseByShort(int16_t flag, void (*a)(void), void (*b)(void))
{
    if (flag != 0)
        a();
    else
        b();
}

void RTwoOutThenUse(uint32_t p, int16_t v, void (*ask)(uint32_t, int16_t *, int16_t *, int), void (*use)(uint32_t, int))
{
    int16_t first = 0, second = 0;
    ask(p, &second, &first, v);
    use(p, first);
}
