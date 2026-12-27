#include "MHK.h"
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

typedef struct {
    uint32_t offset;
    uint32_t size;
} MHKFile;

typedef struct {
    uint16_t resourceID;
    uint16_t fileIndex;
    uint16_t nameIndex; // 0 when unnamed
} MHKEntry;

typedef struct {
    uint32_t tag;
    uint32_t count;
    MHKEntry *entries;
} MHKType;

struct MHKArchive {
    const uint8_t *data;
    size_t length;
    int mapped;
    uint32_t fileCount;
    MHKFile *files;
    uint32_t typeCount;
    MHKType *types;
    uint32_t namesOffset;
};

static uint16_t be16(const uint8_t *p)
{
    return (uint16_t)(p[0] << 8 | p[1]);
}
static uint32_t be32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
}

static int inRange(const MHKArchive *a, size_t offset, size_t size)
{
    return offset <= a->length && size <= a->length - offset;
}

// Layout: "MHWK", u32 size, "RSRC", u16 version, u16 compaction, u32 file
// size, u32 directory offset, u16 file table offset, u16 file table size. The
// directory has u16 name list offset and u16 type count, then per type a tag,
// u16 resource table offset and u16 name table offset (all relative to the
// directory). A resource table is u16 count and (u16 id, u16 file index from
// 1) pairs; a name table is u16 count and (u16 name offset, u16 file index)
// pairs. The file table is u32 count and 10-byte entries: u32 offset, u16 size
// low, u8 size 16-23, u8 flags (low three bits are size 24-26), u16 unused.
static MHKArchive *MHKArchiveParse(const uint8_t *data, size_t length, int mapped)
{
    MHKArchive *a = calloc(1, sizeof(*a));
    if (!a) return NULL;
    a->data = data;
    a->length = length;
    a->mapped = mapped;
    if (length < 28 || memcmp(data, "MHWK", 4) || memcmp(data + 8, "RSRC", 4)) goto fail;
    uint32_t base = be32(data + 20);
    uint32_t fileTable = base + be16(data + 24);
    if (!inRange(a, base, 4) || !inRange(a, fileTable, 4)) goto fail;
    a->namesOffset = be16(data + base);
    a->typeCount = be16(data + base + 2);
    a->fileCount = be32(data + fileTable);
    if (!inRange(a, fileTable + 4, (size_t)a->fileCount * 10) || !inRange(a, base + 4, (size_t)a->typeCount * 8))
        goto fail;
    a->files = calloc(a->fileCount ? a->fileCount : 1, sizeof(MHKFile));
    a->types = calloc(a->typeCount ? a->typeCount : 1, sizeof(MHKType));
    if (!a->files || !a->types) goto fail;
    for (uint32_t i = 0; i < a->fileCount; i++) {
        const uint8_t *e = data + fileTable + 4 + i * 10;
        a->files[i].offset = be32(e);
        a->files[i].size = be16(e + 4) | (uint32_t)e[6] << 16 | (uint32_t)(e[7] & 7) << 24;
    }
    for (uint32_t t = 0; t < a->typeCount; t++) {
        const uint8_t *e = data + base + 4 + t * 8;
        MHKType *type = &a->types[t];
        type->tag = be32(e);
        uint32_t resourceTable = base + be16(e + 4);
        uint32_t nameTable = base + be16(e + 6);
        if (!inRange(a, resourceTable, 2)) goto fail;
        type->count = be16(data + resourceTable);
        if (!inRange(a, resourceTable + 2, (size_t)type->count * 4)) goto fail;
        type->entries = calloc(type->count ? type->count : 1, sizeof(MHKEntry));
        if (!type->entries) goto fail;
        for (uint32_t i = 0; i < type->count; i++) {
            const uint8_t *r = data + resourceTable + 2 + i * 4;
            type->entries[i].resourceID = be16(r);
            type->entries[i].fileIndex = be16(r + 2);
        }
        if (be16(e + 6) && inRange(a, nameTable, 2)) {
            uint32_t names = be16(data + nameTable);
            if (inRange(a, nameTable + 2, (size_t)names * 4)) {
                for (uint32_t i = 0; i < names; i++) {
                    const uint8_t *n = data + nameTable + 2 + i * 4;
                    uint16_t fileIndex = be16(n + 2);
                    for (uint32_t k = 0; k < type->count; k++)
                        if (type->entries[k].fileIndex == fileIndex)
                            type->entries[k].nameIndex = (uint16_t)(be16(n) + 1);
                }
            }
        }
    }
    return a;
fail:
    MHKArchiveClose(a);
    return NULL;
}

