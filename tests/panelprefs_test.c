#include <stdio.h>
#include <string.h>
#include "../src/Engine/RPanelPrefs.h"
#include "../src/Engine/RPrefsStore.h"
#include <stdlib.h>
#include <unistd.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static RPrefs prefs;
int main(void)
{
    RPrefsInit(&prefs);
    char section[16], out[64];
    RPrefsSectionForCode(0x544f4f4e, section);
    CHECK(strcmp(section, "1414483790") == 0); // 'TOON'
    // the store: a missing value gives the default and the error, a present one copies out (cut to the buffer)
    CHECK(RPrefsGetString(&prefs, "s", "k", out, 64, "dflt") == 0x2968 && strcmp(out, "dflt") == 0);
    CHECK(RPrefsGetString(&prefs, "s", "k", NULL, 64, "x") == 0x2968 &&
          RPrefsGetString(&prefs, "s", "k", out, 0, "x") == 0x2968);
    CHECK(RPrefsSetString(&prefs, "s", "k", "hello") == 0 && RPrefsGetString(&prefs, "s", "k", out, 64, "dflt") == 0 &&
          strcmp(out, "hello") == 0);
    CHECK(RPrefsGetString(&prefs, "s", "k", out, 4, NULL) == 0 && strcmp(out, "hel") == 0);
    RPrefsSetString(&prefs, "s", "k", "again");
    CHECK(prefs.count == 1); // replaced, not added
    CHECK(RPrefsGetString(&prefs, "other", "k", out, 64, "-1") == 0x2968 &&
          strcmp(out, "-1") == 0); // sections are separate
    // slots 2 and 3: shorts under the keys "0", "1", ... default -1
    int16_t v[4] = {7, 7, 7, 7};
    RPanelPrefsLoad(&prefs, "panel", 4, v);
    CHECK(v[0] == -1 && v[1] == -1 && v[2] == -1 && v[3] == -1);
    int16_t w[4] = {12, -300, 0, 32767};
    RPanelPrefsSave(&prefs, "panel", 4, w);
    CHECK(RPrefsGetString(&prefs, "panel", "1", out, 64, NULL) == 0 && strcmp(out, "-300") == 0);
    RPanelPrefsLoad(&prefs, "panel", 4, v);
    CHECK(memcmp(v, w, sizeof v) == 0);
    // the toons panel: nothing saved gives id 0 and index 0; a saved selection comes back as id and index
    RToonsPrefs t = {99, 99};
    RToonsPrefsLoad(&prefs, &t);
    CHECK(t.id == 0 && t.index == 0);
    t.id = 0x00123456;
    t.index = 41;
    RToonsPrefsSave(&prefs, &t);
    RToonsPrefs back = {0, 0};
    RToonsPrefsLoad(&prefs, &back);
    CHECK(back.id == 0x00123456 && back.index == 41);
    CHECK(RPrefsGetString(&prefs, "1414483790", "0", out, 64, NULL) == 0 && strcmp(out, "13398") == 0 &&
          RPrefsGetString(&prefs, "1414483790", "1", out, 64, NULL) == 0 && strcmp(out, "18") == 0); // low half first
    t.id = 0xffff;
    RToonsPrefsSave(&prefs, &t); // an id of -1 in the low half reads back as none
    RToonsPrefsLoad(&prefs, &back);
    CHECK(back.id == 0 && back.index == 0);
    // the store holds RPREFS_MAX_ENTRIES entries
    RPrefsInit(&prefs);
    char key[16], last = 0;
    for (int i = 0; i < RPREFS_MAX_ENTRIES + 3; i++) {
        sprintf(key, "%d", i);
        if (RPrefsSetString(&prefs, "big", key, "1") < 0) last = 1;
    }
    CHECK(last == 1 && prefs.count == RPREFS_MAX_ENTRIES);
    // the store on disk: CFPreferences with the plist given by an absolute path (kept in the scratch folder, not in
    // ~/Library/Preferences)
    {
        const char *tmp = getenv("TMPDIR");
        char app[1100], plist[1200];
        snprintf(app, sizeof app, "%s/panelprefs%d", tmp && *tmp ? tmp : "/tmp", (int)getpid());
        snprintf(plist, sizeof plist, "%s.plist", app);
        RPrefsInit(&prefs);
        RToonsPrefs saved = {0x00070008, 12}, loaded = {0, 0};
        RToonsPrefsSave(&prefs, &saved);
        RPanelPrefsSave(&prefs, "other", 2, (int16_t[]){5, -6});
        CHECK(RPrefsSave(&prefs, app, "KidPixPrefs") == 0);
        RPrefs fresh;
        CHECK(RPrefsLoad(&fresh, app, "KidPixPrefs") == 5); // 3 + 2 entries
        RToonsPrefsLoad(&fresh, &loaded);
        CHECK(loaded.id == 0x00070008 && loaded.index == 12);
        int16_t other[2];
        RPanelPrefsLoad(&fresh, "other", 2, other);
        CHECK(other[0] == 5 && other[1] == -6);
        CHECK(RPrefsLoad(&fresh, app, "NoSuchStore") == 0 && fresh.count == 0); // a missing store reads as empty
        RPrefsRemove(app, "KidPixPrefs");
        CHECK(RPrefsLoad(&fresh, app, "KidPixPrefs") == 0);
        unlink(plist);
    }
    if (!fails) printf("panelprefs_test: ok\n");
    return fails;
}
