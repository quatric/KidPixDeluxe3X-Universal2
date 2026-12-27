#ifndef RLEAF36_H
#define RLEAF36_H
#include <stdint.h>
#include <stddef.h>

/* Thirty-sixth batch: helpers for further groups of functions that share one body; the callee is passed in.
   The vector initialisers FUN_0016b73e, FUN_002741fa, FUN_000a4d80, FUN_000e22e4, FUN_00275362, FUN_00141400,
   FUN_00273820 are covered by RInitVectorN and the push_back variants FUN_0020a36a, FUN_0020e59c, FUN_0020ad80,
   FUN_00209e78, FUN_0021165e, FUN_0020f308 by RPushBackNoCheck. */

/* Float getters: FUN_002100c4, FUN_0020e2f2, FUN_00210168, FUN_00210fd6, FUN_00210072, FUN_00210116, FUN_00210020:
 * init(local, 0, k1, k2, 0) fills a 4 float scratch (k1 over the members: 4, 0xe, 2, 0, 5, 1, 0; k2: 0, 2, 0, 0, 0, 0,
 * 0), conv(obj, local) follows and local[0] is returned. */
float RFloatViaPair(void *obj, int k1, int k2, void (*init)(float *local, int a, int k1, int k2, int z),
                    void (*conv)(void *obj, float *local));
/* Wide-result forwards: FUN_0020ef70, FUN_0020d22e, FUN_002061ac, FUN_00213540, FUN_00212bae, FUN_00206e20,
 * FUN_0020db4c: returns the 32 bit result of f(a, b) (the wide result of the original carries unrelated register
 * contents in its upper half). */
uint32_t RForwardWide(uint32_t a, uint32_t b, uint32_t (*f)(uint32_t a, uint32_t b));
/* Ordered merge of two word ranges into out: FUN_00180d9b, FUN_001806f4, FUN_0018081b, FUN_001811a9, FUN_00180541,
 * FUN_001805ca: while both ranges are non-empty copies the word from the second range when less(second, first) holds,
 * else from the first; then appends the remainder of each. Returns the end of out. */
uint32_t *RMergeWords(const uint32_t *a, const uint32_t *aEnd, const uint32_t *b, const uint32_t *bEnd, uint32_t *out,
                      char (*less)(uint32_t second, uint32_t first));
/* Erase of a range of tree nodes: FUN_0020587e, FUN_0021319c, FUN_0020d3da, FUN_0021195c, FUN_0020d8ba, FUN_002127f4:
 * when first is the leftmost node and last the header runs clear(); otherwise for each node from first up to last runs
 * erase(node) after taking its successor with next(node). */
typedef struct RTreeNode {
    struct RTreeNode *up;
    struct RTreeNode *unused;
    struct RTreeNode *left;
    struct RTreeNode *right;
} RTreeNode;
void RTreeEraseRange(void *tree, RTreeNode *first, RTreeNode *last, RTreeNode *leftmost, RTreeNode *header,
                     RTreeNode *(*next)(RTreeNode *n), void (*erase)(void *tree, RTreeNode *n),
                     void (*clear)(void *tree));
/* Recursive node release: FUN_001b5b3c, FUN_001a001c, FUN_0018b4b4, FUN_0014d86e, FUN_00164642, FUN_000c8854: for each
 * node of the left chain releases its right subtree recursively, then frees the node with freeNode(node). */
void RTreeFreeNodes(RTreeNode *n, void (*freeNode)(RTreeNode *n));
/* Component open: FUN_00207bda, FUN_00206906, FUN_00206768, FUN_00207fb6, FUN_00204ec4: for an unopened instance (short
 * at +2 equal to -1) creates an object of size bytes with alloc, runs init(obj, instance), vcall(obj) and
 * store(instance, obj) and returns 0; otherwise returns fallback(). */
uint32_t ROpenComponent(const uint8_t *params, size_t size, void *(*alloc)(size_t n),
                        void (*init)(void *obj, uint32_t instance), void (*vcall)(void *obj),
                        void (*store)(uint32_t instance, void *obj), uint32_t (*fallback)(void));
/* Insert into a red-black tree: FUN_0026d868, FUN_001b004c, FUN_0026f41e, FUN_001b5bda, FUN_001a00ba: decides left =
 * hint != 0 or the parent is the header or key < parent key (word at +0x10), builds the node with make(tree, key),
 * rebalances with rebalance(left, node, parent) and counts it in the word at +0x14. */
uint8_t *RTreeInsertNode(uint8_t *tree, int hint, int parentIsHeader, uint32_t parentKey, uint32_t key,
                         uint8_t *(*make)(uint8_t *tree, uint32_t key), void (*rebalance)(int left, uint8_t *node));
/* Range check: FUN_0002bf9c, FUN_000c8b10, FUN_0027530e, FUN_00051ec6, FUN_0006211c: returns -1 (the original throws
 * out_of_range) when idx >= (end - begin) >> shift, else 0. Shifts 2 for four members and 1 for the last. */
int RRangeCheck(const uint8_t *begin, const uint8_t *end, size_t idx, unsigned shift);
/* Locked call: FUN_001fc3d0, FUN_001fc51a, FUN_001fc5bc, FUN_001fc472, FUN_001fc32e: runs lock(ctxAt, 0, 50000000, 0,
 * &flag) around do(owner, arg) and, when flag is set afterwards, release(ctxAt). */
void RLockedCall(void *ctxAt, uint32_t owner, uint32_t arg, void (*lock)(void *at, int a, int b, int c, char *flag),
                 void (*doIt)(uint32_t owner, uint32_t arg), void (*release)(void *at));
#endif
