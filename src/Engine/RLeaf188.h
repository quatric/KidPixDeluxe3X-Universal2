#ifndef RLEAF188_H
#define RLEAF188_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-eighty-eighth batch: two affine transform builders that turn six fixed-point words into a 3x3 double
 * matrix, invert it and multiply by a constant matrix. */

/* FUN_0025cfd8: in = six words (words 0 / 2 and 1 / 3 are 16.16 fixed values, words 4 / 5 plain integers); the matrix
 * at scratch is the nine doubles (w0 / 65536, w2 / 65536, w4, w1 / 65536, w3 / 65536, w5, 0, 0, 1); inv =
 * invert(scratch + 0x80, scratch), the product mul(scratch + 0x100, constMat, scratch + 0x80) is stored in out as
 * doubles r0 at +0, r1 at +8, zero words at +0x10 / +0x14, r2 at +0x18, r3 at +0x20, r4 at +0x28, zero words at +0x30 /
 * +0x34 and r5 at +0x38. */
void RBuildFixedMatrix(const RGuest70 *g, uint32_t out, uint32_t in, uint32_t constMat, uint32_t scratch, RCall8 invert,
                       RCall8 mul);
/* FUN_0025d0fe: the same with a scale: before the matrix is built the doubles at constMat + 0 and constMat + 0x20 are
 * set to 1.0 / (double)p3 and 1.0 / (double)p4 (the constant matrix holds the zoom), and the last matrix row is (0, 0,
 * 1) written as a double at +0x40. */
void RBuildScaledMatrix(const RGuest70 *g, uint32_t out, uint32_t in, uint16_t p3, uint16_t p4, uint32_t constMat,
                        uint32_t scratch, RCall8 invert, RCall8 mul);
#endif
