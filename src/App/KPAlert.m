#import "KPAlert.h"

static const CGFloat kButtonH = 44, kCap = 53;
// The frame's corner pieces set its proportions: Kid Pix 3D's PNGs are 242 wide, 140 high at the top and 131 at the bottom; Kid Pix Deluxe 3X's
// TIFFs 209, 103 and 123. 3X has no button pictures (AlertBgImages/Buttons): its buttons are drawn as its dialogs' are, an outlined pill on the navy.
static CGFloat kCorner = 242, kTop = 140, kBottom = 131;

@interface KPAlertView : NSView
@property(retain) NSDictionary *art;              // the frame's and the buttons' pictures by file name
@property(copy) NSString *message, *information;
@property(copy) NSArray *titles;
@property NSInteger pressed;                      // the button held down, -1 none
@property(retain) NSSound *click;
@end

@interface KPAlertPanel : NSPanel
@end
@implementation KPAlertPanel
- (BOOL)canBecomeKeyWindow { return YES; }
@end

@implementation KPAlertView
- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstResponder { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent *)e { return YES; }
- (void)dealloc { [_art release]; [_message release]; [_information release]; [_titles release]; [_click release]; [super dealloc]; }

- (void)draw:(NSString *)name in:(NSRect)r
{
    [(NSImage *)self.art[name] drawInRect:r fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:1 respectFlipped:YES hints:nil];
}

- (NSRect)buttonRect:(NSInteger)i
{
    CGFloat w = 150, gap = 24, n = (CGFloat)[self.titles count];
    CGFloat x = (self.bounds.size.width - (n * w + (n - 1) * gap)) / 2 + i * (w + gap);
    return NSMakeRect(x, self.bounds.size.height - 74 - kButtonH, w, kButtonH);
}

