#include "RVm.h"
#include <string.h>
#include <stdint.h>
#include <math.h>

static uint32_t readw(const RGuest70 *g, uint32_t a, int w)
{
    int sg = w & 16;
    switch (w & 15) {
    case 1: {
        uint32_t b = (g->rd32(a & ~3u) >> ((a & 3u) * 8)) & 0xff;
        return sg ? (uint32_t)(int32_t)(int8_t)b : b;
    }
    case 2: {
        int16_t s = g->rd16(a);
        return sg ? (uint32_t)(int32_t)s : (uint32_t)(uint16_t)s;
    }
    default:
        return g->rd32(a);
    }
}
static void writew(const RGuest70 *g, uint32_t a, int w, uint32_t v)
{
    switch (w & 15) {
    case 1:
        g->wr8(a, (uint8_t)v);
        break;
    case 2:
        g->wr16(a, (int16_t)v);
        break;
    default:
        g->wr32(a, v);
    }
}

static uint32_t eval(const RGuest70 *g, const RVmArg *a, const uint32_t *params, const uint32_t *tmp, uint32_t frame)
{
    switch (a->kind) {
    case 0:
        return a->x;
    case 1:
        return params[a->x];
    case 2:
        return readw(g, params[a->x] + a->y, a->w);
    case 3:
        return readw(g, a->x, a->w);
    case 4:
        return a->x;
    case 5: {
        uint32_t b = g->rd32(a->x);
        if (a->w == 1) b = g->rd32(b);
        return b + a->y;
    }
    case 6:
        return params[a->x] + a->y;
    case 7:
        return tmp[a->x];
    case 9:
        return readw(g, tmp[a->x] + a->y, a->w);
    case 10:
        return tmp[a->x] + a->y;
    case 11:
        return readw(g, frame - a->x, a->w);
    case 12:
        return frame - a->x;
    case 13:
        return readw(g, g->rd32(a->x) + a->y, a->w);
    default:
        return 0;
    }
}

static int test(int cmp, uint32_t a, uint32_t b)
{
    int32_t x = (int32_t)a, y = (int32_t)b;
    switch (cmp) {
    case RVM_NE:
        return a != b;
    case RVM_EQ:
        return a == b;
    case RVM_LT:
        return x < y;
    case RVM_LE:
        return x <= y;
    case RVM_GT:
        return x > y;
    case RVM_GE:
        return x >= y;
    case RVM_ULT:
        return a < b;
    case RVM_ULE:
        return a <= b;
    case RVM_UGT:
        return a > b;
    default:
        return a >= b;
    }
}


