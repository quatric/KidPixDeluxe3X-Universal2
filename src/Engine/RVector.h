#ifndef RVECTOR_H
#define RVECTOR_H
#include <stdint.h>
#include "RLeaf70.h"

/* std::vector<T>::_M_insert_aux as linked into the original (77 instances, one per element type), generated table plus
 * one implementation over a guest vector {begin, end, capacity}. */
#define RVECTOR_MAX_ELEM 128
typedef struct RVectorInstance {
    uint32_t address, elemSize, maxSize;
} RVectorInstance;
extern const RVectorInstance kRVectorInstances[];
extern const unsigned kRVectorInstanceCount;
/* The element size of the instance at `address`, 0 when it is not one. */
uint32_t RVectorSizeFor(uint32_t address);
typedef uint32_t (*RVectorAlloc)(uint32_t elements);
typedef void (*RVectorFree)(uint32_t p);
/* Inserts the element at `value` before `pos` in the vector at `vec`: shifts the tail up when there is room, else
 * reallocates to twice the size (one element when empty) and moves the parts around the new element; returns 1 for the
 * length error (size already at the maximum), else 0. */
int RVectorInsertAux(const RGuest70 *g, uint32_t vec, uint32_t pos, uint32_t value, uint32_t size, RVectorAlloc alloc,
                     RVectorFree release);
#endif
