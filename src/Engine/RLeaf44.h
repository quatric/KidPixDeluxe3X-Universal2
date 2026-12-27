#ifndef RLEAF44_H
#define RLEAF44_H
#include <stdint.h>
#include <stddef.h>

/* Forty-fourth batch: hand-ported record and list helpers; guest fields use memcpy at the original offsets, vectors and
 * list nodes are host structs. */

typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVec44;
typedef struct RLNode44 {
    struct RLNode44 *next;
    struct RLNode44 *prev;
    uint32_t pad;
    uint16_t val;
} RLNode44;

/* FUN_0018a0b2: init(v, n) then fills n 12 byte items with the item at src and sets end = begin + n * 12. */
void RVecFill12(RVec44 *v, size_t n, const uint32_t *src, void (*init)(RVec44 *v, size_t n));
/* FUN_001af21a: scans the entry pointers [b, e) for one whose word at +0 is id and whose short at +4 is sub (or sub is
 * -1); copies the 8 bytes at +6 to out2, the word at +0x10 to *out3 and returns 0, else -1. */
int RFindEntryByIdSub(const uint8_t *const *b, const uint8_t *const *e, int32_t sub, uint32_t id, uint32_t *out2,
                      uint32_t *out3);
/* FUN_001e6d26: copies the ten words at +0x44 of src into a temp, runs fix(temp, temp[7], 1) and returns them in dst.
 */
uint32_t *RCopyTenWordsFixed(uint32_t *dst, const uint8_t *src, void (*fix)(uint32_t *tmp, uint32_t w7, int one));
/* FUN_001efa8c: walks the 12 byte items of the vector from the last to the first and runs erase(v, item) on every item
 * whose first two words are a and b; returns 0. */
int RRemoveMatching12(RVec44 *v, uint32_t a, uint32_t b, void (*erase)(RVec44 *v, uint8_t *item));
/* FUN_001da470: lower bound over the list nodes from first up to last by the 16-bit value; returns the first node whose
 * value is not below key. */
RLNode44 *RListLowerBound(RLNode44 *first, RLNode44 *last, uint16_t key);
/* FUN_001ecd06: calls fn(a, b, c, d) and sign-extends the 16-bit result. */
int RShortResultVirt(int16_t (*fn)(int a, int b, int c, int d), int a, int b, int c, int d);
/* FUN_001b6cb2: copies the quads at +0x18 and +8 and runs apply(obj, q8, q18) then finish(obj). */
void RCopyQuadsApply(const uint8_t *obj, void (*apply)(const uint8_t *obj, uint32_t *q8, uint32_t *q18),
                     void (*finish)(const uint8_t *obj));
/* FUN_001e8b04: sets the bytes +0x1c9 = 1 and +0x1c8 = 0 then runs yes(...) when check(...) is non-zero, else no(...);
 * returns 0. */
int RSetFlagsChoose(uint8_t *obj, char (*check)(void), void (*yes)(void), void (*no)(void));
/* FUN_00190afa: when the short at +0xc is set it is cleared and first(word at +8), second(word at +4), third() run. */
void RReleaseTriple(uint8_t *obj, void (*first)(uint32_t h), void (*second)(uint32_t h), void (*third)(void));
#endif
