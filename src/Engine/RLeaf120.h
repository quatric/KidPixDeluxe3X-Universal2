#ifndef RLEAF120_H
#define RLEAF120_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-twentieth batch: two byte-swapping walks over a two-list record table and two bit-stream record writers.
 * The writers' put callback takes a guest scratch address holding the value. */

/* FUN_0027236a: the table at p holds shorts: [0] and [1] = record count; record i at p + 4 + i * 8: its short +4 gives
 * the offset (from p) of a list of shorts (count, then pairs) and +6 of a second list (count, then pairs, the pair
 * order reversed in the walk). Every short in both lists (count included) is byte-swapped, then swap(record) is called
 * for the record, and finally the two header shorts are swapped. */
void RSwapRecordTableOut(const RGuest70 *g, uint32_t p, RCall8 swap);
/* FUN_0027507a: the same swap in the other direction: the header first, then per record swap(record) before its lists;
 * the counts are swapped before the pairs are walked. */
void RSwapRecordTableIn(const RGuest70 *g, uint32_t p, RCall8 swap);
/* FUN_002508c6: records of 0x30 bytes at rec until one with a zero first byte: the byte (put 1 unit from scratch), when
 * set the shorts +2 and +4 (put 2 each), put8(p, rec + 8), and for n > 1 put20(p, rec + 0x20, 1); the bit position
 * (words p + 8 bytes, p + 12 bits) rounds up to a byte. Any non-zero result stops with the word p + 4; the terminator
 * ends with word p + 4 = 0 and returns 0. */
uint32_t RPutRecordsA(const RGuest70 *g, uint32_t p, uint32_t rec, int32_t n, uint32_t scratch, RCall8 put, RCall8 put8,
                      RCall8 put20);
/* FUN_0024f8d4: records of four shorts at rec until one with a zero first short: put 2 units (the short +2), put18(p,
 * rec + 4), then with the position saved and rewound to the start the length (low short of the saved position - start)
 * is put as 4 units and the position restored with its bit count cleared. Results and ending as FUN_002508c6. */
uint32_t RPutRecordsB(const RGuest70 *g, uint32_t p, uint32_t rec, uint32_t scratch, RCall8 put, RCall8 put18);
#endif
