#ifndef RVM_H
#define RVM_H
#include <stdint.h>
#include "RLeaf70.h"

/* A small operation table for decompiled functions made only of field and global stores, null and compare tests (with
   else branches), calls (named or through a vtable slot) and returns over their parameters, up to thirty temporaries,
   locals, arithmetic and loops and fixed-address globals. tools/gen_vm_ports.py translates the functions into rows of
   kRVmPorts; RVmRun interprets one. Operand kinds: 0 immediate x; 1 parameter x; 2 field of parameter x at byte offset
   y; 3 global word at address x; 4 symbol address x; 5 pointer symbol: the word at x plus y; 13 field of width w at the
   address in the word at x, plus y; 6 address of parameter x plus y; 7 temporary x; 8 none; 9 field of temporary x at
   offset y; 10 address of temporary x plus y; 11 local variable at frame - x; 12 address of the local at frame - x.
   Objective-C methods run too: self->_ivar is a four-byte field at 0x10 + 4 * (crc32(name) % 4096) of the object, and a
   message send is a call named objc:-selector (receiver first) or objc:+Class selector. A field width w is 1, 2 or 4
   bytes, plus 16 when the type is signed. */
typedef struct RVmArg {
    int kind;
    uint32_t x;
    uint32_t y;
    int w;
} RVmArg;
enum {
    RVM_STORE = 0,
    RVM_IF = 1,
    RVM_ELSE = 2,
    RVM_CALL = 3,
    RVM_VCALL = 4,
    RVM_RET = 5,
    RVM_ARITH = 6,
    RVM_JMP = 7,
    RVM_DARITH = 8
};
/* RVM_DARITH works on doubles held as a pair of temporaries: a double operand is kind 7 with x = the temporary of the
 * low word and y = the one of the high word; a double result goes to dst (low word) and skip (high word); a single-word
 * result (D2I, D2F, D2U, DNAN, DSET) goes to dst alone. I2D, U2D and F2D take an ordinary operand a. */
enum {
    RVM_DADD = 60,
    RVM_DSUB = 61,
    RVM_DMUL = 62,
    RVM_DDIV = 63,
    RVM_DABS = 64,
    RVM_I2D = 65,
    RVM_U2D = 66,
    RVM_F2D = 67,
    RVM_D2I = 68,
    RVM_D2F = 69,
    RVM_D2U = 70,
    RVM_DNAN = 71,
    RVM_DSET = 80 /* + NE..GE */
};
enum {
    RVM_NE = 0,
    RVM_EQ = 1,
    RVM_LT = 2,
    RVM_LE = 3,
    RVM_GT = 4,
    RVM_GE = 5,
    RVM_ULT = 6,
    RVM_ULE = 7,
    RVM_UGT = 8,
    RVM_UGE = 9
};
enum {
    RVM_ADD = 0,
    RVM_SUB = 1,
    RVM_MUL = 2,
    RVM_AND = 3,
    RVM_OR = 4,
    RVM_XOR = 5,
    RVM_SHL = 6,
    RVM_SAR = 7,
    RVM_SHR = 8,
    RVM_SEXT16 = 9,
    RVM_ZEXT16 = 10,
    RVM_SEXT8 = 11,
    RVM_ZEXT8 = 12,
    RVM_SET = 13 /* + a comparison: dst = (a cmp b) */,
    RVM_FADD = 30,
    RVM_FSUB = 31,
    RVM_FMUL = 32,
    RVM_FDIV = 33,
    RVM_I2F = 34,
    RVM_F2I = 35,
    RVM_DIV = 36,
    RVM_UDIV = 37,
    RVM_MOD = 38,
    RVM_UMOD = 39,
    RVM_FSET = 40 /* + NE..GE: float compare */
};
typedef struct RVmOp {
    int op;
    RVmArg a, b;
    RVmArg args[16];
    int nargs;
    int dst;          /* temporary receiving a call result, or -1 */
    const char *name; /* callee of RVM_CALL */
    uint32_t slot;    /* vtable byte offset of RVM_VCALL (args[0] is the receiver) */
    int skip;         /* ops skipped when an IF is false, an ELSE is reached or a JMP is taken (negative loops back) */
    int cmp;          /* comparison of an IF, or the arithmetic of an ARITH (dst = a op b) */
} RVmOp;
typedef struct RVmPort {
    uint32_t address;
    int nops;
    const RVmOp *ops;
    int nparams;
} RVmPort;
extern const RVmPort kRVmPorts[];
extern const unsigned kRVmPortCount;

/* A callee: name is the decompiled symbol (NULL for a virtual call, whose slot byte offset is given). */
typedef uint32_t (*RVmCall)(void *ctx, const char *name, uint32_t slot, const uint32_t *args, int nargs);
/* Runs one port on the guest memory with the given parameter words and a guest address `frame` that the locals sit
 * below, and returns its result. */
uint32_t RVmRun(const RGuest70 *g, const RVmPort *port, const uint32_t *params, uint32_t frame, RVmCall call,
                void *ctx);
const RVmPort *RVmFind(uint32_t address);
#endif
