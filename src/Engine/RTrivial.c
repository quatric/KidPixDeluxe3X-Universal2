#include "RTrivial.h"
#include <string.h>

const RGlobalAccessor kRGlobalAccessors[] = {
    {0x00003250, 0x00370438, 0, 4}, /* FUN_00003250 */
    {0x0000325a, 0x00291fdc, 1, 4}, /* FUN_0000325a */
    {0x0002430a, 0x00379eac, 0, 4}, /* FUN_0002430a */
    {0x0009cf3c, 0x00379f80, 0, 1}, /* FUN_0009cf3c */
    {0x000a7120, 0x003708b8, 2, 4}, /* FUN_000a7120 */
    {0x000d64f2, 0x00004663, 1, 4}, /* FUN_000d64f2 */
    {0x000d64fc, 0x0000466c, 1, 4}, /* FUN_000d64fc */
    {0x000d6506, 0x00004653, 1, 4}, /* FUN_000d6506 */
    {0x000d7900, 0x0000465f, 1, 4}, /* FUN_000d7900 */
    {0x000d790a, 0x0000466c, 1, 4}, /* FUN_000d790a */
    {0x000d7914, 0x00004651, 1, 4}, /* FUN_000d7914 */
    {0x000d7930, 0x0037090c, 0, 2}, /* FUN_000d7930 */
    {0x000d793c, 0x0037090e, 0, 2}, /* FUN_000d793c */
    {0x001742a6, 0x00004664, 1, 4}, /* FUN_001742a6 */
    {0x001742b0, 0x0000466c, 1, 4}, /* FUN_001742b0 */
    {0x001742ba, 0x00004652, 1, 4}, /* FUN_001742ba */
    {0x0017c7b0, 0x003710b0, 2, 2}, /* FUN_0017c7b0 */
    {0x0017c7be, 0x003710b4, 2, 4}, /* FUN_0017c7be */
    {0x00218378, 0x00379d34, 0, 2}, /* FUN_00218378 */
    {0x0021841a, 0x00379d26, 0, 2}, /* FUN_0021841a */
    {0x0021db60, 0x00371329, 0, 1}, /* FUN_0021db60 */
};
const unsigned kRGlobalAccessorCount = sizeof kRGlobalAccessors / sizeof kRGlobalAccessors[0];

const RVptrInit kRVptrInits[] = {
    {0x0014d084, 0x00355b68, 1}, /* FUN_0014d084 */
    {0x0014d098, 0x00355aa8, 1}, /* FUN_0014d098 */
    {0x0014d0ac, 0x00355b28, 1}, /* FUN_0014d0ac */
    {0x001871e6, 0x00357420, 0}, /* FUN_001871e6 */
    {0x001b9de6, 0x00358078, 0}, /* FUN_001b9de6 */
    {0x001b9df4, 0x00358078, 0}, /* FUN_001b9df4 */
    {0x001e410c, 0x003586f0, 0}, /* FUN_001e410c */
    {0x001f318e, 0x00359700, 0}, /* FUN_001f318e */
    {0x00256866, 0x00363aa8, 1}, /* FUN_00256866 */
};
const unsigned kRVptrInitCount = sizeof kRVptrInits / sizeof kRVptrInits[0];

const RForwardAccessor kRForwardAccessors[] = {
    {0x001fd540, "_player", 0x1fde9e, 0, 1, 0},           /* FUN_001fd540 */
    {0x001fd56c, "_player", 0x8, 1, 0, 0},                /* FUN_001fd56c */
    {0x001fd592, "_player", 0x9, 1, 0, 0},                /* FUN_001fd592 */
    {0x001fd5ea, "_player", 0x3, 1, 1, 0},                /* FUN_001fd5ea */
    {0x001fd66e, "_player", 0x1fc196, 0, 1, 0},           /* FUN_001fd66e */
    {0x001fd824, "_player", 0x1fde9e, 0, 1, 0},           /* FUN_001fd824 */
    {0x001fd850, "_player", 0x8, 1, 0, 0},                /* FUN_001fd850 */
    {0x001fd876, "_player", 0x9, 1, 0, 0},                /* FUN_001fd876 */
    {0x001fd8ce, "_player", 0x3, 1, 1, 0},                /* FUN_001fd8ce */
    {0x001fd952, "_player", 0x1fc196, 0, 1, 0},           /* FUN_001fd952 */
    {0x00200cc6, "_privateAudioData", 0x201a92, 0, 0, 0}, /* FUN_00200cc6 */
    {0x00200d02, "_privateAudioData", 0x201992, 0, 0, 0}, /* FUN_00200d02 */
    {0x00200d28, "_privateAudioData", 0x201b5c, 0, 0, 0}, /* FUN_00200d28 */
    {0x00200d4e, "_privateAudioData", 0x2010b2, 0, 0, 1}, /* FUN_00200d4e */
    {0x00200d78, "_privateAudioData", 0x201102, 0, 0, 1}, /* FUN_00200d78 */
};
const unsigned kRForwardAccessorCount = sizeof kRForwardAccessors / sizeof kRForwardAccessors[0];

static uint32_t cut(uint32_t v, int width)
{
    return width == 1 ? (v & 0xff) : width == 2 ? (v & 0xffff) : v;
}

uint32_t RGlobalRun(RPropBag *globals, uint32_t address, uint32_t arg, int *found)
{
    for (unsigned i = 0; i < kRGlobalAccessorCount; i++) {
        const RGlobalAccessor *a = &kRGlobalAccessors[i];
        if (a->address != address) continue;
        char key[16];
        static const char hex[] = "0123456789abcdef";
        for (int k = 0; k < 8; k++)
            key[k] = hex[(a->data >> (28 - 4 * k)) & 15];
        key[8] = 0;
        if (found) *found = 1;
        if (a->kind == RGLOBAL_ADDRESS) return a->data;
        if (a->kind == RGLOBAL_GET) return cut(RPropGetKey(globals, key), a->width);
        RPropSetKey(globals, key, cut(arg, a->width));
        return 0;
    }
    if (found) *found = 0;
    return 0;
}

int RVptrInitRun(uint32_t *obj, uint32_t address, uint32_t arg)
{
    for (unsigned i = 0; i < kRVptrInitCount; i++) {
        if (kRVptrInits[i].address != address) continue;
        obj[0] = kRVptrInits[i].vtable;
        if (kRVptrInits[i].copiesArg) obj[1] = arg;
        return 1;
    }
    return 0;
}

uint32_t RForwardRun(const RPropBag *bag, uint32_t address, uint32_t arg, RForwardDispatch dispatch, int *found)
{
    for (unsigned i = 0; i < kRForwardAccessorCount; i++) {
        const RForwardAccessor *a = &kRForwardAccessors[i];
        if (a->address != address) continue;
        if (found) *found = 1;
        uint32_t r = dispatch(a->callee, a->isSlot, RPropGet(bag, a->ivar), arg, a->hasArg);
        return a->returns ? r : 0;
    }
    if (found) *found = 0;
    return 0;
}

uint32_t RPropGetKey(const RPropBag *bag, const char *key)
{
    return RPropGet(bag, key);
}
void RPropSetKey(RPropBag *bag, const char *key, uint32_t v)
{
    /* the bag keeps the key pointer, so keys are copied into a small pool */
    static char pool[64][9];
    static unsigned used;
    for (unsigned i = 0; i < bag->count; i++)
        if (strcmp(bag->names[i], key) == 0) {
            bag->values[i] = v;
            return;
        }
    if (used < 64 && bag->count < 64) {
        strcpy(pool[used], key);
        RPropSet(bag, pool[used++], v);
    }
}
