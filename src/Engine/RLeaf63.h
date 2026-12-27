#ifndef RLEAF63_H
#define RLEAF63_H
#include <stdint.h>
#include <stddef.h>

/* Sixty-third batch: hand-ported current-item swap, list teardown and temp-list wrappers; guest words are read through
 * rd(addr) and callees are passed in. */

/* FUN_000a1c30: when the word at +0x10 differs from item it moves to +0x18, item is stored at +0x10 and a previous
 * non-zero value gets release(rd(prev + 8), 0, 1); returns 0. */
uint32_t RSwapCurrent(uint8_t *obj, uint32_t item, uint32_t (*rd)(uint32_t addr),
                      void (*release)(uint32_t h, int a, int b));
/* FUN_000a1e5e: for each slot in the guest word vector [+0x20, +0x24) whose record has a non-zero word at +4 runs
 * release(rd(that + 8), 0, 0); returns 0. */
uint32_t RReleaseAllSlots(const uint8_t *obj, uint32_t (*rd)(uint32_t addr), void (*release)(uint32_t h, int a, int b));
/* FUN_0008cfca: a non-null word vector {begin, end} gets destroy(item) for every item, then fin(v) and is freed. */
typedef struct {
    uint32_t *begin;
    uint32_t *end;
} RWordVec63;
void RDestroyWordVec(RWordVec63 *v, void (*destroy)(uint32_t item), void (*fin)(RWordVec63 *v));
/* FUN_001697b8: circular list whose sentinel is the list itself: each node's payload (at +8) is destroyed and the node
 * freed. */
typedef struct RNode63 {
    struct RNode63 *next;
    struct RNode63 *prev;
} RNode63;
void RFreeList(RNode63 *head, void (*destroy)(void *payload));
/* FUN_00107574, FUN_0018ab24: a temporary circular list is built with build(list, c, d), consumed by use(a, b, list)
 * and its nodes are freed. */
void RWithTempList(uint32_t a, uint32_t b, uint32_t c, uint32_t d, void (*build)(RNode63 *list, uint32_t c, uint32_t d),
                   void (*use)(uint32_t a, uint32_t b, RNode63 *list));
#endif
