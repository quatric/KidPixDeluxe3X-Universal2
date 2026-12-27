#include "RCodeSenders.h"

const RCodeSenderInfo kRCodeSenders[] = {
    {0x0004e102, 0xf0, 0},   /* FUN_0004e102 */
    {0x0004e4d0, 0xf3, 0},   /* FUN_0004e4d0 */
    {0x00081986, 0xf0, 0},   /* FUN_00081986 */
    {0x00080e2e, 0xf2, 0},   /* FUN_00080e2e */
    {0x00081d3a, 0xf3, 0},   /* FUN_00081d3a */
    {0x000818fa, 0xf1, 0},   /* FUN_000818fa */
    {0x000d957c, 0x4e6, 1},  /* FUN_000d957c */
    {0x000d9612, 0x4e5, 1},  /* FUN_000d9612 */
    {0x00178440, 0xf2, 0},   /* FUN_00178440 */
    {0x001786b6, 0xf3, 0},   /* FUN_001786b6 */
    {0x00178596, 0xf1, 0},   /* FUN_00178596 */
    {0x00178626, 0xf0, 0},   /* FUN_00178626 */
    {0x001b437e, 0x7d6f, 1}, /* FUN_001b437e */
};
const unsigned kRCodeSenderCount = sizeof kRCodeSenders / sizeof kRCodeSenders[0];

uint32_t RCodeSenderLookup(uint32_t address, int *guarded)
{
    for (unsigned i = 0; i < kRCodeSenderCount; i++)
        if (kRCodeSenders[i].address == address) {
            if (guarded) *guarded = kRCodeSenders[i].guarded;
            return kRCodeSenders[i].code;
        }
    return 0;
}
