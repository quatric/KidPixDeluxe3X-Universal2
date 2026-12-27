#ifndef RLEAF20_H
#define RLEAF20_H
#include <stdint.h>
#include <stddef.h>

/* Twentieth batch: record builders, guarded call pairs, result-checked chains and fill loops; callees are passed in. */

/* FUN_0014ea66: builds the packed 10 byte record {0 (short), 0 (short), p1 at +4, p2 at +8 (guest offsets 2 and 6 after
 * a short)} and passes it as the first argument of call(rec, a, b, c). */
void RCallWithPairRecord(uint32_t p1, uint32_t p2, int a, uint32_t b, uint32_t c,
                         void (*call)(const uint8_t rec[12], int a, uint32_t b, uint32_t c));
/* FUN_001ffd90: with a positive count word at +0x4c runs first(obj + 0x1c, ...) then second(obj + 0x34, ..., 0, ...);
 * otherwise first() alone. */
void RCountedPair(uint8_t *obj, uint32_t a, uint32_t b, uint32_t c,
                  void (*first)(uint8_t *at, uint32_t a, uint32_t b, uint32_t c),
                  void (*second)(uint8_t *at, uint32_t a, int zero, uint32_t b, uint32_t c));
/* FUN_00272a5a: runs find(owner, key, &node); when it returns nonzero advances node to its first word (the next link),
 * calls insert(owner, node, item) and returns 1, else 0. */
int RFindThenInsertNext(void *owner, void *item, void *key, int (*find)(void *owner, void *key, uint32_t **node),
                        void (*insert)(void *owner, uint32_t *node, void *item));
/* FUN_000c13f0: asks for the size twice: query(get(arg), 0, 0, obj + 0x5c, 1); when that returns zero repeats it with
 * the buffer obj + 0x4c and the size word at +0x5c. */
void RTwoPassQuery(uint8_t *obj, void *arg, void *(*get)(void *arg),
                   int (*query)(void *h, uint8_t *buf, uint32_t size, uint8_t *sizeOut, int flag));
/* FUN_00101962: converts key = mk(0x74574156, a, c); when check(key) is nonzero stores c at +0x3c and returns next();
 * otherwise returns 0x28a3. */
int RCheckedStore(uint8_t *obj, uint32_t a, uint32_t c, uint32_t (*mk)(uint32_t tag, uint32_t a, uint32_t c),
                  short (*check)(uint32_t key), int (*next)(void));
/* FUN_0014e89c: key = mk(a, b, 0); when check(key) is nonzero runs pre(key, 0) and returns post(key, 0), else 0. */
int RCheckedChain(uint32_t a, uint32_t b, uint32_t (*mk)(uint32_t a, uint32_t b, uint32_t z),
                  short (*check)(uint32_t key), void (*pre)(uint32_t key, int z), int (*post)(uint32_t key, int z));
/* FUN_0016ed38: with an 8 byte item vector [*begin, *end) of at least two items calls destroy(ctx, last item), then
 * destroy(ctx, slot) for the incoming slot, and resets end to begin. */
void RTrimToLast(uint8_t **begin, uint8_t **end, void *ctx, uint8_t *slot, void (*destroy)(void *ctx, uint8_t *item));
/* FUN_0018addc: looks up an entry keyed {word at +8, short at +0xc} of the object p (null gives 0) and returns the
 * first word of the found slot. */
uint32_t RLookupKeyed(const uint8_t *p, uint32_t *(*find)(const uint32_t key[2]));
/* FUN_00195f70: temporarily turns the mode word 1 at +4 of the context into 2 around build() and consume(), restores
 * it, returns 0. */
int RWithModeTwo(uint8_t *ctx, void (*build)(void), void (*consume)(void));
/* FUN_0019bbc8: runs a(arg) when the first flag is set and b() when the second flag is set. */
void RTwoFlagCalls(int flagA, int flagB, uint32_t arg, void (*a)(uint32_t arg), void (*b)(void));
/* FUN_001ae4fc: calls call(...) with a zeroed 8 byte record and zero out word; returns the sign-extended short result.
 */
int RCallWithZeroed(short (*call)(uint8_t rec[8], uint32_t *out));
/* FUN_00203292: fills the range [first, last) with the value, driven by next(&first, &last) until it reports done.
 * Returns the final first. */
uint32_t *RFillRangeValue(uint32_t *first, uint32_t *last, const uint32_t *value,
                          char (*next)(uint32_t **first, uint32_t **last));
/* FUN_00221846: runs tag = get(); then prep(a); when test() is nonzero and tag is nonzero runs act(). */
void RPrepThenAct(uint32_t a, void *(*get)(void), void (*prep)(uint32_t a), short (*test)(void), void (*act)(void));
/* FUN_0020c160: sets the vtable pointer to src[0] and stores src[1] at the virtual-base offset read from the word
 * before that vtable. */
void RVtableAdopt(void **dst, void *const *src, long vbaseOffset);
/* FUN_0015139a: converts c then b with conv, then calls call(obj, conv(b), conv(c), d, 0x80000000, 0x7fffffff) (b and c
 * are the second and third arguments). */
void RClampedConvCall(void *obj, uint32_t b, uint32_t c, uint32_t d, uint32_t (*conv)(uint32_t v),
                      void (*call)(void *obj, uint32_t cb, uint32_t cc, uint32_t d, uint32_t lo, uint32_t hi));
#endif
