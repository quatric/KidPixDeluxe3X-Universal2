#include "RCtors.h"
#include <string.h>

const RCtor *RCtorFind(uint32_t addr)
{
    unsigned lo = 0, hi = kRCtorCount;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (kRCtors[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < kRCtorCount && kRCtors[lo].addr == addr ? &kRCtors[lo] : 0;
}

void RCtorRun(const RCtor *c, uint8_t *obj, const RCtorHooks *h)
{
    for (int i = 0; i < c->count; i++) {
        const RCtorOp *op = &kRCtorOps[c->first + i];
        switch (op->kind) {
        case RK_VT:
            if (h->vtable) h->vtable(obj, op->off, op->value, h->ctx);
            break;
        case RK_ST: {
            uint32_t v = op->value;
            memcpy(obj + op->off, &v, op->size);
            break;
        }
        case RK_CALL: {
            intptr_t args[4];
            for (int k = 0; k < op->nargs; k++) {
                const RCtorArg *a = &op->args[k];
                args[k] = a->kind == RK_AC ? a->value : (intptr_t)obj + (a->kind == RK_APO ? a->value : 0);
            }
            if (h->call) h->call(op->value, args, op->nargs, h->ctx);
            break;
        }
        default:
            if (h->release) h->release(obj, h->ctx);
            break;
        }
    }
}
