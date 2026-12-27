#include "KPConfig.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *section, *key, *value;
} Entry;
struct KPConfig {
    Entry *entries;
    size_t count, capacity;
    char **sections;
    size_t sectionCount;
};

static int equalNoCase(const char *a, const char *b)
{
    for (; *a && *b; a++, b++)
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
    return *a == *b;
}

static char *trimmedCopy(const char *s, size_t length)
{
    while (length && isspace((unsigned char)*s)) {
        s++;
        length--;
    }
    while (length && isspace((unsigned char)s[length - 1]))
        length--;
    char *out = malloc(length + 1);
    memcpy(out, s, length);
    out[length] = 0;
    return out;
}

KPConfig *KPConfigCreateWithText(const char *text)
{
    KPConfig *c = calloc(1, sizeof *c);
    char *section = strdup("");
    const char *p = text;
    while (*p) {
        const char *end = strchr(p, '\n');
        size_t length = end ? (size_t)(end - p) : strlen(p);
        const char *line = p;
        p = end ? end + 1 : p + length;
        while (length && isspace((unsigned char)*line)) {
            line++;
            length--;
        }
        if (!length || *line == ';' || (length > 1 && line[0] == '/' && line[1] == '/')) continue;
        if (*line == '[') {
            const char *close = memchr(line, ']', length);
            if (!close) continue;
            free(section);
            section = trimmedCopy(line + 1, (size_t)(close - line - 1));
            c->sections = realloc(c->sections, (c->sectionCount + 1) * sizeof(char *));
            c->sections[c->sectionCount++] = strdup(section);
            continue;
        }
        const char *eq = memchr(line, '=', length);
        if (!eq) continue;
        if (c->count == c->capacity) {
            c->capacity = c->capacity ? c->capacity * 2 : 64;
            c->entries = realloc(c->entries, c->capacity * sizeof(Entry));
        }
        Entry *e = &c->entries[c->count++];
        e->section = strdup(section);
        e->key = trimmedCopy(line, (size_t)(eq - line));
        // A trailing '//' comment after a value is dropped.
        size_t vlen = length - (size_t)(eq + 1 - line);
        const char *comment = NULL;
        for (size_t i = 0; i + 1 < vlen; i++)
            if (eq[1 + i] == '/' && eq[2 + i] == '/') {
                comment = eq + 1 + i;
                break;
            }
        if (comment) vlen = (size_t)(comment - (eq + 1));
        e->value = trimmedCopy(eq + 1, vlen);
    }
    free(section);
    return c;
}

KPConfig *KPConfigCreateWithFile(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buffer = malloc((size_t)size + 1);
    size_t got = fread(buffer, 1, (size_t)size, f);
    buffer[got] = 0;
    fclose(f);
    KPConfig *c = KPConfigCreateWithText(buffer);
    free(buffer);
    return c;
}

void KPConfigFree(KPConfig *c)
{
    if (!c) return;
    for (size_t i = 0; i < c->count; i++) {
        free(c->entries[i].section);
        free(c->entries[i].key);
        free(c->entries[i].value);
    }
    for (size_t i = 0; i < c->sectionCount; i++)
        free(c->sections[i]);
    free(c->entries);
    free(c->sections);
    free(c);
}

int KPConfigGetString(const KPConfig *c, const char *section, const char *key, const char **value)
{
    for (size_t i = 0; i < c->count; i++)
        if (equalNoCase(c->entries[i].section, section) && equalNoCase(c->entries[i].key, key)) {
            if (value) *value = c->entries[i].value;
            return 1;
        }
    return 0;
}

int KPConfigGetInt(const KPConfig *c, const char *section, const char *key, int fallback)
{
    const char *v;
    if (!KPConfigGetString(c, section, key, &v)) return fallback;
    char *end;
    long n = strtol(v, &end, 10);
    return end == v ? fallback : (int)n;
}

// FUN_00217fe9: whether the value begins with the word, ignoring case (the original compares with the case bit masked
// off).
static int beginsWith(const char *value, const char *word)
{
    for (; *word; word++, value++)
        if (!*value || ((*value ^ *word) & 0xdf)) return 0;
    return 1;
}

int KPConfigGetBool(const KPConfig *c, const char *section, const char *key, int fallback)
{
    const char *v;
    if (!KPConfigGetString(c, section, key, &v)) return fallback;
    if (beginsWith(v, "true") || beginsWith(v, "yes") || beginsWith(v, "on") || beginsWith(v, "1")) return 1;
    if (beginsWith(v, "false") || beginsWith(v, "no") || beginsWith(v, "off") || beginsWith(v, "0")) return 0;
    return fallback;
}

int KPConfigHasSection(const KPConfig *c, const char *section)
{
    for (size_t i = 0; i < c->sectionCount; i++)
        if (equalNoCase(c->sections[i], section)) return 1;
    return 0;
}
