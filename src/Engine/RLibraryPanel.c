#include <stdlib.h>
#include <string.h>
#include "RLibraryPanel.h"

static int categoryOfCurrentTab(const RLibraryPanel *p)
{
    return p->categoryOfTab[p->list->tab];
}

int RLibraryPanelRowCount(const RLibraryPanel *p)
{
    int n = 0;
    for (int i = 0; i < p->list->count; i++)
        n += p->list->items[i].category == categoryOfCurrentTab(p);
    return n;
}

int RLibraryPanelItemAtRow(const RLibraryPanel *p, int row)
{
    if (row < 0) return -1;
    for (int i = 0; i < p->list->count; i++)
        if (p->list->items[i].category == categoryOfCurrentTab(p) && row-- == 0) return i;
    return -1;
}

static int rowOfItem(const RLibraryPanel *p, int item)
{
    int row = 0;
    for (int i = 0; i < p->list->count; i++) {
        if (p->list->items[i].category != categoryOfCurrentTab(p)) continue;
        if (i == item) return row;
        row++;
    }
    return -1;
}

int RLibraryPanelFirstRow(const RLibraryPanel *p)
{
    return (int)QDGetControlValue(p->scroll);
}

static void scrollIntoView(RLibraryPanel *p)
{
    int row = rowOfItem(p, p->list->selection[p->list->tab]);
    if (row < 0) return;
    int first = RLibraryPanelFirstRow(p);
    if (row < first)
        QDSetControlValue(p->scroll, row);
    else if (row >= first + p->visibleRows)
        QDSetControlValue(p->scroll, row - p->visibleRows + 1);
}

void RLibraryPanelRefresh(RLibraryPanel *p)
{
    int rows = RLibraryPanelRowCount(p), max = rows > p->visibleRows ? rows - p->visibleRows : 0;
    QDSetControlRange(p->scroll, 0, max);
    for (int t = 0; t < p->tabCount; t++)
        QDSetControlValue(p->tabs[t], p->list->tab == t);
    // a tab whose remembered selection belongs to the other category (nothing chosen yet) starts at its first item
    if (rowOfItem(p, p->list->selection[p->list->tab]) < 0) {
        int first = RLibraryPanelItemAtRow(p, 0);
        if (first >= 0) p->list->selection[p->list->tab] = first;
    }
    scrollIntoView(p);
}

int RLibraryPanelTabRows(int tabCount)
{
    return tabCount > RLibraryPanelTabsPerRow ? 2 : 1;
}

void RLibraryPanelTabRect(int tabCount, int width, int tab, QDRect *r)
{
    int rows = RLibraryPanelTabRows(tabCount), perRow = (tabCount + rows - 1) / rows, row = tab / perRow,
        col = tab % perRow;
    int inRow = row == rows - 1 ? tabCount - row * perRow : perRow;
    QDSetRect(r, (int16_t)(col * width / inRow), (int16_t)(row * RLibraryPanelTabHeight),
              (int16_t)((col + 1) * width / inRow), (int16_t)((row + 1) * RLibraryPanelTabHeight));
}

RLibraryPanel *RLibraryPanelNew(RLibraryList *list, const QDRect *content, const char *title,
                                const int categoryOfTab[2], void (*onChoose)(void *, int), void *user)
{
    return RLibraryPanelNewTabs(list, content, title, categoryOfTab, 2, onChoose, user);
}

