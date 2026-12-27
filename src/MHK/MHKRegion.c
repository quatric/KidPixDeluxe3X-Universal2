#include "MHKRegion.h"
#include <stdlib.h>
#include <string.h>

static unsigned be16(const uint8_t *p)
{
    return (unsigned)(p[0] << 8 | p[1]);
}

static int compareInts(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

uint8_t *MHKRegionMask(const uint8_t *data, size_t length, int *width, int *height)
{
    if (!data || length < 24 || memcmp(data, "rgnR", 4) != 0) return NULL;
    int w = (int)be16(data + 8), h = (int)be16(data + 10);
    if (w < 1 || h < 1 || w > 4096 || h > 4096) return NULL;
    uint8_t *mask = calloc((size_t)w * (size_t)h, 1);
    if (!mask) return NULL;
    size_t pointCount;
    unsigned rows = be16(data + 16), first = 20; // the rows word, a zero word, then the points
    if (rows == 0 || length < first + 4) {
        memset(mask, 255, (size_t)w * (size_t)h);
        *width = w;
        *height = h;
        return mask;
    }
    pointCount = (length - first) / 4;
    int *xs = malloc(sizeof(int) * (pointCount ? pointCount : 1)),
        *ys = malloc(sizeof(int) * (pointCount ? pointCount : 1));
    int *rowCount = calloc((size_t)h + 2, sizeof(int)), *colCount = calloc((size_t)w + 2, sizeof(int));
    uint8_t *rowIn = calloc((size_t)w * (size_t)h, 1), *colIn = calloc((size_t)w * (size_t)h, 1);
    if (!xs || !ys || !rowCount || !colCount || !rowIn || !colIn) {
        free(mask);
        mask = NULL;
        goto done;
    }
    for (size_t i = 0; i < pointCount; i++) {
        xs[i] = (int)be16(data + first + 4 * i);
        ys[i] = (int)be16(data + first + 4 * i + 2);
        if (xs[i] > w) xs[i] = w;
        if (ys[i] > h) ys[i] = h;
        rowCount[ys[i]]++;
        colCount[xs[i]]++;
    }
    int *line = malloc(sizeof(int) * (pointCount ? pointCount : 1));
    // rows the table lists give their spans; a row it skips between two listed rows takes the span of the nearest
    // listed one above it, and the same for the columns (the table lists rows where the outline is steep and columns
    // where it is flat)
    int lastListed = -1;
    for (int y = 0; y < h; y++) {
        if (rowCount[y] >= 2) lastListed = y;
        int source = lastListed;
        int next = -1;
        for (int k = y; k <= h && rowCount[y] < 2; k++)
            if (rowCount[k] >= 2) {
                next = k;
                break;
            }
        if (rowCount[y] < 2 && (source < 0 || next < 0)) continue; // outside the listed rows
        if (source < 0) continue;
        int n = 0;
        for (size_t i = 0; i < pointCount; i++)
            if (ys[i] == source) line[n++] = xs[i];
        qsort(line, (size_t)n, sizeof(int), compareInts);
        for (int k = 0; k + 1 < n; k += 2)
            for (int x = line[k]; x <= line[k + 1]; x++)
                if (x < w) rowIn[(size_t)y * (size_t)w + (size_t)x] = 1;
    }
    lastListed = -1;
    for (int x = 0; x < w; x++) {
        if (colCount[x] >= 2) lastListed = x;
        int next = -1;
        for (int k = x; k <= w && colCount[x] < 2; k++)
            if (colCount[k] >= 2) {
                next = k;
                break;
            }
        if (colCount[x] < 2 && (lastListed < 0 || next < 0)) continue;
        if (lastListed < 0) continue;
        int n = 0;
        for (size_t i = 0; i < pointCount; i++)
            if (xs[i] == lastListed) line[n++] = ys[i];
        qsort(line, (size_t)n, sizeof(int), compareInts);
        for (int k = 0; k + 1 < n; k += 2)
            for (int y = line[k]; y <= line[k + 1]; y++)
                if (y < h) colIn[(size_t)y * (size_t)w + (size_t)x] = 1;
    }
    free(line);
    for (size_t at = 0; at < (size_t)w * (size_t)h; at++)
        mask[at] = rowIn[at] || colIn[at] ? 255 : 0;
    *width = w;
    *height = h;
done:
    free(xs);
    free(ys);
    free(rowCount);
    free(colCount);
    free(rowIn);
    free(colIn);
    return mask;
}
