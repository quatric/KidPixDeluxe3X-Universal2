#ifndef RLEAF147_H
#define RLEAF147_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf146.h"

/* Hundred-and-forty-seventh batch: the narrower siblings of the record scaling walk. */

/* FUN_002121ea (shift 2, unit 4) and FUN_0021229a (shift 1, unit 2): as RScaleRecords (FUN_0021213a: shift 3, unit 8)
 * with the size word >> shift as the unit count and the pointers advanced by 1 << shift bytes. */
void RScaleRecordsShift(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t shift, RDouble2_118 get,
                        RApply146 apply);
#endif
