#include "RMicro.h"
#include <string.h>

static int64_t get(const RMicroRef *r, const intptr_t *args)
{
    switch (r->kind) {
    case RM_CONST:
        return r->value;
    case RM_PAR:
        return args[r->arg];
    case RM_MEM: {
        const uint8_t *p = (const uint8_t *)args[r->arg] + r->off;
        switch (r->size) {
        case 1:
            return r->sign ? (int64_t)(int8_t)*p : (int64_t)*p;
        case 2: {
            uint16_t v;
            memcpy(&v, p, 2);
            return r->sign ? (int64_t)(int16_t)v : (int64_t)v;
        }
        case 8: {
            int64_t v;
            memcpy(&v, p, 8);
            return v;
        }
        default: {
            uint32_t v;
            memcpy(&v, p, 4);
            return r->sign ? (int64_t)(int32_t)v : (int64_t)v;
        }
        }
    }
    default:
        return 0;
    }
}

static void put(const RMicroRef *r, const intptr_t *args, int64_t v)
{
    uint8_t *p = (uint8_t *)args[r->arg] + r->off;
    switch (r->size) {
    case 1:
        *p = (uint8_t)v;
        break;
    case 2: {
        uint16_t x = (uint16_t)v;
        memcpy(p, &x, 2);
        break;
    }
    case 8:
        memcpy(p, &v, 8);
        break;
    default: {
        uint32_t x = (uint32_t)v;
        memcpy(p, &x, 4);
        break;
    }
    }
}

const RMicroFn *RMicroFind(uint32_t addr)
{
    for (unsigned i = 0; i < kRMicroCount; i++)
        if (kRMicroFns[i].addr == addr) return &kRMicroFns[i];
    return 0;
}

int64_t RMicroRun(const RMicroFn *fn, const intptr_t *args)
{
    for (unsigned i = 0; i < fn->count; i++) {
        const RMicroOp *op = &kRMicroOps[fn->first + i];
        put(&op->dst, args, get(&op->src, args));
    }
    return fn->ret.kind == RM_NONE ? 0 : get(&fn->ret, args);
}
