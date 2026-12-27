#ifndef RLEAF32_H
#define RLEAF32_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf29.h"

/* Thirty-second batch: range shifts, clamped setters, point tests, list scans and small dispatchers; callees are passed
 * in. */

/* FUN_0007f18a: stores the low short of *p in the short at +0x7a. */
void RStoreLowShort(uint8_t *obj, const uint32_t *p);
/* FUN_00072702: stores v at +0x1a4 and, when the short id at +0x180 is set and get(id) is non-null, at +200 of that
 * block. */
void RStoreWordAndMirror(uint8_t *obj, uint32_t v, uint8_t *(*get)(int id));
/* FUN_000c0ede: releases the object in the slot with release(it) when set, clears it and zeroes the short. */
void RReleaseSlotClearShort(void **slot, int16_t *shortField, void (*release)(void *it));
/* FUN_001013e8: clamps v to -0x100..0x100; when the short at +0x38 is non-zero runs apply(obj, v); stores v in the
 * short at +0x28. */
void RClampedSet(uint8_t *obj, int16_t v, void (*apply)(uint8_t *obj, int v));
/* FUN_0017c802: with the short at +0x96 not -1, true when the point {h, v} lies in [short +0x9a, short +0x9e) across
 * and [short +0x9c, short +0xa0) down. */
int RPointInBox(const uint8_t *obj, const int16_t pt[2]);
/* FUN_0018d902: stores the low and high shorts of p at +8 and +10 and clears the short at +0x14 when either differs. */
void RStoreSizeClear(uint8_t *obj, uint32_t p);
/* FUN_000a37f2: renumbers the items lo..hi starting at delta: for delta < 1 ascending (from lo + delta), otherwise
 * descending (from hi + delta); set(it, n, 0) per found item; returns 0. */
int RRenumberRange(void *owner, int lo, int hi, int delta, void *(*get)(void *owner, int16_t index),
                   void (*set)(void *it, int n, int z));
/* FUN_001525b0: ORs visit(value) over the circular list entries after the sentinel whose isZero(value) holds. */
uint32_t ROrOverList(RListNode *sentinel, int (*isZero)(uint32_t value), uint32_t (*visit)(uint32_t value));
/* FUN_0005616e: for the two slots at +0xf8 and +0xfc: for a non-zero handle runs g = a(h), b(g), c(g) and clears the
 * slot. */
void RReleaseTwoSlots(uint8_t *obj, uint32_t (*a)(uint32_t h), void (*b)(uint32_t g), void (*c)(uint32_t g));
/* FUN_00031d8a: runs first(word at +0x216, word at +0x21a), then second(word at +0x64, 0, 0, 0). */
void RTwoWordCalls(const uint8_t *obj, void (*first)(uint32_t a, uint32_t b),
                   void (*second)(uint32_t h, int a, int b, int c));
/* FUN_0015ff74: clears byte +0x71; for kind 2 returns 0 unless bit 7 of byte +0x8a is set and bit 0 of flags is clear;
   for other kinds clears the shorts +0x6c, +0x6e and, with bit 7 clear, runs cb1(obj, a, flags, b) and returns 1;
   otherwise runs cb2(obj) and returns 1. */
int RKindDispatch(uint8_t *obj, uint32_t a, int16_t kind, uint32_t flags, uint32_t b,
                  void (*cb1)(uint8_t *obj, uint32_t a, uint32_t flags, uint32_t b), void (*cb2)(uint8_t *obj));
/* FUN_0018906c: runs call(obj), tail() and sets the short at +0x9a to 1. */
void RCallTailSet(uint8_t *obj, void (*call)(uint8_t *obj), void (*tail)(void));
/* FUN_000b0e1f: first node from first (up to last) whose match(value, key) is non-zero; last when none. */
RListNode *RFindListNode(RListNode *first, RListNode *last, const uint32_t key[2],
                         char (*match)(uint32_t value, const uint32_t key[2]));
/* FUN_001844b8: stores make(obj, 0x4c93, p) in the word at +0x7c. */
void RStoreMade(uint8_t *obj, uint32_t p, uint32_t (*make)(uint8_t *obj, uint32_t kind, uint32_t p));
#endif
