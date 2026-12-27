#ifndef RLEAF167_H
#define RLEAF167_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"

/* Hundred-and-sixty-seventh batch: a scan-line edge record insert and a frame grid layout. Allocation, list inserts and
 * message sends are RCall8 / RDoubleCall111 callbacks. */

/* FUN_0012fa44: for two points (shorts x at +0, y at +2) with differing y: alloc(0x14) an edge record (words: lower-end
 * y... top y [0] = larger y, [1] = x of the upper point, [2] = dx (negated when dy < 0), [3] = |dy|, [4] = |dy|), then
 * find in the sorted bucket list at table + 4 (nodes: next word +0, bucket pointer word +8, bucket y word +0xc) the
 * first bucket not below the smaller y; when missing or different alloc(0x10) a bucket (words +4 / +8 point at +4, +0 =
 * bucketVtable, +0xc = y) and insertBucket(sentinel, node, &bucket); finally appendEdge(bucket + 4, bucket + 4, &edge).
 * scratch holds the two stack words (bucket at scratch, edge at scratch + 4). */
void RAddScanEdge(const RGuest70 *g, uint32_t table, uint32_t p1, uint32_t p2, uint32_t bucketVtable, uint32_t scratch,
                  RCall8 alloc, RCall8 insertBucket, RCall8 appendEdge);
/* FUN_001b219a (RFrameCollectionView layout; _dataSource at +80): cols = (uint)(width of the frame, floats at frame +
 * 8, divided by frameItemWidth), clamped at 0 (a zero count lays nothing out; the original would divide by zero); for
 * every item of the data source (count(ds), item(ds, i)): setFrame(item, x = i % cols * w, y = i / cols * h, w, h) as
 * float bit patterns with w = widthF(self), h = heightF(self). */
void RFrameGridLayout(const RGuest70 *g, uint32_t self, uint32_t scratch, RCall8 frame, RDoubleCall111 widthF,
                      RDoubleCall111 heightF, RCall8 count, RCall8 item, RCall8 setFrame);
#endif
