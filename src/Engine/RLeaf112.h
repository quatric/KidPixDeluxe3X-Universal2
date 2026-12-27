#ifndef RLEAF112_H
#define RLEAF112_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf109.h"
#include "RLeaf111.h"

/* Hundred-and-twelfth batch: a countdown step from x87 floats, a ratio resync, an interval record constructor and a
 * quadratic Bezier sampler. */

/* FUN_0020b39c: u = RDoubleToU32((double)getF(p) * ((double)vf(p, 0x98) + (double)vf(p, 0x9c))); flags & 0x10 clear:
 * byte p + 0x100 = 1, returns 0; else byte p + 0x100 set: word p + 0xfc = u, byte p + 0x100 = 0; word p + 0xfc < 1:
 * returns 1; word p + 0xfc -= n; returns 0. */
uint32_t RCountdownStep(const RGuest70 *g, uint32_t p, uint8_t flags, int32_t n, RFloatCall111 getF, RFloatVcall111 vf);
/* FUN_0021c994: o = word p + 0x3c, i = word (word o - 0xc); r1 = (float)(double o + i + 100 / double o + i + 0x3c), r2
 * = (float)(inverse); when r1 != float p + 0x48 (or NaN) or r2 != float p + 0x4c: the five values get[k](o) are read,
 * each with float p + 0x4c as it stands after that read; p + 0x48 = r1, p + 0x4c = r2; set[k](o, value * factor_k *
 * float p + 0x48). */
void RResyncRatios(const RGuest70 *g, uint32_t p, RFloatCall111 get[5], RCall8 set[5]);
/* FUN_001e6512: vptr = vt; ten words of a at +0x44, ten words of b at +0x6c; byte +0x94 = chk(a, b) ^ 1; double +0x98 =
 * a / b (doubles at a and b), word +0xa8 = 0, double +0xa0 = b / a, byte +0xbc = 1, word +0xc0 = 0, eight bytes +0xac
 * and +0xb4 = 0, word +0xc4 = 0x7f, +0xc8 = +0xcc = 0, byte +0xd0 = same(a, b). */
void RInitRateRecord(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t a, uint32_t b,
                     uint32_t (*chk)(uint32_t a, uint32_t b), uint32_t (*same)(uint32_t a, uint32_t b));
/* FUN_00262434: three control points (pairs of ints at in, eight bytes each) and n samples: for j in 0..n-1 with t = j
 * / (n - 1): x, y = sum over k = 0..2 of in[k] * C(2, k) * (1 - t)^(2 - k) * t^k; out pair j = ((int)x, (int)y). */
void RSampleBezier(const RGuest70 *g, uint32_t in, uint32_t out, int32_t n);
#endif
