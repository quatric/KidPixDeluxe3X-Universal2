#include <stdio.h>
#include <string.h>
#include "../src/Engine/RLibraryPanel.h"
static int fails, chosen = -1;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static void onChoose(void *user, int item)
{
    (void)user;
    chosen = item;
}
static RLibraryList list;
static QDEventRecord press(int h, int v, uint32_t when)
{
    QDEventRecord e = {QDMouseDown, 0, when, {(int16_t)v, (int16_t)h}, 0};
    return e;
}
int main(void)
{
    // the stamp panel: one tab per set, the set number is the category (sets of 3, 5, 2 and 4 items)
    static const int sizes[4] = {3, 5, 2, 4};
    RLibraryListInit(&list);
    char name[32];
    for (int s = 0; s < 4; s++)
        for (int i = 0; i < sizes[s]; i++) {
            snprintf(name, sizeof name, "S%d #%02d", s, i);
            RLibraryListAddCategory(&list, name, s);
        }
    RLibraryListSort(&list);
    QDRect content;
    QDSetRect(&content, 0, 0, 200, 24 + 4 * 16); // 200 wide: four tabs of 50
    int cats[4] = {0, 1, 2, 3};
    RLibraryPanel *p = RLibraryPanelNewTabs(&list, &content, "Stamps", cats, 4, onChoose, NULL);
    CHECK(p->tabCount == 4 && RLibraryPanelRowCount(p) == 3 && QDGetControlValue(p->tabs[0]) == 1 &&
          QDGetControlValue(p->tabs[3]) == 0);
    // a press on the third tab (x 100 to 150) shows its set; the other tabs' radio buttons let go
    QDEventRecord e = press(110, 5, 10);
    CHECK(RLibraryPanelHandleEvent(p, &e) && list.tab == 2 && RLibraryPanelRowCount(p) == 2);
    CHECK(QDGetControlValue(p->tabs[2]) == 1 && QDGetControlValue(p->tabs[0]) == 0 &&
          QDGetControlValue(p->tabs[1]) == 0);
    int first = RLibraryPanelItemAtRow(p, 0);
    CHECK(first >= 0 && list.items[first].category == 2 && list.selection[2] == first);
    // each tab remembers its own selection
    e = press(10, 24 + 16 + 3, 20);
    RLibraryPanelHandleEvent(p, &e); // set 2 row 1
    int picked = list.selection[2];
    e = press(160, 5, 30);
    CHECK(RLibraryPanelHandleEvent(p, &e) && list.tab == 3 && RLibraryPanelRowCount(p) == 4);
    e = press(10, 5, 40);
    RLibraryPanelHandleEvent(p, &e); // back to set 0
    e = press(110, 5, 50);
    RLibraryPanelHandleEvent(p, &e);
    CHECK(list.tab == 2 && list.selection[2] == picked);
    // a double press chooses an item of the shown set
    e = press(10, 24 + 3, 60);
    RLibraryPanelHandleEvent(p, &e);
    e = press(10, 24 + 3, 70);
    RLibraryPanelHandleEvent(p, &e);
    CHECK(chosen >= 0 && list.items[chosen].category == 2);
    // the titles and the drawing of all four tabs
    for (int t = 0; t < 4; t++) {
        snprintf(name, sizeof name, "%d", t + 1);
        RLibraryPanelSetTabTitle(p, t, name);
    }
    CHECK(strcmp(p->tabTitles[3], "4") == 0);
    QDRect bounds;
    QDSetRect(&bounds, 0, 0, 200, 24 + 4 * 16);
    QDPixMap pix;
    QDNewPixMap(&pix, &bounds);
    QDGrafPort port;
    QDOpenPort(&port, &pix);
    RLibraryPanelDraw(p, &port);
    int dark = 0;
    for (int y = 0; y < 24; y++)
        for (int x = 0; x < 200; x++)
            if ((pix.pixels[y * (pix.rowWords) + x] & 0xffffff) == 0) dark++;
    CHECK(dark > 100);
    QDDisposePixMap(&pix);
    RLibraryPanelDispose(p);
    // the original's layout: two handles stacked on the right edge (42 wide, 45 high, the second 28 below the first),
    // rows from the top
    {
        RLibraryList two;
        RLibraryListInit(&two);
        for (int i = 0; i < 12; i++) {
            snprintf(name, sizeof name, "A%02d", i);
            RLibraryListAddCategory(&two, name, 0);
        }
        for (int i = 0; i < 3; i++) {
            snprintf(name, sizeof name, "B%02d", i);
            RLibraryListAddCategory(&two, name, 1);
        }
        RLibraryListSort(&two);
        QDRect big;
        QDSetRect(&big, 0, 0, 200, 96);
        int c2[2] = {0, 1};
        RLibraryPanel *h = RLibraryPanelNewTabs(&two, &big, "Handles", c2, 2, onChoose, NULL);
        CHECK(h->visibleRows == 4 && h->topOffset == 24);
        RLibraryPanelUseHandles(h, 42, 45, 28);
        CHECK(h->topOffset == 0 && h->visibleRows == 6 && h->handleWidth == 42 && h->skipTabs);
        QDEventRecord ev = press(10, 5, 10); // the first row is at the very top now
        CHECK(RLibraryPanelHandleEvent(h, &ev) && two.selection[0] == 3 && two.tab == 0);
        ev = press(10, 16 * 2 + 3, 20);
        RLibraryPanelHandleEvent(h, &ev);
        CHECK(two.selection[0] == 5); // category 1 sorts first: tab 0 starts at item 3
        ev = press(190, 60, 30);      // the second handle, below the overlap
        CHECK(RLibraryPanelHandleEvent(h, &ev) && two.tab == 1 && RLibraryPanelRowCount(h) == 3);
        ev = press(190, 5, 40); // the first handle, above the overlap
        CHECK(RLibraryPanelHandleEvent(h, &ev) && two.tab == 0);
        ev = press(100, 5, 50); // left of the scroll bar is a row, not the handle column
        RLibraryPanelHandleEvent(h, &ev);
        CHECK(two.selection[0] == 3);
        // the scroll bar sits left of the handles: its down arrow scrolls
        ev = press(200 - 42 - 8, 90, 60);
        CHECK(RLibraryPanelHandleEvent(h, &ev) && RLibraryPanelFirstRow(h) == 1);
        QDRect b2;
        QDSetRect(&b2, 0, 0, 200, 96);
        QDPixMap px;
        QDNewPixMap(&px, &b2);
        QDGrafPort pt;
        QDOpenPort(&pt, &px);
        RLibraryPanelDraw(h, &pt); // draws with no tab strip
        QDDisposePixMap(&px);
        RLibraryPanelDispose(h);
        RLibraryPanel *three = RLibraryPanelNewTabs(&two, &big, "Three", (int[]){0, 1, 2}, 3, onChoose, NULL);
        RLibraryPanelUseHandles(three, 42, 45, 28); // only for two tabs
        CHECK(three->topOffset == 24 && three->handleWidth == 0);
        RLibraryPanelDispose(three);
    }
    // at most RLIB_MAX_TABS and at least two tabs
    int many[40];
    for (int i = 0; i < 40; i++)
        many[i] = i;
    p = RLibraryPanelNewTabs(&list, &content, "Many", many, 40, onChoose, NULL);
    CHECK(p->tabCount == RLIB_MAX_TABS);
    RLibraryPanelDispose(p);
    p = RLibraryPanelNewTabs(&list, &content, "One", many, 1, onChoose, NULL);
    CHECK(p->tabCount == 2);
    RLibraryPanelDispose(p);
    if (!fails) printf("librarytabs_test: ok\n");
    return fails;
}
