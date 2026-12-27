// Where the panels' preferences live (`FUN_000cd600`, `FUN_000cd670`, `FUN_000cd7c8`, `FUN_000cd890`, `FUN_000cd33a`):
// the application's CFPreferences. The store reference of RPanelPrefs is the name of one top-level preference key; its
// value is a dictionary of sections and each section a dictionary of string values (`FUN_000cd600` reads the key with
// CFPreferencesCopyAppValue and, when the user has none, falls back to the dictionary of defaults the application
// loaded; `FUN_000cd670` writes a changed section back with the others kept; `FUN_000cd33a`, called by the panels' load
// and save, is CFPreferencesAppSynchronize). RPrefsLoad and RPrefsSave move an RPrefs model (src/Engine/RPanelPrefs) to
// and from it. The application ID may be an absolute path to a plist (as CFPreferences takes).
#ifndef RPREFSSTORE_H
#define RPREFSSTORE_H
#include "RPanelPrefs.h"

// Reads the store: synchronizes, then fills `prefs` (replacing its entries) with every string, number or boolean value
// of every section (numbers and booleans as decimal text). A missing store leaves it empty. Returns the number of
// entries read.
int RPrefsLoad(RPrefs *prefs, const char *applicationID, const char *storeKey);
// Writes the model as the store's dictionary of sections and synchronizes. Returns 0, or -1 when the store could not be
// written.
int RPrefsSave(const RPrefs *prefs, const char *applicationID, const char *storeKey);
// Removes the store key (and synchronizes).
void RPrefsRemove(const char *applicationID, const char *storeKey);
#endif
