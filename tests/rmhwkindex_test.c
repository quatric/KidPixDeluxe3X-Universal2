#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RMhwkIndex.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL %s:%d\n", __FILE__, __LINE__);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static void p32(uint8_t *p, uint32_t v)
{
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
}
static void p16(uint8_t *p, uint32_t v)
{
    p[0] = v >> 8;
    p[1] = v;
}
int main(void)
{
    uint8_t b[64];
    memset(b, 0, sizeof b);
    memcpy(b, "MHWK", 4);
    p32(b + 4, 56);
    memcpy(b + 8, "RSRC", 4);
    p16(b + 12, 0x100);
    p32(b + 16, 64);
    p32(b + 20, 28);
    p16(b + 24, 8);
    p16(b + 26, 20); /* dir at 28, 8 bytes; file table 20 bytes */
    p16(b + 28, 8);
    p16(b + 30, 1);         /* typeTable 8, 1 type */
    p16(b + 28 + 8 + 2, 2); /* 2 files */
    RMhwkIndex ix;
    CHECK(RMhwkParse(b, 64, &ix) == 1);
    CHECK(ix.dirOffset == 28 && ix.dirSize == 8 && ix.typeCount == 1 && ix.typeTable == 8 && ix.fileTable == 40 &&
          ix.fileCount == 2);
    p16(b + 28 + 8 + 2, 3);
    CHECK(RMhwkParse(b, 64, &ix) == 0); /* 30 bytes > 20 */
    p16(b + 28 + 8 + 2, 2);
    b[0] = 'X';
    CHECK(RMhwkParse(b, 64, &ix) == 0);
    b[0] = 'M';
    CHECK(RMhwkParse(b, 63, &ix) == 0 && RMhwkParse(NULL, 64, &ix) == 0);
    p16(b + 12, 0x101);
    CHECK(RMhwkParse(b, 64, &ix) == 0);
    printf("rmhwkindex ok\n");
    return 0;
}
