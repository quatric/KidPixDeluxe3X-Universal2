// Reader for KPD3.cfg, the INI file of the original app (en.lproj/KPD3.cfg): [Section] headers, "key = value"
// lines (spaces or tabs around the equals sign, keys case-insensitive: the file has both densityBias and
// densitybias), comments starting with ';' or '//'. File sets ("File_0 = ...") and tool settings share the format.
#ifndef KPConfig_h
#define KPConfig_h

#ifdef __cplusplus
extern "C" {
#endif

typedef struct KPConfig KPConfig;

KPConfig *KPConfigCreateWithText(const char *text);
KPConfig *KPConfigCreateWithFile(const char *path); // NULL when the file cannot be read
void KPConfigFree(KPConfig *config);

// Looks a value up; returns 1 and fills the output when the section and key exist.
int KPConfigGetString(const KPConfig *config, const char *section, const char *key, const char **value);
// The integer value, or `fallback` when the key is missing or not a number (a quoted string, a word).
int KPConfigGetInt(const KPConfig *config, const char *section, const char *key, int fallback);
// A yes/no value as the engine's reader (FUN_00242d9a) takes it: the value begins, ignoring case, with true, yes, on or
// 1 (true) or false, no, off or 0 (false); anything else, or a missing key, gives `fallback`. Only the beginning
// counts.
int KPConfigGetBool(const KPConfig *config, const char *section, const char *key, int fallback);
int KPConfigHasSection(const KPConfig *config, const char *section);

#ifdef __cplusplus
}
#endif

#endif
