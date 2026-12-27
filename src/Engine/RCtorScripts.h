#ifndef RCTORSCRIPTS_H
#define RCTORSCRIPTS_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf70.h"

/* Constructors and initialisers that are a short script over their first argument (tools/gen_ctor_scripts.py):
 * base-class calls, vtable stores and field stores of zero, an argument or a constant, in the original order. */
typedef struct RCtorArg {
    int isParam;
    uint32_t v;
} RCtorArg;
typedef struct RCtorOp {
    int kind;        /* 0 base call, 1 store */
    uint32_t target; /* callee address, or the byte offset of the store */
    int width;       /* argument count for a call, 1/2/4 byte store width */
    RCtorArg a[4];
} RCtorOp;
typedef struct RCtorScript {
    uint32_t address;
    int nops;
    RCtorOp ops[32];
} RCtorScript;
extern const RCtorScript kRCtorScripts[];
extern const unsigned kRCtorScriptCount;

/* Runs the script of the function at `address` on the guest object obj; params[k] is the k-th argument of the original
 * function (params[1] is obj itself). Base calls go through base(callee, obj, args, n). Returns 0 when the address is
 * not tabled. */
int RCtorScriptRun(const RGuest70 *g, uint32_t obj, uint32_t address, const uint32_t *params,
                   void (*base)(uint32_t callee, uint32_t obj, const uint32_t *args, int n));
#endif
