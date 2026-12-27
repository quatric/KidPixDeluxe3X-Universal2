#ifndef RINPUTREGISTRY_H
#define RINPUTREGISTRY_H
#include <stddef.h>

/* RInputObject (vtable 0x34a128) keeps every live instance in one global vector
   (0x3717f4..0x3717f8). Registering stores the priority/owner word at +4 and, when the
   object is not yet present, inserts it at the FRONT, so the newest object is asked first
   (FUN_00075774). Unregistering finds it by linear search and erases it (FUN_000757d6). */
typedef struct {
    void **items;
    size_t count, capacity;
} RInputRegistry;

void RInputRegistryInit(RInputRegistry *r);
void RInputRegistryFree(RInputRegistry *r);
int RInputRegistryFind(const RInputRegistry *r, void *obj); /* index or -1 */
int RInputRegister(RInputRegistry *r, void *obj);           /* 1 if inserted, 0 if already there */
int RInputUnregister(RInputRegistry *r, void *obj);         /* 1 if removed */

/* The seven default virtual handlers (slots 0x14..0x2c) all return 0 (not handled); slots
   0x8..0x10 do nothing. */
static inline int RInputDefaultHandler(void)
{
    return 0;
}
#endif