MHKArchive *MHKArchiveOpenData(const void *data, size_t length)
{
    return MHKArchiveParse(data, length, 0);
}

MHKArchive *MHKArchiveOpen(const char *path)
{
    int fd = open(path, O_RDONLY);
    if (fd < 0) return NULL;
    struct stat st;
    if (fstat(fd, &st) != 0 || st.st_size <= 0) {
        close(fd);
        return NULL;
    }
    void *map = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);
    if (map == MAP_FAILED) return NULL;
    MHKArchive *a = MHKArchiveParse(map, (size_t)st.st_size, 1);
    if (!a) munmap(map, (size_t)st.st_size);
    return a;
}

void MHKArchiveClose(MHKArchive *a)
{
    if (!a) return;
    for (uint32_t t = 0; t < a->typeCount && a->types; t++)
        free(a->types[t].entries);
    free(a->types);
    free(a->files);
    if (a->mapped) munmap((void *)a->data, a->length);
    free(a);
}

static const MHKType *findType(const MHKArchive *a, uint32_t tag)
{
    for (uint32_t t = 0; t < a->typeCount; t++)
        if (a->types[t].tag == tag) return &a->types[t];
    return NULL;
}

static const MHKEntry *findEntry(const MHKType *type, uint16_t resourceID)
{
    for (uint32_t i = 0; i < type->count; i++)
        if (type->entries[i].resourceID == resourceID) return &type->entries[i];
    return NULL;
}

uint32_t MHKArchiveTypeCount(const MHKArchive *a)
{
    return a->typeCount;
}

uint32_t MHKArchiveTypeAtIndex(const MHKArchive *a, uint32_t index)
{
    return index < a->typeCount ? a->types[index].tag : 0;
}

uint32_t MHKArchiveResourceCount(const MHKArchive *a, uint32_t type)
{
    const MHKType *t = findType(a, type);
    return t ? t->count : 0;
}

uint32_t MHKArchiveResourceIDs(const MHKArchive *a, uint32_t type, uint16_t *ids, uint32_t capacity)
{
    const MHKType *t = findType(a, type);
    if (!t) return 0;
    for (uint32_t i = 0; i < t->count && i < capacity; i++)
        ids[i] = t->entries[i].resourceID;
    return t->count;
}

const uint8_t *MHKArchiveResourceData(const MHKArchive *a, uint32_t type, uint16_t resourceID, size_t *length)
{
    const MHKType *t = findType(a, type);
    const MHKEntry *e = t ? findEntry(t, resourceID) : NULL;
    if (!e || e->fileIndex == 0 || e->fileIndex > a->fileCount) return NULL;
    const MHKFile *f = &a->files[e->fileIndex - 1];
    if (!inRange(a, f->offset, f->size)) return NULL;
    if (length) *length = f->size;
    return a->data + f->offset;
}

// The name table of the original stores offsets into the archive's name list,
// which sits at namesOffset past the directory base; the name is kept in the
// entry as offset + 1 so zero can mean unnamed.
const char *MHKArchiveResourceName(const MHKArchive *a, uint32_t type, uint16_t resourceID)
{
    const MHKType *t = findType(a, type);
    const MHKEntry *e = t ? findEntry(t, resourceID) : NULL;
    if (!e || !e->nameIndex) return NULL;
    size_t offset = be32(a->data + 20) + a->namesOffset + (size_t)(e->nameIndex - 1);
    if (offset >= a->length) return NULL;
    const uint8_t *s = a->data + offset;
    size_t room = a->length - offset;
    return memchr(s, 0, room) ? (const char *)s : NULL;
}
