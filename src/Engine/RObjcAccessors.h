#ifndef ROBJCACCESSORS_H
#define ROBJCACCESSORS_H
#include <stdint.h>
#include <stddef.h>

/* Objective-C property accessors that only read or write one instance variable of self (the getters, the non-nil tests
 * and the setters, including the set-if-changed form), tabled by tools/gen_objc_accessors.py. The object is a property
 * bag of named instance variables. */
typedef struct RObjcAccessor {
    uint32_t address;
    const char *ivar;
    int kind;
    int width;
} RObjcAccessor;
enum { ROBJC_GET = 0, ROBJC_NONNIL = 1, ROBJC_SET = 2 };
extern const RObjcAccessor kRObjcAccessors[];
extern const unsigned kRObjcAccessorCount;

typedef struct RPropBag {
    const char *names[64];
    uint32_t values[64];
    unsigned count;
} RPropBag;
/* The value of an instance variable (0 when never set), and storing one. */
uint32_t RPropGet(const RPropBag *bag, const char *name);
void RPropSet(RPropBag *bag, const char *name, uint32_t v);
/* Runs the accessor at `address` on the bag: a getter returns the variable cut to its width, a non-nil test returns
 * whether it is non-zero and a setter stores arg cut to its width and returns 0. *found is cleared when the address is
 * not tabled. */
uint32_t RObjcAccessorRun(RPropBag *bag, uint32_t address, uint32_t arg, int *found);
#endif
