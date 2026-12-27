#ifndef RLEAF155_H
#define RLEAF155_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"
#include "RLeaf151.h"

/* Hundred-and-fifty-fifth batch: a float property setter with kind-dependent rounding and the default font list lookup.
 * Stack locals are scratch guest addresses. */

typedef uint32_t (*RFloatApply155)(uint32_t p1, uint32_t kind, uint32_t p3, uint32_t p4, float f, uint32_t p6);
typedef void (*RSetIdxFloat155)(uint32_t p1, uint32_t idx, float f);
typedef double (*RGetIdx155)(uint32_t p1, uint32_t idx);

/* FUN_001ee5aa: kinds 0, 1, 4 and 5 (and 2 after setting bit 1 of word p1 + 0x154 when f differs from get(p1, 2)) round
 * the clamped unsigned f to (u & 0xfff0) + (u >> 16) * 65536; kind 3 and kinds above 5 leave it; r = apply(p1, kind,
 * p3, p4, f, p6); on 0 a kind 0 that raises or a kind 1 that lowers get(p1, 2) stores it with set(p1, 2, f); returns r.
 */
uint32_t RSetRoundedFloat(const RGuest70 *g, uint32_t p1, uint32_t kind, uint32_t p3, uint32_t p4, float f, uint32_t p6,
                          RGetIdx155 get, RFloatApply155 apply, RSetIdxFloat155 set);
/* FUN_00169046: when out is set: prep(p1); the three candidate names (default name from getDefault(defTok), then two
 * fixed ones) are looked up at scratch + 0 / + 4 / + 8 with find(word p1 + 0x48, word p1 + 0x4c, name address, cmpTok)
 * until a non-empty range gives build(p1, index) (the 12-byte entry index of the range start); a held default name is
 * released; out takes array(0, scratch + 12, 1, cbs) of the entry or 0. */
void RDefaultFontList(const RGuest70 *g, uint32_t p1, uint32_t out, uint32_t defTok, uint32_t nameB, uint32_t nameC,
                      uint32_t cmpTok, uint32_t cbs, uint32_t scratch, RCall8 prep, RCall8 getDefault,
                      RCallPair151 find, RCall8 build, RCall8 release, RCall8 array);
#endif