- (void)drawRect:(NSRect)dirty
{
    NSRect b = self.bounds;
    CGFloat W = b.size.width, H = b.size.height;
    [self draw:@"TopLeft" in:NSMakeRect(0, 0, kCorner, kTop)];
    [self draw:@"TopRight" in:NSMakeRect(W - kCorner, 0, kCorner, kTop)];
    [self draw:@"BottomLeft" in:NSMakeRect(0, H - kBottom, kCorner, kBottom)];
    [self draw:@"BottomRight" in:NSMakeRect(W - kCorner, H - kBottom, kCorner, kBottom)];
    [self draw:@"TopMiddle" in:NSMakeRect(kCorner, 0, W - 2 * kCorner, kTop)];
    [self draw:@"BottomMiddle" in:NSMakeRect(kCorner, H - kBottom, W - 2 * kCorner, kBottom)];
    [self draw:@"LeftMiddle" in:NSMakeRect(0, kTop, kCorner, H - kTop - kBottom)];
    [self draw:@"RightMiddle" in:NSMakeRect(W - kCorner, kTop, kCorner, H - kTop - kBottom)];
    [self draw:@"Middle" in:NSMakeRect(kCorner, kTop, W - 2 * kCorner, H - kTop - kBottom)];
    NSMutableParagraphStyle *centre = [[[NSMutableParagraphStyle alloc] init] autorelease];
    centre.alignment = NSTextAlignmentCenter;
    NSShadow *shade = [[[NSShadow alloc] init] autorelease];
    shade.shadowColor = [NSColor colorWithWhite:0 alpha:0.5];
    shade.shadowOffset = NSMakeSize(0, -1);
    // the original's save questions are three short lines with no second paragraph
    BOOL dialogLook = !self.art[@"btn_mid_bg"];      // 3X: lettered as its dialogs are (the labels' rounded geometric capitals and green), 3D: the system's bold white
    NSFont *messageFont = dialogLook ? ([NSFont fontWithName:@"Futura-Bold" size:21] ?: [NSFont boldSystemFontOfSize:19]) : [NSFont boldSystemFontOfSize:19];
    [self.message drawInRect:NSMakeRect(60, 58, W - 120, self.information ? 56 : 104) withAttributes:@{NSFontAttributeName: messageFont, NSForegroundColorAttributeName: dialogLook ? [NSColor colorWithDeviceRed:0.2 green:1 blue:0.4 alpha:1] : NSColor.whiteColor,
                                                                              NSParagraphStyleAttributeName: centre, NSShadowAttributeName: shade}];
    [self.information drawInRect:NSMakeRect(60, 118, W - 120, 44) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:14], NSForegroundColorAttributeName: self.art[@"btn_mid_bg"] ? [NSColor colorWithDeviceRed:0.08 green:0.12 blue:0.35 alpha:1] : [NSColor colorWithDeviceRed:0.75 green:0.8 blue:1 alpha:1],
                                                                                  NSParagraphStyleAttributeName: centre}];
    for (NSInteger i = 0; i < (NSInteger)[self.titles count]; i++) {
        NSRect r = [self buttonRect:i];
        BOOL cancel = i == (NSInteger)[self.titles count] - 1 && [self.titles count] > 1;      // the dialogs' Cancel is red, the rest blue
        NSColor *ink;
        NSString *title = self.titles[i];
        if (self.art[@"btn_mid_bg"]) {
            NSString *hl = i == 0 || i == self.pressed ? @"_hl" : @"";      // the first button is the default: the blue pill
            [self draw:[@"btn_left_bg" stringByAppendingString:hl] in:NSMakeRect(r.origin.x, r.origin.y, kCap, kButtonH)];
            [self draw:[@"btn_mid_bg" stringByAppendingString:hl] in:NSMakeRect(r.origin.x + kCap, r.origin.y, r.size.width - 2 * kCap, kButtonH)];
            [self draw:[@"btn_right_bg" stringByAppendingString:hl] in:NSMakeRect(NSMaxX(r) - kCap, r.origin.y, kCap, kButtonH)];
            ink = cancel ? [NSColor colorWithDeviceRed:1 green:0.32 blue:0.36 alpha:1] : i == 0 ? NSColor.whiteColor : [NSColor colorWithDeviceRed:0.3 green:0.66 blue:1 alpha:1];
        } else {      // 3X: the dialogs' pill as GO and QUIT of the login are drawn (navy, a lilac outline, lilac-purple capitals), lit while held
            ink = [NSColor colorWithDeviceRed:180 / 255.0 green:90 / 255.0 blue:1 alpha:1];
            NSBezierPath *pill = [NSBezierPath bezierPathWithRoundedRect:NSInsetRect(r, 14, 6) xRadius:4 yRadius:4];
            [(i == self.pressed ? [NSColor colorWithDeviceRed:40 / 255.0 green:20 / 255.0 blue:170 / 255.0 alpha:1] : [NSColor colorWithDeviceRed:0 green:0 blue:115 / 255.0 alpha:1]) setFill];
            [pill fill];
            pill.lineWidth = 2;
            [[NSColor colorWithDeviceRed:98 / 255.0 green:98 / 255.0 blue:1 alpha:1] setStroke];
            [pill stroke];
            title = [title uppercaseString];
        }
        NSFont *buttonFont = dialogLook ? ([NSFont fontWithName:@"Futura-Bold" size:16] ?: [NSFont boldSystemFontOfSize:15]) : [NSFont boldSystemFontOfSize:15];
        NSDictionary *a = @{NSFontAttributeName: buttonFont, NSForegroundColorAttributeName: ink, NSParagraphStyleAttributeName: centre};
        NSSize s = [title sizeWithAttributes:a];
        [title drawInRect:NSMakeRect(r.origin.x, NSMidY(r) - s.height / 2 - 1, r.size.width, s.height) withAttributes:a];
    }
}

- (NSInteger)buttonAt:(NSPoint)p
{
    for (NSInteger i = 0; i < (NSInteger)[self.titles count]; i++) if (NSPointInRect(p, NSInsetRect([self buttonRect:i], 4, 4))) return i;
    return -1;
}
- (void)mouseDown:(NSEvent *)e { self.pressed = [self buttonAt:[self convertPoint:e.locationInWindow fromView:nil]]; [self setNeedsDisplay:YES]; }
- (void)mouseUp:(NSEvent *)e
{
    NSInteger was = self.pressed;
    self.pressed = -1;
    [self setNeedsDisplay:YES];
    if (was >= 0 && [self buttonAt:[self convertPoint:e.locationInWindow fromView:nil]] == was) [self choose:was];
}
- (void)choose:(NSInteger)i
{
    if (!getenv("KP3D_NOSOUND")) [self.click play];
    [NSApp stopModalWithCode:i];
}
- (void)keyDown:(NSEvent *)e
{
    if ([e.charactersIgnoringModifiers isEqualToString:@"\r"] || [e.charactersIgnoringModifiers isEqualToString:@"\3"]) [self choose:0];
    else if (e.keyCode == 53) [self choose:(NSInteger)[self.titles count] - 1];      // Escape
    else [super keyDown:e];
}
@end

