#include <stdlib.h>
#include <string.h>
#include "RLibraryList.h"

void RLibraryListInit(RLibraryList *list)
{
    memset(list, 0, sizeof *list);
}

void RLibraryListAdd(RLibraryList *list, const char *fileName, int regular)
{
    RLibraryListAddCategory(list, fileName, regular ? 1 : 0);
}

void RLibraryListAddCategory(RLibraryList *list, const char *fileName, int category)
{
    if (list->count >= RLIB_MAX_ITEMS) return;
    RLibraryItem *item = &list->items[list->count++];
    memset(item, 0, sizeof *item);
    strncpy(item->name, fileName, RLIB_NAME - 1);
    char *dot = strchr(item->name, '.');
    if (dot) *dot = 0;
    item->category = category < 0 ? 0 : category >= RLIB_MAX_TABS ? RLIB_MAX_TABS - 1 : category;
}

static int compare(const void *a, const void *b)
{
    const RLibraryItem *x = a, *y = b;
    if (x->category != y->category) return y->category - x->category; // regular (1) first
    return strcmp(x->name, y->name);
}

void RLibraryListSort(RLibraryList *list)
{
    qsort(list->items, (size_t)list->count, sizeof(RLibraryItem), compare);
    int counters[RLIB_MAX_TABS] = {0};
    for (int i = 0; i < list->count; i++)
        list->items[i].number = counters[list->items[i].category]++;
}

int RLibraryListFirstOfSecondCategory(const RLibraryList *list)
{
    for (int i = 0; i < list->count; i++)
        if (list->items[i].category == 0) return i;
    return 0;
}

int RLibraryListSelectTab(RLibraryList *list, int tab)
{
    list->tab = tab < 0 ? 0 : tab >= RLIB_MAX_TABS ? RLIB_MAX_TABS - 1 : tab;
    return list->selection[list->tab];
}

int RLibraryListSelect(RLibraryList *list, int index)
{
    if (index < 0 || index >= list->count) return -1;
    list->selection[list->tab] = index;
    return index;
}

int RLibraryListStep(RLibraryList *list, int direction)
{
    int current = list->selection[list->tab];
    if (direction < 0) {
        if (current < 1) return current;
        int target = strcmp(list->items[current - 1].name, "-") == 0 ? current - 2 : current - 1;
        return RLibraryListSelect(list, target) < 0 ? current : target;
    }
    if (current + 1 >= list->count) return current; // the original: (count - 1) <= index leaves it
    int target = strcmp(list->items[current + 1].name, "-") == 0 ? current + 2 : current + 1;
    return RLibraryListSelect(list, target) < 0 ? current : target;
}
