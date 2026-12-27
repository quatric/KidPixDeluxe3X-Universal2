#include "RExterns.h"

const RExternEntry *RExternFind(uint32_t addr)
{
    unsigned lo = 0, hi = kRExternCount;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (kRExterns[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < kRExternCount && kRExterns[lo].addr == addr ? &kRExterns[lo] : 0;
}

unsigned RExternCountOf(int klass)
{
    unsigned n = 0;
    for (unsigned i = 0; i < kRExternCount; i++)
        n += kRExterns[i].klass == klass;
    return n;
}
