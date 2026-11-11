#import "KPPaths.h"
#import "KPSlideListView.h"
#import "KPEaselView.h"

static const CGFloat kThumbW = 96, kPad = 10, kCaption = 18;

@implementation KPSlideListView {
    KPSlideShow *_show;
    NSInteger _selected;
    NSInteger _dragFrom;           // the slide being dragged, -1 when none
    NSPoint _dragStart, _dragAt;
    BOOL _dragging;
    void (^_openHandler)(NSUInteger);
    void (^_changeHandler)(void);
}

- (id)initWithFrame:(NSRect)frame slideShow:(KPSlideShow *)show
{
    if ((self = [super initWithFrame:frame])) { _show = [show retain]; _selected = -1; _dragFrom = -1; }
    return self;
}

- (void)dealloc
{
    [_show release];
    [_openHandler release];
    [_changeHandler release];
    [super dealloc];
}

- (KPSlideShow *)slideShow { return _show; }
- (void)setSlideShow:(KPSlideShow *)show
{
    if (show != _show) { [_show release]; _show = [show retain]; }
    _selected = -1;
    _dragFrom = -1;
    _dragging = NO;
    [self setNeedsDisplay:YES];
}
- (BOOL)isDragging { return _dragging && _dragFrom >= 0; }
- (NSPoint)dragPoint { return _dragAt; }

- (BOOL)acceptsFirstResponder { return YES; }
- (BOOL)isFlipped { return YES; }
- (NSInteger)selectedIndex { return _selected; }
- (void)setSelectedIndex:(NSInteger)index
{
    _selected = index >= 0 && (NSUInteger)index < [_show count] ? index : -1;
    [self setNeedsDisplay:YES];
}
- (void (^)(NSUInteger))openHandler { return _openHandler; }
- (void)setOpenHandler:(void (^)(NSUInteger))handler { [_openHandler release]; _openHandler = [handler copy]; }
- (void (^)(void))changeHandler { return _changeHandler; }
- (void)setChangeHandler:(void (^)(void))handler { [_changeHandler release]; _changeHandler = [handler copy]; }

// every slide's cell is as tall as the first page's shape at the thumbnail width (4:3 when empty)
- (CGFloat)thumbHeight
{
    CGImageRef first = [_show pageAtIndex:0];
    return first && CGImageGetWidth(first) ? round(kThumbW * (double)CGImageGetHeight(first) / (double)CGImageGetWidth(first)) : 72;
}

- (NSRect)rectForSlide:(NSUInteger)index
{
    return NSMakeRect(kPad + index * (kThumbW + kPad), kPad, kThumbW, [self thumbHeight]);
}

- (NSSize)contentSize { return NSMakeSize(kPad + [_show count] * (kThumbW + kPad), 2 * kPad + [self thumbHeight] + kCaption); }

- (NSInteger)slideAtPoint:(NSPoint)p
{
    for (NSUInteger i = 0; i < [_show count]; i++) {
        NSRect r = [self rectForSlide:i];
        if (NSPointInRect(p, NSMakeRect(r.origin.x, r.origin.y, r.size.width, r.size.height + kCaption))) return (NSInteger)i;
    }
    return -1;
}

- (NSUInteger)dropIndexForPoint:(NSPoint)p
{
    double slot = (p.x - kPad / 2.0) / (kThumbW + kPad);       // slides before the point's halfway
    return (NSUInteger)MAX(0, MIN((double)[_show count], floor(slot + 0.5)));
}

- (void)mouseDown:(NSEvent *)event
{
    [[self window] makeFirstResponder:self];
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    NSInteger hit = [self slideAtPoint:p];
    self.selectedIndex = hit;
    _dragFrom = hit;
    _dragStart = _dragAt = p;
    _dragging = NO;
    if (hit >= 0 && [event clickCount] >= 2 && _openHandler) { _dragFrom = -1; _openHandler((NSUInteger)hit); }
}

- (void)mouseDragged:(NSEvent *)event
{
    if (_dragFrom < 0) return;
    _dragAt = [self convertPoint:[event locationInWindow] fromView:nil];
    if (hypot(_dragAt.x - _dragStart.x, _dragAt.y - _dragStart.y) > 4) _dragging = YES;
    [self setNeedsDisplay:YES];
}

