#ifndef RLEAF131_H
#define RLEAF131_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-first batch: a vector resize, an insertion sort, an audio buffer allocation and a chunk scan. */

typedef uint32_t (*RIndirect3_131)(uint32_t fn, uint32_t a, uint32_t b, uint32_t c);
typedef void (*RLog131)(const char *message);

/* FUN_001f3a2c: the vector at p + 8 (size(v), grow(v, n), push(v, scratch), back(v) = slot pointer) is resized to n:
 * growing: grow, then while below n push value = word... fn(word p, word p + 4, size) where fn is the word at (word
 * (word p)); shrinking: back(v) slot's object is released (vcall slot 4) after word p + 12 drops by 4. */
void RResizeObjects(const RGuest70 *g, uint32_t p, uint32_t n, uint32_t scratch, RCall8 size, RCall8 grow, RCall8 push,
                    RCall8 back, RIndirect3_131 make, RVcall75 vcall);
/* FUN_0018ffb3: insertion sort of the words [first, last) under cmp(addrA, addrB) (low byte: a before b); values are
 * staged at scratch and scratch + 4; shift(first, it, it + 4) makes room at the front. */
void RInsertionSort(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t scratch, RCall8 cmp, RCall8 shift);
/* FUN_000d6990: an audio buffer header (0x20 bytes, from alloc(0x20)) and its data (alloc(size)) are allocated and
 * locked; the header's words 0 and 1 are the data pointer and its size, the data is zeroed, hookA(p, hdr), hookB(p,
 * hdr) and push(p + 0x28, scratch = &hdr) run and 0 is returned; failures log and return 1 (freeing the header when the
 * data fails). */
uint32_t RGetAudioBuffer(const RGuest70 *g, uint32_t p, uint32_t size, uint32_t scratch, RCall8 alloc, RCall8 lock,
                         RCall8 dataSize, RLog131 logf, RCall8 free1, RCall8 free2, RCall8 hookA, RCall8 hookB,
                         RCall8 push);
/* FUN_000baf4a: with the short p + 0x88 set: when the short p + 0x2a2 is clear and a 'tBMP' chunk first exists whose
 * vcall 0x30 is zero, the other '??PO' chunks (short +0x34 clear, not first) are scanned until one's vcall 0x30 is
 * non-zero; returns 1 (0 when the short p + 0x88 is clear or the scan runs out). */
uint32_t RScanOtherChunks(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 fetchTb, RCall8 fetch,
                          RVcall75 vcall);
#endif
