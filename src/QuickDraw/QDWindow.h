// Window Manager core: a z-ordered window list with visibility, hit testing (FindWindow), SelectWindow,
// BringToFront / SendBehind, and the update region each window accumulates when others move over it.
#ifndef QDWINDOW_H
#define QDWINDOW_H
#include "QDRegion.h"

typedef struct QDWindow QDWindow;
enum { QDInDesk = 0, QDInContent = 3, QDInDrag = 4, QDInGoAway = 6 }; // FindWindow part codes
enum { QDTitleBarHeight = 20, QDGoAwayWidth = 20 };

QDWindow *QDNewWindow(const QDRect *content, const char *title, bool visible, bool hasGoAway, void *refCon);
void QDDisposeWindow(QDWindow *w);
QDWindow *QDFrontWindow(void);             // the front visible window
QDWindow *QDNextWindow(const QDWindow *w); // the window behind w, NULL at the back
void QDShowWindow(QDWindow *w);            // shows and brings it to the front
void QDHideWindow(QDWindow *w);
void QDSelectWindow(QDWindow *w);                     // brings it to the front
void QDSendBehind(QDWindow *w, QDWindow *behind);     // behind NULL sends it to the back
void QDMoveWindow(QDWindow *w, int16_t h, int16_t v); // sets the content's top-left, invalidating what is uncovered
int QDFindWindow(QDPoint global, QDWindow **found);
void QDGetWindowContent(const QDWindow *w, QDRect *out);
void *QDGetWRefCon(const QDWindow *w);
bool QDIsWindowVisible(const QDWindow *w);
QDRegion *QDWindowUpdateRgn(QDWindow *w); // owned by the window; cleared by QDEndUpdate
void QDInvalRect(QDWindow *w, const QDRect *r);
void QDEndUpdate(QDWindow *w);
#endif
