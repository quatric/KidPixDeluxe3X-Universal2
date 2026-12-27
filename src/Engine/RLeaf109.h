#ifndef RLEAF109_H
#define RLEAF109_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-ninth batch: random fill, double clamping, timebase set-up, chunked list append, record-chain free,
 * collinear point merge and resource-map record lookups. */
typedef long (*RRandom109)(void);

/* FUN_000d0822: vector at p (words +0 begin, +4 end, +0xc capacity in floats): n = min(count, capacity - size); n
 * times: float = (double)random() * double at p + 0x10, stored at buf and push(p, buf). */
void RFillRandom(const RGuest70 *g, uint32_t p, uint32_t count, uint32_t buf, RRandom109 rnd, RCall8 push);
/* FUN_0021c74e: the double clamped to [0, 4294967295] converted to unsigned. */
uint32_t RDoubleToU32(double d);
/* FUN_001fe586: words gb + 0 = 1, +4 = numer, +8 = denom, +0xc = denom, +0x10 = numer, +0x14 = 1; double gb + 0x18 =
 * denom / numer * 1e9. */
void RInitTimebase(const RGuest70 *g, uint32_t gb, uint32_t numer, uint32_t denom);
/* FUN_0025ce3c: chunks of 0x3fd pairs headed at word p + 0x1c (word +0 = previous chunk, +4 = count, pairs from +8): a
 * full or missing chunk gets a new alloc(0x1ff8) chunk; the pair (a, b) is appended; returns its address. */
uint32_t RChunkAppend(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RCall8 alloc);
/* FUN_001d427e: chunks at word p + 0x1c: each of the (short +4) records rec of 0x38 bytes from +8: fn = word rec + 0x30
 * set: invoke(fn, word rec + 0x34, word rec + 0x28, word rec + 0x2c); free(chunk) along the word +0 chain; then the
 * plain chain at word p + 0x2c freed; free(p). */
void RFreeRecordChains(const RGuest70 *g, uint32_t p, RCall8 invoke, RCall8 fr);
/* FUN_0016eea6: points (x, y) of eight bytes in the vector at p (words +0 begin, +4 end): two or more points whose last
 * two share x with the new x (or y with the new y, no NaN): the last point is overwritten by (x, y); otherwise push(p,
 * buf) with (x, y) at buf. */
void RAppendMergedPoint(const RGuest70 *g, uint32_t p, float x, float y, uint32_t buf, RCall8 push);
/* FUN_00264ca7: map h (deref to a record starting 'RMAP' = 0x524d4150), index i = (idx & 0xffff) - 1 and entry e = rec
 * + 0x1e * i; entry byte +0x5b & byte maskA == 0: outA = word rec + 0x18, outB = word e + 0x54, outC = byte maskB &
 * byte e + 0x5b << 24 | the three bytes at e + 0x58; error word = 0; returns 0; otherwise error word = 0x28d5 and
 * returns 0x28d5. Null outputs are skipped. */
uint32_t RMapEntryInfo(const RGuest70 *g, uint32_t idx, uint32_t h, uint32_t outA, uint32_t outB, uint32_t outC,
                       uint32_t maskA, uint32_t maskB, uint32_t errAddr, RCall8 deref);
/* FUN_00263f88: as above without outputs: ok: error word = 0, table = deref(word rec + 0x24): short table + 2 * idx - 2
 * negative: lookup(word e + 0x5c); else the packed value as RMapEntryInfo outC; failure: error word = 0x28d5 and
 * 0xffff. */
uint32_t RMapEntryValue(const RGuest70 *g, uint32_t idx, uint32_t h, uint32_t maskA, uint32_t maskB, uint32_t errAddr,
                        RCall8 deref, RCall8 lookup);
#endif
