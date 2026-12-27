#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../src/MHK/MHKWriter.h"

static int failures;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            failures++;                                                                                                \
        }                                                                                                              \
    } while (0)

int main(void)
{
    MHKWriter *w = MHKWriterNew();
    CHECK(w && MHKWriterBuild(w, NULL) == NULL); // nothing to write
    const uint8_t page[5] = {1, 2, 3, 4, 5};
    const uint8_t style[2 + 48] = {0, 1};
    CHECK(MHKWriterAdd(w, MHK_TYPE('t', 'B', 'M', 'P'), 1, page, 5) == 0);
    CHECK(MHKWriterAdd(w, MHK_TYPE('t', 'T', 'H', 'M'), 1, "thumb", 5) == 0);
    CHECK(MHKWriterAdd(w, MHK_TYPE('t', 'S', 'T', 'L'), 7, style, sizeof style) == 0);
    CHECK(MHKWriterAdd(w, MHK_TYPE('t', 'B', 'M', 'P'), 2, NULL, 0) == 0); // an empty resource
    CHECK(MHKWriterAdd(w, MHK_TYPE('t', 'B', 'M', 'P'), 1, "pg", 2) == 0); // replaces id 1
    CHECK(MHKWriterAdd(w, 0, 1, page, 5) == -1 && MHKWriterAdd(NULL, 1, 1, page, 5) == -1 &&
          MHKWriterAdd(w, 1, 1, NULL, 3) == -1);
    size_t length = 0;
    uint8_t *bytes = MHKWriterBuild(w, &length);
    CHECK(bytes && length > 28 && memcmp(bytes, "MHWK", 4) == 0);
    MHKArchive *a = bytes ? MHKArchiveOpenData(bytes, length) : NULL;
    CHECK(a && MHKArchiveTypeCount(a) == 3 && MHKArchiveResourceCount(a, MHK_TYPE('t', 'B', 'M', 'P')) == 2);
    size_t n = 0;
    const uint8_t *d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), 1, &n) : NULL;
    CHECK(d && n == 2 && memcmp(d, "pg", 2) == 0);
    d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), 2, &n) : NULL;
    CHECK(d && n == 0);
    d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'S', 'T', 'L'), 7, &n) : NULL;
    CHECK(d && n == sizeof style && memcmp(d, style, n) == 0);
    d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'T', 'H', 'M'), 1, &n) : NULL;
    CHECK(d && n == 5 && memcmp(d, "thumb", 5) == 0);
    CHECK(a && MHKArchiveResourceData(a, MHK_TYPE('t', 'T', 'H', 'M'), 2, &n) == NULL);
    if (a) MHKArchiveClose(a);
    free(bytes);
    // to a file and back, with a resource over 64 KB (the size fields past 16 bits)
    {
        size_t big = 200000;
        uint8_t *blob = malloc(big);
        for (size_t i = 0; i < big; i++)
            blob[i] = (uint8_t)(i * 7);
        MHKWriterAdd(w, MHK_TYPE('t', 'W', 'A', 'V'), 3, blob, big);
        const char *tmp = getenv("TMPDIR");
        char path[1100];
        snprintf(path, sizeof path, "%s/mhkwriter_test_%d.mhk", tmp ? tmp : "/tmp", (int)getpid());
        CHECK(MHKWriterSave(w, path) == 0);
        MHKArchive *f = MHKArchiveOpen(path);
        d = f ? MHKArchiveResourceData(f, MHK_TYPE('t', 'W', 'A', 'V'), 3, &n) : NULL;
        CHECK(d && n == big && memcmp(d, blob, big) == 0);
        CHECK(f && MHKArchiveResourceCount(f, MHK_TYPE('t', 'B', 'M', 'P')) == 2);
        if (f) MHKArchiveClose(f);
        unlink(path);
        CHECK(MHKWriterSave(w, "/nonexistent/dir/x.mhk") == -1 && MHKWriterSave(w, NULL) == -1);
        free(blob);
    }
    // too many resources for the 64 KB directory
    {
        MHKWriter *many = MHKWriterNew();
        for (int i = 0; i < 5000; i++)
            MHKWriterAdd(many, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)i, "x", 1);
        CHECK(MHKWriterBuild(many, NULL) == NULL);
        MHKWriterFree(many);
    }
    { // the tWAV encoder: layout and limits (the decode round trip is in canvas_test)
        int16_t pcm[3] = {1, -2, 0x1234};
        size_t n = 0;
        uint8_t *wav = MHKSoundEncode(pcm, 3, 22050, &n);
        CHECK(wav && n == 8 + 28 + 6 && memcmp(wav, "Data", 4) == 0 && wav[8] == 0x56 && wav[9] == 0x22 &&
              wav[13] == 3 && wav[14] == 16 && wav[15] == 1);
        CHECK(wav && wav[36] == 0 && wav[37] == 1 && wav[38] == 0xff && wav[39] == 0xfe && wav[40] == 0x12 &&
              wav[41] == 0x34);
        free(wav);
        CHECK(!MHKSoundEncode(NULL, 3, 8000, NULL) && !MHKSoundEncode(pcm, 0, 8000, NULL) &&
              !MHKSoundEncode(pcm, 3, 0, NULL) && !MHKSoundEncode(pcm, 3, 70000, NULL));
    }
    MHKWriterFree(w);
    if (failures) {
        printf("%d failures\n", failures);
        return 1;
    }
    printf("all passed\n");
    return 0;
}
