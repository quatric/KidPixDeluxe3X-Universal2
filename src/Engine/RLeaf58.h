#ifndef RLEAF58_H
#define RLEAF58_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-eighth batch: hand-ported memory stream helpers, reference drops and property selectors; host pointers are used
 * where the original held addresses, callees are passed in. */

/* Memory stream state for FUN_001d4014 (write) and FUN_001d406c (read): begin, current position, capacity. */
typedef struct {
    uint8_t *begin;
    uint8_t *pos;
    size_t cap;
} RMemStream;
/* FUN_001d4014: a zero count returns 0; when the room left is below n errno is set to 0x1b (27) and 0xffffffff is
 * returned; else the bytes are copied at the position, which advances by n; returns n. */
uint32_t RMemStreamWrite(RMemStream *s, const void *src, uint32_t n, int *errnoOut);
/* FUN_001d406c: reads at most the room left: a zero count gives 0; no room gives 0; else min(n, room) bytes are copied
 * out and the position advances; returns the count. */
uint32_t RMemStreamRead(RMemStream *s, void *dst, uint32_t n);
/* FUN_001d1ab0: decrements the count; at zero runs release() (when set) and then del(). */
void RDropRef(uint32_t *count, void (*release)(void), void (*del)(void));
/* FUN_001d63b6: the big-endian 16-bit offset in *p indexes the string pool; an offset below the pool size compares the
 * table's string with the pooled one case-insensitively and returns the result, else 0. */
int RStrcasecmpAt(const char *table, const char *pool, uint32_t poolSize, const uint16_t *beOffset);
/* FUN_001d2f3a: 0 for a zero first argument, else the zlib compress bound of n (n + n / 4096 + n / 16384 + n / 33554432
 * + 13). */
uint32_t RCompressBoundIf(uint32_t p, uint32_t n);
/* FUN_001eb292: 0xffffd591 unless the word at +0x188 is 2, then run() and 0. */
uint32_t RIfStateTwoRun(const uint8_t *obj, void (*run)(void));
/* FUN_001edaaa: selector 0x1a gives *flag = 1, 0x1d gives *flag = 0, any other runs fallback(); *size = 4; returns 0.
 */
uint32_t RPropFlagSize(int sel, uint32_t *size, uint32_t *flag, uint32_t (*fallback)(void));
/* FUN_001bb10e: 9 unless the first word of the object and the argument are set, then call(). */
uint32_t RGuardedCall9(const uint32_t *obj, uint32_t arg, uint32_t (*call)(void));
/* FUN_001dbd22: 5 for kind 2; else reads two bytes with read(&v) and on success stores v (as a short at +0x28 of the
 * record) and returns 0, else 2. */
uint32_t RReadShortField(uint8_t *rec, uint32_t kind, int (*read)(uint16_t *v));
/* FUN_001516d4: call(p, q) then returns p. */
uint32_t RCallReturnFirst(uint32_t p, uint32_t q, void (*call)(uint32_t p, uint32_t q));
/* FUN_001513ea (word out), FUN_0015146a (short out): the out value starts at zero, call(out) runs and the out value is
 * returned. */
uint32_t RCallOutWord(void (*call)(uint32_t *out));
uint16_t RCallOutShort(void (*call)(uint16_t *out));
/* FUN_001e6e6e: call(obj + 0x34, word at +4 * word at +0x24). */
void RCallWithProduct(const uint8_t *obj, void (*call)(const uint8_t *at, uint32_t v));
/* FUN_001d990c: call(obj + 4, word at +8, a, b). */
void RCallWithField8(const uint8_t *obj, uint32_t a, uint32_t b,
                     void (*call)(const uint8_t *at, uint32_t w, uint32_t a, uint32_t b));
/* FUN_001efff6: g(f(a, b), c); returns 0. */
int RComposeCReturnZero(uint32_t a, uint32_t b, uint32_t c, uint32_t (*f)(uint32_t a, uint32_t b),
                        void (*g)(uint32_t v, uint32_t c));
/* FUN_001efaea: call(&{a, b}); returns 0. */
int RCallPairReturnZero(uint32_t a, uint32_t b, void (*call)(uint32_t *pair));
#endif
