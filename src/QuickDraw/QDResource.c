#include <stdlib.h>
#include <string.h>
#include "QDResource.h"

struct QDResource {
    MHKArchive *archive;
    int16_t file;
    uint32_t type;
    int32_t id;
    const uint8_t *data;
    size_t size;
};

static MHKArchive *files[QD_RES_MAX_FILES + 1]; // indexed by reference number
static int16_t order[QD_RES_MAX_FILES], openCount, current, resError;

int16_t QDResError(void)
{
    return resError;
}
int16_t QDCurResFile(void)
{
    return current;
}

int16_t QDOpenResFile(const char *path)
{
    resError = QDNoErr;
    if (openCount >= QD_RES_MAX_FILES) {
        resError = QDResFNotFound;
        return -1;
    }
    MHKArchive *a = path ? MHKArchiveOpen(path) : NULL;
    if (!a) {
        resError = QDResFNotFound;
        return -1;
    }
    int16_t ref = 1;
    while (files[ref])
        ref++;
    files[ref] = a;
    order[openCount++] = ref;
    current = ref;
    return ref;
}

static int valid(int16_t ref)
{
    return ref >= 1 && ref <= QD_RES_MAX_FILES && files[ref];
}

void QDCloseResFile(int16_t ref)
{
    resError = QDNoErr;
    if (!valid(ref)) {
        resError = QDBadRefNum;
        return;
    }
    MHKArchiveClose(files[ref]);
    files[ref] = NULL;
    int k = 0;
    for (int i = 0; i < openCount; i++)
        if (order[i] != ref) order[k++] = order[i];
    openCount = (int16_t)k;
    if (current == ref) current = openCount ? order[openCount - 1] : 0;
}

void QDUseResFile(int16_t ref)
{
    resError = QDNoErr;
    if (!valid(ref)) {
        resError = QDBadRefNum;
        return;
    }
    current = ref;
}

static QDResource *make(int16_t ref, uint32_t type, int32_t id)
{
    size_t size = 0;
    const uint8_t *d = MHKArchiveResourceData(files[ref], type, (uint16_t)id, &size);
    if (!d) return NULL;
    QDResource *r = calloc(1, sizeof *r);
    r->archive = files[ref];
    r->file = ref;
    r->type = type;
    r->id = id;
    r->data = d;
    r->size = size;
    return r;
}

QDResource *QDGet1Resource(uint32_t type, int32_t id)
{
    resError = QDNoErr;
    QDResource *r = valid(current) ? make(current, type, id) : NULL;
    if (!r) resError = QDResNotFound;
    return r;
}

QDResource *QDGetResource(uint32_t type, int32_t id)
{
    resError = QDNoErr;
    for (int i = openCount - 1; i >= 0; i--) {
        QDResource *r = make(order[i], type, id);
        if (r) return r;
    }
    resError = QDResNotFound;
    return NULL;
}

int16_t QDCount1Resources(uint32_t type)
{
    resError = QDNoErr;
    return valid(current) ? (int16_t)MHKArchiveResourceCount(files[current], type) : 0;
}

static int compareIDs(const void *a, const void *b)
{
    return (int)*(const uint16_t *)a - (int)*(const uint16_t *)b;
}

QDResource *QDGet1IndResource(uint32_t type, int16_t index)
{
    resError = QDNoErr;
    if (!valid(current) || index < 1) {
        resError = QDResNotFound;
        return NULL;
    }
    uint32_t n = MHKArchiveResourceCount(files[current], type);
    if ((uint32_t)index > n) {
        resError = QDResNotFound;
        return NULL;
    }
    uint16_t *ids = malloc(n * sizeof *ids);
    MHKArchiveResourceIDs(files[current], type, ids, n);
    qsort(ids, n, sizeof *ids, compareIDs);
    QDResource *r = make(current, type, (int32_t)ids[index - 1]);
    free(ids);
    if (!r) resError = QDResNotFound;
    return r;
}

int16_t QDCount1Types(void)
{
    return valid(current) ? (int16_t)MHKArchiveTypeCount(files[current]) : 0;
}

uint32_t QDGet1IndType(int16_t index)
{
    if (!valid(current) || index < 1 || (uint32_t)index > MHKArchiveTypeCount(files[current])) return 0;
    return MHKArchiveTypeAtIndex(files[current], (uint32_t)index - 1);
}

const uint8_t *QDResourceData(const QDResource *r)
{
    return r ? r->data : NULL;
}
size_t QDResourceSize(const QDResource *r)
{
    return r ? r->size : 0;
}
int16_t QDHomeResFile(const QDResource *r)
{
    return r ? r->file : 0;
}

void QDGetResInfo(const QDResource *r, int32_t *id, uint32_t *type, const char **name)
{
    if (!r) return;
    if (id) *id = r->id;
    if (type) *type = r->type;
    if (name) {
        const char *n = MHKArchiveResourceName(r->archive, r->type, (uint16_t)r->id);
        *name = n ? n : "";
    }
}

void QDReleaseResource(QDResource *r)
{
    free(r);
}
