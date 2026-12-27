#ifndef RPAGEOBJECT_H
#define RPAGEOBJECT_H
#include <stddef.h>
#include <stdint.h>

/* Data fields of the page-object family (RSoundPageObject 0x34b928, and the sibling
   RTextPageObject/RBitMapPageObject/RMoviePageObject which share the same ten slots). */
typedef struct RPageObject {
    uint32_t extent[2]; /* +0x20, +0x24 */
    void *data;         /* +0x28 owned copy of the payload */
    size_t dataSize;    /* +0x2c */
    void *owner;        /* +0x30 */
    uint32_t userValue; /* +0x40 */
} RPageObject;

/* FUN_000c1a6e: copies the payload; the size is kept only when the allocation worked. */
void RPageObjectSetData(RPageObject *o, const void *src, size_t size);
/* FUN_000c0b08: replaces the owner and returns the previous one. */
void *RPageObjectSetOwner(RPageObject *o, void *owner);
/* FUN_000c325a: stores an 8-byte extent. */
void RPageObjectSetExtent(RPageObject *o, const uint32_t extent[2]);
/* FUN_000c0ec4 / FUN_000c0ed2 / FUN_000c0adc */
void RPageObjectSetValue(RPageObject *o, uint32_t v);
uint32_t RPageObjectValue(const RPageObject *o);
size_t RPageObjectDataSize(const RPageObject *o);

/* RBitMapPageObject FUN_000c0c8c: the override at +0x54 wins over the base value at +0x50. */
int RPageObjectEffective(int base, int override_);
/* RBitMapPageObject FUN_000c0c54: stores the value at +0x50 and reports whether it changed
   (the original then calls virtual slot 0x2c to refresh). */
int RPageObjectUpdateIfChanged(int *field, int value);
/* RMoviePageObject FUN_000c0e24: stores the movie handle (+0x40) and returns the
   "has movie" flag the original writes to +0x16. */
uint16_t RPageObjectSetMovie(void **handleField, void *handle);
#endif
