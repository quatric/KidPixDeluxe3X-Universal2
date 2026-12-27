#ifndef RLEAF40_H
#define RLEAF40_H
#include <stdint.h>
#include <stddef.h>

/* Fortieth batch: shared-body pairs; the callee is passed in and the per-member constants are noted. */

/* Vector reserve with per-item destroy: FUN_001d22b6, FUN_00169f16: for n above max returns -1; when the capacity (in
 * items of stride) is below n allocates with relocate(vec, n, begin, end), runs destroy on every old item, frees the
 * old block and sets begin, end (same used length) and cap = begin + n * stride. Strides 0xc (limit 0x15555555) and
 * 0x18 (0xaaaaaaa). */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVecD;
int RVectorReserveDestroy(RVecD *v, size_t n, size_t stride, size_t max,
                          uint8_t *(*relocate)(RVecD *v, size_t n, uint8_t *b, uint8_t *e),
                          void (*destroy)(uint8_t *item), void (*release)(uint8_t *block));
/* String buffer set: FUN_0007f63e, FUN_0007f6a6: when the capacity word is below strlen(s) frees the buffer, sets
 * capacity = strlen + 1 and allocates; then copies s. Offsets of the capacity and pointer words: 0x558, 0x554 and
 * 0x550, 0x54c. */
typedef struct {
    char *data;
    size_t cap;
} RStrBuf;
void RSetStringBuf(RStrBuf *b, const char *s, void (*release)(char *p), char *(*alloc)(size_t n));
/* Tree copy-assign: FUN_002063de, FUN_0020f0a8: for a different source clears the destination with clear(dst); a
 * non-empty source root is copied with copyTree(dst, srcRoot, header), then leftmost and rightmost are found by walking
 * left and right children and the count is copied. */
typedef struct RTNode {
    void *a;
    void *b;
    struct RTNode *left;
    struct RTNode *right;
} RTNode;
typedef struct {
    uint8_t pad[4];
    uint8_t header[4];
    RTNode *root;
    RTNode *leftmost;
    RTNode *rightmost;
    uint32_t count;
} RTreeBox;
RTreeBox *RTreeAssign(RTreeBox *dst, const RTreeBox *src, void (*clear)(RTreeBox *dst),
                      RTNode *(*copyTree)(RTreeBox *dst, RTNode *srcRoot, void *header));
/* Notify and store: FUN_001020ae, FUN_00102008: when the short at +0x38 and the word at +0x34 are non-zero runs
 * notify(word, v); stores v at +0x20 (second member +0x24). */
void RNotifyThenStore(uint8_t *obj, size_t storeOff, uint32_t v, void (*notify)(uint32_t h, uint32_t v));
/* Factory with a field: FUN_0021b239, FUN_0021b91a: null for a zero first argument; else allocates 100 bytes, runs
 * ctor(obj, p), stores the vtable word at +0 and the first argument at +0x60 (word index 0x18). */
void *RCreateWithField(uint32_t p1, uint32_t p2, void *(*alloc)(size_t n), void (*ctor)(void *obj, uint32_t p),
                       uint32_t vtableWord);
/* Copy of a 0xc byte item vector: FUN_00141460, FUN_0018a10c: init(dst, n, src) with n the item count, then dst->end =
 * copy(src->begin, src->end, dst->begin). */
void RCopyVectorInit(RVecD *dst, const RVecD *src, size_t stride, void (*init)(RVecD *dst, size_t n, const RVecD *src),
                     uint8_t *(*copy)(const uint8_t *b, const uint8_t *e, uint8_t *to));
/* Rounded reallocation: FUN_00206fc4, FUN_00207428: n is rounded down to a multiple of 8; when it differs from the
 * capacity word at +0x1c stores it and reallocates the block slot (the pointer at +0x18) to n * 4 bytes. */
void RResizeBlock8(uint8_t *obj, void **block, uint32_t n, void *(*realloc_)(void *p, size_t bytes));
/* Cache by key: FUN_001d7ede, FUN_001d7f22: a null key clears the cached slot; a key whose first word differs from the
 * cached object's first word (or an empty cache) replaces the slot with make(owner, key, aux). */
void RCacheByKeyWord(uint32_t **slot, const uint32_t *key, uint32_t aux,
                     uint32_t *(*make)(const uint32_t *key, uint32_t aux));
/* Global word or zero: FUN_0015b198, FUN_0015b184: the word at off of the global block, or 0 when the block is missing
 * (offsets 0x44 and 0x48). */
uint32_t RGlobalWordOrZero(const uint8_t *global, size_t off);
/* Split shorts call: FUN_002452a4, FUN_0021e206: runs call(word at +0x18, low short of p, high short of p) then tail().
 */
void RSplitShortsCall(const uint8_t *obj, uint32_t p, void (*call)(uint32_t h, int lo, int hi), void (*tail)(void));
/* Two words of a block: FUN_00163175, FUN_0015eab5: runs call(word at +0x3a, word at +0x3e) of the block. */
void RTwoWordsOf(const uint8_t *block, void (*call)(uint32_t a, uint32_t b));
/* Flush when set: FUN_002607e2, FUN_002607fa: runs flush(word at +0x30) when that word is set. */
void RIfWord30(const uint8_t *obj, void (*flush)(uint32_t h));
#endif