- (void)mouseUp:(NSEvent *)event
{
    if (_dragFrom >= 0 && _dragging) {
        NSUInteger drop = [self dropIndexForPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        NSUInteger from = (NSUInteger)_dragFrom;
        if (drop != from && drop != from + 1 && [_show movePage:from before:drop]) {
            _selected = (NSInteger)(drop > from ? drop - 1 : drop);
            if (_changeHandler) _changeHandler();
        }
    }
    _dragFrom = -1;
    _dragging = NO;
    [self setNeedsDisplay:YES];
}

- (void)keyDown:(NSEvent *)event
{
    NSString *chars = [event characters];
    unichar k = [chars length] ? [chars characterAtIndex:0] : 0;
    if ((k == NSDeleteFunctionKey || k == 0x7f || k == 8) && _selected >= 0) {
        NSUInteger at = (NSUInteger)_selected;
        if ([_show removePageAtIndex:at]) {
            _selected = [_show count] ? (NSInteger)MIN(at, [_show count] - 1) : -1;
            if (_changeHandler) _changeHandler();
            [self setNeedsDisplay:YES];
        }
    } else if ((k == 'd' || k == 'D') && _selected >= 0) {                 // a copy of the selected slide (time and sound too) right after it
        NSUInteger at = (NSUInteger)_selected;
        NSData *sound = [[[_show soundSamplesAtIndex:at] retain] autorelease];
        unsigned rate = [_show soundRateAtIndex:at];
        if ([_show insertPage:[_show pageAtIndex:at] seconds:[_show secondsAtIndex:at] atIndex:at + 1]) {
            if ([sound length]) [_show setSoundSamples:[sound bytes] count:[sound length] / sizeof(int16_t) rate:rate atIndex:at + 1];
            _selected = (NSInteger)at + 1;
            if (_changeHandler) _changeHandler();
            [self setNeedsDisplay:YES];
        }
    } else if ((k == '+' || k == '=' || k == '-') && _selected >= 0) {      // half a second more or less for the selected slide
        double seconds = [_show secondsAtIndex:(NSUInteger)_selected] + (k == '-' ? -0.5 : 0.5);
        if ([_show setSeconds:seconds atIndex:(NSUInteger)_selected]) { if (_changeHandler) _changeHandler(); [self setNeedsDisplay:YES]; }
    } else if (k == NSLeftArrowFunctionKey && [_show count]) self.selectedIndex = _selected > 0 ? _selected - 1 : 0;
    else if (k == NSRightArrowFunctionKey && [_show count]) self.selectedIndex = MIN(_selected + 1, (NSInteger)[_show count] - 1);
    else [super keyDown:event];
}

- (void)drawRect:(NSRect)dirty
{
    [[NSColor colorWithCalibratedWhite:0.82 alpha:1] set];
    NSRectFill([self bounds]);
    CGContextRef cx = [[NSGraphicsContext currentContext] CGContext];
    for (NSUInteger i = 0; i < [_show count]; i++) {
        NSRect r = [self rectForSlide:i];
        [[NSColor whiteColor] set];
        NSRectFill(r);
        CGImageRef image = [_show pageAtIndex:i];
        if (image) {
            CGContextSaveGState(cx);
            CGContextTranslateCTM(cx, r.origin.x, r.origin.y + r.size.height);          // the view is flipped: draw the image upright
            CGContextScaleCTM(cx, 1, -1);
            CGContextDrawImage(cx, CGRectMake(0, 0, r.size.width, r.size.height), image);
            CGContextRestoreGState(cx);
        }
        [[NSColor colorWithCalibratedWhite:0.35 alpha:1] set];
        NSFrameRect(r);
        NSString *caption = [NSString stringWithFormat:@"%lu  %gs%@", (unsigned long)i + 1, [_show secondsAtIndex:i], [_show hasSoundAtIndex:i] ? @"  ♪" : @""];
        [caption drawAtPoint:NSMakePoint(r.origin.x, r.origin.y + r.size.height + 2) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:10]}];
        if ((NSInteger)i == _selected) {
            [[NSColor selectedControlColor] set];
            NSFrameRectWithWidth(NSInsetRect(r, -3, -3), 3);
        }
    }
    if (_dragging && _dragFrom >= 0) {   // the gap the slide would drop into
        NSUInteger drop = [self dropIndexForPoint:_dragAt];
        [[NSColor blackColor] set];
        NSRectFill(NSMakeRect(kPad / 2.0 + drop * (kThumbW + kPad) - 1, kPad - 4, 3, [self thumbHeight] + 8));
    }
}

@end

// The holders' places in Picker.MHK: slot c, r (four across, three down) has its frame art at 139 + 120c, 213 + 128r; the frame itself (the
// green and yellow scripts' opaque part) starts 21, 7 into that, 101 x 108, the picture well is 82 x 60 at 170 + 120c, 239 + 128r, the
// number sits in the band above the well and the caption in the band below it.
enum { kFirstArt = 5046, kArtCount = 5103 - 5046 + 1, kSlots = 12, kRowsShown = 3 };
// The white wells of Kid Pix Deluxe 3X's slide holders (Picker.MHK script 5058): 81 x 60, 123 apart across and 117 down (2.2.4's are
// 82 x 60 at 170, 239, 120 and 128 apart).
enum { kWellX = 161, kWellY = 263, kWellPitchX = 123, kWellPitchY = 117 };
static NSRect HolderWell(int slot) { return NSMakeRect(kWellX + kWellPitchX * (slot % 4), kWellY + kWellPitchY * (slot / 4), 81, 60); }
static NSRect HolderFrame(int slot) { NSRect w = HolderWell(slot); return NSMakeRect(w.origin.x - 10, w.origin.y - 19, 101, 108); }      // the frame round the well

static void DrawUpright(CGImageRef image, NSRect r)
{
    if (!image) return;
    CGContextRef c = [[NSGraphicsContext currentContext] CGContext];
    CGContextSaveGState(c);
    CGContextTranslateCTM(c, r.origin.x, r.origin.y + r.size.height);      // the view is flipped: draw the image right way up
    CGContextScaleCTM(c, 1, -1);
    CGContextDrawImage(c, CGRectMake(0, 0, r.size.width, r.size.height), image);
    CGContextRestoreGState(c);
}

