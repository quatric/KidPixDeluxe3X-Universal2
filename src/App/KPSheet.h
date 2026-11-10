// Modal dialogs as sheets of the app's window, so they come down inside it (full screen included) instead of opening windows of their own.
// Without a visible window to hang from (a test, the window not up yet) each runs as before.
#import <Cocoa/Cocoa.h>

static inline NSWindow *KPSheetParent(NSWindow *sheet)
{
    NSWindow *p = [NSApp mainWindow] ?: [NSApp keyWindow];
    if (!p)      // no main window at the moment (the app not frontmost, or a dialog just taken down): the app's own front window, so the panel still comes down
        for (NSWindow *w in [NSApp orderedWindows]) if (w != sheet && w.isVisible && ![w isKindOfClass:[NSPanel class]] && w.canBecomeMainWindow) { p = w; break; }
    while (p.sheetParent) p = p.sheetParent;
    return p && p != sheet && p.isVisible && !p.attachedSheet ? p : nil;
}

// An Open or Save panel: NSModalResponseOK or Cancel, as runModal.
static inline NSModalResponse KPRunSavePanel(NSSavePanel *panel)
{
    NSWindow *p = KPSheetParent(panel);
    if (!p) return [panel runModal];
    [panel beginSheetModalForWindow:p completionHandler:^(NSModalResponse r) { [NSApp stopModalWithCode:r]; }];
    return [NSApp runModalForWindow:panel];
}

// An alert: NSAlertFirstButtonReturn and on, as runModal.
static inline NSModalResponse KPRunAlert(NSAlert *alert)
{
    NSWindow *p = KPSheetParent(alert.window);
    if (!p) return [alert runModal];
    [alert beginSheetModalForWindow:p completionHandler:^(NSModalResponse r) { [NSApp stopModalWithCode:r]; }];
    return [NSApp runModalForWindow:alert.window];
}

// A window of the app's own that ends itself with stopModalWithCode: as runModalForWindow:.
static inline NSModalResponse KPRunWindowSheet(NSWindow *w)
{
    NSWindow *p = KPSheetParent(w);
    if (!p) return [NSApp runModalForWindow:w];
    [p beginSheet:w completionHandler:nil];
    NSModalResponse r = [NSApp runModalForWindow:w];
    [p endSheet:w];
    [w orderOut:nil];
    return r;
}
