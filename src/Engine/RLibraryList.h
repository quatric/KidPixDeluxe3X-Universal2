// The item list and selection logic of the library panels (RToonsPanel slots 43, 45 and 24; the stamp and sticker
// panels share the base): items with a name and a category (1 the regular toons, 0 the 3D toons), a running number per
// category, two tabs that each remember their selection, and the up and down keys that step over separator items (named
// "-"). Reconstructed from `FUN_0018e852` (build), `FUN_0018e00c` (where the second category starts) and `FUN_0018ee98`
// (tabs and keys); the drawing and the control plumbing are not part of it.
#ifndef RLIBRARYLIST_H
#define RLIBRARYLIST_H
#include <stddef.h>

#define RLIB_MAX_ITEMS 8192
#define RLIB_NAME      64
#define RLIB_MAX_TABS  24 // the toons and stickers panels use two; the stamp panel has one tab per set (3X has 20)

typedef struct {
    char name[RLIB_NAME];
    int category; // 1: regular toons (the "RegularToons" table), 0: 3D toons or unlisted (below RLIB_MAX_TABS)
    int number;   // the running number within its category, from 0
} RLibraryItem;

typedef struct {
    RLibraryItem items[RLIB_MAX_ITEMS];
    int count;
    int tab; // the current tab, 0 or 1 for the toons and stickers (this[0xf5]), below RLIB_MAX_TABS in general
    int selection[RLIB_MAX_TABS]; // the selection remembered per tab (the shorts at +0x3d6)
} RLibraryList;

void RLibraryListInit(RLibraryList *list);
// Adds one library entry (its name cut at the first '.'); `regular` is what the panel's table lookup found. Call
// RLibraryListSort after.
void RLibraryListAdd(RLibraryList *list, const char *fileName, int regular);
// Like RLibraryListAdd with any category below RLIB_MAX_TABS (the stamp panel: the set number).
void RLibraryListAddCategory(RLibraryList *list, const char *fileName, int category);
// Sorts by category (regular first, as slot 43 expects) and name, then numbers the items per category.
void RLibraryListSort(RLibraryList *list);
// Slot 43: the index of the first item whose category is 0 (where the 3D toons start), or 0 when there is none.
int RLibraryListFirstOfSecondCategory(const RLibraryList *list);
// Codes 0x12e and 0x12f: choose tab 0 or 1 (any tab below RLIB_MAX_TABS, others are clamped); returns the selection
// remembered for it.
int RLibraryListSelectTab(RLibraryList *list, int tab);
// Selecting an item remembers it for the current tab and returns it (-1 when out of range).
int RLibraryListSelect(RLibraryList *list, int index);
// The up (direction -1) and down (+1) keys: from the current selection, one item, two when that item is a separator
// ("-"); nothing happens at either end (the down key only when the item after the current one exists). Returns the new
// selection.
int RLibraryListStep(RLibraryList *list, int direction);
#endif
