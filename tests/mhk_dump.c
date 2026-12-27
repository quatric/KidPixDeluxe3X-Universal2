#include "../src/MHK/MHK.h"
#include <stdio.h>
// Prints "path types resources bytes named" for each archive given.
int main(int argc, char **argv)
{
    int bad = 0;
    for (int i = 1; i < argc; i++) {
        MHKArchive *a = MHKArchiveOpen(argv[i]);
        if (!a) {
            printf("%s NOT-MHK\n", argv[i]);
            bad++;
            continue;
        }
        unsigned long resources = 0, bytes = 0, named = 0;
        for (uint32_t t = 0; t < MHKArchiveTypeCount(a); t++) {
            uint32_t tag = MHKArchiveTypeAtIndex(a, t);
            uint32_t n = MHKArchiveResourceCount(a, tag);
            uint16_t ids[8192];
            if (n > 8192) n = 8192;
            MHKArchiveResourceIDs(a, tag, ids, n);
            for (uint32_t k = 0; k < n; k++) {
                size_t len = 0;
                if (MHKArchiveResourceData(a, tag, ids[k], &len)) {
                    resources++;
                    bytes += len;
                }
                if (MHKArchiveResourceName(a, tag, ids[k])) named++;
            }
        }
        printf("%s %u %lu %lu %lu\n", argv[i], MHKArchiveTypeCount(a), resources, bytes, named);
        MHKArchiveClose(a);
    }
    return bad;
}
