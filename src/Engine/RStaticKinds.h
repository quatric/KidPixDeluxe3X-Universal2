#ifndef RSTATICKINDS_H
#define RSTATICKINDS_H
#include <stdint.h>

/* What each static initialiser of the original does (the engine has 136 of them, all `if (phase == 1 && flag ==
 * 0xffff)`). Constant stores are in RStaticInit.c. */
enum {
    RSK_BIND_APP = 1, /* sets three globals from the application singleton's accessors (FUN_000030b0, FUN_00003058,
                         FUN_00003084) */
    RSK_ATEXIT = 2,   /* registers a destructor to run at exit */
    RSK_NAMES =
        4, /* builds named string constants (file names such as "KPD3.cfg"), listed in `names` separated by '|' */
    RSK_CTOR = 8,   /* runs the constructor of a static object */
    RSK_CONSTS = 16 /* stores constants */
};
typedef struct RStaticKind {
    uint32_t function;
    int flags;
    const char *names;
} RStaticKind;
extern const RStaticKind kRStaticKinds[];
extern const unsigned kRStaticKindCount;
/* The entry for a function address, or NULL. */
const RStaticKind *RStaticKindFor(uint32_t function);
#endif
