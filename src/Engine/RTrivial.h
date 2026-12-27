#ifndef RTRIVIAL_H
#define RTRIVIAL_H
#include <stdint.h>
#include <stddef.h>
#include "RObjcAccessors.h"

/* Trivial accessors tabled by tools/gen_trivial_tables.py: global variable getters, address getters and setters;
 * vtable-pointer initialisers; and Objective-C methods that forward to a callee or a vtable slot of one instance
 * variable. */
typedef struct RGlobalAccessor {
    uint32_t address, data;
    int kind, width;
} RGlobalAccessor;
enum { RGLOBAL_GET = 0, RGLOBAL_ADDRESS = 1, RGLOBAL_SET = 2 };
extern const RGlobalAccessor kRGlobalAccessors[];
extern const unsigned kRGlobalAccessorCount;
typedef struct RVptrInit {
    uint32_t address, vtable;
    int copiesArg;
} RVptrInit;
extern const RVptrInit kRVptrInits[];
extern const unsigned kRVptrInitCount;
typedef struct RForwardAccessor {
    uint32_t address;
    const char *ivar;
    uint32_t callee;
    int isSlot, hasArg, returns;
} RForwardAccessor;
extern const RForwardAccessor kRForwardAccessors[];
extern const unsigned kRForwardAccessorCount;

/* Property bag keyed by an arbitrary string, used for the globals (keyed by the 8 digit hex of the data address). */
uint32_t RPropGetKey(const RPropBag *bag, const char *key);
void RPropSetKey(RPropBag *bag, const char *key, uint32_t v);
/* The accessor at `address`: a getter returns the stored value cut to its width, an address getter the data address
 * itself and a setter stores arg; *found is cleared for untabled addresses. */
uint32_t RGlobalRun(RPropBag *globals, uint32_t address, uint32_t arg, int *found);
/* The initialiser at `address`: obj[0] takes the vtable address and, for the two-word forms, obj[1] takes arg; returns
 * 0 for untabled addresses. */
int RVptrInitRun(uint32_t *obj, uint32_t address, uint32_t arg);
/* The forwarder at `address` calls dispatch(callee or slot, isSlot, ivar value, arg, hasArg); the result is returned
 * for the value-returning ones. */
typedef uint32_t (*RForwardDispatch)(uint32_t calleeOrSlot, int isSlot, uint32_t target, uint32_t arg, int hasArg);
uint32_t RForwardRun(const RPropBag *bag, uint32_t address, uint32_t arg, RForwardDispatch dispatch, int *found);
#endif