RLibraryPanel *RLibraryPanelNewTabs(RLibraryList *list, const QDRect *content, const char *title,
                                    const int *categoryOfTab, int tabCount, void (*onChoose)(void *, int), void *user)
{
    if (tabCount < 2) tabCount = 2;
    if (tabCount > RLIB_MAX_TABS) tabCount = RLIB_MAX_TABS;
    RLibraryPanel *p = calloc(1, sizeof *p);
    p->list = list;
    p->tabCount = tabCount;
    for (int t = 0; t < tabCount; t++)
        p->categoryOfTab[t] = categoryOfTab[t];
    p->onChoose = onChoose;
    p->user = user;
    p->lastRow = -1;
    p->window = QDNewWindow(content, title, true, false, p);
    int width = content->right - content->left, height = content->bottom - content->top;
    p->topOffset = RLibraryPanelTabRows(tabCount) * RLibraryPanelTabHeight;
    p->visibleRows = (height - p->topOffset) / RLibraryPanelRowHeight;
    p->controls = QDNewControlList();
    QDRect r;
    for (int t = 0; t < tabCount; t++) {
        RLibraryPanelTabRect(tabCount, width, t, &r);
        p->tabs[t] = QDNewControl(p->controls, &r, "", true, t == 0, 0, 1, QDRadioButton, p);
    }
    p->contentWidth = width;
    p->contentHeight = height;
    QDSetRect(&r, (int16_t)(width - RLibraryPanelScrollWidth), (int16_t)p->topOffset, (int16_t)width, (int16_t)height);
    p->scroll = QDNewControl(p->controls, &r, "", true, 0, 0, 0, QDScrollBar, p);
    RLibraryPanelRefresh(p);
    return p;
}

void RLibraryPanelDispose(RLibraryPanel *p)
{
    if (!p) return;
    QDDisposeControlList(p->controls);
    QDDisposeWindow(p->window);
    free(p);
}

static void choose(RLibraryPanel *p, int item)
{
    if (item >= 0 && p->onChoose) p->onChoose(p->user, item);
}

static void press(RLibraryPanel *p, QDPoint local, uint32_t when)
{
    QDControl *c = NULL;
    int part = QDFindControl(p->controls, local, &c);
    int tab = -1;
    for (int t = 0; t < p->tabCount; t++)
        if (c == p->tabs[t]) tab = t;
    if (tab >= 0) {
        QDClickControl(p->controls, c, QDInCheckBox, 0);
        RLibraryListSelectTab(p->list, tab);
        RLibraryPanelRefresh(p);
        p->lastRow = -1;
        return;
    }
    if (c == p->scroll) {
        QDClickControl(p->controls, c, part, p->visibleRows);
        return;
    }
    int row = (local.v - p->topOffset) / RLibraryPanelRowHeight;
    if (local.v < p->topOffset || local.h >= p->contentWidth - p->handleWidth - RLibraryPanelScrollWidth ||
        row >= p->visibleRows)
        return;
    int item = RLibraryPanelItemAtRow(p, RLibraryPanelFirstRow(p) + row);
    if (item < 0) return;
    RLibraryListSelect(p->list, item);
    if (p->lastRow == row && when - p->lastWhen <= 20) {
        choose(p, item);
        p->lastRow = -1;
    } else {
        p->lastRow = row;
        p->lastWhen = when;
    }
}

bool RLibraryPanelHandleEvent(RLibraryPanel *p, const QDEventRecord *e)
{
    if (e->what == QDMouseDown) {
        QDWindow *w = NULL;
        if (QDFindWindow(e->where, &w) != QDInContent || w != p->window) return false;
        QDRect content;
        QDGetWindowContent(p->window, &content);
        QDPoint local = {(int16_t)(e->where.v - content.top), (int16_t)(e->where.h - content.left)};
        press(p, local, e->when);
        return true;
    }
    if (e->what == QDKeyDown || e->what == QDAutoKey) {
        if (QDFrontWindow() != p->window) return false;
        int c = e->message & 0xff;
        if (c == 13 || c == 3) {
            choose(p, p->list->selection[p->list->tab]);
            return true;
        }
        if (c == 30 || c == 31) {
            int before = p->list->selection[p->list->tab];
            int after = RLibraryListStep(p->list, c == 31 ? 1 : -1);
            if (p->list->items[after].category != categoryOfCurrentTab(p))
                p->list->selection[p->list->tab] = after = before; // never into the other tab's items
            scrollIntoView(p);
            return true;
        }
    }
    return false;
}

void RLibraryPanelSetTabTitles(RLibraryPanel *p, const char *first, const char *second)
{
    strncpy(p->tabTitles[0], first, 31);
    strncpy(p->tabTitles[1], second, 31);
}

