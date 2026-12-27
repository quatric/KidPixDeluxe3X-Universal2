// A library panel on the QuickDraw shim's window and control managers: the first consumer of the shell's event queue.
// It owns a QDWindow, a QDControlList with the two tab radio buttons and a vertical scroll bar, and shows the items of
// the RLibraryList that belong to the current tab as rows. It handles QDEvent records (QDMouseDown and QDKeyDown): a
// press on a tab chooses it (RLibraryListSelectTab, codes 0x12e and 0x12f of RToonsPanel slot 24), a press on the
// scroll bar scrolls by its arrows and pages, a press on a row selects it and a second press on the same row within 20
// ticks chooses it; the up and down keys (Mac control characters 30 and 31) step over separators and keep the selection
// in view, Return chooses the selected item.
#ifndef RLIBRARYPANEL_H
#define RLIBRARYPANEL_H
#include "RLibraryList.h"
#include "../QuickDraw/QDWindow.h"
#include "../QuickDraw/QDControl.h"
#include "../QuickDraw/QDEvent.h"
#include "../QuickDraw/QDGrafPort.h"
#include "../QuickDraw/QDText.h"

enum {
    RLibraryPanelTabHeight = 24,
    RLibraryPanelRowHeight = 16,
    RLibraryPanelScrollWidth = 16,
    RLibraryPanelTabsPerRow = 12
};

typedef struct RLibraryPanel {
    QDWindow *window;
    QDControlList *controls;
    QDControl *tabs[RLIB_MAX_TABS];
    int tabCount; // 2 for the toons and stickers panels
    QDControl *scroll;
    RLibraryList *list;               // not owned
    int categoryOfTab[RLIB_MAX_TABS]; // the category of the items each tab shows
    int visibleRows;
    void (*onChoose)(void *user, int itemIndex); // an item was chosen (double press or Return)
    void *user;
    char tabTitles[RLIB_MAX_TABS][32];
    int topOffset;   // where the rows start below the top of the window: the tab rows' height, 0 with handles
    int handleWidth; // the width of the column the stacked tab handles take at the right edge (0 without them)
    int skipTabs; // set by a host that draws the tab strip itself (with the original's art): RLibraryPanelDraw leaves
                  // it out
    int contentWidth, contentHeight; // the window content size
    int lastRow;                     // the row of the last press and its time, for the double press
    uint32_t lastWhen;
} RLibraryPanel;

// `content` is the window's content rectangle in global coordinates (tabs on top, rows below, the scroll bar at the
// right edge).
RLibraryPanel *RLibraryPanelNew(RLibraryList *list, const QDRect *content, const char *title,
                                const int categoryOfTab[2], void (*onChoose)(void *user, int itemIndex), void *user);
// The same with `tabCount` tabs (2 to RLIB_MAX_TABS) side by side, tab t showing the items of category
// categoryOfTab[t].
RLibraryPanel *RLibraryPanelNewTabs(RLibraryList *list, const QDRect *content, const char *title,
                                    const int *categoryOfTab, int tabCount, void (*onChoose)(void *user, int itemIndex),
                                    void *user);
// The original's tab layout (the tSCR rectangles of MBTN 18901): the two tabs are handles stacked on the right edge,
// each `width` wide and `height` high, the second `step` pixels below the first (and over it where they overlap); the
// rows then start at the top of the window and the scroll bar sits left of the handles. Only for panels with two tabs;
// the host draws the handles (skipTabs is set).
void RLibraryPanelUseHandles(RLibraryPanel *panel, int width, int height, int step);
void RLibraryPanelSetTabTitle(RLibraryPanel *panel, int tab, const char *title);
// The strip's tabs: one row, or two when there are more than RLibraryPanelTabsPerRow (3X's twenty stamp sets).
int RLibraryPanelTabRows(int tabCount);
void RLibraryPanelTabRect(int tabCount, int width, int tab, QDRect *r);
void RLibraryPanelDispose(RLibraryPanel *panel);
// Re-reads the list (after it was rebuilt): the scroll bar's range, the tab's selection scrolled into view.
void RLibraryPanelRefresh(RLibraryPanel *panel);
// The model index of the item in a row of the current tab (-1 when the row is past the end).
int RLibraryPanelItemAtRow(const RLibraryPanel *panel, int row);
int RLibraryPanelRowCount(const RLibraryPanel *panel);
int RLibraryPanelFirstRow(const RLibraryPanel *panel); // the scroll bar's value
// Returns whether the event was for the panel (a press in its window, or a key while its window is in front).
bool RLibraryPanelHandleEvent(RLibraryPanel *panel, const QDEventRecord *event);
// Draws the panel into a port whose pixel map is at least as large as the content, in the window's local coordinates
// (0, 0 at its top-left): a frame, the two tab titles (the current tab inverted), the visible rows' names (the selected
// row inverted) and the scroll bar (a frame with a black thumb sized and placed by the rows shown and the first row).
void RLibraryPanelSetTabTitles(RLibraryPanel *panel, const char *first, const char *second);
void RLibraryPanelDraw(const RLibraryPanel *panel, QDGrafPort *port);
#endif
