// Lists an MHK archive's resources, one line each: type, id, length, and a 32-bit FNV hash of the data.
// Used by tools/variant/compare.sh to check that another edition's archives carry the resources the port reads.
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "../../src/MHK/MHK.h"
int main(int argc, char **argv)
{
    for (int a = 1; a < argc; a++) {
        MHKArchive *m = MHKArchiveOpen(argv[a]);
        if (!m) {
            fprintf(stderr, "cannot open %s\n", argv[a]);
            continue;
        }
        for (uint32_t t = 0; t < MHKArchiveTypeCount(m); t++) {
            uint32_t ty = MHKArchiveTypeAtIndex(m, t), n = MHKArchiveResourceCount(m, ty);
            uint16_t *ids = calloc(n ? n : 1, 2);
            MHKArchiveResourceIDs(m, ty, ids, n);
            for (uint32_t i = 0; i < n; i++) {
                size_t len = 0;
                const uint8_t *d = MHKArchiveResourceData(m, ty, ids[i], &len);
                uint32_t h = 2166136261u;
                for (size_t k = 0; d && k < len; k++)
                    h = (h ^ d[k]) * 16777619u;
                printf("%c%c%c%c %u %zu %08x\n", ty >> 24, ty >> 16, ty >> 8, ty, ids[i], len, h);
            }
            free(ids);
        }
        MHKArchiveClose(m);
    }
    return 0;
}
