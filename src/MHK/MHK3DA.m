#import <ImageIO/ImageIO.h>
#import <Foundation/Foundation.h>
#include "MHK3DA.h"
#include <stdlib.h>
#include <string.h>

struct MHK3DA {
    const uint8_t *data;
    size_t length;
    size_t width, height, frames, pictures;
    const uint8_t **png;   // frames * pictures
    size_t *pngLength;
};

static uint32_t BE32(const uint8_t *p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

MHK3DA *MHK3DACreate(const uint8_t *data, size_t length)
{
    static const uint8_t signature[8] = {0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a};
    if (!data || length < 0x20 || BE32(data) != 0)
        return NULL;
    // The size of the pictures is at 0x14 as two u16; the u32 pair at 4 is the size of the toon's
    // box, which is not always the pictures' size.
    size_t width = data[0x14] << 8 | data[0x15], height = data[0x16] << 8 | data[0x17], frames = BE32(data + 12);
    if (!width || !height || !frames || frames > 4096 || 0x1c + frames * 4 > length)
        return NULL;
    MHK3DA *toon = calloc(1, sizeof *toon);
    toon->data = data;
    toon->length = length;
    toon->width = width;
    toon->height = height;
    toon->frames = frames;
    // Each frame is a run of PNGs, each preceded by its length; the frame offsets delimit the runs.
    size_t offsets[4097];
    for (size_t i = 0; i < frames; i++)
        offsets[i] = BE32(data + 0x1c + i * 4);
    offsets[frames] = length;
    size_t capacity = frames * 2;
    toon->png = calloc(capacity, sizeof *toon->png);
    toon->pngLength = calloc(capacity, sizeof *toon->pngLength);
    size_t perFrame = 0;
    for (size_t f = 0; f < frames; f++) {
        size_t count = 0;
        size_t start = offsets[f], end = MIN(offsets[f + 1], length);
        for (size_t p = start + 4; p + 8 <= end; p++) {
            if (memcmp(data + p, signature, 8))
                continue;
            size_t pngLength = BE32(data + p - 4);
            if (p + pngLength > length)
                break;
            if (f * 2 + count >= capacity)
                break;
            toon->png[f * 2 + count] = data + p;
            toon->pngLength[f * 2 + count] = pngLength;
            count++;
            p += pngLength - 1;
        }
        if (f == 0)
            perFrame = count;
        if (count != perFrame || !count) {
            MHK3DAFree(toon);
            return NULL;
        }
    }
    toon->pictures = perFrame;
    return toon;
}

void MHK3DAFree(MHK3DA *toon)
{
    if (!toon)
        return;
    free(toon->png);
    free(toon->pngLength);
    free(toon);
}

size_t MHK3DAFrameCount(const MHK3DA *toon) { return toon->frames; }
size_t MHK3DAPictureCount(const MHK3DA *toon) { return toon->pictures; }
void MHK3DASize(const MHK3DA *toon, size_t *width, size_t *height)
{
    if (width) *width = toon->width;
    if (height) *height = toon->height;
}

CGImageRef MHK3DACreateImage(const MHK3DA *toon, size_t frame, size_t picture)
{
    if (frame >= toon->frames || picture >= toon->pictures)
        return NULL;
    size_t slot = frame * 2 + picture;
    // The image decodes its PNG lazily, when it is first drawn or a layer shows it, so it must own the bytes: a copy, not the toon's
    // own buffer, which goes with the toon (the canvas frees each toon as soon as it has made the frame's image).
    CFDataRef data = CFDataCreate(NULL, toon->png[slot], (CFIndex)toon->pngLength[slot]);
    CGImageSourceRef source = CGImageSourceCreateWithData(data, NULL);
    CGImageRef image = source ? CGImageSourceCreateImageAtIndex(source, 0, NULL) : NULL;
    if (source)
        CFRelease(source);
    CFRelease(data);
    return image;
}
