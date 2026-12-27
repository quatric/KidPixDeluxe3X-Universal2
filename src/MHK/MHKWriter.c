#include "MHKWriter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t type;
    uint16_t id;
    uint8_t *data;
    size_t length;
} Res;

struct MHKWriter {
    Res *items;
    size_t count, capacity;
};

MHKWriter *MHKWriterNew(void)
{
    return calloc(1, sizeof(MHKWriter));
}

void MHKWriterFree(MHKWriter *w)
{
    if (!w) return;
    for (size_t i = 0; i < w->count; i++)
        free(w->items[i].data);
    free(w->items);
    free(w);
}

int MHKWriterAdd(MHKWriter *w, uint32_t type, uint16_t id, const void *data, size_t length)
{
    if (!w || !type || (length && !data) || length > 0x7ffffff) return -1;
    uint8_t *copy = malloc(length ? length : 1);
    if (!copy) return -1;
    if (length) memcpy(copy, data, length);
    for (size_t i = 0; i < w->count; i++)
        if (w->items[i].type == type && w->items[i].id == id) {
            free(w->items[i].data);
            w->items[i].data = copy;
            w->items[i].length = length;
            return 0;
        }
    if (w->count == w->capacity) {
        size_t cap = w->capacity ? w->capacity * 2 : 16;
        Res *grown = realloc(w->items, cap * sizeof(Res));
        if (!grown) {
            free(copy);
            return -1;
        }
        w->items = grown;
        w->capacity = cap;
    }
    w->items[w->count++] = (Res){type, id, copy, length};
    return 0;
}

static void put16(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}
static void put32(uint8_t *p, uint32_t v)
{
    put16(p, v >> 16);
    put16(p + 2, v & 0xffff);
}

// Layout (the reader's): 28 byte header, the resources' data, then the directory: u16 name list offset, u16 type count,
// 8 byte type entries, a resource table per type (u16 count, then u16 id and u16 file index from 1), the empty name
// list (u16 0), the file table (u32 count, 10 byte entries). Offsets in the directory are relative to its start.
uint8_t *MHKWriterBuild(const MHKWriter *w, size_t *length)
{
    if (!w || !w->count) return NULL;
    uint32_t types[256];
    size_t typeCount = 0;
    for (size_t i = 0; i < w->count; i++) {
        size_t t = 0;
        while (t < typeCount && types[t] != w->items[i].type)
            t++;
        if (t == typeCount) {
            if (typeCount == 256) return NULL;
            types[typeCount++] = w->items[i].type;
        }
    }
    size_t dataSize = 0;
    for (size_t i = 0; i < w->count; i++)
        dataSize += w->items[i].length;
    size_t dirSize = 4 + typeCount * 8 + w->count * 4 + typeCount * 2 + 2 + 4 + w->count * 10;
    if (dirSize > 0xffff || 28 + dataSize + dirSize > 0x7fffffff) return NULL;
    size_t total = 28 + dataSize + dirSize;
    uint8_t *out = calloc(1, total);
    if (!out) return NULL;
    memcpy(out, "MHWK", 4);
    put32(out + 4, (uint32_t)(total - 8));
    memcpy(out + 8, "RSRC", 4);
    put16(out + 12, 0x0100);
    put16(out + 14, 1);
    put32(out + 16, (uint32_t)total);
    put32(out + 20, (uint32_t)(28 + dataSize));
    uint8_t *dir = out + 28 + dataSize;
    size_t offsets[w->count];
    size_t at = 28;
    for (size_t i = 0; i < w->count; i++) {
        offsets[i] = at;
        if (w->items[i].length) memcpy(out + at, w->items[i].data, w->items[i].length);
        at += w->items[i].length;
    }
    size_t tables = 4 + typeCount * 8;
    size_t cursor = tables, emptyNames = 0;
    for (size_t t = 0; t < typeCount; t++) {
        uint8_t *e = dir + 4 + t * 8;
        put32(e, types[t]);
        put16(e + 4, (uint32_t)cursor);
        put16(e + 6, 0);
        uint8_t *table = dir + cursor;
        size_t n = 0;
        for (size_t i = 0; i < w->count; i++)
            if (w->items[i].type == types[t]) {
                put16(table + 2 + n * 4, w->items[i].id);
                put16(table + 2 + n * 4 + 2, (uint32_t)(i + 1));
                n++;
            }
        put16(table, (uint32_t)n);
        cursor += 2 + n * 4;
    }
    emptyNames = cursor;
    put16(dir, (uint32_t)emptyNames);
    put16(dir + 2, (uint32_t)typeCount);
    put16(dir + emptyNames, 0);
    cursor += 2;
    put16(out + 24, (uint32_t)cursor);
    put16(out + 26, (uint32_t)(4 + w->count * 10));
    uint8_t *files = dir + cursor;
    put32(files, (uint32_t)w->count);
    for (size_t i = 0; i < w->count; i++) {
        uint8_t *e = files + 4 + i * 10;
        size_t size = w->items[i].length;
        put32(e, (uint32_t)offsets[i]);
        put16(e + 4, (uint32_t)(size & 0xffff));
        e[6] = (uint8_t)((size >> 16) & 0xff);
        e[7] = (uint8_t)((size >> 24) & 7);
    }
    if (length) *length = total;
    return out;
}

int MHKWriterSave(const MHKWriter *w, const char *path)
{
    size_t length = 0;
    uint8_t *bytes = path ? MHKWriterBuild(w, &length) : NULL;
    if (!bytes) return -1;
    FILE *f = fopen(path, "wb");
    int ok = f && fwrite(bytes, 1, length, f) == length;
    if (f && fclose(f) != 0) ok = 0;
    free(bytes);
    return ok ? 0 : -1;
}

uint8_t *MHKSoundEncode(const int16_t *samples, size_t count, unsigned rate, size_t *length)
{
    if (!samples || !count || !rate || rate > 0xffff || count > (1u << 28)) return NULL;
    size_t total = 8 + 28 + count * 2;
    uint8_t *out = calloc(1, total);
    if (!out) return NULL;
    memcpy(out, "Data", 4);
    put32(out + 4, (uint32_t)(total - 8));
    uint8_t *header = out + 8;
    put16(header, rate);
    put32(header + 2, (uint32_t)count);
    header[6] = 16;
    header[7] = 1;
    put16(header + 8, 0);
    for (size_t i = 0; i < count; i++)
        put16(header + 28 + i * 2, (uint16_t)samples[i]);
    if (length) *length = total;
    return out;
}