static double getd(const RVmArg *a, const uint32_t *tmp)
{
    uint64_t v = (uint64_t)tmp[a->x] | (uint64_t)tmp[a->y] << 32;
    double d;
    memcpy(&d, &v, 8);
    return d;
}
static void putd(uint32_t *tmp, int lo, int hi, double d)
{
    uint64_t v;
    memcpy(&v, &d, 8);
    tmp[lo] = (uint32_t)v;
    tmp[hi] = (uint32_t)(v >> 32);
}
static uint32_t d2i(double x)
{
    if (!(x > -2147483649.0) || !(x < 2147483648.0)) return 0x80000000u;
    return (uint32_t)(int32_t)x;
}
static void darith(const RVmOp *o, const RVmArg *a, const RVmArg *b, uint32_t *tmp, uint32_t av)
{
    int c = o->cmp;
    switch (c) {
    case RVM_DADD:
        putd(tmp, o->dst, o->skip, getd(a, tmp) + getd(b, tmp));
        return;
    case RVM_DSUB:
        putd(tmp, o->dst, o->skip, getd(a, tmp) - getd(b, tmp));
        return;
    case RVM_DMUL:
        putd(tmp, o->dst, o->skip, getd(a, tmp) * getd(b, tmp));
        return;
    case RVM_DDIV:
        putd(tmp, o->dst, o->skip, getd(a, tmp) / getd(b, tmp));
        return;
    case RVM_DABS:
        putd(tmp, o->dst, o->skip, fabs(getd(a, tmp)));
        return;
    case RVM_I2D:
        putd(tmp, o->dst, o->skip, (double)(int32_t)av);
        return;
    case RVM_U2D:
        putd(tmp, o->dst, o->skip, (double)av);
        return;
    case RVM_F2D: {
        float f;
        memcpy(&f, &av, 4);
        putd(tmp, o->dst, o->skip, (double)f);
        return;
    }
    case RVM_D2I:
        tmp[o->dst] = d2i(getd(a, tmp));
        return;
    case RVM_D2F: {
        float f = (float)getd(a, tmp);
        memcpy(&tmp[o->dst], &f, 4);
        return;
    }
    case RVM_D2U: {
        double x = getd(a, tmp);
        int flag = 2147483648.0 <= x;
        tmp[o->dst] = d2i(x - (flag ? 2147483648.0 : 0.0)) ^ (flag ? 0x80000000u : 0u);
        return;
    }
    case RVM_DNAN:
        tmp[o->dst] = isnan(getd(a, tmp)) ? 1 : 0;
        return;
    default: {
        double x = getd(a, tmp), y = getd(b, tmp);
        int r = 0;
        switch (c - RVM_DSET) {
        case RVM_NE:
            r = x != y;
            break;
        case RVM_EQ:
            r = x == y;
            break;
        case RVM_LT:
            r = x < y;
            break;
        case RVM_LE:
            r = x <= y;
            break;
        case RVM_GT:
            r = x > y;
            break;
        default:
            r = x >= y;
            break;
        }
        tmp[o->dst] = (uint32_t)r;
    }
    }
}
static int test(int cmp, uint32_t a, uint32_t b);
static uint32_t arith(int code, uint32_t a, uint32_t b)
{
    switch (code) {
    case RVM_ADD:
        return a + b;
    case RVM_SUB:
        return a - b;
    case RVM_MUL:
        return a * b;
    case RVM_AND:
        return a & b;
    case RVM_OR:
        return a | b;
    case RVM_XOR:
        return a ^ b;
    case RVM_SHL:
        return b > 31 ? 0 : a << b;
    case RVM_SAR:
        return (uint32_t)((int32_t)a >> (b > 31 ? 31 : b));
    case RVM_SHR:
        return b > 31 ? 0 : a >> b;
    case RVM_SEXT16:
        return (uint32_t)(int32_t)(int16_t)a;
    case RVM_ZEXT16:
        return (uint16_t)a;
    case RVM_SEXT8:
        return (uint32_t)(int32_t)(int8_t)a;
    case RVM_ZEXT8:
        return (uint8_t)a;
    case RVM_FADD:
    case RVM_FSUB:
    case RVM_FMUL:
    case RVM_FDIV: {
        float x, y, r;
        memcpy(&x, &a, 4);
        memcpy(&y, &b, 4);
        r = code == RVM_FADD ? x + y : code == RVM_FSUB ? x - y : code == RVM_FMUL ? x * y : x / y;
        memcpy(&a, &r, 4);
        return a;
    }
    case RVM_I2F: {
        float r = (float)(int32_t)a;
        memcpy(&a, &r, 4);
        return a;
    }
    case RVM_F2I: {
        float x;
        memcpy(&x, &a, 4);
        if (!(x > -2147483648.0f)) return 0x80000000u;
        if (x >= 2147483648.0f) return 0x80000000u;
        return (uint32_t)(int32_t)x;
    }
    case RVM_DIV:
        return b == 0 || ((int32_t)a == INT32_MIN && (int32_t)b == -1) ? 0 : (uint32_t)((int32_t)a / (int32_t)b);
    case RVM_UDIV:
        return b == 0 ? 0 : a / b;
    case RVM_MOD:
        return b == 0 || ((int32_t)a == INT32_MIN && (int32_t)b == -1) ? 0 : (uint32_t)((int32_t)a % (int32_t)b);
    case RVM_UMOD:
        return b == 0 ? 0 : a % b;
    case RVM_FSET + 0:
    case RVM_FSET + 1:
    case RVM_FSET + 2:
    case RVM_FSET + 3:
    case RVM_FSET + 4:
    case RVM_FSET + 5: {
        float x, y;
        memcpy(&x, &a, 4);
        memcpy(&y, &b, 4);
        switch (code - RVM_FSET) {
        case RVM_NE:
            return x != y;
        case RVM_EQ:
            return x == y;
        case RVM_LT:
            return x < y;
        case RVM_LE:
            return x <= y;
        case RVM_GT:
            return x > y;
        default:
            return x >= y;
        }
    }
    default:
        return (uint32_t)test(code - RVM_SET, a, b);
    }
}

