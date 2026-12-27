#include "RLeaf7.h"

void RForEachPtr(void *const *begin, void *const *end, void (*fn)(void *))
{
    for (; begin != end; begin++)
        fn(*begin);
}

int16_t RSubShort7c(const int16_t *p)
{
    return p ? p[0x7c / 2] : 0;
}

void RZero4(uint32_t w[4])
{
    w[0] = w[1] = w[2] = w[3] = 0;
}

void RInitCounter9(uint32_t w[9])
{
    for (int i = 0; i < 7; i++)
        w[i] = 0;
    w[7] = 1;
    w[8] = 4;
}

void RSetDirection(RDirRec *r, int16_t dir, uint32_t first, uint32_t last)
{
    if (dir == 1) {
        r->b = last;
        r->a = first;
        r->flag = 0;
    } else if (dir == -1) {
        r->b = first;
        r->a = last;
        r->flag = 0x10;
    }
    r->dir = dir;
}

int RPenFromSetting(int16_t setting, int16_t *penSize)
{
    *penSize = (setting == 0 || setting > 0x7f) ? 3 : setting;
    return 1;
}

RIdNode *RFindIdInChain(RIdNode *head, int16_t id)
{
    for (; head && head->id != id; head = head->next) {
    }
    return head;
}

int RGridRowFor(int16_t x, int16_t y, const int16_t bounds[4], const int16_t *rowHeights, const int16_t *rowIds,
                int16_t extra)
{
    if (x < bounds[0] || x >= bounds[2] || y < bounds[1] || y >= bounds[3]) return -1;
    int n = 0;
    while (n != 0x80 && rowIds[n] != -1)
        n++;
    int16_t acc = rowHeights[0];
    uint16_t i = 0;
    while (acc < (int16_t)((y - bounds[1]) - extra)) {
        if (n <= i) break;
        acc = (int16_t)(acc + rowHeights[(uint16_t)(i + 1)]);
        i++;
    }
    int r = (uint16_t)(i - (i == n));
    return rowIds[r] != -1 ? r : -1;
}
