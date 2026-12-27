#ifndef RSTUBTABLE_H
#define RSTUBTABLE_H
#include <stdint.h>

/* Functions that do nothing but call another function with one constant (a literal or the address of a global) as an
 * argument, tabled by tools/gen_stub_table.py. */
typedef struct RStubRow {
    uint32_t address, callee;
    int argIndex;
    uint32_t value;
} RStubRow;
extern const RStubRow kRStubRows[];
extern const unsigned kRStubRowCount;
typedef uint32_t (*RStubCall)(uint32_t callee, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
/* The stub at `address` calls call(callee, ...) with its constant in argument argIndex and zero elsewhere; *found is
 * cleared for untabled addresses. */
uint32_t RStubRun(uint32_t address, RStubCall call, int *found);
#endif
