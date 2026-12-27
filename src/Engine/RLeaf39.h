#ifndef RLEAF39_H
#define RLEAF39_H
#include <stdint.h>
#include <stddef.h>

/* Thirty-ninth batch: a sort driver, a vector assign and other shared-body groups; the callee is passed in. The 8 byte
 * push_backs FUN_0027406a, FUN_0026d4d2, FUN_0016d75a are covered by RPushBackCopy and the owned destructors
 * FUN_001da08a, FUN_001dab80, FUN_001abd88 by RDestroyOwned. */

/* Sort of a word range: FUN_000a5063, FUN_0002b27e, FUN_0008f4fc: for a non-empty [first, last) runs introLoop(first,
   last, 2 * floor(log2(n)), cmp); for more than 16 words sorts the first 16 with insertion(first, first + 16, cmp) and
   inserts each remaining word by moving larger words up (cmp(value, previous) true means move); otherwise
   insertion(first, last, cmp). */
void RSortWordsDriver(uint32_t *first, uint32_t *last, char (*cmp)(uint32_t a, uint32_t b),
                      void (*introLoop)(uint32_t *first, uint32_t *last, int depth, void *cmp),
                      void (*insertion)(uint32_t *first, uint32_t *last, void *cmp));
/* Vector assign of 4 byte items: FUN_000d0294, FUN_00031890, FUN_0002c096: for a different source, a destination
 * capacity below the source size allocates with alloc(dst, n, srcBegin, srcEnd), frees the old block and sets begin and
 * cap; with a smaller used size moves what fits and appends the rest; otherwise moves everything; sets end = begin + n
 * words. */
typedef struct {
    uint32_t *begin;
    uint32_t *end;
    uint32_t *cap;
} RWVec;
RWVec *RVectorAssignWords(RWVec *dst, const RWVec *src,
                          uint32_t *(*alloc)(RWVec *dst, size_t n, const uint32_t *b, const uint32_t *e),
                          void (*release)(uint32_t *block));
/* Alloc and fill: FUN_00209fe0, FUN_0020b10c, FUN_00209ebc: u = allocN(a, b, 0); ctor(&scratch, a); fill(c, d, u,
 * &scratch); dtor(&scratch); returns u. */
uint32_t RAllocFill(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t (*allocN)(uint32_t a, uint32_t b, int z),
                    void (*ctor)(uint8_t *scratch, uint32_t a),
                    void (*fill)(uint32_t c, uint32_t d, uint32_t u, uint8_t *scratch), void (*dtor)(uint8_t *scratch));
/* Swapped word copy: FUN_000c091e, FUN_001baba4, FUN_001ba26d: copies *p3 and *p2 into locals and calls call(p1,
 * &local2, &local3, p4, p5, (char)local2); returns p1. */
uint32_t RSwapPairCall(uint32_t p1, const uint32_t *p2, const uint32_t *p3, uint32_t p4, uint32_t p5,
                       void (*call)(uint32_t p1, const uint32_t *a, const uint32_t *b, uint32_t p4, uint32_t p5,
                                    char c));
/* Range forward: FUN_00181188, FUN_001814cc: calls call(word at +4, word at +8, (char)word at +4). */
void RCallWithRangeWords(const uint8_t *obj, void (*call)(uint32_t first, uint32_t last, char c));
/* Word comparison: FUN_001ef66a, FUN_001421f0: true when the word at offA of a is below the word at offB of b (offsets
 * 0x10 and 0x10, or 0x94 and 0x78). */
int RWordLessAt(const uint8_t *a, size_t offA, const uint8_t *b, size_t offB);
/* Short-selected call: FUN_0011b226, FUN_00122e08, FUN_0012279c: for 0 runs a(), for 1 runs b(), otherwise nothing. */
void RChooseSlot(int16_t sel, void (*a)(void), void (*b)(void));
#endif
