#include "RLeaf113.h"
#include <stdlib.h>
#include <string.h>

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t REnumerateChunks(const RGuest70 *g, uint32_t self, uint32_t enumerate, uint32_t cls, RCall8 fallback,
                          RMsg113 msg)
{
    if (enumerate == 0) return fallback(0, 0, 0, 0, 0, 0, 0, 0);
    return msg(cls, "enumerateChunksAtURL:processor:", g->rd32(self + 4), enumerate);
}

float RFitHeight(uint32_t self, uint32_t rows, const float rect[4])
{
    (void)self;
    return rows != 0 ? rect[1] + rect[3] : 0.0f;
}

uint32_t RImageToDraw(const RGuest70 *g, uint32_t self, uint32_t image, RMsg113 msg)
{
    uint32_t enabled = msg(self, "isEnabled", 0, 0) & 0xff;
    if (enabled == 0 && g->rd32(self + 68) != 0) return g->rd32(self + 68);
    return image;
}

void RUpdateDevicePopUp(const RGuest70 *g, uint32_t self, uint32_t popOff, uint32_t listOff, RMsg113 msg)
{
    uint32_t pop = g->rd32(self + popOff), en = 0;
    if ((g->rd32(self + 184) & 8) == 0 && msg(g->rd32(self + listOff), "captureDeviceCount", 0, 0) != 0) en = 1;
    msg(pop, "setEnabled:", en, 0);
}

uint32_t RInitRegistryDelegate(const RGuest70 *g, uint32_t self, uint32_t resource, uint32_t builder, RCall8 superInit,
                               RMsg113 msg)
{
    uint32_t r = superInit(self, 0, 0, 0, 0, 0, 0, 0);
    if (r != 0) {
        g->wr32(r + 0x20, msg(resource, "retain", 0, 0));
        g->wr32(r + 4, builder);
    }
    return r;
}

uint32_t RSetSpatialEnable(const RGuest70 *g, int16_t on, uint32_t g1, uint32_t flagAddr, RCall8 post)
{
    int was = rb(g, g1) != 0;
    g->wr8(g1, on != 0);
    g->wr8(flagAddr, 1);
    if (was != (on != 0)) post(0, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

int RPickValidation(const RGuest70 *g, uint32_t self, uint32_t note, RMsg113 msg)
{
    uint32_t o = msg(note, "object", 0, 0);
    if (g->rd32(self + 100) == o || g->rd32(self + 104) == o) return 1;
    if (g->rd32(self + 60) == o || g->rd32(self + 64) == o) return 2;
    if (g->rd32(self + 68) != o) return 0;
    g->wr32(self + 152, g->rd32(self + 152) & 0xfffffffd);
    return 2;
}

uint32_t RLazyDocument(const RGuest70 *g, uint32_t self, RMsg113 msg, RVcall75 vc)
{
    if (g->rd32(self + 40) == 0) {
        if (g->rd32(self + 32) == 0) return 0;
        if ((msg(g->rd32(self + 32), "parse", 0, 0) & 0xff) == 0) {
            uint32_t d = g->rd32(self + 40);
            if (d == 0) return 0;
            vc(d, 4, 0, 0, 0, 0, 0);
        }
    }
    return g->rd32(self + 40);
}

char *RPascalToCString(const uint8_t *s)
{
    if (s == NULL) return NULL;
    unsigned n = s[0];
    char *r = malloc(n + 1);
    if (r == NULL) return NULL;
    r[n] = 0;
    memmove(r, s + 2, n);
    return r;
}

void RControlBounds(const RGuest70 *g, uint32_t self, uint32_t buf, RCall8 getBounds)
{
    for (uint32_t k = 0; k < 8; k += 2)
        g->wr16(buf + k, 0);
    if (g->rd32(self + 4) != 0) getBounds(g->rd32(self + 4), buf, 0, 0, 0, 0, 0, 0);
}

uint32_t RFindRegistered(const RGuest70 *g, uint32_t rootAddr, uint32_t key, RCall8 find)
{
    uint32_t root = g->rd32(rootAddr);
    uint32_t it = find(root, key, 0, 0, 0, 0, 0, 0);
    if (it == root + 4) return 0;
    return g->rd32(g->rd32(it + 0x14) + 8);
}
