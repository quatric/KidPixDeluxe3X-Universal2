// Rembrandt::RPanelPrefs (vtable 0x34bc80, 4 slots) and the profile store under it. The store is a dictionary of
// sections that hold string values (`FUN_000cda54` finds a CFString for a section and key; `FUN_000cdcdc` copies it
// out, or a default when it is missing; `FUN_000cdb36` writes one). A panel's preferences are one section, named by the
// decimal text of a four-character code
// (`FUN_00162e0c`: 'TOON' is "1414483790"), whose keys are the decimal indices "0", "1", ... and whose values are
// decimal strings: slot 2 (`FUN_000c60ba`, load) reads as many shorts as the class's own slot `+0x10` says, each by
// `atoi` with the default "-1", and slot 3
// (`FUN_000c5ffe`, save) writes them back. This is the in-memory model of both; where the store lives on disk was not
// read.
#ifndef RPANELPREFS_H
#define RPANELPREFS_H
#include <stdint.h>

#define RPREFS_MAX_ENTRIES 512
#define RPREFS_TEXT        64

typedef struct {
    char section[RPREFS_TEXT];
    char key[RPREFS_TEXT];
    char value[RPREFS_TEXT];
} RPrefsEntry;

typedef struct {
    RPrefsEntry entries[RPREFS_MAX_ENTRIES];
    int count;
} RPrefs;

void RPrefsInit(RPrefs *p);
// `FUN_000cdb36`: sets a value (replacing an existing one). Returns 0, or -1 when the store is full.
int RPrefsSetString(RPrefs *p, const char *section, const char *key, const char *value);
// `FUN_000cdcdc`: copies the value to out (cut to `size` - 1), or `fallback` when there is none; returns 0, or 0x2968
// when `out` is NULL or `size` is 0 or the value is missing (the original sets the error and still copies the default).
int RPrefsGetString(const RPrefs *p, const char *section, const char *key, char *out, int size, const char *fallback);
// The section name for a four-character code: its value in decimal (`FUN_00162e0c` with base 10).
void RPrefsSectionForCode(uint32_t code, char *out);
// Slot 2: `count` shorts from keys "0" to "count - 1" of the section, "-1" where a key is missing.
void RPanelPrefsLoad(const RPrefs *p, const char *section, int count, int16_t *values);
// Slot 3: writes the shorts under the same keys.
void RPanelPrefsSave(RPrefs *p, const char *section, int count, const int16_t *values);

// `RToonsPanel` slot 20 (`FUN_0018ed2c`) reads its three shorts as a 32 bit id (the first two, low half first, as on
// i386) and a 16 bit index; an id whose low 16 bits are -1 means nothing was saved and both become 0. Slot 21
// (`FUN_0018e38c`) writes them back.
typedef struct {
    uint32_t id;
    int16_t index;
} RToonsPrefs;
void RToonsPrefsLoad(const RPrefs *p, RToonsPrefs *out);
void RToonsPrefsSave(RPrefs *p, const RToonsPrefs *in);
#endif
