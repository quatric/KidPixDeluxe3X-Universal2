#include <CoreFoundation/CoreFoundation.h>
#include <string.h>
#include "RPrefsStore.h"

static CFStringRef cf(const char *s)
{
    return CFStringCreateWithCString(NULL, s, kCFStringEncodingUTF8);
}

static void text(CFTypeRef v, char *out)
{
    out[0] = 0;
    if (CFGetTypeID(v) == CFStringGetTypeID())
        CFStringGetCString(v, out, RPREFS_TEXT, kCFStringEncodingUTF8);
    else if (CFGetTypeID(v) == CFNumberGetTypeID()) {
        long long n = 0;
        CFNumberGetValue(v, kCFNumberLongLongType, &n);
        snprintf(out, RPREFS_TEXT, "%lld", n);
    } else if (CFGetTypeID(v) == CFBooleanGetTypeID())
        strcpy(out, CFBooleanGetValue(v) ? "1" : "0");
}

int RPrefsLoad(RPrefs *prefs, const char *applicationID, const char *storeKey)
{
    RPrefsInit(prefs);
    CFStringRef app = cf(applicationID), key = cf(storeKey);
    CFPreferencesAppSynchronize(app);
    CFPropertyListRef store = CFPreferencesCopyAppValue(key, app);
    int count = 0;
    if (store && CFGetTypeID(store) == CFDictionaryGetTypeID()) {
        CFIndex n = CFDictionaryGetCount(store);
        CFTypeRef *sections = malloc((size_t)n * sizeof *sections), *names = malloc((size_t)n * sizeof *names);
        CFDictionaryGetKeysAndValues(store, (const void **)names, (const void **)sections);
        for (CFIndex i = 0; i < n; i++) {
            if (CFGetTypeID(names[i]) != CFStringGetTypeID() || CFGetTypeID(sections[i]) != CFDictionaryGetTypeID())
                continue;
            char section[RPREFS_TEXT];
            CFStringGetCString(names[i], section, sizeof section, kCFStringEncodingUTF8);
            CFIndex m = CFDictionaryGetCount(sections[i]);
            CFTypeRef *keys = malloc((size_t)m * sizeof *keys), *values = malloc((size_t)m * sizeof *values);
            CFDictionaryGetKeysAndValues(sections[i], (const void **)keys, (const void **)values);
            for (CFIndex k = 0; k < m; k++) {
                char name[RPREFS_TEXT], value[RPREFS_TEXT];
                if (CFGetTypeID(keys[k]) != CFStringGetTypeID()) continue;
                CFStringGetCString(keys[k], name, sizeof name, kCFStringEncodingUTF8);
                text(values[k], value);
                if (RPrefsSetString(prefs, section, name, value) == 0) count++;
            }
            free(keys);
            free(values);
        }
        free(sections);
        free(names);
    }
    if (store) CFRelease(store);
    CFRelease(app);
    CFRelease(key);
    return count;
}

int RPrefsSave(const RPrefs *prefs, const char *applicationID, const char *storeKey)
{
    CFStringRef app = cf(applicationID), key = cf(storeKey);
    CFMutableDictionaryRef store =
        CFDictionaryCreateMutable(NULL, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    for (int i = 0; i < prefs->count; i++) {
        const RPrefsEntry *e = &prefs->entries[i];
        CFStringRef section = cf(e->section), name = cf(e->key), value = cf(e->value);
        CFMutableDictionaryRef d = (CFMutableDictionaryRef)CFDictionaryGetValue(store, section);
        if (!d) {
            d = CFDictionaryCreateMutable(NULL, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
            CFDictionarySetValue(store, section, d);
            CFRelease(d);
        }
        CFDictionarySetValue(d, name, value);
        CFRelease(section);
        CFRelease(name);
        CFRelease(value);
    }
    CFPreferencesSetAppValue(key, store, app);
    Boolean ok = CFPreferencesAppSynchronize(app);
    CFRelease(store);
    CFRelease(app);
    CFRelease(key);
    return ok ? 0 : -1;
}

void RPrefsRemove(const char *applicationID, const char *storeKey)
{
    CFStringRef app = cf(applicationID), key = cf(storeKey);
    CFPreferencesSetAppValue(key, NULL, app);
    CFPreferencesAppSynchronize(app);
    CFRelease(app);
    CFRelease(key);
}
