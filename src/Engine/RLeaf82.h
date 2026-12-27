#ifndef RLEAF82_H
#define RLEAF82_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eighty-second batch: destructors, constructors and forwarding helpers of the 0x1db000-0x1f0000 audio and registry
 * classes. Callees are RCall8; virtual calls use RVcall75; globals are guest addresses. */

/* FUN_001db004 (vptr 0x358468): store vptr; when word 8 is set array-delete it; sub(obj + 0x28); base(obj);
 * delete(obj). */
void RDtorArrayMember(const RGuest70 *g, uint32_t obj, RCall8 arrdel, RCall8 sub, RCall8 base, RCall8 del);
/* FUN_001dcc78: n = byte +0x18 * 5 + 0x19; q = alloc(n); when q is set copy(q, p, n); returns q or 0. */
uint32_t RDupTagRecord(const RGuest70 *g, uint32_t p, RCall8 alloc, RCall8 copy);
/* FUN_001e055e: when fd (word +8) is open: r = flock(fd, 0xc); close(fd); fd = -1; when r is not -1 unlink(word +0) and
 * clear byte +4; returns byte +4 ^ 1. */
uint32_t RReleaseLockFile(const RGuest70 *g, uint32_t obj, RCall8 flock_, RCall8 close_, RCall8 unlink_);
/* FUN_001e35b6: call(word +4, 0xffffffff, 0xff, 0x2a2a2a2a, obj + 0x10). */
void RRemoveDeviceListener(const RGuest70 *g, uint32_t obj, RCall8 call);
/* FUN_001e40f0: the byte result of call(single() + 0x28). */
uint8_t RSingletonFlagAt28(RCall8 single, RCall8 call);
/* FUN_001e536e (global 0x37ab9c, size 0x54, name "GlobalGuardForQuickTime"): create once with ctor(p, name). */
uint32_t RLazyNamedGuard(const RGuest70 *g, uint32_t global, uint32_t name, RCall8 alloc, RCall8 ctor);
/* FUN_001e6440: word 0xa8 = v; slot 0x1c; clear words 0xc8 and 0xcc; slot 0x14(obj + 0xc8, obj + 0xcc); clear 0xcc;
 * call(obj, word 0xc8 / word 0x5c) unsigned. */
void RRecomputeBuffers(const RGuest70 *g, uint32_t obj, uint32_t v, RCall8 call, RVcall75 vc);
/* FUN_001e6dce (vptr 0x358aa8): store vptr; when word 0x34 is set free it and zero words 0x34-0x3c; base(obj);
 * delete(obj). */
void RDtorFreeBuffer(const RGuest70 *g, uint32_t obj, RCall8 free_, RCall8 base, RCall8 del);
/* FUN_001e863e (vptr 0x358c68): store vptr; call(word 0xd4), call(word 0xd8); slot 4 of word 0xdc when set; base(obj);
 * delete(obj). */
void RDtorThreeMembers(const RGuest70 *g, uint32_t obj, RCall8 call, RCall8 base, RCall8 del, RVcall75 vc);
/* FUN_001e94d6 (vptrs 0x358d28 / 0x358e18): base(obj, a, 1, 1, 0); store vptrs at +0 / +8; sub(obj + 0xec); clear byte
 * +0x308. */
void RCtorAudioUnit(const RGuest70 *g, uint32_t obj, uint32_t a, RCall8 base, RCall8 sub);
/* FUN_001eae78 (vptrs 0x358e88, 0x358f7c, 0x358f90): base(obj, a, 1, 0, name); stores at +0, +8, +0x180; word 0x1a4 =
 * 0. */
void RCtorFileInput(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t name, RCall8 base);
/* FUN_001e9a18: i = a(obj, 0); u = b(obj + 0xec, p2, p3, p4); c(d(i + 0x5c), u) ordering as in the original; returns 0.
 */
uint32_t RForwardComposite(uint32_t obj, uint32_t p2, uint32_t p3, uint32_t p4, RCall8 a, RCall8 b, RCall8 c, RCall8 d);
/* FUN_001eafce: 0 when word +0x1a4 is 0, else a new 100-byte object ctor(p, obj, word +0x1a4). */
uint32_t RNewIfSource(const RGuest70 *g, uint32_t obj, RCall8 alloc, RCall8 ctor);
/* FUN_001ec602: a(obj + 8, p); b(get(), word p); c(get(), word p, obj + 0x18, 0); returns 0. */
uint32_t RForwardPair(const RGuest70 *g, uint32_t obj, uint32_t p, RCall8 a, RCall8 get, RCall8 b, RCall8 c);
/* FUN_001edd9a: r = a(obj); u = b(obj, 0, 0); when word +0x128 is 0 store c(u); returns r. */
uint32_t RFillMissingMember(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b, RCall8 c);
/* FUN_001ee55c: r = a(obj); u = b(obj, 2, 0); c(obj + 0x128, u); returns r. */
uint32_t RStoreMember128(uint32_t obj, RCall8 a, RCall8 b, RCall8 c);
/* FUN_001ef14e: f(word e8) then f(word f8) (globals 0x37abf8 and 0x37abe8). */
void RReleaseTwoGlobals(const RGuest70 *g, uint32_t first, uint32_t second, RCall8 f);
/* FUN_001ef590: when byte +0xd is 0: i = slot 0x14; when 0 set the byte and call slot 0xbc; returns i. */
int RInitOnce(const RGuest70 *g, uint32_t obj, RVcall75 vc);
/* FUN_001efc58: u = a(p1, p3); b(u, p4, p5); c(p1, p2, 1, p3); returns 0. */
uint32_t RForwardAfter(uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, RCall8 a, RCall8 b, RCall8 c);
#endif
