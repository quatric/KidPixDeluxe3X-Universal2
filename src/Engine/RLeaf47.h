#ifndef RLEAF47_H
#define RLEAF47_H
#include <stdint.h>
#include <stddef.h>

/* Forty-seventh batch: buffer table helpers and property handlers; callees are passed in. */

/* FUN_001c1976: clears begin, end and cap; for n non-zero allocates n * 16 bytes with alloc(n) and sets begin = end =
 * block and cap = block + n * 16. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVec47;
void RVecInitAlloc16(RVec47 *v, size_t n, uint8_t *(*alloc)(size_t n));
/* FUN_001e43a8: the words of a table are a count n followed by n triples; every triple whose first word is zero needs
 * non-zero second and third words (else returns 0) and gets total / n as the first word. Returns 1. */
int RFillBufferSizes(uint32_t *table, uint32_t total);
/* FUN_001edb36: property set: selector 0x1a stores *in at +300 and returns 0; 0x1d returns 0xffffd58f; any other
 * selector runs fallback(). */
uint32_t RSetProp1a(uint8_t *obj, int sel, const uint32_t *in, uint32_t (*fallback)(void));
/* FUN_001edafa: property get: selector 0x1a stores the word at +300 into *out and returns 0; any other runs fallback().
 */
uint32_t RGetProp1a(const uint8_t *obj, int sel, uint32_t *out, uint32_t (*fallback)(void));
/* FUN_001eaf52: property get: selector 0xfa01 with kind 1 stores the word at +0x1a4 into *out and returns 0xffffd58b
 * when it is zero, else 0; any other pair runs fallback(). */
uint32_t RGetPropFa01(const uint8_t *obj, uint32_t sel, uint32_t kind, uint32_t *out, uint32_t (*fallback)(void));
/* FUN_001f3e7a: r = call(); then for the two tables (count then triples) adds n * triple[1] * 4 to the fourth word of
 * each triple (tables are word arrays with the count first); returns r. */
uint32_t RAdjustTableOffsets(uint32_t (*call)(void), uint32_t *t1, uint32_t *t2, uint32_t n);
#endif
