#ifndef RLEAF100_H
#define RLEAF100_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundredth batch: record chain copy, guarded assigns, button sync and chunk reader. Callees are RCall8, virtual calls
 * RVcall75 (slot = byte offset). */

/* FUN_000a4e2c: f(p + 4, q + 4); gg(p + 0x24, q + 0x24); then for k = 0..6 the word at +0x38 + 0x18 k and gg at +0x3c +
 * 0x18 k; word +0xe0; f(p + 0xe4, q + 0xe4); words +0x104..+0x114; shorts +0x118, +0x11a; returns p. */
uint32_t RCopyRecordChain(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg);
/* FUN_00271eee: q or r null: word p + 0x1c = 0x27a7; else when slot 0x20(q) is 0 twice: a = slot 0xc(q), b = slot
 * 0xc(r); slot 8(q, r) when they differ; word p + 0x1c = 0, 0; else 0x27a8. */
uint32_t RAssignIfDifferent(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t r, RVcall75 vc);
/* FUN_000e2a76: info = f(global); b = (get(global) == 1 and info and short info is 1 or 3); h(word +0x54 + slot 0x58(p,
 * 0x4741) * 0xb8, b); slot 0x90(p, b ? short +0x1a6 : -0x80, 2); the same h for 0x473e. */
void RSyncButtons(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 get, RCall8 h, RVcall75 vc);
/* FUN_001012fe: 0x29ff unless word +0x34 and i = f(it); s = gg(i, word (word +0x40)); 0: h(i, optional +4) then k(i,
 * optional +8); returns s. */
int RApplyOptionalValues(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_0024ae3c: n == 0: word (get()) = 0, 0; a == 0: file f: fseek(f, off + base, 0) and fread(buf, 1, n, f); failure:
 * word (get()) = 0xffffffd9; no file: 0xffffffff; else memmove(buf, a + off, n); returns the stored code. */
uint32_t RReadChunk(const RGuest70 *g, uint32_t a, uint32_t file, uint32_t base, uint32_t buf, uint32_t n, uint32_t off,
                    RCall8 get, RCall8 fseekf, RCall8 freadf, RCall8 movef);
#endif
