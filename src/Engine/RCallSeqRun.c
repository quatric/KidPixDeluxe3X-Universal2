#include "RCallSeq.h"

const RCallSeq *RCallSeqFind(uint32_t addr)
{
    unsigned lo = 0, hi = kRCallSeqCount;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (kRCallSeqs[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < kRCallSeqCount && kRCallSeqs[lo].addr == addr ? &kRCallSeqs[lo] : 0;
}

intptr_t RCallSeqRun(const RCallSeq *s, const intptr_t *params, intptr_t *locals,
                     intptr_t (*do_call)(uint32_t, const intptr_t *, int, void *), void *ctx)
{
    intptr_t result = 0;
    for (int i = 0; i < s->count; i++) {
        const RCallOp *op = &kRCallOps[s->first + i];
        intptr_t args[5];
        for (int k = 0; k < op->nargs; k++) {
            const RCallArg *a = &op->args[k];
            switch (a->kind) {
            case RC_P:
                args[k] = params[a->index];
                break;
            case RC_PO:
                args[k] = params[a->index] + a->value;
                break;
            case RC_C:
                args[k] = a->value;
                break;
            case RC_L:
                args[k] = locals[a->index];
                break;
            default:
                args[k] = (intptr_t)&locals[a->index];
                break;
            }
        }
        intptr_t r = do_call(op->target, args, op->nargs, ctx);
        if (i == s->returnOp) result = r;
    }
    return result;
}
