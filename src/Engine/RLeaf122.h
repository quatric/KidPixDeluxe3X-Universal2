#ifndef RLEAF122_H
#define RLEAF122_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf117.h"

/* Hundred-and-twenty-second batch: a strided byte scale, a counted record writer and two affine matrix multipliers. */

typedef void (*RMultMatrix122)(const double m[16]);

/* FUN_00212348: s = scale(a, b); n records (three words from p + 4: stride, length, data) with length and data set: for
 * each lane i < stride the bytes data + i + k * stride (k running to length / ... until data + length + i, stepping
 * four strides at a time) become (signed char)(int)((float)(int)(signed char)byte * s). */
void RScaleBytes(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RFloat2_117 scale);
/* FUN_0024ffde: rec null: put8(p, 8, 0) result. Otherwise the count short (< 0xff: one byte; else 0xff, put 1, then the
 * short, 2 units) is put, then for each of the count entries (six bytes at rec + 2 + 6 * i): put 2 units of the short,
 * then put1ce(p, entry + 2, 2 < n). Returns word p + 4 unless the null case. */
uint32_t RPutRecordsC(const RGuest70 *g, uint32_t p, uint32_t rec, int32_t n, uint32_t scratch, RCall8 put, RCall8 put8,
                      RCall8 put1ce);
/* FUN_0025dbb2: the 4x4 matrix (a, b, 0, 0, c, d, 0, 0, 0, 0, 1, 0, e, f, 0, 1) of the six floats goes to mult. */
void RMultAffine(float a, float b, float c, float d, float e, float f, RMultMatrix122 mult);
/* FUN_0025dc4e: as RMultAffine with a, b, c, d the 16.16 fixed values (times 1.52587890625e-05) and e, f plain
 * integers. */
void RMultAffineFixed(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, RMultMatrix122 mult);
#endif
