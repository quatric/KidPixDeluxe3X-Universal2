// Lists the MBTN (button table) resources of a Mohawk archive with the first bytes of each.
// Build: clang -o build/mbtn tools/kp3d/mbtn.c src/MHK/MHK.c -lz
#include <stdio.h>
#include <stdlib.h>
#include "../../src/MHK/MHK.h"
int main(int argc, char **argv)
{
    MHKArchive *a = MHKArchiveOpen(argv[1]);
    if (!a) return 1;
    uint16_t ids[4096];
    uint32_t n = MHKArchiveResourceIDs(a, MHK_TYPE('M', 'B', 'T', 'N'), ids, 4096);
    printf("%u MBTN\n", n);
    for (uint32_t i = 0; i < n; i++) {
        size_t len;
        const uint8_t *d = MHKArchiveResourceData(a, MHK_TYPE('M', 'B', 'T', 'N'), ids[i], &len);
        printf("id %u len %zu:", ids[i], len);
        for (size_t k = 0; k < len && k < 96; k++)
            printf("%s%02x", k % 32 == 0 ? "\n  " : " ", d[k]);
        printf("\n");
    }
    return 0;
}