@implementation KPAlert
+ (NSInteger)runWithMessage:(NSString *)message information:(NSString *)information buttons:(NSArray<NSString *> *)titles
                  resources:(NSString *)resources overWindow:(NSWindow *)window
{
    NSString *dir = [resources stringByAppendingPathComponent:@"AlertBgImages"];
    NSMutableDictionary *art = [NSMutableDictionary dictionary];
    for (NSString *n in @[@"TopLeft", @"TopMiddle", @"TopRight", @"LeftMiddle", @"Middle", @"RightMiddle", @"BottomLeft", @"BottomMiddle", @"BottomRight"]) {
        NSImage *img = [[[NSImage alloc] initWithContentsOfFile:[dir stringByAppendingPathComponent:[n stringByAppendingPathExtension:@"png"]]] autorelease]
            ?: [[[NSImage alloc] initWithContentsOfFile:[dir stringByAppendingPathComponent:[n stringByAppendingPathExtension:@"tiff"]]] autorelease];      // 3X's are TIFFs
        if (!img) return -1;
        art[n] = img;
    }
    NSImageRep *corner = [art[@"TopLeft"] representations].firstObject, *low = [art[@"BottomLeft"] representations].firstObject;
    if (corner.pixelsWide > 0 && corner.pixelsHigh > 0 && low.pixelsHigh > 0) { kCorner = corner.pixelsWide; kTop = corner.pixelsHigh; kBottom = low.pixelsHigh; }
    BOOL buttons = YES;
    NSMutableDictionary *buttonArt = [NSMutableDictionary dictionary];
    for (NSString *n in @[@"btn_left_bg", @"btn_mid_bg", @"btn_right_bg", @"btn_left_bg_hl", @"btn_mid_bg_hl", @"btn_right_bg_hl"]) {
        NSImage *img = [[[NSImage alloc] initWithContentsOfFile:[[dir stringByAppendingPathComponent:@"Buttons"] stringByAppendingPathComponent:[n stringByAppendingPathExtension:@"png"]]] autorelease];
        if (!img) { buttons = NO; break; }
        buttonArt[n] = img;
    }
    if (buttons) [art addEntriesFromDictionary:buttonArt];      // all six or none: without them the buttons are drawn
    CGFloat w = MAX(2 * kCorner + 60, [titles count] * 174 + 120);
    NSRect frame = NSMakeRect(0, 0, w, kTop + kBottom + 50);
    KPAlertView *view = [[[KPAlertView alloc] initWithFrame:frame] autorelease];
    view.art = art;
    view.message = message;
    view.information = information;
    view.titles = titles;
    view.pressed = -1;
    view.click = [[[NSSound alloc] initWithContentsOfFile:[dir stringByAppendingPathComponent:@"ButtonSound.aiff"] byReference:YES] autorelease];
    if (getenv("KP3D_ALERTSHOT")) {      // KP3D_ALERTSHOT=file.png: the alert as a picture, answered Cancel
        NSBitmapImageRep *rep = [view bitmapImageRepForCachingDisplayInRect:view.bounds];
        [view cacheDisplayInRect:view.bounds toBitmapImageRep:rep];
        [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithUTF8String:getenv("KP3D_ALERTSHOT")] atomically:YES];
        return (NSInteger)[titles count] - 1;
    }
    NSView *stage = window.contentView;
    if (window.isVisible && [stage respondsToSelector:@selector(showDialog:)] && [stage respondsToSelector:@selector(dismissDialog:)]) {
        // the app's console stage: the alert comes up inside its window, over the console, rather than in a window of its own
        NSResponder *was = window.firstResponder;
        [stage performSelector:@selector(showDialog:) withObject:view];
        [window makeKeyAndOrderFront:nil];
        [window makeFirstResponder:view];
        NSInteger r = [NSApp runModalForWindow:window];
        [stage performSelector:@selector(dismissDialog:) withObject:view];
        [window makeFirstResponder:was];
        return r;
    }
    KPAlertPanel *panel = [[[KPAlertPanel alloc] initWithContentRect:frame styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO] autorelease];
    panel.releasedWhenClosed = NO;
    panel.opaque = NO;
    panel.backgroundColor = NSColor.clearColor;
    panel.hasShadow = NO;      // the frame's art has its own shadow
    panel.level = NSModalPanelWindowLevel;
    panel.collectionBehavior = NSWindowCollectionBehaviorFullScreenAuxiliary | NSWindowCollectionBehaviorMoveToActiveSpace;
    panel.contentView = view;
    NSRect over = window ? window.frame : [[NSScreen mainScreen] frame];
    [panel setFrameOrigin:NSMakePoint(NSMidX(over) - w / 2, NSMidY(over) - frame.size.height / 2)];
    [panel makeKeyAndOrderFront:nil];
    [panel makeFirstResponder:view];
    NSInteger r = [NSApp runModalForWindow:panel];
    [panel orderOut:nil];
    return r;
}
@end
