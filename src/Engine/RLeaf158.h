#ifndef RLEAF158_H
#define RLEAF158_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fifty-eighth batch: the merge sort of a circular doubly linked list (the std::list::sort instantiations
 * at 0x105912, 0x1077e0 and 0x169dc4). */

/* FUN_00105912, FUN_001077e0 (cmpTok = param_2) and FUN_00169dc4 (no comparator): a list (head p) of at least two nodes
 * is sorted with the sixty-four bucket counters at scratch (eight bytes each: next, prev) and the carry list at scratch
 * + 0x200: all lists start self-linked; splice(carry, word carry, p, first) moves the first node of p into the carry,
 * which is merged up through the filled counters with merge(counter, carry, cmpTok) and swapped (swap(a, b)) into the
 * first empty one; afterwards the counters are merged downwards and the result is swapped into p; destroy(list) is run
 * for the carry and every counter. */
void RListMergeSort(const RGuest70 *g, uint32_t p, uint32_t cmpTok, uint32_t scratch, RCall8 splice, RCall8 merge,
                    RCall8 swap, RCall8 destroy);
#endif