uint32_t RVmRun(const RGuest70 *g, const RVmPort *port, const uint32_t *callerParams, uint32_t frame, RVmCall call,
                void *ctx)
{
    uint32_t params[24] = {0}; /* parameters are the callee's own copies, so assigning to one stays local */
    for (int k = 0; k < port->nparams && k < 24; k++)
        params[k] = callerParams[k];
    uint32_t tmp[256] = {0};
    int pc = 0;
    unsigned steps = 0;
    while (pc < port->nops) {
        if (++steps > 200000) return 0; /* a loop that a stand-in memory image never ends */
        const RVmOp *o = &port->ops[pc];
        switch (o->op) {
        case RVM_STORE: {
            uint32_t v = eval(g, &o->b, params, tmp, frame);
            switch (o->a.kind) {
            case 2:
                writew(g, params[o->a.x] + o->a.y, o->a.w, v);
                break;
            case 3:
                writew(g, o->a.x, o->a.w, v);
                break;
            case 1:
                params[o->a.x] = v;
                break;
            case 7:
                tmp[o->a.x] = v;
                break;
            case 9:
                writew(g, tmp[o->a.x] + o->a.y, o->a.w, v);
                break;
            case 11:
                writew(g, frame - o->a.x, o->a.w, v);
                break;
            case 13:
                writew(g, g->rd32(o->a.x) + o->a.y, o->a.w, v);
                break;
            default:
                break;
            }
            pc++;
            break;
        }
        case RVM_IF:
            pc +=
                test(o->cmp, eval(g, &o->a, params, tmp, frame), eval(g, &o->b, params, tmp, frame)) ? 1 : 1 + o->skip;
            break;
        case RVM_ELSE:
        case RVM_JMP:
            pc += 1 + o->skip;
            break;
        case RVM_ARITH:
            tmp[o->dst] = arith(o->cmp, eval(g, &o->a, params, tmp, frame), eval(g, &o->b, params, tmp, frame));
            pc++;
            break;
        case RVM_DARITH: {
            uint32_t av =
                (o->cmp == RVM_I2D || o->cmp == RVM_U2D || o->cmp == RVM_F2D) ? eval(g, &o->a, params, tmp, frame) : 0;
            darith(o, &o->a, &o->b, tmp, av);
            pc++;
            break;
        }
        case RVM_CALL:
        case RVM_VCALL: {
            uint32_t args[16];
            for (int k = 0; k < o->nargs; k++)
                args[k] = eval(g, &o->args[k], params, tmp, frame);
            uint32_t r =
                o->op == RVM_CALL ? call(ctx, o->name, 0, args, o->nargs) : call(ctx, NULL, o->slot, args, o->nargs);
            if (o->dst >= 0) tmp[o->dst] = r;
            pc++;
            break;
        }
        default:
            return eval(g, &o->a, params, tmp, frame);
        }
    }
    return 0;
}

const RVmPort *RVmFind(uint32_t address)
{
    for (unsigned i = 0; i < kRVmPortCount; i++)
        if (kRVmPorts[i].address == address) return &kRVmPorts[i];
    return NULL;
}
