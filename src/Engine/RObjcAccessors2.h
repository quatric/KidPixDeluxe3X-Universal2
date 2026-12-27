#ifndef ROBJCACCESSORS2_H
#define ROBJCACCESSORS2_H
#include <stdint.h>
#include "RObjcAccessors.h"

/* Objective-C methods over one instance variable of self that send messages: pointer getters, lazy creators (class new,
 * or alloc then an init selector with one integer argument) and retaining setters (release the old value, retain the
 * new). Tabled by tools/gen_objc_accessors2.py. */
typedef struct RObjcAccessor2 {
    uint32_t address;
    const char *ivar;
    int kind;
    const char *cls;
    const char *sel;
    uint32_t arg;
} RObjcAccessor2;
enum { ROBJC2_GET = 0, ROBJC2_LAZY_NEW = 1, ROBJC2_LAZY_ALLOC = 2, ROBJC2_RETAIN_SET = 3 };
extern const RObjcAccessor2 kRObjcAccessors2[];
extern const unsigned kRObjcAccessor2Count;

/* Message send: recv 0 with a class name sends to the class (new, alloc), otherwise to the object recv (init selectors,
 * release, retain); returns the receiver's result. */
typedef uint32_t (*RObjcMsg)(void *ctx, uint32_t recv, const char *cls, const char *sel, uint32_t arg);
/* Runs the method at `address` on the bag. A getter returns the variable, a lazy creator creates it when nil and
 * returns it, a setter stores arg when it differs (releasing the old, retaining the new) and returns 0. *found is
 * cleared when the address is not tabled. */
uint32_t RObjcAccessor2Run(RPropBag *bag, uint32_t address, uint32_t arg, RObjcMsg msg, void *ctx, int *found);
#endif
