#include "RObjcAccessors.h"
#include <string.h>

const RObjcAccessor kRObjcAccessors[] = {
    {0x001a4574, "_delegate", 0, 4},                     /* FUN_001a4574 */
    {0x001a457f, "_delegate", 2, 4},                     /* FUN_001a457f */
    {0x001a4592, "_countDownTimer", 1, 4},               /* FUN_001a4592 */
    {0x001b1ca5, "_selectedItemIndex", 0, 4},            /* FUN_001b1ca5 */
    {0x001b1cb0, "_dataSource", 2, 4},                   /* FUN_001b1cb0 */
    {0x001b2654, "_id", 0, 4},                           /* FUN_001b2654 */
    {0x001b265f, "_libraryURL", 0, 4},                   /* FUN_001b265f */
    {0x001b266a, "_title", 0, 4},                        /* FUN_001b266a */
    {0x001b2699, "_selected", 0, 1},                     /* FUN_001b2699 */
    {0x001b26a5, "_selected", 2, 1},                     /* FUN_001b26a5 */
    {0x001b26b3, "_category", 0, 4},                     /* FUN_001b26b3 */
    {0x001b3331, "_maxLength", 0, 4},                    /* FUN_001b3331 */
    {0x001b333c, "_maxLength", 2, 4},                    /* FUN_001b333c */
    {0x001b334a, "_trimmingCharacterSet", 0, 4},         /* FUN_001b334a */
    {0x001b3355, "_isSoundAlertAllowed", 0, 1},          /* FUN_001b3355 */
    {0x001b3361, "_isSoundAlertAllowed", 2, 1},          /* FUN_001b3361 */
    {0x001bb4d1, "_highlightImage", 0, 4},               /* FUN_001bb4d1 */
    {0x001bcaa3, "_isInUpdateMode", 0, 1},               /* FUN_001bcaa3 */
    {0x001bcaaf, "_isInUpdateMode", 2, 1},               /* FUN_001bcaaf */
    {0x001c2dd4, "_name", 0, 4},                         /* FUN_001c2dd4 */
    {0x001c2e99, "_url", 0, 4},                          /* FUN_001c2e99 */
    {0x001c43a3, "_bytesSize", 0, 4},                    /* FUN_001c43a3 */
    {0x001c43d6, "_type", 0, 4},                         /* FUN_001c43d6 */
    {0x001c43e1, "_identifier", 0, 4},                   /* FUN_001c43e1 */
    {0x001c440c, "_groupIdentifier", 1, 4},              /* FUN_001c440c */
    {0x001c441c, "_contentIdentifier", 0, 4},            /* FUN_001c441c */
    {0x001c686c, "_isComposite", 0, 1},                  /* FUN_001c686c */
    {0x001c6889, "_dataURL", 0, 4},                      /* FUN_001c6889 */
    {0x001c68ad, "_sourceURL", 0, 4},                    /* FUN_001c68ad */
    {0x001cae99, "_subParserDelegate", 0, 4},            /* FUN_001cae99 */
    {0x001caea4, "_attributeDictionary", 0, 4},          /* FUN_001caea4 */
    {0x001caeaf, "_parsingError", 0, 4},                 /* FUN_001caeaf */
    {0x001caeba, "_parsingError", 0, 4},                 /* FUN_001caeba */
    {0x001cd724, "_error", 0, 4},                        /* FUN_001cd724 */
    {0x001cdc8e, "_registryChunk", 0, 4},                /* FUN_001cdc8e */
    {0x001ddc25, "_delegate", 2, 4},                     /* FUN_001ddc25 */
    {0x001ddc33, "_transitionName", 0, 4},               /* FUN_001ddc33 */
    {0x001ddc3e, "_transitionSoundName", 0, 4},          /* FUN_001ddc3e */
    {0x001ddf1a, "_pageIndex", 0, 4},                    /* FUN_001ddf1a */
    {0x001ddf25, "_pageName", 0, 4},                     /* FUN_001ddf25 */
    {0x001ddf30, "_documentName", 0, 4},                 /* FUN_001ddf30 */
    {0x001de121, "_documentCompatibilityVersion", 0, 2}, /* FUN_001de121 */
    {0x001de12d, "_documentModificationVersion", 0, 2},  /* FUN_001de12d */
    {0x001de139, "_libraryCompatibilityVersion", 0, 2},  /* FUN_001de139 */
    {0x001de145, "_libraryModificationVersion", 0, 2},   /* FUN_001de145 */
    {0x001de151, "_authorString", 0, 4},                 /* FUN_001de151 */
    {0x001de15c, "_creatorString", 0, 4},                /* FUN_001de15c */
    {0x001e0811, "_parent", 0, 4},                       /* FUN_001e0811 */
    {0x001e081c, "_parent", 2, 4},                       /* FUN_001e081c */
    {0x001fd6c6, "_delegate", 0, 4},                     /* FUN_001fd6c6 */
    {0x001fd9aa, "_delegate", 0, 4},                     /* FUN_001fd9aa */
    {0x00200f76, "_filename", 0, 4},                     /* FUN_00200f76 */
    {0x002021de, "_deviceIdentifier", 0, 4},             /* FUN_002021de */
};
const unsigned kRObjcAccessorCount = sizeof kRObjcAccessors / sizeof kRObjcAccessors[0];

uint32_t RPropGet(const RPropBag *bag, const char *name)
{
    for (unsigned i = 0; i < bag->count; i++)
        if (strcmp(bag->names[i], name) == 0) return bag->values[i];
    return 0;
}

void RPropSet(RPropBag *bag, const char *name, uint32_t v)
{
    for (unsigned i = 0; i < bag->count; i++)
        if (strcmp(bag->names[i], name) == 0) {
            bag->values[i] = v;
            return;
        }
    if (bag->count < 64) {
        bag->names[bag->count] = name;
        bag->values[bag->count++] = v;
    }
}

static uint32_t cut(uint32_t v, int width)
{
    return width == 1 ? (v & 0xff) : width == 2 ? (v & 0xffff) : v;
}

uint32_t RObjcAccessorRun(RPropBag *bag, uint32_t address, uint32_t arg, int *found)
{
    for (unsigned i = 0; i < kRObjcAccessorCount; i++) {
        const RObjcAccessor *a = &kRObjcAccessors[i];
        if (a->address != address) continue;
        if (found) *found = 1;
        if (a->kind == ROBJC_GET) return cut(RPropGet(bag, a->ivar), a->width);
        if (a->kind == ROBJC_NONNIL) return RPropGet(bag, a->ivar) != 0;
        RPropSet(bag, a->ivar, cut(arg, a->width));
        return 0;
    }
    if (found) *found = 0;
    return 0;
}
