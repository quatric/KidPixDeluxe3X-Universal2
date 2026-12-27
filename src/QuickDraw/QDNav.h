// The Navigation Services shim: NavCreateGetFileDialog and NavCreatePutFileDialog (the engine's open and save dialogs,
// see `nm -u`) over NSOpenPanel and NSSavePanel, answering with an FSSpec of src/QuickDraw/QDFile. The dialog is modal
// and can't run in a test, so the answer can come from a chooser function the host installs instead (QDNavSetChooser);
// with none installed the real panels run.
#ifndef QDNAV_H
#define QDNAV_H
#include "QDFile.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { QDNavNoErr = 0, QDNavUserCanceled = -128, QDNavParamErr = -50 };

typedef struct {
    char title[128];            // the window title (kNavWindowTitle)
    char message[256];          // the prompt shown in the panel
    char defaultName[64];       // a save dialog's suggested file name (kNavSaveFileName)
    char fileExtensions[8][16]; // the types an open dialog accepts, without the dot ("png", "klb"); empty means any
    int allowMultiple;          // not used by the engine: a single file is returned
    int fileExtensionCount;
} QDNavOptions;

// NavGetDefaultDialogCreationOptions: empty strings, no types.
void QDNavDefaultOptions(QDNavOptions *options);

// What a chooser is asked: an open (put == 0) or save (put == 1) dialog and its options; it fills `path` and returns 1,
// or returns 0 to cancel. A test installs one to stand for the user.
typedef int (*QDNavChooser)(int put, const QDNavOptions *options, char *path, size_t size);
void QDNavSetChooser(QDNavChooser chooser);
// An accessory view (an NSView, passed as void *) for the next real save or open panel only; the panel keeps it, the
// call after that has none.
void QDNavSetAccessoryView(void *view);

// NavDialogRun + NavDialogGetReply for an open dialog: the chosen file as an FSSpec (fnfErr style errors of
// QDFSMakeFSSpec are folded into noErr, as the file exists), or userCanceledErr.
int16_t QDNavGetFile(const QDNavOptions *options, QDFSSpec *spec);
// For a save dialog: the spec of the file to write (it may not exist yet; an existing one is the user's replace
// answer).
int16_t QDNavPutFile(const QDNavOptions *options, QDFSSpec *spec);

#ifdef __cplusplus
}
#endif
#endif
