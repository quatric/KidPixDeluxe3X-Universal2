#ifndef RLEAF64_H
#define RLEAF64_H
#include <stdint.h>
#include <stddef.h>

/* Sixty-fourth batch: hand-ported stream readers, cached float records and field clears; callees are passed in and
 * guest fields use memcpy at the original offsets. */

/* FUN_001dc28a: reads one byte through read(buf, 1); a value of 0xff is followed by a 16-bit read (*out takes that
 * value, an error there gives 5); a failed first read gives 2; returns 0 on success. */
uint32_t RReadVarCount64(uint16_t *out, int (*read)(void *buf, int n));
/* FUN_001dcd7a: reads a 16-bit word, then readName(rec + 6) must succeed; the short at rec + 4 gets the word and
 * *counter is incremented into the word at rec + 0; returns 0 or 2. */
uint32_t RReadIdAndName(uint8_t *rec, uint32_t *counter, int (*read)(void *buf, int n), int (*readName)(uint8_t *dst));
/* FUN_001e76a2: n = *len goes through call(obj, &n); *len gets n back, the word at +0x108 grows by n and the byte at
 * +0x10c becomes (result == -0x27) unless already set; returns 0. */
uint32_t RAccumulateLen(uint8_t *obj, int32_t *len, int (*call)(uint8_t *obj, int32_t *len));
/* FUN_001d9424: the record word at +0x20 is kept when its byte at +0x18 is 0 and its floats at +0x10 and +0x14 equal
 * (a, b); otherwise make(obj, a, b) replaces it. */
void RCachedFloatPair(uint8_t *obj, float a, float b, const uint8_t *(*rdp)(uint32_t addr),
                      uint32_t (*make)(uint8_t *obj, float a, float b));
/* FUN_0019ffd6: with the word at +0x4c not above the word at +8, call(obj, at, a, b) runs and +0x4c grows by the word
 * at +0x10 when it returns 0; returns the result (1 when skipped). */
int RStepWhenInRange(uint8_t *obj, uint32_t a, uint32_t b,
                     int (*call)(uint8_t *obj, uint32_t at, uint32_t a, uint32_t b));
/* FUN_001ec428: step(obj, i) for each i below count(), then returns whether the word at +0x78 is non-zero. */
int RStepEach(const uint8_t *obj, int (*count)(void), void (*step)(const uint8_t *obj, int i));
/* FUN_001d8a98: 1 only when *p equals the word at +4 and test(p) is zero. */
int REndAndNotTest(const uint8_t *obj, const int32_t *p, int (*test)(const int32_t *p));
/* FUN_0018c4b6: a non-zero word at +0x7c is released through releaseA(field) and cleared; a non-zero word at +0x80 is
 * released through releaseB(word at +0x84, value) and cleared. */
void RClearTwoFields(uint8_t *obj, void (*releaseA)(uint8_t *field), void (*releaseB)(uint32_t a, uint32_t b));
#endif
