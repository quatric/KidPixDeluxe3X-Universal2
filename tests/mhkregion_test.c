// The cut shape regions of CutRgns.MHK ('MRGN'): a hand made one first, then the original's ten.
#include "../src/MHK/MHK.h"
#include "../src/MHK/MHKRegion.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

static long area(const uint8_t *m, int w, int h)
{
    long n = 0;
    for (long i = 0; i < (long)w * h; i++)
        n += m[i] != 0;
    return n;
}

int main(void)
{
    // a rectangle has no points: the whole of its width and height
    uint8_t rect[24] = {'r', 'g', 'n', 'R', 0, 0, 0, 0, 0, 10, 0, 6, 0, 1, 0, 1, 0, 0, 0, 0, 0, 10, 0, 6};
    int w = 0, h = 0;
    uint8_t *m = MHKRegionMask(rect, sizeof rect, &w, &h);
    CHECK(m && w == 10 && h == 6 && area(m, w, h) == 60);
    free(m);
    CHECK(MHKRegionMask(rect, 8, &w, &h) == NULL);
    rect[0] = 'x';
    CHECK(MHKRegionMask(rect, sizeof rect, &w, &h) == NULL);

    const char *root = getenv("KP3D_ORIG");
    if (!root) {
        printf("mhkregion_test: skipped the archive checks (no KP3D_ORIG)\n");
        return fails;
    }
    char path[1024];
    snprintf(path, sizeof path, "%s/Data/Tools/CutRgns.MHK", root);
    MHKArchive *a = MHKArchiveOpen(path);
    CHECK(a != NULL);
    if (!a) return fails + 1;
    for (uint16_t id = 13004; id <= 13013; id++) {
        size_t length = 0;
        const uint8_t *d = MHKArchiveResourceData(a, MHK_TYPE('M', 'R', 'G', 'N'), id, &length);
        m = d ? MHKRegionMask(d, length, &w, &h) : NULL;
        CHECK(m != NULL);
        if (!m) continue;
        double fraction = (double)area(m, w, h) / ((double)w * h);
        if (id <= 13005)
            CHECK(fraction == 1.0); // the square and the tall rectangle
        else
            CHECK(fraction > 0.2 && fraction < 0.95); // a shape inside its box
        if (id == 13006) {                            // the circle: pi / 4 of its box, empty corners, full centre
            CHECK(w == 163 && h == 163 && fabs(fraction - M_PI / 4) < 0.04);
            CHECK(m[0] == 0 && m[w - 1] == 0 && m[(size_t)(h - 1) * w] == 0 && m[(size_t)(h - 1) * w + w - 1] == 0);
            CHECK(m[(size_t)(h / 2) * w + w / 2] == 255);
        }
        if (id == 13007) CHECK(w == 81 && h == 163 && fabs(fraction - M_PI / 4) < 0.06); // the ellipse
        free(m);
    }
    MHKArchiveClose(a);
    printf("mhkregion_test: %d failures\n", fails);
    return fails;
}
