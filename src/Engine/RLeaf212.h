#ifndef RLEAF212_H
#define RLEAF212_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-twelfth batch: the two point-feeding steps of the curve flattener. Points are 8-byte guest records
 * (float x, float y); the working list is the vector at self + 8 (begin +8, end +0xc), the result list a vector at out
 * (begin word +0, end word +4); push(vecAddr, pointAddr) appends a point. Floats travel as bit patterns. */

/* FUN_0016de0c: A = (ax, ay) and B = (bx, by) are written to scratchA / scratchB. A point near the flattening line (|ay
 * - lineY(self)| < 2) flushes the working list into out with A and B; otherwise A joins the working list (for an empty
 * list the last point of out is carried over first, then B follows) and from three points on the turn measure ((C - B)
 * x (B - A) ...) divided by both edge lengths (edgeLen) decides whether to keep going (0 <= measure < float at self +
 * 0x14) or to flush the middle point with B and clear the working list. */
void RFlattenFeedA(const RGuest70 *g, uint32_t self, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t out,
                   uint32_t scratchA, uint32_t scratchB, RCall8 push, float (*lineY)(uint32_t self),
                   float (*edgeLen)(uint32_t self, float x1, float y1, float x2, float y2));
/* FUN_0016ebc6: seeds the working list from out when it is empty, puts A in an empty out list, then compares A against
 * every working point P_k (k >= 1) with dist(self, P0, A, P_k) > threshold (float at self + 0x14): the first such
 * point, or a point within 2 of the line, flushes the last working point and B into out; when no point matches A joins
 * the working list. */
void RFlattenFeedB(const RGuest70 *g, uint32_t self, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t out,
                   uint32_t scratchA, uint32_t scratchB, RCall8 push, float (*lineY)(uint32_t self),
                   float (*dist)(uint32_t self, float x0, float y0, float ax, float ay, float x1, float y1));
#endif
