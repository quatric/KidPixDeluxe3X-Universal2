#include "RMhwkIndex.h"

static uint32_t be16(const uint8_t *p)
{
    return (uint32_t)(p[0] << 8 | p[1]);
}
static uint32_t be32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

int RMhwkParse(const uint8_t *buf, uint32_t size, RMhwkIndex *out)
{
    if (!buf || size <= 0x2d) return 0;
    uint32_t len = be32(buf + 4);
    if (be32(buf) != 0x4d48574b || len != size - 8 || len <= 0x13) return 0;
    uint32_t dirOff = be32(buf + 0x14);
    uint32_t dirSize = be16(buf + 0x18), fileBytes = be16(buf + 0x1a);
    if (be32(buf + 8) != 0x52535243 || be16(buf + 0xc) != 0x100 || size != be32(buf + 0x10)) return 0;
    if (dirOff + dirSize + fileBytes > size || dirSize <= 3) return 0;
    const uint8_t *dir = buf + dirOff;
    uint32_t typeTable = be16(dir), types = be16(dir + 2);
    if (typeTable > dirSize || types * 8 > typeTable || size - (dirOff + dirSize) <= 3) return 0;
    uint32_t files = be16(dir + dirSize + 2);
    if (files * 10 > fileBytes) return 0;
    out->dirOffset = dirOff;
    out->dirSize = dirSize;
    out->typeCount = types;
    out->typeTable = typeTable;
    out->fileTable = dirOff + dirSize + 4;
    out->fileCount = files;
    return 1;
}
