#ifndef RLEAF151_H
#define RLEAF151_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fifty-first batch: a sorted-list merge through node transfers and a find-or-create tree node with a
 * register-pair range result. Stack locals are scratch guest addresses. */

typedef uint64_t (*RCallPair151)(uint32_t a, uint32_t b, uint32_t c, uint32_t d);

/* FUN_001076fc: merges the circular list b (head p2) into the list a (head p1): while both have nodes, the element
 * (node + 8, copied through copy(scratch, node + 8) and released with drop(scratch)) of b's node is tested with less(b
 * element, a element) (low byte) against a's: true moves b's node before a's through move(a node, b node), else a
 * advances; a remainder of b is moved before the head p1. The temporaries live at scratch and scratch + 0x20. */
void RMergeSortedLists(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 copy, RCall8 drop,
                       RCall8 less, RCall8 move);
/* FUN_001d7c1a: range = lower(word p3, word p3 + 4, word key, low byte of word key) as (low, high) halves; an empty
 * range allocates a 0x18-byte node (words 0 and 1 = word key, short +8 = short key + 4, the six bytes at +10 = those at
 * key + 6, word +16 = p1, word +20 = 0; alloc(0x18) null yields 0) stored at scratch and inserted with insert(p3, low,
 * scratch); otherwise the node is the word at low. Returns the node. */
uint32_t RFindOrCreateNode(const RGuest70 *g, uint32_t p1, uint32_t key, uint32_t p3, uint32_t scratch,
                           RCallPair151 lower, RCall8 alloc, RCall8 insert);
#endif
