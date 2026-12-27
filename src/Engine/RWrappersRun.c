#include "RWrappers.h"

const RWrapper *RWrapperFind(uint32_t addr)
{
    unsigned lo = 0, hi = kRWrapperCount;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (kRWrappers[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < kRWrapperCount && kRWrappers[lo].addr == addr ? &kRWrappers[lo] : 0;
}

void RWrapperArgs(const RWrapper *w, const intptr_t *params, intptr_t *out)
{
    for (int i = 0; i < w->nargs; i++) {
        const RWrapArg *a = &w->args[i];
        switch (a->kind) {
        case RW_P:
            out[i] = params[a->index];
            break;
        case RW_PO:
            out[i] = params[a->index] + a->value;
            break;
        case RW_C:
            out[i] = a->value;
            break;
        default:
            out[i] = (intptr_t)a->text;
            break;
        }
    }
}

intptr_t RWrapperResult(const RWrapper *w, intptr_t r)
{
    switch (w->mode) {
    case 1:
    case 3:
        return r;
    case 2:
        return r == 0;
    default:
        return 0;
    }
}