void RLibraryPanelUseHandles(RLibraryPanel *p, int width, int height, int step)
{
    if (p->tabCount != 2) return;
    p->topOffset = 0;
    p->handleWidth = width;
    p->skipTabs = 1;
    p->visibleRows = p->contentHeight / RLibraryPanelRowHeight;
    QDRect r;
    QDSetRect(&r, (int16_t)(p->contentWidth - width), (int16_t)(RLibraryPanelRowHeight * 0), (int16_t)p->contentWidth,
              (int16_t)height);
    QDSetControlBounds(p->tabs[0], &r);
    QDSetRect(&r, (int16_t)(p->contentWidth - width), (int16_t)step, (int16_t)p->contentWidth,
              (int16_t)(step + height));
    QDSetControlBounds(p->tabs[1], &r);
    QDSetRect(&r, (int16_t)(p->contentWidth - width - RLibraryPanelScrollWidth), 0, (int16_t)(p->contentWidth - width),
              (int16_t)p->contentHeight);
    QDSetControlBounds(p->scroll, &r);
    RLibraryPanelRefresh(p);
}

void RLibraryPanelSetTabTitle(RLibraryPanel *p, int tab, const char *title)
{
    if (tab >= 0 && tab < p->tabCount) strncpy(p->tabTitles[tab], title, 31);
}

void RLibraryPanelDraw(const RLibraryPanel *p, QDGrafPort *port)
{
    QDRect content, all;
    QDGetWindowContent(p->window, &content);
    int width = content.right - content.left, height = content.bottom - content.top;
    QDSetRect(&all, 0, 0, (int16_t)width, (int16_t)height);
    QDEraseRect(port, &all);
    QDFrameRect(port, &all);
    QDTextFont("Helvetica");
    QDTextSize(11);
    int ascent = QDFontAscent();
    // the tabs
    for (int t = 0; t < p->tabCount && !p->skipTabs; t++) {
        QDRect r;
        RLibraryPanelTabRect(p->tabCount, width, t, &r);
        QDFrameRect(port, &r);
        QDMoveTo(port, (int16_t)(r.left + 6), (int16_t)(r.top + RLibraryPanelTabHeight / 2 + ascent / 2));
        QDDrawString(port, p->tabTitles[t]);
        if (p->list->tab == t) QDInvertRect(port, &r);
    }
    // the rows
    int first = RLibraryPanelFirstRow(p), rowsWide = width - p->handleWidth - RLibraryPanelScrollWidth;
    for (int row = 0; row < p->visibleRows; row++) {
        int item = RLibraryPanelItemAtRow(p, first + row);
        if (item < 0) break;
        int top = p->topOffset + row * RLibraryPanelRowHeight;
        QDMoveTo(port, 4, (int16_t)(top + (RLibraryPanelRowHeight + ascent) / 2 - 1));
        QDDrawString(port, p->list->items[item].name);
        if (item == p->list->selection[p->list->tab]) {
            QDRect r;
            QDSetRect(&r, 1, (int16_t)top, (int16_t)rowsWide, (int16_t)(top + RLibraryPanelRowHeight));
            QDInvertRect(port, &r);
        }
    }
    // the scroll bar: a track and a thumb in proportion to the rows shown
    QDRect track;
    QDSetRect(&track, (int16_t)rowsWide, (int16_t)p->topOffset, (int16_t)(width - p->handleWidth), (int16_t)height);
    QDFrameRect(port, &track);
    int rows = RLibraryPanelRowCount(p), trackHeight = track.bottom - track.top - 2 * RLibraryPanelScrollWidth;
    if (rows > p->visibleRows && trackHeight > 0) {
        int max = rows - p->visibleRows, thumb = trackHeight * p->visibleRows / rows;
        if (thumb < 8) thumb = 8;
        int top = track.top + RLibraryPanelScrollWidth + (trackHeight - thumb) * first / max;
        QDRect r;
        QDSetRect(&r, (int16_t)(track.left + 2), (int16_t)top, (int16_t)(track.right - 2), (int16_t)(top + thumb));
        QDPaintRect(port, &r);
    }
}
