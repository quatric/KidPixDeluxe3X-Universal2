#ifndef RCODESENDERS_H
#define RCODESENDERS_H
#include <stdint.h>

/* Decompiled functions that do nothing but send an otherwise zeroed event record carrying one code (RSendCodeEvent in
   RLeaf3). `guarded` ones send only when the target object (a field of the owner) exists. The table lists each by its
   address in the i386 slice. */
typedef struct RCodeSenderInfo {
    uint32_t address, code;
    int guarded;
} RCodeSenderInfo;
extern const RCodeSenderInfo kRCodeSenders[];
extern const unsigned kRCodeSenderCount;
/* The event code sent by the function at `address` (0 when it is not in the table); *guarded gets its guard flag. */
uint32_t RCodeSenderLookup(uint32_t address, int *guarded);
#endif
