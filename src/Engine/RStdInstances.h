#ifndef RSTDINSTANCES_H
#define RSTDINSTANCES_H
#include <stdint.h>
#include <stddef.h>

/* The std::vector helper instances the binary repeats for each element type; RLeaf6 has one implementation of each. */
enum {
    RSTD_ERASE4 = 1, /* erase one 4 byte element: memmove the tail down, shrink the end by 4 (FUN_00006044) */
    RSTD_COPYBACK4,  /* copy_backward of trivially copyable 4 byte elements: memmove to dstEnd - bytes (FUN_00015569) */
    RSTD_COPYBACK2,  /* the same for 2 byte elements (FUN_00061f68) */
    RSTD_DESTROY_BACK /* walk the end back to the begin calling a destructor on each 4 byte slot (FUN_00015478) */
};
typedef struct RStdInstance {
    uint32_t function;
    int kind;
} RStdInstance;
extern const RStdInstance kRStdInstances[];
extern const unsigned kRStdInstanceCount;

/* FUN_00006044 and its copies: erases the element at `pos` from the vector whose end pointer is *end; returns pos. */
void *RStdErase4(uint8_t **end, uint8_t *pos);
/* FUN_00015569 (4 byte), FUN_00061f68 (2 byte) and copies: moves [first, last) so that it ends at dstEnd; returns the
 * new start. `elem` is 4 or 2 (the byte count is rounded down to it). */
void *RStdCopyBackward(const void *first, const void *last, void *dstEnd, size_t elem);
/* FUN_00015478 and copies: calls `destroy` on each 4 byte slot from the end back to `*end == begin`, moving *end down;
 * returns destroy. */
typedef void (*RStdDestroyFn)(uint32_t value);
RStdDestroyFn RStdDestroyBackward(uint8_t **end, uint8_t *const *begin, RStdDestroyFn destroy);
#endif