// The part of `image` (at `at`) inside `keep` (from its top left) that `under` (at `underAt`) does not already show: the Load Picture icon of the
// yellow holder with the icon (its corner only: the two frames' antialiased edges differ a little all round).
static CGImageRef ImageLess(CGImageRef image, NSRect at, CGImageRef under, NSRect underAt, NSRect keep, NSRect *rect)
{
    size_t w = CGImageGetWidth(image), h = CGImageGetHeight(image);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef a = CGBitmapContextCreate(NULL, w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedLast);
    CGContextRef b = CGBitmapContextCreate(NULL, w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(cs);
    CGContextDrawImage(a, CGRectMake(0, 0, w, h), image);
    CGFloat dx = underAt.origin.x - at.origin.x, dy = underAt.origin.y - at.origin.y;      // from the top left
    CGContextDrawImage(b, CGRectMake(dx, h - dy - CGImageGetHeight(under), CGImageGetWidth(under), CGImageGetHeight(under)), under);
    uint8_t *pa = CGBitmapContextGetData(a), *pb = CGBitmapContextGetData(b);
    size_t x0 = w, y0 = h, x1 = 0, y1 = 0;
    for (size_t y = 0; y < h; y++) for (size_t x = 0; x < w; x++) {      // the buffer's rows run top to bottom
        uint8_t *q = pa + (y * w + x) * 4, *u = pb + (y * w + x) * 4;
        if (q[3] < 16) { q[0] = q[1] = q[2] = q[3] = 0; continue; }
        BOOL same = u[3] > 128 && abs(q[0] - u[0]) < 48 && abs(q[1] - u[1]) < 48 && abs(q[2] - u[2]) < 48;
        int r = q[0] * 255 / q[3], g = q[1] * 255 / q[3], bl = q[2] * 255 / q[3];
        BOOL frame = u[3] > 0 && r > 180 && g > 120 && bl < 120;      // the yellow frame's own colours where the two frames' edges do not line up
        if (same || frame || q[3] < 16 || !NSPointInRect(NSMakePoint(x, y), keep)) { q[0] = q[1] = q[2] = q[3] = 0; continue; }
        if (x < x0) x0 = x;
        if (x > x1) x1 = x;
        if (y < y0) y0 = y;
        if (y > y1) y1 = y;
    }
    CGImageRef whole = CGBitmapContextCreateImage(a), part = NULL;
    if (x1 >= x0 && y1 >= y0) {
        part = CGImageCreateWithImageInRect(whole, CGRectMake(x0, y0, x1 - x0 + 1, y1 - y0 + 1));
        *rect = NSMakeRect(at.origin.x + x0, at.origin.y + y0, x1 - x0 + 1, y1 - y0 + 1);
    }
    CGImageRelease(whole);
    CGContextRelease(a);
    CGContextRelease(b);
    return part;
}

@implementation KPLightboardView {
    CGImageRef _art[kArtCount];
    NSRect _artRect[kArtCount];
    CGImageRef _holders, _icon;
    NSRect _holdersRect, _iconRect;      // the icon's for slot 0
    CGImageRef _arrows[4];               // up, down, and the two with no row that way
    NSRect _arrowRect[4];
    NSInteger _firstRow, _hover, _chosenEmpty;
    void (^_loadHandler)(NSUInteger);
    CGImageRef _optionSheet[3], _optionPressed[3][kSlots];      // Edit Transitions: each option's buttons for all twelve holders, and each slot's pressed one
    NSRect _optionSheetRect[3], _optionPressedRect[3][kSlots];
    BOOL _editing;
    NSInteger _pressedSlide, _pressedOption;                     // the option button held down (-1 none)
    KPEaselView *_console;                                       // not retained: it holds this view
    void (^_optionHandler)(NSUInteger, KPSlideOption);
    CGImageRef (^_transitionIcon)(NSInteger);
}

static const int kOptionSheet[3] = {5131, 5105, 5118}, kOptionPressed[3] = {5132, 5106, 5119};      // by KPSlideOption

- (id)initWithConsole:(KPEaselView *)console slideShow:(KPSlideShow *)show
{
    NSRect area = NSMakeRect(128, 195, 604, 412);      // the slides area and the arrows' pill, in the console's coordinates
    if (!(self = [super initWithFrame:area slideShow:show])) return nil;
    [self setBoundsOrigin:area.origin];
    _console = console;
    _hover = _chosenEmpty = -1;
    for (int i = 0; i < kArtCount; i++) _art[i] = [console copyImageOfScript:kFirstArt + i rect:&_artRect[i]];
    _holders = [console copyImageOfScript:5058 rect:&_holdersRect];
    static const int arrows[4] = {5060, 5063, 5067, 5066};
    for (int i = 0; i < 4; i++) _arrows[i] = [console copyImageOfScript:arrows[i] rect:&_arrowRect[i]];
    // 3X's arrows stand above and below the holders, at 362, 149 and 362, 567, outside 2.2.4's area: the view takes them in
    NSRect whole = NSUnionRect(area, NSUnionRect(_arrowRect[0], _arrowRect[1]));
    if (!NSEqualRects(whole, area)) { [self setFrame:whole]; [self setBoundsOrigin:whole.origin]; }
    CGImageRef withIcon = [console copyImageOfScript:5068 rect:&_iconRect];
    if (withIcon && _art[5080 - kFirstArt]) _icon = ImageLess(withIcon, _iconRect, _art[5080 - kFirstArt], _artRect[5080 - kFirstArt], NSMakeRect(0, 50, 70, 100), &_iconRect);
    CGImageRelease(withIcon);
    for (int o = 0; o < 3; o++) {
        _optionSheet[o] = [console copyImageOfScript:kOptionSheet[o] rect:&_optionSheetRect[o]];
        for (int slot = 0; slot < kSlots; slot++) _optionPressed[o][slot] = [console copyImageOfScript:kOptionPressed[o] + slot rect:&_optionPressedRect[o][slot]];
    }
    _pressedSlide = _pressedOption = -1;
    [self addTrackingArea:[[[NSTrackingArea alloc] initWithRect:NSZeroRect options:NSTrackingMouseMoved | NSTrackingMouseEnteredAndExited | NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect owner:self userInfo:nil] autorelease]];
    return self;
}

- (void)dealloc
{
    for (int i = 0; i < kArtCount; i++) CGImageRelease(_art[i]);
    for (int i = 0; i < 4; i++) CGImageRelease(_arrows[i]);
    CGImageRelease(_holders);
    CGImageRelease(_icon);
    for (int o = 0; o < 3; o++) {
        CGImageRelease(_optionSheet[o]);
        for (int slot = 0; slot < kSlots; slot++) CGImageRelease(_optionPressed[o][slot]);
    }
    [_loadHandler release];
    [_optionHandler release];
    [_transitionIcon release];
    [super dealloc];
}

- (void (^)(NSUInteger))loadHandler { return _loadHandler; }
- (void)setLoadHandler:(void (^)(NSUInteger))handler { [_loadHandler release]; _loadHandler = [handler copy]; }
- (NSInteger)chosenEmpty { return _chosenEmpty; }
- (void (^)(NSUInteger, KPSlideOption))optionHandler { return _optionHandler; }
- (void)setOptionHandler:(void (^)(NSUInteger, KPSlideOption))handler { [_optionHandler release]; _optionHandler = [handler copy]; }
- (CGImageRef (^)(NSInteger))transitionIcon { return _transitionIcon; }
- (void)setTransitionIcon:(CGImageRef (^)(NSInteger))block { [_transitionIcon release]; _transitionIcon = [block copy]; [self setNeedsDisplay:YES]; }
- (BOOL)editingTransitions { return _editing; }
- (void)setEditingTransitions:(BOOL)editing
{
    if (editing == _editing) return;
    _editing = editing;
    _pressedSlide = _pressedOption = -1;
    [self setNeedsDisplay:YES];
}

// A slot's option button lies where its pressed art does (the sheet's buttons sit within a pixel or two of it).
- (NSRect)optionRect:(KPSlideOption)option forSlide:(NSUInteger)index
{
    NSInteger slot = (NSInteger)index - _firstRow * 4;
    if (!_editing || option < 0 || option > 2 || index >= [self.slideShow count] || [self.slideShow isBlankAtIndex:index] || slot < 0 || slot >= kSlots || !_optionPressed[option][slot]) return NSZeroRect;
    return _optionPressedRect[option][slot];
}

- (BOOL)optionAtPoint:(NSPoint)p slide:(NSInteger *)slide option:(NSInteger *)option
{
    NSUInteger count = [self.slideShow count];
    for (NSUInteger i = (NSUInteger)_firstRow * 4; i < count && i < (NSUInteger)(_firstRow * 4 + kSlots); i++)
        for (int o = 0; o < 3; o++) if (NSPointInRect(p, [self optionRect:o forSlide:i])) { *slide = (NSInteger)i; *option = o; return YES; }
    return NO;
}
- (NSInteger)firstRow { return _firstRow; }
- (NSInteger)rowCount { return MAX(kRowsShown, (NSInteger)([self.slideShow count] + 1 + 3) / 4); }
- (void)setFirstRow:(NSInteger)row
{
    _firstRow = MAX(0, MIN(row, [self rowCount] - kRowsShown));
    [self setNeedsDisplay:YES];
}

- (void)setSlideShow:(KPSlideShow *)show
{
    _chosenEmpty = -1;
    _firstRow = 0;
    [super setSlideShow:show];
}

// A holder with no slide: past the last, or a blank slide between slides.
- (BOOL)isEmptyHolder:(NSInteger)holder { return holder >= (NSInteger)[self.slideShow count] || [self.slideShow isBlankAtIndex:(NSUInteger)holder]; }

- (void)setSelectedIndex:(NSInteger)index
{
    if (index >= 0 && [self.slideShow isBlankAtIndex:(NSUInteger)index]) { [self chooseHolder:index]; return; }      // a blank is an empty holder
    [super setSelectedIndex:index];
    if (self.selectedIndex >= 0) { _chosenEmpty = -1; [self showHolder:self.selectedIndex]; }
}

// A holder chosen by the keys: a slide, or an empty holder (a blank between slides, or the first one after the last).
- (void)chooseHolder:(NSInteger)holder
{
    NSInteger count = (NSInteger)[self.slideShow count];
    holder = MAX(0, MIN(holder, count));
    if (![self isEmptyHolder:holder]) { self.selectedIndex = holder; return; }
    [super setSelectedIndex:-1];
    _chosenEmpty = holder;
    [self showHolder:holder];
    [self setNeedsDisplay:YES];
}

- (void)showHolder:(NSInteger)holder
{
    NSInteger row = holder / 4;
    if (row < _firstRow) self.firstRow = row;
    else if (row >= _firstRow + kRowsShown) self.firstRow = row - kRowsShown + 1;
}

- (NSInteger)holderAtPoint:(NSPoint)p
{
    for (int slot = 0; slot < kSlots; slot++) if (NSPointInRect(p, HolderFrame(slot))) return _firstRow * 4 + slot;
    return -1;
}

- (NSRect)rectForSlide:(NSUInteger)index { return HolderWell((int)((NSInteger)index - _firstRow * 4)); }

- (NSInteger)slideAtPoint:(NSPoint)p
{
    NSInteger holder = [self holderAtPoint:p];
    return holder >= 0 && ![self isEmptyHolder:holder] ? holder : -1;
}

// The gap before the holder under the point, or after it past the holder's middle; slides only go between slides.
- (NSUInteger)dropIndexForPoint:(NSPoint)p
{
    NSInteger col = (NSInteger)floor((p.x - (kWellX - 31)) / kWellPitchX), row = (NSInteger)floor((p.y - (kWellY - 26)) / kWellPitchY);
    col = MAX(0, MIN(col, 3));
    row = MAX(0, MIN(row, kRowsShown - 1));
    NSInteger at = (_firstRow + row) * 4 + col + (p.x > kWellX - 31 + kWellPitchX * col + 70 ? 1 : 0);
    return (NSUInteger)MAX(0, MIN(at, (NSInteger)[self.slideShow count]));
}

- (NSSize)contentSize { return self.bounds.size; }

- (NSRect)arrowRect:(BOOL)up      // where the arrow's art is (5060 and 5063)
{
    NSRect art = _arrowRect[up ? 0 : 1];
    if (!NSIsEmptyRect(art)) return art;
    return up ? NSMakeRect(679, 321, 48, 57) : NSMakeRect(679, 378, 48, 58);
}

- (NSRect)loadPictureRect
{
    NSInteger chosen = self.selectedIndex >= 0 ? self.selectedIndex : _chosenEmpty;
    NSInteger slot = chosen - _firstRow * 4;
    if (!_icon || _editing || chosen < 0 || slot < 0 || slot >= kSlots) return NSZeroRect;
    return NSOffsetRect(_iconRect, kWellPitchX * (slot % 4), kWellPitchY * (slot / 4));
}

- (void)mouseDown:(NSEvent *)event
{
    [[self window] makeFirstResponder:self];
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    BOOL up = _firstRow > 0, down = _firstRow + kRowsShown < [self rowCount];
    if (NSPointInRect(p, [self arrowRect:YES])) { if (up) [_console playArchiveSound:5003]; self.firstRow = _firstRow - 1; return; }      // the arrows' pressed scripts 5061 and 5064 play 5003
    if (NSPointInRect(p, [self arrowRect:NO])) { if (down) [_console playArchiveSound:5003]; self.firstRow = _firstRow + 1; return; }
    NSUInteger count = [self.slideShow count];
    NSInteger slide, option;
    if ([self optionAtPoint:p slide:&slide option:&option]) {      // held pressed while the button is down and the pointer on it, acted on at release over it
        NSRect r = [self optionRect:option forSlide:(NSUInteger)slide];
        BOOL inside = YES;
        _pressedSlide = slide; _pressedOption = option;
        [self setNeedsDisplayInRect:r];
        [self displayIfNeeded];
        for (NSEvent *e = event; [e type] != NSEventTypeLeftMouseUp; ) {
            e = [[self window] nextEventMatchingMask:NSEventMaskLeftMouseDragged | NSEventMaskLeftMouseUp];
            if (!e) break;
            inside = NSPointInRect([self convertPoint:[e locationInWindow] fromView:nil], r);
            _pressedSlide = inside ? slide : -1;
            [self setNeedsDisplayInRect:r];
            [self displayIfNeeded];
        }
        _pressedSlide = _pressedOption = -1;
        [self setNeedsDisplayInRect:r];
        if (inside) {
            self.selectedIndex = slide;
            if (_optionHandler) _optionHandler((NSUInteger)slide, (KPSlideOption)option);
        }
        return;
    }
    if (NSPointInRect(p, [self loadPictureRect])) {
        NSInteger at = self.selectedIndex >= 0 ? self.selectedIndex : _chosenEmpty >= 0 ? _chosenEmpty : (NSInteger)count;
        if (_loadHandler) _loadHandler((NSUInteger)at);
        return;
    }
    NSInteger holder = [self holderAtPoint:p];
    if (holder >= 0 && [self isEmptyHolder:holder]) {
        [super setSelectedIndex:-1];
        _chosenEmpty = holder;      // a click may choose any empty holder: a picture loaded there leaves the holders before it blank
        [self setNeedsDisplay:YES];
        if ([event clickCount] >= 2 && _loadHandler) _loadHandler((NSUInteger)holder);
        return;
    }
    _chosenEmpty = -1;
    [super mouseDown:event];
}

- (void)mouseMoved:(NSEvent *)event
{
    NSInteger h = [self holderAtPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
    if (h != _hover) { _hover = h; [self setNeedsDisplay:YES]; }
}

- (void)mouseExited:(NSEvent *)event { if (_hover >= 0) { _hover = -1; [self setNeedsDisplay:YES]; } }

- (void)scrollWheel:(NSEvent *)event
{
    if (fabs(event.scrollingDeltaY) < 0.5) return;
    self.firstRow = _firstRow + (event.scrollingDeltaY < 0 ? 1 : -1);
}

- (void)keyDown:(NSEvent *)event
{
    NSString *chars = [event charactersIgnoringModifiers];
    unichar k = [chars length] ? [chars characterAtIndex:0] : 0;
    if (k != NSUpArrowFunctionKey && k != NSDownArrowFunctionKey && k != NSLeftArrowFunctionKey && k != NSRightArrowFunctionKey) { [super keyDown:event]; return; }
    NSInteger count = (NSInteger)[self.slideShow count];
    NSInteger at = self.selectedIndex >= 0 ? self.selectedIndex : _chosenEmpty;
    if (at < 0) { [self chooseHolder:0]; return; }
    BOOL command = ([event modifierFlags] & NSEventModifierFlagCommand) != 0;
    if (k == NSUpArrowFunctionKey) at = command ? 0 : (at >= 4 ? at - 4 : at);
    else if (k == NSDownArrowFunctionKey) at = command ? count : MIN(at + 4, count);
    else if (k == NSLeftArrowFunctionKey) at = command ? at - at % 4 : at - 1;
    else at = command ? MIN(at - at % 4 + 3, count) : at + 1;
    [self chooseHolder:at];
}

- (void)drawRect:(NSRect)dirty
{
    KPSlideShow *show = self.slideShow;
    NSInteger count = (NSInteger)[show count];
    NSInteger chosen = self.selectedIndex >= 0 ? self.selectedIndex : _chosenEmpty;
    DrawUpright(_holders, _holdersRect);
    NSMutableParagraphStyle *centred = [[[NSMutableParagraphStyle alloc] init] autorelease];
    centred.alignment = NSTextAlignmentCenter;
    // 3X's holders have no light band under the well: the number and caption stand on the console's purple, so they are light
    NSDictionary *numberStyle = @{NSFontAttributeName: [NSFont boldSystemFontOfSize:9], NSForegroundColorAttributeName: [NSColor colorWithCalibratedWhite:0.92 alpha:1]};
    centred.lineBreakMode = NSLineBreakByTruncatingTail;
    NSDictionary *captionStyle = @{NSFontAttributeName: [NSFont systemFontOfSize:9], NSForegroundColorAttributeName: [NSColor colorWithCalibratedWhite:0.92 alpha:1], NSParagraphStyleAttributeName: centred};
    CGContextRef cx = [[NSGraphicsContext currentContext] CGContext];
    for (int slot = 0; slot < kSlots; slot++) {
        NSInteger index = _firstRow * 4 + slot;
        NSRect well = HolderWell(slot);
        if (index == chosen) DrawUpright(_art[5092 + slot - kFirstArt], _artRect[5092 + slot - kFirstArt]);
        else if (index == _hover) DrawUpright(_art[5080 + slot - kFirstArt], _artRect[5080 + slot - kFirstArt]);
        if (index < count) {      // a blank slide's holder stays empty
            CGImageRef page = [show pageAtIndex:(NSUInteger)index];
            if (page && CGImageGetWidth(page) && CGImageGetHeight(page)) {      // the page fitted to the well, centred
                double k = MIN(well.size.width / CGImageGetWidth(page), well.size.height / CGImageGetHeight(page));
                NSSize s = NSMakeSize(round(CGImageGetWidth(page) * k), round(CGImageGetHeight(page) * k));
                CGContextSetInterpolationQuality(cx, kCGInterpolationHigh);
                DrawUpright(page, NSMakeRect(NSMidX(well) - s.width / 2, NSMidY(well) - s.height / 2, s.width, s.height));
            }
        }
        [[NSString stringWithFormat:@"%02ld", (long)index + 1] drawAtPoint:NSMakePoint(well.origin.x, well.origin.y - 13) withAttributes:numberStyle];
        NSString *name = index < count ? [show nameAtIndex:(NSUInteger)index] : nil;      // the slide's name, as the original's holders show it; its time when it has none
        NSString *caption = [self isEmptyHolder:index] ? KPLocalized(@"SlideShow.EmptySlide", @"Empty Slide") : [NSString stringWithFormat:@"%@%@", name ?: [NSString stringWithFormat:@"%g s", [show secondsAtIndex:(NSUInteger)index]], [show hasSoundAtIndex:(NSUInteger)index] ? @"  ♪" : @""];
        [caption drawInRect:NSMakeRect(well.origin.x - 8, NSMaxY(well) + 5, well.size.width + 16, 13) withAttributes:captionStyle];
    }
    for (int slot = 0; _editing && slot < kSlots; slot++) {      // each slide's option buttons: the sheet's own, cut to the slot, or the slot's pressed one
        NSInteger index = _firstRow * 4 + slot;
        if (index >= count) break;
        for (int o = 0; o < 3; o++) {
            NSRect r = [self optionRect:o forSlide:(NSUInteger)index];
            if (NSIsEmptyRect(r)) continue;
            if (index == _pressedSlide && o == _pressedOption) { DrawUpright(_optionPressed[o][slot], _optionPressedRect[o][slot]); continue; }
            CGContextSaveGState(cx);
            CGContextClipToRect(cx, NSRectToCGRect(NSInsetRect(r, -3, -3)));
            DrawUpright(_optionSheet[o], _optionSheetRect[o]);
            CGContextRestoreGState(cx);
            NSInteger own = o == KPSlideOptionTransition ? [show transitionAtIndex:(NSUInteger)index] : KPSlideShowsTransition;
            CGImageRef icon = own != KPSlideShowsTransition && _transitionIcon ? _transitionIcon(own) : NULL;
            if (icon && CGImageGetWidth(icon) && CGImageGetHeight(icon)) {      // in the arrow's dark-framed box (25 x 20, 5 and 10 into 5131's arrow), fitted
                NSRect well = HolderWell(slot), box = NSMakeRect(well.origin.x - 23, well.origin.y + 18, 25, 20);
                double k = MIN(box.size.width / CGImageGetWidth(icon), box.size.height / CGImageGetHeight(icon));
                NSSize s = NSMakeSize(round(CGImageGetWidth(icon) * k), round(CGImageGetHeight(icon) * k));
                CGContextSetInterpolationQuality(cx, kCGInterpolationHigh);
                DrawUpright(icon, NSMakeRect(NSMidX(box) - s.width / 2, NSMidY(box) - s.height / 2, s.width, s.height));
            }
        }
    }
    if (self.dragging) {
        NSInteger slot = (NSInteger)[self dropIndexForPoint:self.dragPoint] - _firstRow * 4;
        if (slot >= 0 && slot < kSlots) DrawUpright(_art[slot], _artRect[slot]);
    } else if (!NSIsEmptyRect([self loadPictureRect])) DrawUpright(_icon, [self loadPictureRect]);
    BOOL up = _firstRow > 0, down = _firstRow + kRowsShown < [self rowCount];
    DrawUpright(_arrows[up ? 0 : 2], _arrowRect[up ? 0 : 2]);
    DrawUpright(_arrows[down ? 1 : 3], _arrowRect[down ? 1 : 3]);
}

@end

enum { kTubeShown = 4 };
static const int kTubeArrows[2][3] = {{5217, 5218, 5219}, {5220, 5221, 5222}};      // left, right: at rest, pressed, dimmed (Picker.MHK: 5223 is the bubbles over the title, 5224 the trash can)

@implementation KPSavedShowsTube {
    CGImageRef _item[kTubeShown][3];      // at rest, pressed or open, under the pointer
    NSRect _itemRect[kTubeShown][3];
    CGImageRef _arrow[2][3];
    NSRect _arrowArt[2][3];
    NSArray *_paths;
    NSString *_currentPath;
    NSInteger _firstItem, _hover, _pressed;      // _pressed: an item, or -2 / -3 the left / right arrow
    void (^_openHandler)(NSString *);
    KPEaselView *_console;                       // not retained: it holds this view
    NSArray *_roll[2];                           // the tube rolling a show left (5240) or right (5241): every frame
    NSRect _rollRect[2];
    NSInteger _rolling, _rollFrame;              // the roll playing (0 or 1, -1 none) and its frame
    NSTimer *_rollTimer;
}

- (id)initWithConsole:(KPEaselView *)console
{
    NSRect area = NSMakeRect(185, 645, 620, 110);      // from the left arrow to the right one, in the console's coordinates
    if (!(self = [super initWithFrame:area])) return nil;
    [self setBoundsOrigin:area.origin];
    _console = console;
    for (int k = 0; k < kTubeShown; k++) for (int s = 0; s < 3; s++) _item[k][s] = [console copyImageOfScript:5009 + 3 * k + s rect:&_itemRect[k][s]];
    for (int a = 0; a < 2; a++) for (int s = 0; s < 3; s++) _arrow[a][s] = [console copyImageOfScript:kTubeArrows[a][s] rect:&_arrowArt[a][s]];
    for (int a = 0; a < 2; a++) _roll[a] = [[console imagesOfScript:5240 + a rect:&_rollRect[a]] retain];
    _hover = _pressed = _rolling = -1;
    [self addTrackingArea:[[[NSTrackingArea alloc] initWithRect:NSZeroRect options:NSTrackingMouseMoved | NSTrackingMouseEnteredAndExited | NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect owner:self userInfo:nil] autorelease]];
    return self;
}

- (void)dealloc
{
    for (int k = 0; k < kTubeShown; k++) for (int s = 0; s < 3; s++) CGImageRelease(_item[k][s]);
    for (int a = 0; a < 2; a++) for (int s = 0; s < 3; s++) CGImageRelease(_arrow[a][s]);
    for (int a = 0; a < 2; a++) [_roll[a] release];
    [_rollTimer invalidate];
    [_paths release];
    [_currentPath release];
    [_openHandler release];
    [super dealloc];
}

- (BOOL)isFlipped { return YES; }
- (NSArray *)paths { return _paths; }
- (void)setPaths:(NSArray *)paths { [_paths release]; _paths = [paths copy]; self.firstItem = _firstItem; [self setNeedsDisplay:YES]; }
- (NSString *)currentPath { return _currentPath; }
- (void)setCurrentPath:(NSString *)path
{
    [_currentPath release];
    _currentPath = [path copy];
    NSUInteger at = path ? [_paths indexOfObject:path] : NSNotFound;
    if (at != NSNotFound && ((NSInteger)at < _firstItem || (NSInteger)at >= _firstItem + kTubeShown)) self.firstItem = (NSInteger)at - kTubeShown + 1;
    [self setNeedsDisplay:YES];
}
- (void (^)(NSString *))openHandler { return _openHandler; }
- (void)setOpenHandler:(void (^)(NSString *))handler { [_openHandler release]; _openHandler = [handler copy]; }
- (NSInteger)firstItem { return _firstItem; }
- (void)setFirstItem:(NSInteger)first
{
    _firstItem = MAX(0, MIN(first, (NSInteger)[_paths count] - kTubeShown));
    [self setNeedsDisplay:YES];
}

- (NSRect)rectForItem:(NSUInteger)index
{
    NSInteger k = (NSInteger)index - _firstItem;
    if (index >= [_paths count] || k < 0 || k >= kTubeShown) return NSZeroRect;
    return _itemRect[k][0];
}

- (NSInteger)itemAtPoint:(NSPoint)p
{
    for (NSInteger i = _firstItem; i < _firstItem + kTubeShown && i < (NSInteger)[_paths count]; i++) if (NSPointInRect(p, [self rectForItem:(NSUInteger)i])) return i;
    return -1;
}

- (NSRect)arrowRect:(BOOL)left { return _arrowArt[left ? 0 : 1][0]; }
- (BOOL)canMove:(BOOL)left { return left ? _firstItem > 0 : _firstItem + kTubeShown < (NSInteger)[_paths count]; }

- (void)mouseDown:(NSEvent *)event
{
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    NSInteger hit = [self itemAtPoint:p];
    NSRect r = hit >= 0 ? [self rectForItem:(NSUInteger)hit] : NSZeroRect;
    for (int a = 0; hit < 0 && a < 2; a++) if (NSPointInRect(p, [self arrowRect:a == 0]) && [self canMove:a == 0]) { hit = -2 - a; r = [self arrowRect:a == 0]; }
    if (hit == -1) return;
    BOOL inside = YES;
    _pressed = hit;
    [_console playArchiveSound:hit >= 0 ? 5003 : 5011];      // the scripts' own sounds: the pressed cartridges (5010 + 3k) 5003, the pressed arrows (5218, 5221) 5011
    [self display];
    for (NSEvent *e = event; [e type] != NSEventTypeLeftMouseUp; ) {      // pressed while the pointer stays on it, acted on at release over it
        e = [[self window] nextEventMatchingMask:NSEventMaskLeftMouseDragged | NSEventMaskLeftMouseUp];
        if (!e) break;
        inside = NSPointInRect([self convertPoint:[e locationInWindow] fromView:nil], r);
        _pressed = inside ? hit : -1;
        [self display];
    }
    _pressed = -1;
    if (!inside) { [self setNeedsDisplay:YES]; return; }
    if (hit < -1) {      // the tube rolls (5240 or 5241, with 5238 / 5239's sound 5014), then shows the next shows
        self.firstItem = _firstItem + (hit == -2 ? -1 : 1);
        [_console playArchiveSound:5014];
        [self roll:hit == -2 ? 0 : 1];
    }
    else if (_openHandler) _openHandler(_paths[(NSUInteger)hit]);
    [self setNeedsDisplay:YES];
}

- (BOOL)isRolling { return _rolling >= 0; }

- (void)roll:(int)way
{
    if (![_roll[way] count]) return;
    [_rollTimer invalidate];
    _rolling = way;
    _rollFrame = 0;
    _rollTimer = [NSTimer scheduledTimerWithTimeInterval:0.1 target:self selector:@selector(rollTick:) userInfo:nil repeats:YES];      // 5240 / 5241 ask for 100 ms a frame (op 4)
    [self setNeedsDisplay:YES];
}

- (void)rollTick:(NSTimer *)timer
{
    if (_rolling < 0 || ++_rollFrame >= (NSInteger)[_roll[_rolling] count]) { [_rollTimer invalidate]; _rollTimer = nil; _rolling = -1; }
    [self setNeedsDisplay:YES];
}

- (void)mouseMoved:(NSEvent *)event
{
    NSInteger h = [self itemAtPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
    if (h != _hover) { _hover = h; [self setNeedsDisplay:YES]; }
}

- (void)mouseExited:(NSEvent *)event { if (_hover >= 0) { _hover = -1; [self setNeedsDisplay:YES]; } }

- (void)scrollWheel:(NSEvent *)event
{
    CGFloat d = fabs(event.scrollingDeltaX) > fabs(event.scrollingDeltaY) ? event.scrollingDeltaX : event.scrollingDeltaY;
    if (fabs(d) >= 0.5) self.firstItem = _firstItem + (d < 0 ? 1 : -1);
}

- (void)drawRect:(NSRect)dirty
{
    for (int a = 0; a < 2; a++) {
        int s = ![self canMove:a == 0] ? 2 : _pressed == -2 - a ? 1 : 0;
        DrawUpright(_arrow[a][s], _arrowArt[a][s]);
    }
    NSFont *font = [NSFont fontWithName:@"Lucida Grande" size:11] ?: [NSFont systemFontOfSize:11];
    NSMutableParagraphStyle *centred = [[[NSMutableParagraphStyle alloc] init] autorelease];
    centred.alignment = NSTextAlignmentCenter;
    centred.lineBreakMode = NSLineBreakByTruncatingTail;
    NSDictionary *style = @{NSFontAttributeName: font, NSForegroundColorAttributeName: [NSColor colorWithCalibratedWhite:0.15 alpha:1], NSParagraphStyleAttributeName: centred};
    if (_rolling >= 0 && _rollFrame < (NSInteger)[_roll[_rolling] count]) {      // the cartridges on the move, without their names
        CGImageRef frame = (CGImageRef)_roll[_rolling][(NSUInteger)_rollFrame];
        DrawUpright(frame, NSMakeRect(_rollRect[_rolling].origin.x, _rollRect[_rolling].origin.y, CGImageGetWidth(frame), CGImageGetHeight(frame)));
        return;
    }
    for (int k = 0; k < kTubeShown; k++) {
        NSInteger i = _firstItem + k;
        if (i >= (NSInteger)[_paths count]) break;
        NSString *path = _paths[(NSUInteger)i];
        int s = i == _pressed || (_pressed < 0 && [path isEqualToString:_currentPath]) ? 1 : i == _hover ? 2 : 0;
        DrawUpright(_item[k][s], _itemRect[k][s]);
        NSRect bar = NSMakeRect(_itemRect[k][s].origin.x + 4, _itemRect[k][s].origin.y + 63, _itemRect[k][s].size.width - 8, 16);      // the name bar: rows 61 to 80 of the art
        [[[path lastPathComponent] stringByDeletingPathExtension] drawInRect:bar withAttributes:style];
    }
}

@end
