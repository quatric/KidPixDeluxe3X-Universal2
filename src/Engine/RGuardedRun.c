#include "RGuarded.h"

const RGuarded *RGuardedFind(uint32_t addr)
{
    unsigned lo = 0, hi = kRGuardedCount;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (kRGuarded[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < kRGuardedCount && kRGuarded[lo].addr == addr ? &kRGuarded[lo] : 0;
}

intptr_t RGuardedRun(const RGuarded *g, const intptr_t *params,
                     intptr_t (*do_call)(uint32_t, const intptr_t *, int, void *), void *ctx)
{
    int same = (int32_t)params[g->param] == g->value;
    int pass = g->notEqual ? !same : same;
    if (!pass) return g->elseValue;
    intptr_t last = 0;
    for (int i = 0; i < g->count; i++) {
        const RGuardedOp *op = &kRGuardedOps[g->first + i];
        intptr_t args[4];
        for (int k = 0; k < op->nargs; k++) {
            const RGuardArg *a = &op->args[k];
            args[k] = a->kind == RG_AC ? a->value : params[a->index] + (a->kind == RG_APO ? a->value : 0);
        }
        last = do_call(op->target, args, op->nargs, ctx);
    }
    return g->kind == 1 ? last : 0;
}
