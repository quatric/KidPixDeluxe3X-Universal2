#include "RLeaf36.h"
#include <string.h>

float RFloatViaPair(void *obj, int k1, int k2, void (*init)(float *, int, int, int, int), void (*conv)(void *, float *))
{
    float local[4] = {0, 0, 0, 0};
    init(local, 0, k1, k2, 0);
    conv(obj, local);
    return local[0];
}

uint32_t RForwardWide(uint32_t a, uint32_t b, uint32_t (*f)(uint32_t, uint32_t))
{
    return f(a, b);
}

uint32_t *RMergeWords(const uint32_t *a, const uint32_t *aEnd, const uint32_t *b, const uint32_t *bEnd, uint32_t *out,
                      char (*less)(uint32_t, uint32_t))
{
    while (a != aEnd && b != bEnd) {
        if (less(*b, *a) == 0)
            *out++ = *a++;
        else
            *out++ = *b++;
    }
    memmove(out, a, (size_t)(aEnd - a) * 4);
    out += aEnd - a;
    memmove(out, b, (size_t)(bEnd - b) * 4);
    out += bEnd - b;
    return out;
}

void RTreeEraseRange(void *tree, RTreeNode *first, RTreeNode *last, RTreeNode *leftmost, RTreeNode *header,
                     RTreeNode *(*next)(RTreeNode *), void (*erase)(void *, RTreeNode *), void (*clear)(void *))
{
    if (first == leftmost && last == header) {
        clear(tree);
        return;
    }
    while (last != first) {
        RTreeNode *n = next(first);
        erase(tree, first);
        first = n;
    }
}

void RTreeFreeNodes(RTreeNode *n, void (*freeNode)(RTreeNode *))
{
    while (n != NULL) {
        RTreeFreeNodes(n->right, freeNode);
        RTreeNode *l = n->left;
        freeNode(n);
        n = l;
    }
}

uint32_t ROpenComponent(const uint8_t *params, size_t size, void *(*alloc)(size_t), void (*init)(void *, uint32_t),
                        void (*vcall)(void *), void (*store)(uint32_t, void *), uint32_t (*fallback)(void))
{
    int16_t s;
    memcpy(&s, params + 2, 2);
    if (s == -1) {
        uint32_t inst;
        memcpy(&inst, params + 4, 4);
        void *obj = alloc(size);
        init(obj, inst);
        vcall(obj);
        store(inst, obj);
        return 0;
    }
    return fallback();
}

uint8_t *RTreeInsertNode(uint8_t *tree, int hint, int parentIsHeader, uint32_t parentKey, uint32_t key,
                         uint8_t *(*make)(uint8_t *, uint32_t), void (*rebalance)(int, uint8_t *))
{
    int left = 1;
    if (hint == 0 && !parentIsHeader) left = key < parentKey;
    uint8_t *node = make(tree, key);
    rebalance(left, node);
    uint32_t cnt;
    memcpy(&cnt, tree + 0x14, 4);
    cnt++;
    memcpy(tree + 0x14, &cnt, 4);
    return node;
}

int RRangeCheck(const uint8_t *begin, const uint8_t *end, size_t idx, unsigned shift)
{
    return (size_t)(end - begin) >> shift <= idx ? -1 : 0;
}

void RLockedCall(void *ctxAt, uint32_t owner, uint32_t arg, void (*lock)(void *, int, int, int, char *),
                 void (*doIt)(uint32_t, uint32_t), void (*release)(void *))
{
    char flag = 0;
    lock(ctxAt, 0, 50000000, 0, &flag);
    doIt(owner, arg);
    if (flag != 0) release(ctxAt);
}
