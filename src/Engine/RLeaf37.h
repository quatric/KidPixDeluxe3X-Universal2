#ifndef RLEAF37_H
#define RLEAF37_H
#include <stdint.h>
#include <stddef.h>

/* Thirty-seventh batch: more groups of functions that share one body; the callee is passed in. The push_back members
 * FUN_0016a192, FUN_001d21da, FUN_00274c5c, FUN_0016dbfa, FUN_00098108 are covered by RPushBackStride and the lazy
 * creators FUN_000774bc, FUN_0017f0c8, FUN_00083876, FUN_0003405c by RLazyCreate. */

/* Destroy-all and free over a vector {begin, end}: FUN_00169662, FUN_0016d79a, FUN_000b6996, FUN_0016b810,
 * FUN_0016d35e: destroy(item) for each item of stride (0x18 or 0xc), then frees the block when set. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
} RVecSE2;
void RDestroyItemsFree(RVecSE2 *v, size_t stride, void (*destroy)(uint8_t *item), void (*release)(uint8_t *block));
/* Erase of a node range with an inline reset: FUN_0026f68e, FUN_0018b764, FUN_001b03a4, FUN_0014d8d6, FUN_001b5e4c:
 * when first is the leftmost node and last the header runs destroyAll(tree, root), resets leftmost, root, rightmost and
 * count; otherwise erases from first up to last. */
typedef struct {
    uint8_t pad[4];
    void *header;
    void *root;
    void *leftmost;
    void *rightmost;
    uint32_t count;
} RTreeHdr;
void RTreeEraseRangeReset(RTreeHdr *t, void *first, void *last, void *(*next)(void *n),
                          void (*erase)(RTreeHdr *t, void *n), void (*destroyAll)(RTreeHdr *t, void *root));
/* Copy-construct range: FUN_0020e052, FUN_002113bc, FUN_002095f8, FUN_0020ea54, FUN_0020a7ce: while next(&first, &last)
 * reports more runs copyOne(dst, first) advancing both by stride (strides 0x14, 8, 0x20, 3, 0x18); returns the final
 * dst. */
uint8_t *RCopyRangeBy(uint8_t *first, uint8_t *last, uint8_t *dst, size_t stride,
                      char (*next)(uint8_t **first, uint8_t **last), void (*copyOne)(uint8_t *dst, const uint8_t *src));
/* Foreign process check: FUN_0026ba0e, FUN_0026cb08, FUN_0026cade, FUN_0026b9e4: true when the word is neither 0 nor -1
 * and differs from getpid(). */
int RIsOtherPid(int v, int (*getpid_)(void));
/* Show hook: FUN_0004d4f8, FUN_00025a7c, FUN_001775a8, FUN_00051f18: runs a(obj + 0x48, flag); when b() is above 2 and
 * flag and the handle word are non-zero runs c(handle). */
void RShowHook(uint8_t *obj, int flag, uint32_t handleOff, void (*a)(uint8_t *at, int flag), int (*b)(void),
               void (*c)(uint32_t h));
/* Circular list clear: FUN_001537f3, FUN_001537a5, FUN_000d0c42, FUN_000b0e81: runs pre(&cursor, &first, tag) over the
 * nodes, frees every node after the sentinel with release(node) and links the sentinel to itself. */
typedef struct RLNode {
    struct RLNode *next;
    struct RLNode *prev;
} RLNode;
void RCircularListClear(RLNode *head, void (*pre)(RLNode **cursor, RLNode **first, const void *tag), const void *tag,
                        void (*release)(RLNode *n));
/* Factory with init: FUN_00185fcf, FUN_0018606a, FUN_001860d5, FUN_00185f64: obj = alloc(size); ctor(obj, a, b); on
 * non-null obj init(obj, c) and a non-zero result destroys the object (returns null). */
void *RCreateInit(size_t size, uint32_t a, uint32_t b, uint32_t c, void *(*alloc)(size_t n),
                  void (*ctor)(void *obj, uint32_t a, uint32_t b), short (*init)(void *obj, uint32_t c),
                  void (*destroy)(void *obj));
#endif
