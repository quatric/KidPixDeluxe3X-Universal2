#ifndef RDUP_H
#define RDUP_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf5.h"

/* Functions that the binary repeats once per template instance; the table in RDupTable.c lists the copies of each kind.
 */
enum {
    RDUP_VEC4_PUSH = 1,   /* std::vector<4 byte>::push_back, e.g. FUN_00182992: RVec4Push */
    RDUP_TREE_ERASE,      /* std::_Rb_tree::_M_erase, e.g. FUN_0021274e: RTreeErase */
    RDUP_PEN_SIZE_1,      /* pen size from the tool's size field with default 1, e.g. FUN_0012bccc: RPenSize(v, 1) */
    RDUP_PEN_SIZE_5,      /* the same with default 5, e.g. FUN_001241a8: RPenSize(v, 5) */
    RDUP_FIELD4,          /* returns the word at +4 of an object, e.g. FUN_001aeffe: RField4 */
    RDUP_ADD16,           /* returns the object address + 0x10, e.g. FUN_0020555a: RAdd16 */
    RDUP_NODE_ASSIGN,     /* allocates a list node and stores a value at +8, e.g. FUN_001d76aa: RNodeAssign */
    RDUP_MAP_INIT,        /* std::map header initialisation, e.g. FUN_002028a2: RMapInit */
    RDUP_FIELD8,          /* returns the word at +8 (FUN_001b35ec) */
    RDUP_FIELD12,         /* returns the word at +0xc (FUN_001b35c8) */
    RDUP_DEREF,           /* returns *p (FUN_00256be2) */
    RDUP_SHORT48,         /* returns the short at +0x48 (FUN_000192dc) */
    RDUP_GLOBAL_SET,      /* returns whether a global is non-zero (FUN_0016fa1a) */
    RDUP_WORD_DISTANCE,   /* (*a - *b) >> 2: size of a vector of words (FUN_0020b2ce) */
    RDUP_ITER_NE,         /* *a != *b (FUN_002031dc) */
    RDUP_ITER_EQ,         /* *a == *b (FUN_002082a4) */
    RDUP_COPY_8_C,        /* *(p + 0xc) = *(p + 8) (FUN_0016ea44) */
    RDUP_SET_14,          /* *(p + 0x14) = v (FUN_0016ea36) */
    RDUP_LOWER_BOUND,     /* std::map::lower_bound on an unsigned key (FUN_0020cd60) */
    RDUP_UPPER_BOUND,     /* std::map::upper_bound (FUN_002055a4) */
    RDUP_TREE_FIND,       /* std::map::find (FUN_0020ce4e) */
    RDUP_TREE_SUBSCRIPT,  /* std::map::operator[] (FUN_001b0278) */
    RDUP_KIND_OF,         /* class name check: equal to the class's own name, else asks the base (FUN_00240f8e) */
    RDUP_LIST_REMOVE_ALL, /* std::list::remove (FUN_00272a24) */
    RDUP_COLOR_SWIZZLE,   /* byte order change of a pixel around a per-pixel hook (FUN_0001c652) */
    RDUP_GRID_DRIVER,     /* the row by row driver of the pixel effect tools (FUN_0001a19e, FUN_0001b6a0) */
    RDUP_SORT_HEAP        /* std::sort_heap loop (FUN_0018fd86) */
};
typedef struct RDupEntry {
    uint32_t function;
    int kind;
} RDupEntry;
extern const RDupEntry kRDupTable[];
extern const unsigned kRDupCount;

/* The tree node of std::_Rb_tree: colour/parent words, left (+8), right (+0xc). */
typedef struct RTreeNode {
    uint32_t color;
    struct RTreeNode *parent, *left, *right;
} RTreeNode;
/* FUN_0021274e: frees the subtree under `node`: right subtree recursively, left one by looping, `freeNode` on each. */
void RTreeErase(RTreeNode *node, void (*freeNode)(RTreeNode *n));
/* FUN_001aeffe: the word at +4. */
uint32_t RField4(const uint32_t *obj);
/* FUN_0020555a: obj + 0x10. */
uint8_t *RAdd16(uint8_t *obj);
/* FUN_001d76aa: when the node was allocated (allocation result != -8 in the original, i.e. non-NULL here) stores
 * `value` at +8; returns the node. */
uint32_t *RNodeAssign(uint32_t *node, uint32_t value);
/* FUN_002028a2: an empty std::map header: size 0, root 0, leftmost and rightmost point at the header itself. */
typedef struct RMapHeader {
    uint32_t pad[1];
    uint32_t root;
    uint32_t size0;
    void *leftmost, *rightmost;
    uint32_t aux;
} RMapHeader;
void RMapInit(RMapHeader *m);

/* Further members of the table (all take the object as `p`, a pointer to its 32 bit words): */
uint32_t RField8(const uint32_t *p);
uint32_t RField12(const uint32_t *p);
uint32_t RDeref(const uint32_t *p);
int16_t RShort48(const uint8_t *p);
int RWordDistance(const uint8_t *a, const uint8_t *b);
int RIterNe(const void *const *a, const void *const *b);
int RIterEq(const void *const *a, const void *const *b);
void RCopy8To12(uint32_t *p);
void RSet14(uint32_t *p, uint32_t v);
/* Tree lookups over RTreeNode with the unsigned key at +0x10 (as `key`); `header` is the sentinel (its left/root is
 * node 1). Return the node, or the header when there is none. */
typedef struct RKeyNode {
    uint32_t color;
    struct RKeyNode *parent, *left, *right;
    uint32_t key;
} RKeyNode;
RKeyNode *RTreeLowerBound(RKeyNode *header, uint32_t key);
RKeyNode *RTreeUpperBound(RKeyNode *header, uint32_t key);
RKeyNode *RTreeFind(RKeyNode *header, uint32_t key);
/* FUN_00240f8e: true when `name` equals `own`, else the answer of `base`. */
int RKindOf(const char *own, const char *name, int (*base)(void *ctx), void *ctx);
/* FUN_00272a24: removes every node of the circular list whose value (word 2) equals *key through `erase`. */
typedef struct RListNode {
    struct RListNode *next, *prev;
    uint32_t value;
} RListNode;
void RListRemoveAll(RListNode *head, const uint32_t *key, void (*erase)(RListNode *head, RListNode *node));
/* FUN_0001c652: the block at +0x1f4 (12 bytes: b0 b1 b2 pad | word | word) is filled from the big endian pixel at *px,
   `hook` runs, then the pixel is rebuilt as b2 << 24 | b1 << 16 | b0 << 8 | 0xff and written back. */
void RColorSwizzle(uint32_t *px, uint8_t block[12], void (*hook)(void *ctx), void *ctx);
/* FUN_0001a19e: for `rows` rows of `cols` cells: both cursors start at the row bases, `cell` runs for each cell
 * (cursors move 4 bytes), the bases move on by their strides. */
typedef struct RGridCursor {
    intptr_t a, b;
} RGridCursor;
void RGridDrive(RGridCursor *cur, intptr_t baseA, intptr_t baseB, intptr_t strideA, intptr_t strideB, uint16_t rows,
                uint16_t cols, void (*cell)(void *ctx, RGridCursor *cur), void *ctx);
/* FUN_0018fd86: std::sort_heap: while more than one element is left calls pop(begin, end) and moves end down by one
 * element. */
void RSortHeap(int begin, int end, void (*pop)(void *ctx, int begin, int end), void *ctx);
#endif
