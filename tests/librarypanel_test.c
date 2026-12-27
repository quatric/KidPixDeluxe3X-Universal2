#include <stdio.h>
#include <string.h>
#include "../src/Engine/RLibraryPanel.h"
static int fails, chosen = -1, chosenCount;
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
    chosenCount++;
}
static RLibraryList list;
static QDEventRecord press(int h, int v, uint32_t when)
{
    QDEventRecord e = {QDMouseDown, 0, when, {(int16_t)v, (int16_t)h}, 0};
    return e;
}
static QDEventRecord key(int c)
{
    QDEventRecord e = {QDKeyDown, (uint32_t)c, 0, {0, 0}, 0};
    return e;
}
int main(void)
{
    RLibraryListInit(&list);
    char name[16];
    for (int i = 0; i < 10; i++) {
        snprintf(name, sizeof name, "R%02d", i);
        RLibraryListAdd(&list, name, 1);
    }
    for (int i = 0; i < 3; i++) {
        snprintf(name, sizeof name, "D%02d", i);
        RLibraryListAdd(&list, name, 0);
    }
    RLibraryListSort(&list); // the ten regular items are 0...9, the 3D ones 10...12
    QDRect content;
    QDSetRect(&content, 100, 50, 300, 50 + 24 + 4 * 16); // 200 wide, four rows
    int cats[2] = {1, 0};
    RLibraryPanel *p = RLibraryPanelNew(&list, &content, "Toons", cats, onChoose, NULL);
    CHECK(p->visibleRows == 4 && RLibraryPanelRowCount(p) == 10 && RLibraryPanelFirstRow(p) == 0);
    CHECK(QDGetControlValue(p->tabs[0]) == 1 && QDGetControlValue(p->tabs[1]) == 0 && list.selection[0] == 0);
    QDEventRecord e;
    // a press on a row selects it (global point = content + local)
    e = press(100 + 20, 50 + 24 + 16 * 2 + 3, 10);
    CHECK(RLibraryPanelHandleEvent(p, &e) && list.selection[0] == 2 && chosenCount == 0);
    e = press(100 + 20, 50 + 24 + 16 * 2 + 3, 20); // the same row 10 ticks later: chosen
    CHECK(RLibraryPanelHandleEvent(p, &e) && chosen == 2 && chosenCount == 1);
    e = press(100 + 20, 50 + 24 + 16 * 3 + 3, 25);
    RLibraryPanelHandleEvent(p, &e);
    e = press(100 + 20, 50 + 24 + 16 * 3 + 3, 80);
    RLibraryPanelHandleEvent(p, &e); // too late: only a selection
    CHECK(list.selection[0] == 3 && chosenCount == 1);
    // a press outside every window is not the panel's
    e = press(10, 10, 0);
    CHECK(!RLibraryPanelHandleEvent(p, &e));
    // keys: down steps and scrolls the selection into view, up steps back; Return chooses
    e = key(31);
    RLibraryPanelHandleEvent(p, &e);
    RLibraryPanelHandleEvent(p, &e);                                // 3 -> 5
    CHECK(list.selection[0] == 5 && RLibraryPanelFirstRow(p) == 2); // rows 2...5 show
    e = key(30);
    RLibraryPanelHandleEvent(p, &e);
    CHECK(list.selection[0] == 4 && RLibraryPanelFirstRow(p) == 2);
    for (int i = 0; i < 5; i++) {
        e = key(30);
        RLibraryPanelHandleEvent(p, &e);
    }
    CHECK(list.selection[0] == 0 && RLibraryPanelFirstRow(p) == 0);
    e = key(13);
    RLibraryPanelHandleEvent(p, &e);
    CHECK(chosen == 0 && chosenCount == 2);
    // down at the end of the regular items does not enter the 3D items
    list.selection[0] = 9;
    RLibraryPanelRefresh(p);
    e = key(31);
    RLibraryPanelHandleEvent(p, &e);
    CHECK(list.selection[0] == 9);
    // the scroll bar: its down arrow (bottom of the bar) scrolls one row, a page press scrolls a page
    QDRect bar;
    (void)bar;
    e = press(100 + 200 - 8, 50 + 24 + 4 * 16 - 4, 200); // the bottom arrow
    RLibraryPanelRefresh(p);
    QDSetControlValue(p->scroll, 0);
    CHECK(RLibraryPanelHandleEvent(p, &e) && RLibraryPanelFirstRow(p) == 1);
    e = press(100 + 200 - 8, 50 + 24 + 4 * 16 - 24, 300); // below the thumb: a page down
    RLibraryPanelHandleEvent(p, &e);
    CHECK(RLibraryPanelFirstRow(p) >= 5 && RLibraryPanelFirstRow(p) <= 6);
    // tabs: a press on the second tab shows the 3D items with their own selection
    e = press(100 + 150, 50 + 5, 400);
    CHECK(RLibraryPanelHandleEvent(p, &e) && list.tab == 1 && RLibraryPanelRowCount(p) == 3 &&
          QDGetControlValue(p->tabs[1]) == 1 && QDGetControlValue(p->tabs[0]) == 0);
    CHECK(list.selection[1] == 10 && RLibraryPanelFirstRow(p) == 0);
    e = key(31);
    RLibraryPanelHandleEvent(p, &e);
    CHECK(list.selection[1] == 11);
    e = press(100 + 20, 50 + 5, 500);
    RLibraryPanelHandleEvent(p, &e); // back to the first tab: its selection is remembered
    CHECK(list.tab == 0 && list.selection[0] == 9);
    // keys go only to the front window
    QDRect other;
    QDSetRect(&other, 400, 400, 450, 450);
    QDWindow *w2 = QDNewWindow(&other, "x", true, false, NULL);
    e = key(13);
    CHECK(!RLibraryPanelHandleEvent(p, &e));
    QDDisposeWindow(w2);
    // drawing: tab titles, row names, the inverted selection, the scroll thumb
    {
        RLibraryPanelSetTabTitles(p, "Toons", "3D toons");
        QDRect bounds;
        QDSetRect(&bounds, 0, 0, 200, 88);
        QDPixMap pm;
        QDGrafPort port;
        QDNewPixMap(&pm, &bounds);
        QDOpenPort(&port, &pm);
        list.selection[0] = 1;
        list.tab = 0;
        RLibraryPanelRefresh(p);
        QDSetControlValue(p->scroll, 0);
        RLibraryPanelDraw(p, &port);
#define INK(l, t, r, b)                                                                                                \
    ({                                                                                                                 \
        int n_ = 0;                                                                                                    \
        for (int v_ = (t); v_ < (b); v_++)                                                                             \
            for (int h_ = (l); h_ < (r); h_++)                                                                         \
                n_ += *QDPixelAddr(&pm, h_, v_) != 0xffffffff;                                                         \
        n_;                                                                                                            \
    })
#define DARK(l, t, r, b)                                                                                               \
    ({                                                                                                                 \
        int n_ = 0;                                                                                                    \
        for (int v_ = (t); v_ < (b); v_++)                                                                             \
            for (int h_ = (l); h_ < (r); h_++)                                                                         \
                n_ += *QDPixelAddr(&pm, h_, v_) == 0xff000000;                                                         \
        n_;                                                                                                            \
    })
        CHECK(DARK(2, 2, 98, 22) > 96 * 20 * 8 / 10); // the current tab is inverted (mostly black)
        CHECK(DARK(102, 2, 198, 22) < 96 * 20 / 4 &&
              INK(104, 4, 190, 20) > 20); // the other has a title in black on white
        CHECK(INK(4, 24, 100, 40) > 20 && DARK(2, 24, 180, 40) < 178 * 16 / 3); // row 0 is text on white, not inverted
        CHECK(DARK(2, 40, 180, 56) > 178 * 16 * 8 / 10);                        // row 1, the selection, is inverted
        CHECK(DARK(185, 40, 197, 60) > 10 * 4 && DARK(185, 80, 197, 87) < 5);   // the thumb is near the top
        QDSetControlValue(p->scroll, 6);
        QDEraseRect(&port, &bounds);
        RLibraryPanelDraw(p, &port);
        CHECK(DARK(185, 66, 197, 86) > 10 * 4 && DARK(185, 40, 197, 46) < 5); // and near the bottom after scrolling
        QDDisposePixMap(&pm);
    }
    RLibraryPanelDispose(p);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
