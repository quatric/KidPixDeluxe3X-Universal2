#include "RObjcAccessors2.h"

const RObjcAccessor2 kRObjcAccessors2[] = {
    {0x0011c2d6, "_searchDirectoryUrl", 3, "", "", 0},                                      /* FUN_0011c2d6 */
    {0x0011c31c, "_selectedFileUrl", 3, "", "", 0},                                         /* FUN_0011c31c */
    {0x001a6cc7, "_cgImage", 0, "", "", 0},                                                 /* FUN_001a6cc7 */
    {0x001b0c4f, "_selectedTabFrameItems", 1, "NSMutableArray", "new", 0},                  /* FUN_001b0c4f */
    {0x001b0c82, "_frameItems", 2, "NSMutableArray", "init", 0},                            /* FUN_001b0c82 */
    {0x001c2793, "_cgImage", 0, "", "", 0},                                                 /* FUN_001c2793 */
    {0x001c43ae, "_bytes", 0, "", "", 0},                                                   /* FUN_001c43ae */
    {0x001caec5, "_elementNameStack", 1, "NSMutableArray", "new", 0},                       /* FUN_001caec5 */
    {0x001caef8, "_restoringDictionary", 2, "NSMutableDictionary", "initWithCapacity_", 0}, /* FUN_001caef8 */
    {0x001caf45, "_currentStringValue", 2, "NSMutableString", "initWithCapacity_", 0},      /* FUN_001caf45 */
    {0x001cb7fa, "_parsingError", 3, "", "", 0},                                            /* FUN_001cb7fa */
    {0x001cb840, "_elementNameStack", 3, "", "", 0},                                        /* FUN_001cb840 */
    {0x001cb8cc, "_currentStringValue", 3, "", "", 0},                                      /* FUN_001cb8cc */
    {0x001cb912, "_subParserDelegate", 3, "", "", 0},                                       /* FUN_001cb912 */
    {0x001cb958, "_restoringDictionary", 3, "", "", 0},                                     /* FUN_001cb958 */
    {0x001dd6f1, "_currentStringValue", 2, "NSMutableString", "initWithCapacity_", 0},      /* FUN_001dd6f1 */
    {0x001dd9fb, "_currentStringValue", 3, "", "", 0},                                      /* FUN_001dd9fb */
    {0x00200f82, "_filename", 3, "", "", 0},                                                /* FUN_00200f82 */
};
const unsigned kRObjcAccessor2Count = sizeof kRObjcAccessors2 / sizeof kRObjcAccessors2[0];

uint32_t RObjcAccessor2Run(RPropBag *bag, uint32_t address, uint32_t arg, RObjcMsg msg, void *ctx, int *found)
{
    for (unsigned i = 0; i < kRObjcAccessor2Count; i++) {
        const RObjcAccessor2 *a = &kRObjcAccessors2[i];
        if (a->address != address) continue;
        if (found) *found = 1;
        uint32_t cur = RPropGet(bag, a->ivar);
        switch (a->kind) {
        case ROBJC2_GET:
            return cur;
        case ROBJC2_LAZY_NEW:
            if (cur == 0) RPropSet(bag, a->ivar, msg(ctx, 0, a->cls, a->sel, 0));
            return RPropGet(bag, a->ivar);
        case ROBJC2_LAZY_ALLOC:
            if (cur == 0) {
                uint32_t o = msg(ctx, 0, a->cls, "alloc", 0);
                RPropSet(bag, a->ivar, msg(ctx, o, a->cls, a->sel, a->arg));
            }
            return RPropGet(bag, a->ivar);
        default:
            if (cur != arg) {
                msg(ctx, cur, "", "release", 0);
                RPropSet(bag, a->ivar, msg(ctx, arg, "", "retain", 0));
            }
            return 0;
        }
    }
    if (found) *found = 0;
    return 0;
}
