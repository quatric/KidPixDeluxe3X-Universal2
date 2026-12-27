#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RPanelPrefs.h"

void RPrefsInit(RPrefs *p)
{
    memset(p, 0, sizeof *p);
}

static RPrefsEntry *find(const RPrefs *p, const char *section, const char *key)
{
    for (int i = 0; i < p->count; i++)
        if (strcmp(p->entries[i].section, section) == 0 && strcmp(p->entries[i].key, key) == 0)
            return (RPrefsEntry *)&p->entries[i];
    return NULL;
}

int RPrefsSetString(RPrefs *p, const char *section, const char *key, const char *value)
{
    RPrefsEntry *e = find(p, section, key);
    if (!e) {
        if (p->count >= RPREFS_MAX_ENTRIES) return -1;
        e = &p->entries[p->count++];
        memset(e, 0, sizeof *e);
        strncpy(e->section, section, RPREFS_TEXT - 1);
        strncpy(e->key, key, RPREFS_TEXT - 1);
    }
    memset(e->value, 0, RPREFS_TEXT);
    strncpy(e->value, value, RPREFS_TEXT - 1);
    return 0;
}

int RPrefsGetString(const RPrefs *p, const char *section, const char *key, char *out, int size, const char *fallback)
{
    if (!out || size <= 0) return 0x2968;
    out[0] = 0;
    const RPrefsEntry *e = find(p, section, key);
    int status = 0x2968;
    if (e) {
        strncpy(out, e->value, (size_t)size - 1);
        out[size - 1] = 0;
        status = 0;
    }
    if (out[0] == 0 && fallback) {
        strncpy(out, fallback, (size_t)size - 1);
        out[size - 1] = 0;
    }
    return status;
}

void RPrefsSectionForCode(uint32_t code, char *out)
{
    sprintf(out, "%u", code);
}

void RPanelPrefsLoad(const RPrefs *p, const char *section, int count, int16_t *values)
{
    char key[16], text[RPREFS_TEXT];
    for (int i = 0; i < count; i++) {
        sprintf(key, "%d", i);
        RPrefsGetString(p, section, key, text, RPREFS_TEXT, "-1");
        values[i] = (int16_t)atoi(text);
    }
}

void RPanelPrefsSave(RPrefs *p, const char *section, int count, const int16_t *values)
{
    char key[16], text[16];
    for (int i = 0; i < count; i++) {
        sprintf(key, "%d", i);
        sprintf(text, "%d", values[i]);
        RPrefsSetString(p, section, key, text);
    }
}

void RToonsPrefsLoad(const RPrefs *p, RToonsPrefs *out)
{
    char section[16];
    int16_t s[3];
    RPrefsSectionForCode(0x544f4f4e, section); // 'TOON'
    RPanelPrefsLoad(p, section, 3, s);
    out->id = (uint32_t)(uint16_t)s[0] | ((uint32_t)(uint16_t)s[1] << 16);
    out->index = s[2];
    if ((int16_t)(out->id & 0xffff) == -1) {
        out->id = 0;
        out->index = 0;
    }
}

void RToonsPrefsSave(RPrefs *p, const RToonsPrefs *in)
{
    char section[16];
    int16_t s[3] = {(int16_t)(in->id & 0xffff), (int16_t)(in->id >> 16), in->index};
    RPrefsSectionForCode(0x544f4f4e, section);
    RPanelPrefsSave(p, section, 3, s);
}
