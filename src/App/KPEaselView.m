#import "KPPaths.h"
#import "../Effects/KPConfig.h"
#import "KPEaselView.h"
#import "KPCursors.h"
#import "../MHK/MHK.h"
#import "../MHK/MHKImage.h"
#import "../MHK/MHKPlayer.h"
#import "KPSoundPlayer.h"

typedef struct {
    int message;
    NSRect rect;
    CGImageRef normal, pressed;
    int pressSound;       // tWAV id, 0 none
    BOOL toggle;
    BOOL tray;
    CGImageRef *idleFrames, *pressFrames;     // an animated button (more than three frames: the firehose): every frame of its two scripts
    uint32_t idleCount, pressCount, idx;
    CGImageRef base;                          // a brush of a tray: its art before it takes the current colour
    int table;                                // the tray's MBTN id, and the position among that table's buttons
    int position;
    int seq;                                  // 0 at rest, 1 playing the pressed script, 2 playing the rest script back
    BOOL pressPlays;                          // a still button whose pressed script is an animation (the slide show's trash and New, the Flipbook): a press plays it through once
    CGImageRef *spinFrames;                   // a brush of a tray: every frame of its script (the tool turning over), before it takes the colour
    uint32_t spinCount, spinIdx;              // spinIdx < spinCount while it turns
    CGImageRef mask, *spinMasks;              // a brush whose colour part is not drawn red (the paint brush, the microphone, the bucket): its cyan mask layer, at rest and per frame
    int row, helpTable;                       // its row of its MBTN table and that table's id: the keys of its spoken help (ExtendedHelp.plist)
    CGPoint lead;                             // how far its art reaches left of and above its script's rectangle (0 or less): every frame is drawn from there
    BOOL chooses, chosen;                     // it has a chosen state's art (s[3], the same script as its pressed art), and shows it
    int group;                                // the Sounds & Movies tray (678): its panel (s[14]: 1 the sound buttons, 2 the open recorder, 3 the movie buttons, 0 the tabs)
    // the pointer over it: the record's s[10] script plays once and holds its last frame until the pointer leaves (the original's enter handler
    // FUN_00072c66 starts it as a sprite, the leave handler FUN_000724f6 takes it down), its sound op at its frame
    CGImageRef *hoverFrames, *hoverMasks;
    uint32_t hoverCount, hoverIdx, hoverCue;
    BOOL hoverLoops;      // the record's word 11: the hover script starts over at its end for as long as the pointer stays (FUN_00072084, FUN_00072c66)
    int hoverSound;                           // tWAV id, 0 none
    NSSize hoverSize;                         // what its frames cover from the rectangle's origin
    int turnSound;                            // a tray tool: the sound of its rest script (s[0]) at frame turnCue, played as it turns over when the tray comes up
    uint32_t turnCue;
    BOOL turnSounds;
    int disabledScript;                       // the record's s[3]: on the console its greyed art (the Play triangle's 1042), shown while it is disabled
    CGImageRef disabledArt;
    BOOL disabled;
} EaselButton;

// The water over the page: a view above the canvas, the console's size, showing one frame at a time.
@interface KPSprayView : NSView
@property(assign) CGImageRef image;
@property NSPoint at;
@end

// Help's bubble (the "?" button's Help): the yellow splat of EaselHelp.MHK's cel set 20000 (cels 13 to 17, the smallest the words fit) with
// the button's HelpStrings.N of Localizable.strings in Jester 16 (HelpTextSettings.plist), beside the button the pointer rests on.
@interface KPHelpBubbleView : NSView
@property(assign) CGImageRef image;
@property(copy) NSString *text;
@property NSRect splatRect, textRect;   // where the cel is drawn and where its words go, in the view's coordinates
@end

// The paper texture strip's own view, over the page (which lies over the console where the strip unrolls): it draws the strip and hands the
// presses on it to the console.
@interface KPStripView : NSView
@property(assign) KPEaselView *easel;
@end

@implementation KPEaselView {
    MHKArchive *_archive;
    CGImageRef _background;
    EaselButton *_buttons;
    NSUInteger _count;
    NSInteger _down;      // index of the held button, -1 none
    NSInteger _hover;     // index of the button the pointer is over, -1 none
    NSMutableArray *_voices;     // players of the hover and turn sounds, which play over each other and the press sounds
    NSMutableDictionary *_voiceFor;   // the player of each tWAV id playing: the engine plays one sound once at a time (FUN_00159c76 takes the slot that has it, FUN_00159059 stops it)
    NSString *_lastVoice;        // the tWAV id of the last of those, for tests
    BOOL _turnsHeard;            // the tools' turn sounds play once the console has come up (replayTrayTurn), not behind the opening and the login
    KPSoundPlayer *_player;
    NSString *_lastSound;
    BOOL _sound;
    NSString *_resources;
    MHKArchive *_tp;
    CGImageRef _trayBackdrop;
    NSRect _trayBackdropRect;
    int _trayTable;
    NSSize _dialogSize;      // non-zero for a dialog: the size of its picture
    int _trayGroup;          // the Sounds & Movies tray's panel shown: its buttons of other groups are neither drawn nor pressed
    NSMutableSet *_hidden;   // messages whose buttons are neither drawn nor pressed (the stop square under the play triangle)
    NSMutableDictionary *_labels;   // tray buttons' field words: message -> @[text, rect]
    NSArray *_options;              // the option row's pictures (CGImageRef), nil for none
    int _optionSlot, _optionArrow;  // the first cell's slot; the row arrow held (1 up, 2 down, 0 none)
    NSArray *_optionNames;          // the row's names for the name field under it (a library tray's), nil for no field
    NSRect _nameField;              // the name field's dark inside (measured from its art), console coordinates; empty until measured
    NSInteger _optionChosen, _optionRow;
    BOOL _optionActsOnRelease;      // the option row's pick is made when the press lets go without a drag (a drag carries the picture to the page)
    NSInteger _optionDrag;          // the picture pressed in the option row, -1 none: a drag off it carries it to the page
    NSPoint _optionDragFrom;
    BOOL _optionDragging;
    CGImageRef _optionArt[20];      // the cell rows (4), the red frames (7), the arrows (up, up held, down, down held, both dimmed) and the row number's box
    NSRect _optionArtRect[20];
    NSTimer *_animTimer;
    CGImageRef _guyIdle;     // the undo guy's face (script 1094) over the pod, and the animation that replaces it while it plays
    NSRect _guyRect;
    CGImageRef *_guyFrames;
    uint32_t _guyCount, _guyIndex, _guyCue, _guySound;
    BOOL _guyPlaying;
    BOOL _guyPressed;        // a press began on the guy himself (not on a button): letting go on him is an undo, as the arrow's
    MHKArchive *_guyArchive; // where the guy's scripts and sounds are: PickerUndo.MHK for the slide show's (5300 at rest, 5301 to 5320 his moves); NULL: _archive
    uint16_t _guyFirst, _guyMoves;      // his moves: _guyFirst and the _guyMoves - 1 after it (1095 to 1115 for the Paint Zone's)
    // the slide show's dome (FUN_0007e2f6, FUN_0007bc12): the girl, the boy and the dog stand at the first frame of 5248, 5257 and 5244 (their
    // sprites start paused and play once, flags 0x4c08000); one plays when the pointer comes over it (the hot spots of FUN_00077a78 send
    // 0x5b3, 0x5b4, 0x5b2) or when the 'TOut' timer picks it, every 3 to 7 seconds: the girl 5248, the boy 5257, the dog 5245 or 5246.
    // A played script leaves its last frame up.
    CGImageRef *_kidFrames[3];
    uint32_t _kidCount[3], _kidIndex[3];
    BOOL _kidPlaying[3];
    NSRect _kidRect[3], _kidHot[3];
    int _kidOver;            // the one the pointer is over, -1 none
    NSTimer *_kidTimer, *_domeTimer;
    BOOL _helpMode;          // the "?" button's Help: resting on a button speaks what it does
    NSInteger _helpButton;   // the button the pointer rests on, -1 none
    NSTimer *_helpTimer;
    KPHelpBubbleView *_helpBubble;      // the words of the help last given, by its button, until the pointer leaves it or Help goes off
    CGImageRef _helpSplats[5];          // EaselHelp.MHK's tBMH 20000 cels 13 to 17
    CGImageRef _lcdDigits[10];          // Easel.MHK's tBMH 1000 cels 74 to 83: the glowing blue seven-segment 0 to 9 of the option row's number
    MHKArchive *_helpSounds; // en.lproj/Data/EaselHelp.MHK (PickerHelp.MHK for the slide show console)
    int _lastTrayIndex;
    uint8_t *_splatPixels;   // tBMP 7000, the colour well's splat, 64 x 62 RGBA with its green key cleared
    CGImageRef _splat;       // the same tinted with the current colour
    NSColor *_tint;          // the current colour: the splat and the tray's brushes are drawn in it
    int _lastTrayTable;
    // the Paper Texture Canister's strip: its unrolling (script 1055, clipped to its rectangle), the cells, the swatches and the arrows
    CGImageRef *_stripFrames;
    uint32_t _stripCount, _stripIndex;
    int _stripState;         // 0 rolled up, 1 unrolling, 2 out, 3 rolling back
    KPStripView *_stripView; // the strip's view over the page while it is not rolled up
    BOOL _overWheel;         // the pointer is over the colour wheel
    int _stripPage, _stripChosen, _stripArrow;      // _stripArrow: the arrow held, 1071 or 1074, 0 none
    CGImageRef _stripCells, _stripRed[7], _stripUp[2], _stripDown[2], _swatches[21];
    NSTimer *_stripTimer;
    void (^_stripHandler)(int);
    // the firehose's jet (Eraser.MHK script 3900): its frames and where each goes, made at the first press and kept, so a press sprays at once
    CGImageRef *_jetFrames;
    NSPoint *_jetPlaces;
    uint32_t _jetCount;
    NSRect _jetStage;
    NSTimeInterval _jetDelay;
}
@synthesize pictureHandler, messageHandler, trayHandler, drawingRect = _drawingRect, flipbookCounter = _flipbookCounter, pageName = _pageName, wheelHoverHandler = _wheelHoverHandler;
@synthesize trayTable = _trayTable;
@synthesize lastTrayIndex = _lastTrayIndex;
@synthesize lastTrayTable = _lastTrayTable;

- (void)pressTrayTable:(int)table index:(int)index
{
    _lastTrayTable = table;
    _lastTrayIndex = index;
    if (trayHandler) trayHandler(0);
}

// Pure green is the colour key of the tray art in Tp.MHK: it is made transparent.
static void KeyGreen(CGContextRef c, size_t w, size_t h)
{
    uint8_t *base = CGBitmapContextGetData(c);
    size_t stride = CGBitmapContextGetBytesPerRow(c);
    for (size_t y = 0; y < h; y++) {
        uint8_t *px = base + y * stride;
        for (size_t x = 0; x < w; x++, px += 4)
            if (px[1] > 160 && px[1] > px[0] + 90 && px[1] > px[2] + 90) px[0] = px[1] = px[2] = px[3] = 0;     // also the blended edge pixels
    }
}

// The colour well's splat (Easel tBMP 7000, 64 x 62) centred in the console's colour ring, whose middle is at (85, 703).
static const NSRect KPSplatRect = {{53, 672}, {64, 62}};
static void ScriptInfo(MHKArchive *a, uint16_t script, NSRect *rect, int *soundArg);
static CGImageRef RenderFrame(MHKPlayer *p, uint32_t frame, int mode);
static CGImageRef RenderFrameLead(MHKPlayer *p, uint32_t frame, int mode, CGPoint lead);

static CGImageRef FrameImageN(MHKArchive *a, uint16_t script, NSRect *rect, int *soundArg, uint32_t frame, BOOL key)
{
    MHKPlayer *p = MHKPlayerCreate(a, script);
    if (!p) return NULL;
    ScriptInfo(a, script, rect, soundArg);
    CGImageRef img = RenderFrame(p, frame, key ? 1 : 0);
    if (rect && img) rect->size = NSMakeSize(CGImageGetWidth(img), CGImageGetHeight(img));
    MHKPlayerFree(p);
    return img;
}

static CGImageRef FrameImage(MHKArchive *a, uint16_t script, NSRect *rect, int *soundArg)
{
    return FrameImageN(a, script, rect, soundArg, 0, NO);
}

// The three frames of a button's script are its states, the middle one the raised button at rest (the outer two have the inset bevel of a
// pressed one, checked against the original's screenshot); the long ones (the firehose) end at rest.
// The art's cyan becomes the colour: its shading (luminance against the cyan's own) and its highlights carry over.
static CGImageRef TintedImage(CGImageRef base, NSColor *color)
{
    size_t w = CGImageGetWidth(base), h = CGImageGetHeight(base);
    NSColor *rgb = [color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]] ?: [NSColor blackColor];
    CGFloat r = rgb.redComponent, g = rgb.greenComponent, b = rgb.blueComponent;
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(NULL, w, h, 8, 0, cs, kCGImageAlphaPremultipliedLast);
    CGContextDrawImage(c, CGRectMake(0, 0, w, h), base);
    uint8_t *data = CGBitmapContextGetData(c);
    size_t stride = CGBitmapContextGetBytesPerRow(c);
    for (size_t y = 0; y < h; y++) {
        uint8_t *q = data + y * stride;
        for (size_t x = 0; x < w; x++, q += 4) {
            if (!q[3]) continue;
            double a = q[3] / 255.0;
            double pr = q[0] / 255.0 / a, pg = q[1] / 255.0 / a, pb = q[2] / 255.0 / a;
            double lum = 0.3 * pr + 0.59 * pg + 0.11 * pb;      // the art's mid cyan is about 0.55: darker is shadow, lighter is highlight
            double k = lum / 0.55;
            double shade = MIN(1.0, k);
            double white = MIN(0.4, MAX(0.0, (k - 1.0) * 0.6));      // highlights are a lighter shade
            double top = MAX(pr, MAX(pg, pb)), sat = top > 0 ? (top - MIN(pr, MIN(pg, pb))) / top : 0;
            double t = MIN(1.0, MAX(0.0, (sat - 0.2) / 0.5));         // the whites of the art (the marker's lid) stay white, only the cyan takes the colour
            double grey = (pr + pg + pb) / 3;
            q[0] = (uint8_t)(255 * a * (t * MIN(1.0, r * shade + white) + (1 - t) * grey));
            q[1] = (uint8_t)(255 * a * (t * MIN(1.0, g * shade + white) + (1 - t) * grey));
            q[2] = (uint8_t)(255 * a * (t * MIN(1.0, b * shade + white) + (1 - t) * grey));
        }
    }
    CGImageRef out = CGBitmapContextCreateImage(c);
    CGContextRelease(c); CGColorSpaceRelease(cs);
    return out;
}

// The brush icons are drawn in red; the red parts take the colour (shading from the red channel, highlights from the others) and the whites,
// greys, yellows and pinks of the art (the marker's lid, a pencil's wood and eraser) stay as they are.
static CGImageRef RecolouredImage(CGImageRef base, NSColor *color)
{
    size_t w = CGImageGetWidth(base), h = CGImageGetHeight(base);
    NSColor *rgb = [color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]] ?: [NSColor blackColor];
    CGFloat r = rgb.redComponent, g = rgb.greenComponent, b = rgb.blueComponent;
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(NULL, w, h, 8, 0, cs, kCGImageAlphaPremultipliedLast);
    CGContextDrawImage(c, CGRectMake(0, 0, w, h), base);
    uint8_t *data = CGBitmapContextGetData(c);
    size_t stride = CGBitmapContextGetBytesPerRow(c);
    for (size_t y = 0; y < h; y++) {
        uint8_t *q = data + y * stride;
        for (size_t x = 0; x < w; x++, q += 4) {
            if (!q[3]) continue;
            double a = q[3] / 255.0;
            double pr = q[0] / 255.0 / a, pg = q[1] / 255.0 / a, pb = q[2] / 255.0 / a;
            double other = MAX(pg, pb);
            BOOL red = pg < 0.42 * pr || (fabs(pg - pb) < 0.12 * pr && pr >= 1.4 * other);    // the red paint (green under half the red), and its blends toward the white of a lid (green and blue alike)
            if (pr < 0.12 || !red) continue;                // the pencil's wood and gold bands (green 0.5 to 0.8 of the red, over the blue), its pink eraser (blue over green), whites and greys keep their colours
            double hl = (pg + pb) / 2;
            q[0] = (uint8_t)(255 * a * MIN(1.0, r * pr + hl));
            q[1] = (uint8_t)(255 * a * MIN(1.0, g * pr + hl));
            q[2] = (uint8_t)(255 * a * MIN(1.0, b * pr + hl));
        }
    }
    CGImageRef out = CGBitmapContextCreateImage(c);
    CGContextRelease(c); CGColorSpaceRelease(cs);
    return out;
}

// A brush in the colour: the red brushes recoloured, the masked ones with their mask layer tinted over the picture.
static CGImageRef BrushImage(CGImageRef base, CGImageRef mask, NSColor *color)
{
    if (!mask) return RecolouredImage(base, color);
    size_t w = MAX(CGImageGetWidth(base), CGImageGetWidth(mask)), h = MAX(CGImageGetHeight(base), CGImageGetHeight(mask));
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(NULL, w, h, 8, 0, cs, kCGImageAlphaPremultipliedLast);
    CGImageRef tint = TintedImage(mask, color);
    CGContextDrawImage(c, CGRectMake(0, (CGFloat)h - CGImageGetHeight(base), CGImageGetWidth(base), CGImageGetHeight(base)), base);
    CGContextDrawImage(c, CGRectMake(0, (CGFloat)h - CGImageGetHeight(mask), CGImageGetWidth(mask), CGImageGetHeight(mask)), tint);
    CGImageRelease(tint);
    CGImageRef out = CGBitmapContextCreateImage(c);
    CGContextRelease(c); CGColorSpaceRelease(cs);
    return out;
}

static uint32_t RestFrame(uint32_t count);
static void FreeFrames(CGImageRef *f, uint32_t n) { for (uint32_t i = 0; f && i < n; i++) CGImageRelease(f[i]); free(f); }
// One frame of an open player as an image the size of the script's rectangle.
static CGImageRef RenderFrame(MHKPlayer *p, uint32_t frame, int mode)     // mode 0 as is, 1 green key cleared, 2 the picture layer of a picture-and-mask script, 3 its mask layer, green key cleared
{
    return RenderFrameLead(p, frame, mode, CGPointZero);
}

// How far the art of any frame reaches left of and above the script's rectangle (the copy button's cel sits 65 pixels left of its own, the console's
// right-hand tool buttons' bevels 7 to 10): 0 or less on each axis.
static CGPoint ArtLead(MHKPlayer *p)
{
    CGPoint lead = CGPointZero;
    for (uint32_t f = 0; f < MHKPlayerFrameCount(p); f++) {
        CGRect cb = MHKPlayerContentBounds(p, f);
        if (CGRectIsNull(cb)) continue;
        lead.x = MIN(lead.x, floor(cb.origin.x));
        lead.y = MIN(lead.y, floor(cb.origin.y));
    }
    return lead;
}

// The frame drawn from `lead` (ArtLead or less) instead of the rectangle's top left, so art left of or above the rectangle is kept.
static CGImageRef RenderFrameLead(MHKPlayer *p, uint32_t frame, int mode, CGPoint lead)
{
    // the art of a script reaches past its rectangle (a button 83 x 29 has cels 108 x 44): the image is as big as the art, from the rectangle's top left
    CGSize s = MHKPlayerSize(p);
    uint32_t n = MHKPlayerFrameCount(p);
    uint32_t f = MIN(frame, n ? n - 1 : 0);
    CGRect cb = MHKPlayerContentBounds(p, f);
    CGFloat fw = MAX(s.width, 0), fh = MAX(s.height, 0);     // a script whose rectangle runs right to left is sized by its art alone
    if (!CGRectIsNull(cb)) { fw = MAX(fw, ceil(CGRectGetMaxX(cb))); fh = MAX(fh, ceil(CGRectGetMaxY(cb))); }
    size_t w = (size_t)(fw - lead.x), h = (size_t)(fh - lead.y);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(NULL, w, h, 8, 0, cs, kCGImageAlphaPremultipliedLast);
    if (!c) { CGColorSpaceRelease(cs); return NULL; }
    CGContextTranslateCTM(c, -lead.x, lead.y);      // the rectangle's top left at (-lead.x, -lead.y) from the image's (the context's origin is its bottom left)
    if (mode == 2) MHKPlayerDrawFrameBase(p, f, c, (CGFloat)h);
    else if (mode == 3) MHKPlayerDrawFrameMask(p, f, c, (CGFloat)h);
    else MHKPlayerDrawFrameAt(p, f, c, 0, 0, (CGFloat)h);
    if (mode == 1 || mode == 3) KeyGreen(c, w, h);
    CGImageRef img = CGBitmapContextCreateImage(c);
    CGContextRelease(c); CGColorSpaceRelease(cs);
    return img;
}

static void RenderAllLead(MHKPlayer *p, int key, CGPoint lead, CGImageRef **out, uint32_t *count)
{
    uint32_t n = MHKPlayerFrameCount(p);
    *out = calloc(n + 1, sizeof(CGImageRef));
    for (uint32_t f = 0; f < n; f++) (*out)[f] = RenderFrameLead(p, f, key, lead);
    *count = n;
}

static void RenderAll(MHKPlayer *p, int key, CGImageRef **out, uint32_t *count) { RenderAllLead(p, key, CGPointZero, out, count); }

// The frames of a script drawn into `stage` (the console's coordinates, top left origin) wherever its art falls, so frames whose art passes the
// script's own rectangle (above or left of it) are whole. *out has *count images, each stage's size.
static void LoadFramesInStage(MHKArchive *a, uint16_t script, NSRect stage, CGImageRef **out, uint32_t *count)
{
    MHKPlayer *p = MHKPlayerCreate(a, script);
    *out = NULL; *count = 0;
    if (!p) return;
    uint32_t n = MHKPlayerFrameCount(p);
    CGPoint o = MHKPlayerOrigin(p);
    *out = calloc(n + 1, sizeof(CGImageRef));
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    for (uint32_t f = 0; f < n; f++) {
        CGContextRef c = CGBitmapContextCreate(NULL, (size_t)stage.size.width, (size_t)stage.size.height, 8, 0, cs, kCGImageAlphaPremultipliedLast);
        MHKPlayerDrawFrameAt(p, f, c, o.x - stage.origin.x, o.y - stage.origin.y, stage.size.height);
        (*out)[f] = CGBitmapContextCreateImage(c);
        CGContextRelease(c);
    }
    CGColorSpaceRelease(cs);
    *count = n;
    MHKPlayerFree(p);
}

// Where a script's art falls on the stage over all its frames (its rectangle's origin plus each frame's cels).
static NSRect StageBounds(MHKArchive *a, uint16_t script)
{
    MHKPlayer *p = MHKPlayerCreate(a, script);
    if (!p) return NSZeroRect;
    CGPoint o = MHKPlayerOrigin(p);
    NSRect all = NSZeroRect;
    for (uint32_t f = 0; f < MHKPlayerFrameCount(p); f++) {
        CGRect cb = MHKPlayerContentBounds(p, f);
        if (CGRectIsNull(cb)) continue;
        NSRect r = NSMakeRect(o.x + cb.origin.x, o.y + cb.origin.y, cb.size.width, cb.size.height);
        all = NSIsEmptyRect(all) ? r : NSUnionRect(all, r);
    }
    MHKPlayerFree(p);
    return NSIntegralRect(all);
}

static void LoadFramesLead(MHKArchive *a, uint16_t script, int key, CGPoint lead, CGImageRef **out, uint32_t *count)
{
    MHKPlayer *p = MHKPlayerCreate(a, script);
    *out = NULL; *count = 0;
    if (!p) return;
    RenderAllLead(p, key, lead, out, count);
    MHKPlayerFree(p);
}

static void LoadFrames(MHKArchive *a, uint16_t script, int key, CGImageRef **out, uint32_t *count) { LoadFramesLead(a, script, key, CGPointZero, out, count); }

// A button's rectangle and sound argument from its script (the last sound op).
static void ScriptInfo(MHKArchive *a, uint16_t script, NSRect *rect, int *soundArg)
{
    size_t n = 0;
    const uint8_t *data = MHKArchiveResourceData(a, MHK_TYPE('t', 'S', 'C', 'R'), script, &n);
    MHKScript *m = data ? MHKScriptCreate(data, n) : NULL;
    if (!m) return;
    if (rect) *rect = NSMakeRect(m->left, m->top, m->right - m->left, m->bottom - m->top);
    // the tWAV of its first sound op: the argument + the script's cel set word, as the engine's sprite step adds them (FUN_00161d4b)
    if (soundArg) for (uint32_t i = 0; i < m->commandCount; i++)
        if (m->commands[i].op == 3 && m->commands[i].itemCount) { *soundArg = m->args[m->commands[i].firstItem] + m->celSet; break; }
    MHKScriptFree(m);
}

// The tWAV a script's first sound op names (its argument + the script's cel set word) when the archive has it, and the frame it plays at; 0 for none.
static int CueSound(MHKArchive *a, uint16_t script, uint32_t *frame)
{
    MHKPlayer *p = script ? MHKPlayerCreate(a, script) : NULL;
    if (!p) return 0;
    uint32_t f = 0, arg = 0;
    int ok = MHKPlayerSoundCue(p, &f, &arg);
    int sound = (int)(uint16_t)(MHKPlayerSoundBase(p) + arg);
    MHKPlayerFree(p);
    if (!ok || !MHKArchiveResourceData(a, MHK_TYPE('t', 'W', 'A', 'V'), (uint16_t)sound, NULL)) return 0;
    if (frame) *frame = f;
    return sound;
}

// A button's hover animation (its record's s[10]) drawn from its lead, and its sound; a script of one frame is no animation. `masks`: the brushes'
// cyan mask layer per frame as well.
static void LoadHover(MHKArchive *a, const uint16_t *s, EaselButton *b, int key, BOOL masks)
{
    if (!s[10]) return;
    // drawn at the rest art's place, so the hover script's rectangle is moved by how far it lies from the rest script's (the firehose's rest
    // rectangle is the whole page its spray covers, its hover rectangle the hose alone)
    NSRect r0 = NSZeroRect, r10 = NSZeroRect;
    ScriptInfo(a, s[0], &r0, NULL);
    ScriptInfo(a, s[10], &r10, NULL);
    CGPoint lead = CGPointMake(b->lead.x - (r10.origin.x - r0.origin.x), b->lead.y - (r10.origin.y - r0.origin.y));
    LoadFramesLead(a, s[10], key, lead, &b->hoverFrames, &b->hoverCount);
    if (masks && b->hoverCount) { uint32_t n = 0; LoadFramesLead(a, s[10], 3, lead, &b->hoverMasks, &n); if (n != b->hoverCount) { FreeFrames(b->hoverMasks, n); b->hoverMasks = NULL; } }
    if (b->hoverCount < 2 || (masks && !b->hoverMasks)) { FreeFrames(b->hoverFrames, b->hoverCount); FreeFrames(b->hoverMasks, b->hoverCount); b->hoverFrames = b->hoverMasks = NULL; b->hoverCount = 0; return; }
    for (uint32_t f = 0; f < b->hoverCount; f++) {
        b->hoverSize.width = MAX(b->hoverSize.width, (CGFloat)CGImageGetWidth(b->hoverFrames[f]));
        b->hoverSize.height = MAX(b->hoverSize.height, (CGFloat)CGImageGetHeight(b->hoverFrames[f]));
    }
    b->hoverSound = CueSound(a, s[10], &b->hoverCue);
    b->hoverLoops = s[11] != 0;      // 0 makes its sprite play once (flags 0x800031); the console's all loop, the trays' play once
}

static void FreeButton(EaselButton *b)
{
    CGImageRelease(b->normal); CGImageRelease(b->pressed); CGImageRelease(b->base); CGImageRelease(b->mask);
    FreeFrames(b->idleFrames, b->idleCount); FreeFrames(b->pressFrames, b->pressCount);
    FreeFrames(b->spinFrames, b->spinCount); FreeFrames(b->spinMasks, b->spinCount);
    FreeFrames(b->hoverFrames, b->hoverCount); FreeFrames(b->hoverMasks, b->hoverCount);
}

// Fills the images of a button from its record: the rest frame, the pressed art and, for a long script, every frame to animate (one player a script).
static void MakeButtonArt(MHKArchive *a, const uint16_t *s, EaselButton *b, int *arg0, int *arg1, int key)
{
    MHKPlayer *p0 = MHKPlayerCreate(a, s[0]);
    if (!p0) return;
    MHKPlayer *p1 = s[1] ? MHKPlayerCreate(a, s[1]) : NULL;
    uint32_t nc = MHKPlayerFrameCount(p0);
    ScriptInfo(a, s[0], &b->rect, arg0);
    b->lead = ArtLead(p0);      // both scripts drawn from the same corner, so the pressed art lands where the rest art is
    NSRect r0 = NSZeroRect, r1 = NSZeroRect;      // the pressed script's rectangle can stand apart from the rest script's (the trash's, 19 above)
    ScriptInfo(a, s[0], &r0, NULL);
    if (p1) ScriptInfo(a, s[1], &r1, NULL);
    CGPoint shift1 = p1 ? CGPointMake(r1.origin.x - r0.origin.x, r1.origin.y - r0.origin.y) : CGPointZero;
    if (p1) { CGPoint l1 = ArtLead(p1); b->lead = CGPointMake(MIN(b->lead.x, l1.x + shift1.x), MIN(b->lead.y, l1.y + shift1.y)); }
    MHKPlayer *p10 = s[10] ? MHKPlayerCreate(a, s[10]) : NULL;      // the hover script, drawn from the same corner
    if (p10) { CGPoint l = ArtLead(p10); b->lead = CGPointMake(MIN(b->lead.x, l.x), MIN(b->lead.y, l.y)); MHKPlayerFree(p10); }
    b->normal = RenderFrameLead(p0, RestFrame(nc), key, b->lead);
    if (!b->normal) { MHKPlayerFree(p0); if (p1) MHKPlayerFree(p1); return; }
    b->rect.origin.x += b->lead.x;
    b->rect.origin.y += b->lead.y;
    b->rect.size = NSMakeSize(CGImageGetWidth(b->normal), CGImageGetHeight(b->normal));
    BOOL animated = nc >= 4 && key != 2;      // the brushes' long scripts are not animated here (their rest frame is the last)
    if (animated) RenderAllLead(p0, key, b->lead, &b->idleFrames, &b->idleCount);
    MHKPlayerFree(p0);
    if (!p1) return;
    uint32_t pc = MHKPlayerFrameCount(p1);
    // drawn at the rest art's place, so the pressed script's rectangle is moved by how far it lies from the rest script's, as its sprite
    // stands at its own rectangle (the slide show's trash: 5006 is 19 pixels above 5005, its lid lifted out of the can)
    ScriptInfo(a, s[1], NULL, arg1);
    CGPoint lead1 = CGPointMake(b->lead.x - shift1.x, b->lead.y - shift1.y);
    b->pressed = RenderFrameLead(p1, animated ? (pc ? pc - 1 : 0) : 0, key, lead1);
    if (animated && pc >= 2) RenderAllLead(p1, key, lead1, &b->pressFrames, &b->pressCount);
    else { FreeFrames(b->idleFrames, b->idleCount); b->idleFrames = NULL; b->idleCount = 0; }
    // a rest script of one frame with a pressed script of four or more is a press animation: the trash's 5006 lifts its lid and drops it
    // (cels 98 to 103 and back, 1.1 seconds, its sound on the first frame), the New can's 5026 and the Flipbook's 1127 likewise. The engine's
    // console button sprites are created 0xc08000 (play once, its last frame staying up), so it plays through; held on its first frame, a
    // click had only blinked the lifted lid.
    if (!animated && nc < 4 && pc >= 4 && key != 2) { RenderAllLead(p1, key, lead1, &b->pressFrames, &b->pressCount); b->pressPlays = b->pressCount > 0; }
    MHKPlayerFree(p1);
}

static uint32_t RestFrame(uint32_t count) { return count >= 4 ? count - 1 : count == 3 ? 1 : 0; }

+ (instancetype)easelViewWithResourcesPath:(NSString *)resources
{
    return [self consoleViewWithResourcesPath:resources file:@"en.lproj/Data/Easel.MHK" background:1000 table:75];
}

+ (instancetype)slideShowViewWithResourcesPath:(NSString *)resources
{
    return [self consoleViewWithResourcesPath:resources file:@"en.lproj/Data/Picker.MHK" background:5000 table:888];
}

+ (instancetype)dialogViewWithResourcesPath:(NSString *)resources name:(NSString *)name
{
    return [self dialogViewWithResourcesPath:resources name:name table:0];
}

+ (instancetype)dialogViewWithResourcesPath:(NSString *)resources name:(NSString *)name table:(int)chosen
{
    NSString *file = [NSString stringWithFormat:@"en.lproj/Data/%@.MHK", name];
    MHKArchive *a = MHKArchiveOpen([KPResourcePath(resources, file) fileSystemRepresentation]);
    if (!a) return nil;
    uint16_t scr[256], btn[16];
    uint32_t ns = MHKArchiveResourceIDs(a, MHK_TYPE('t', 'S', 'C', 'R'), scr, 256), nb = MHKArchiveResourceIDs(a, MHK_TYPE('M', 'B', 'T', 'N'), btn, 16);
    uint16_t first = 0xffff;
    for (uint32_t i = 0; i < ns && i < 256; i++) if (scr[i] < first) first = scr[i];
    MHKArchiveClose(a);
    if (first == 0xffff) return nil;
    int tableID = chosen ?: (nb ? btn[0] : 0);
    KPEaselView *v = [self consoleViewWithResourcesPath:resources file:file background:first table:tableID];
    if (!v) return nil;
    // The picture is every script of the archive that no button uses (the panel, the labels, the fields' backdrops) drawn where its rectangle puts it;
    // the panel reaches past the first script's own rectangle.
    NSMutableSet *used = [NSMutableSet set];
    size_t blen = 0;
    for (uint32_t ti = 0; ti < nb; ti++) {
        if (!chosen && btn[ti] != tableID) continue;      // by default only the first table's scripts are the buttons'; a chosen table keeps every table's out of the picture
        const uint8_t *table = MHKArchiveResourceData(v->_archive, MHK_TYPE('M', 'B', 'T', 'N'), btn[ti], &blen);
        for (size_t o = 0; table && o + 32 <= blen; o += 32) {
            for (int k = 0; k < 16; k++) { int id = (table[o + 2 * k] << 8) | table[o + 2 * k + 1]; if ((k < 4 || k == 10) && id) [used addObject:@(id)]; }
        }
    }
    // The other states' art laid over what the panel already shows: TimerSettings' outline title (17001) and its second set of arrows with a
    // "Seconds" label far above them (17005); TransSound's second "Apply to all slides" label (7069, the checkbox 7066 has its own) and the
    // cells of its transition and sound grids (7034 to 7077), which the app replaces with pop-up menus.
    NSIndexSet *otherStates = [name isEqualToString:@"TimerSettings"] ? [NSIndexSet indexSetWithIndexesInRange:NSMakeRange(17001, 1)]
        : [name isEqualToString:@"TransSound"] ? [NSIndexSet indexSetWithIndexesInRange:NSMakeRange(7034, 7077 - 7034 + 1)] : nil;
    if ([name isEqualToString:@"TimerSettings"]) { NSMutableIndexSet *s = [[otherStates mutableCopy] autorelease]; [s addIndex:17005]; otherStates = s; }
    // Kid Pix Deluxe 3X's EnterName holds both titles at the top: 7210 "Give your SlideShow a name" and 7211 "Give your page a name:";
    // the dialog names a page, so the slide show's title is the other state (in 2.2.4, 7210 is a spare pill the test below leaves out)
    if ([name isEqualToString:@"EnterName"]) otherStates = [NSIndexSet indexSetWithIndex:7210];
    NSSize buttonSize = NSZeroSize;      // the size of the chosen table's first button
    if (chosen && v->_count) buttonSize = NSMakeSize(v->_buttons[0].rect.size.width + v->_buttons[0].lead.x, v->_buttons[0].rect.size.height + v->_buttons[0].lead.y);     // as its script's own image (without the art left of or above it)
    NSMutableArray *buttonContent = [NSMutableArray array];      // the drawn size of each button's own art (its rect is the whole image, hot spot offsets included)
    for (NSNumber *u in used) {
        MHKPlayer *bp = MHKPlayerCreate(v->_archive, [u unsignedShortValue]);
        if (!bp) continue;
        CGRect bb = MHKPlayerContentBounds(bp, 0);
        if (!CGRectIsNull(bb)) [buttonContent addObject:[NSValue valueWithSize:bb.size]];
        MHKPlayerFree(bp);
    }
    NSMutableArray *players = [NSMutableArray array];
    NSRect all = NSZeroRect;
    BOOL have = NO;
    for (uint32_t i = 0; i < ns && i < 256; i++) {
        if ([used containsObject:@(scr[i])] || [otherStates containsIndex:scr[i]]) continue;
        // The login's rows (7644 to 7651 the mint bars, 7652 to 7659 the bright green ones) are the list's selection states, not its picture: an empty list is the
        // bare dark well, and the app draws the chosen name's bar itself
        if (chosen == 777 && [name isEqualToString:@"RDlgLogin"] && scr[i] >= 7644 && scr[i] <= 7659) continue;
        NSRect sr;
        CGImageRef probe = FrameImage(v->_archive, scr[i], &sr, NULL);
        if (!probe) continue;
        CGImageRelease(probe);
        if (chosen && buttonSize.width && fabs(sr.size.width - buttonSize.width) < 1 && fabs(sr.size.height - buttonSize.height) < 1 && sr.origin.x > 400) continue;   // the unused spares of the buttons' own scripts (a fifth button no table has) are not picture
        MHKPlayer *pl = MHKPlayerCreate(v->_archive, scr[i]);
        if (!pl) continue;
        CGRect cb = MHKPlayerContentBounds(pl, 0);
        if (CGRectIsNull(cb)) { MHKPlayerFree(pl); continue; }
        BOOL spare = NO;      // a button's spare script (the one after its own three, a pill of the buttons' art size) is not picture: drawn, it shows a second button beside or behind a real one
        for (NSValue *bs in buttonContent) {
            NSSize s = bs.sizeValue;
            if (s.width >= 60 && fabs(cb.size.width - s.width) < 1 && fabs(cb.size.height - s.height) < 1) { spare = YES; break; }   // pills only: small squares (the grids' cells) repeat by design
        }
        if (spare) { MHKPlayerFree(pl); continue; }
        if (chosen && sr.size.width < 100 && cb.size.width > sr.size.width * 1.5) { MHKPlayerFree(pl); continue; }     // a part the list moves (the scroll bar's slider, a pill-sized cel far outside its own rectangle)
        NSRect stage = NSMakeRect(sr.origin.x + cb.origin.x, sr.origin.y + cb.origin.y, cb.size.width, cb.size.height);
        if (have && !NSIntersectsRect(NSInsetRect(all, -20, -20), stage)) { MHKPlayerFree(pl); continue; }     // scripts off the panel keep another frame of reference
        all = have ? NSUnionRect(all, stage) : stage;
        have = YES;
        if (getenv("KP3D_DIALOGDEBUG")) NSLog(@"dialog picture: script %d at %@ content %@", scr[i], NSStringFromRect(sr), NSStringFromRect(stage));
        [players addObject:@[[NSValue valueWithPointer:pl], @(sr.origin.x), @(sr.origin.y), @(scr[i])]];
    }
    if (!have) return nil;
    NSRect r = all;
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef bc = CGBitmapContextCreate(NULL, (size_t)r.size.width, (size_t)r.size.height, 8, 0, cs, kCGImageAlphaPremultipliedLast);
    for (NSArray *e in players) {
        MHKPlayer *pl = [[e objectAtIndex:0] pointerValue];
        int sid = [e[3] intValue];      // 7602 and 7603 are the blue focus frames of the login's user list and name field (the real fields draw their own focus): kept for the size, not drawn
        if (!(chosen && (sid == 7602 || sid == 7603)))
            MHKPlayerDrawFrameAt(pl, 0, bc, [e[1] doubleValue] - r.origin.x, [e[2] doubleValue] - r.origin.y, r.size.height);
        MHKPlayerFree(pl);
    }
    CGImageRef pic = CGBitmapContextCreateImage(bc);
    CGContextRelease(bc); CGColorSpaceRelease(cs);
    CGImageRelease(v->_background);
    v->_background = pic;
    for (NSUInteger i = 0; i < v->_count; i++) { v->_buttons[i].rect.origin.x -= r.origin.x; v->_buttons[i].rect.origin.y -= r.origin.y; }
    v->_drawingRect = NSZeroRect;
    [v setFrameSize:r.size];
    v->_dialogSize = r.size;
    v.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];     // the fields the app lays over the art are white: in dark mode their text would be white too
    return v;
}

+ (instancetype)consoleViewWithResourcesPath:(NSString *)resources file:(NSString *)file background:(int)backgroundID table:(int)tableID
{
    NSString *path = KPResourcePath(resources, file);
    MHKArchive *a = MHKArchiveOpen([path fileSystemRepresentation]);
    if (!a) return nil;
    KPEaselView *v = [[[self alloc] initWithFrame:NSMakeRect(0, 0, 1024, 768)] autorelease];
    v->_archive = a;
    v->_down = -1;
    v->_optionDrag = -1;
    v->_hover = -1;
    v->_resources = [resources copy];
    v->_sound = YES;
    size_t n = 0;
    uint16_t pid[4];
    size_t pl = 0;
    const uint8_t *pd = MHKArchiveResourceIDs(a, MHK_TYPE('t', 'P', 'A', 'L'), pid, 4) ? MHKArchiveResourceData(a, MHK_TYPE('t', 'P', 'A', 'L'), pid[0], &pl) : NULL;
    uint8_t pal[768];
    if (pd) MHKPaletteExpand(pd, pl, pal);
    const uint8_t *bg = MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)backgroundID, &n);
    if (bg) v->_background = MHKImageCreate(bg, n, pd ? pal : NULL);
    // the white drawing area: the largest white run found along the middle row and column of the picture
    v->_drawingRect = NSMakeRect(164, 67, 720, 542);
    if (v->_background) {
        size_t w = CGImageGetWidth(v->_background), h = CGImageGetHeight(v->_background);
        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        uint8_t *px = calloc(w * h, 4);
        CGContextRef c = CGBitmapContextCreate(px, w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedLast);
        CGContextDrawImage(c, CGRectMake(0, 0, w, h), v->_background);
        #define WHITE(x, y) (px[((y) * w + (x)) * 4] == 255 && px[((y) * w + (x)) * 4 + 1] == 255 && px[((y) * w + (x)) * 4 + 2] == 255)
        size_t cx = w / 2, cy = h / 2;           // the image rows run top to bottom in this buffer
        size_t x0 = cx, x1 = cx, y0 = cy, y1 = cy;
        while (x0 > 0 && WHITE(x0 - 1, cy)) x0--;
        while (x1 + 1 < w && WHITE(x1 + 1, cy)) x1++;
        while (y0 > 0 && WHITE(cx, y0 - 1)) y0--;
        while (y1 + 1 < h && WHITE(cx, y1 + 1)) y1++;
        if (x1 > x0 + 300 && y1 > y0 + 300) v->_drawingRect = NSMakeRect(x0, y0, x1 - x0 + 1, y1 - y0 + 1);
        CGContextRelease(c); CGColorSpaceRelease(cs); free(px);
    }
    size_t len = 0;
    const uint8_t *table = MHKArchiveResourceData(a, MHK_TYPE('M', 'B', 'T', 'N'), (uint16_t)tableID, &len);
    v->_buttons = calloc(len / 32 + 1, sizeof(EaselButton));
    for (size_t r = 0; table && r + 32 <= len; r += 32) {
        uint16_t s[16];
        for (int k = 0; k < 16; k++) s[k] = (uint16_t)((table[r + 2 * k] << 8) | table[r + 2 * k + 1]);
        if (!s[0]) continue;
        EaselButton b = {0};
        int arg0 = -1, arg1 = -1;
        b.message = s[6];
        b.toggle = s[4] == 2;
        b.row = (int)(r / 32);
        b.helpTable = tableID;
        b.chooses = s[3] != 0;      // a radio button of a dialog: chosen, it shows its pressed art (chooseMessage:among:)
        b.disabledScript = s[3];
        MakeButtonArt(a, s, &b, &arg0, &arg1, NO);
        if (arg1 >= 0) b.pressSound = MHKArchiveResourceData(a, MHK_TYPE('t', 'W', 'A', 'V'), (uint16_t)arg1, &n) ? arg1 : 0;   // the pressed script's sound
        if (!b.normal) continue;
        LoadHover(a, s, &b, NO, NO);
        v->_buttons[v->_count++] = b;
    }
    v->_hidden = [[NSMutableSet alloc] init];
    if (backgroundID == 5000 && tableID == 888) {
        // the undo guy of PickerUndo.MHK (sprite 5300, FUN_00077a78), who plays one of 5301 to 5320 at random on an undo or redo
        // (messages 302, 303 and 260 in FUN_0007bc12)
        v->_guyArchive = MHKArchiveOpen([KPResourcePath(resources, @"en.lproj/Data/PickerUndo.MHK") fileSystemRepresentation]);
        if (v->_guyArchive) { v->_guyIdle = FrameImage(v->_guyArchive, 5300, &v->_guyRect, NULL); v->_guyFirst = 5301; v->_guyMoves = 20; }
        v->_kidOver = -1;
        for (int k = 0; k < 3; k++) [v restKid:k];
        [v armDomeTimer];
    }
    if (backgroundID == 1000 && tableID == 75) {
        [v->_hidden addObject:@244];      // the stop square sits under the play triangle until a show runs
        [v performSelector:@selector(loadJet) withObject:nil afterDelay:1.5];      // the firehose's jet made while the console sits idle, so its first press sprays at once
        v->_guyIdle = FrameImage(a, 1094, &v->_guyRect, NULL);      // the undo guy over the pod's ball
        size_t sl = 0;
        const uint8_t *sd = MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), 7000, &sl);
        CGImageRef base = sd ? MHKImageCreate(sd, sl, NULL) : NULL;
        if (base) {
            v->_splatPixels = calloc(64 * 62, 4);
            CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
            CGContextRef c = CGBitmapContextCreate(v->_splatPixels, 64, 62, 8, 64 * 4, cs, kCGImageAlphaPremultipliedLast);
            CGContextDrawImage(c, CGRectMake(0, 0, 64, 62), base);
            KeyGreen(c, 64, 62);
            CGContextRelease(c); CGColorSpaceRelease(cs); CGImageRelease(base);
            [v setSplatColor:[NSColor redColor]];
        }
    }
    return v;
}

- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent *)e { return YES; }     // the press that activates the window must still press the button
// The pointing glove (tCUR 10030) over every button of the console and the tray.
- (void)resetCursorRects
{
    static NSCursor *glove;
    if (!glove && _resources) glove = [[KPCursors cursorWithID:10030 resourcesPath:_resources] retain];
    if (!glove) return;
    if (_guyIdle && !NSIsEmptyRect(_guyRect)) [self addCursorRect:NSIntersectionRect(_guyRect, self.bounds) cursor:glove];      // the undo guy takes a click
    NSRect page = _drawingRect;      // the canvas lies over this: its own cursor must win there (the firehose's rectangle covers much of it)
    for (NSUInteger i = 0; i < _count; i++) {
        NSRect r = NSIntersectionRect(_buttons[i].rect, self.bounds);
        if (NSIsEmptyRect(r) || [self hidesButton:i]) continue;
        if (NSIsEmptyRect(page) || !NSIntersectsRect(r, page)) { [self addCursorRect:r cursor:glove]; continue; }
        NSRect parts[4] = {      // the rectangle less the page: the strips above, below, left and right of it
            NSMakeRect(NSMinX(r), NSMinY(r), r.size.width, MAX(0, NSMinY(page) - NSMinY(r))),
            NSMakeRect(NSMinX(r), NSMaxY(page), r.size.width, MAX(0, NSMaxY(r) - NSMaxY(page))),
            NSMakeRect(NSMinX(r), MAX(NSMinY(r), NSMinY(page)), MAX(0, NSMinX(page) - NSMinX(r)), MIN(NSMaxY(r), NSMaxY(page)) - MAX(NSMinY(r), NSMinY(page))),
            NSMakeRect(NSMaxX(page), MAX(NSMinY(r), NSMinY(page)), MAX(0, NSMaxX(r) - NSMaxX(page)), MIN(NSMaxY(r), NSMaxY(page)) - MAX(NSMinY(r), NSMinY(page))),
        };
        for (int k = 0; k < 4; k++) if (!NSIsEmptyRect(parts[k])) [self addCursorRect:parts[k] cursor:glove];
    }
}
- (BOOL)hasButtonAtPoint:(NSPoint)p { return [self buttonAtPoint:p] >= 0; }
- (int)messageAtPoint:(NSPoint)p { NSInteger i = [self buttonAtPoint:p]; return i >= 0 ? _buttons[i].message : -1; }

- (NSUInteger)showTrayTable:(int)mbtn backdrop:(int)script
{
    // drop the old tray
    NSUInteger keep = 0;
    for (NSUInteger i = 0; i < _count; i++) {
        if (_buttons[i].tray) FreeButton(&_buttons[i]);
        else _buttons[keep++] = _buttons[i];
    }
    _count = keep;
    CGImageRelease(_trayBackdrop);
    _trayBackdrop = NULL;
    _trayTable = 0;
    _trayGroup = 0;
    [_labels removeAllObjects];
    [self setOptions:nil firstSlot:0 chosen:-1];
    _down = -1;
    _hover = -1;
    if (!mbtn) { [self setNeedsDisplay:YES]; [self.window invalidateCursorRectsForView:self]; return 0; }
    return [self addTrayTable:mbtn backdrop:script];
}

- (NSUInteger)showTrayTables:(NSArray *)tables backdrop:(int)script
{
    NSUInteger made = [self showTrayTable:0 backdrop:0];
    BOOL first = YES;
    for (NSNumber *t in tables) { made += [self addTrayTable:[t intValue] backdrop:first ? script : 0]; first = NO; }
    return made;
}

// Adds one table's buttons to the tray (the left panel's and the right panel's tables are separate in Tp.MHK). The first table added names the tray.
- (NSUInteger)addTrayTable:(int)mbtn backdrop:(int)script
{
    if (!_tp) _tp = MHKArchiveOpen([KPResourcePath(_resources, @"en.lproj/Data/Tools/Tp.MHK") fileSystemRepresentation]);
    if (!_tp) return 0;
    size_t len = 0;
    const uint8_t *table = MHKArchiveResourceData(_tp, MHK_TYPE('M', 'B', 'T', 'N'), (uint16_t)mbtn, &len);
    if (!table) return 0;
    if (script) _trayBackdrop = FrameImage(_tp, (uint16_t)script, &_trayBackdropRect, NULL);
    _buttons = realloc(_buttons, (_count + len / 32 + 1) * sizeof(EaselButton));
    NSUInteger made = 0;
    for (size_t r = 0; r + 32 <= len; r += 32) {
        uint16_t s[16];
        for (int k = 0; k < 16; k++) s[k] = (uint16_t)((table[r + 2 * k] << 8) | table[r + 2 * k + 1]);
        if (!s[0]) continue;
        EaselButton b = {0};
        int arg1 = -1, arg0 = -1;
        b.message = s[6];
        b.toggle = s[4] == 2;
        b.tray = YES;
        b.table = mbtn;
        b.position = (int)made;
        b.row = (int)(r / 32);
        b.helpTable = mbtn;
        b.chooses = s[3] != 0;
        if (mbtn == 678) { b.group = s[14]; if (!_trayGroup) _trayGroup = 1; }
        // each brush's script pairs its picture with a cyan mask of the part that takes the colour: the Draw brushes' pictures are red there, the
        // Paint tray's brush and microphone and the Fill tray's bucket are not, so their mask is tinted over them (the spray can is a plain picture)
        BOOL masked = (mbtn == 18000 && made < 2) || (mbtn == 18300 && made == 0);
        BOOL brush = (mbtn == 18400 && made < 4) || masked;
        MakeButtonArt(_tp, s, &b, &arg0, &arg1, brush ? 2 : 1);
        if (!b.normal) continue;
        // the pressed script's sound plays on the press, the hover script's when the pointer comes over it
        if (arg1 >= 0 && MHKArchiveResourceData(_tp, MHK_TYPE('t', 'W', 'A', 'V'), (uint16_t)arg1, NULL)) b.pressSound = arg1;
        LoadHover(_tp, s, &b, brush ? 2 : 1, masked);
        if (getenv("KP3D_TRAYDEBUG")) NSLog(@"tray %d button %d message %d script %d rect %@", mbtn, b.position, b.message, s[0], NSStringFromRect(b.rect));
        if (brush) {
            b.base = b.normal;
            if (masked) { MHKPlayer *mp = MHKPlayerCreate(_tp, s[0]); if (mp) { b.mask = RenderFrameLead(mp, RestFrame(MHKPlayerFrameCount(mp)), 3, b.lead); MHKPlayerFree(mp); } }
            b.normal = BrushImage(b.base, b.mask, _tint ?: [NSColor redColor]);
            CGImageRelease(b.pressed);      // its pressed art is in the raw red: held down, the brush would leave the current colour
            b.pressed = NULL;
            if (b.idleFrames || b.pressFrames) { FreeFrames(b.idleFrames, b.idleCount); FreeFrames(b.pressFrames, b.pressCount); b.idleFrames = b.pressFrames = NULL; b.idleCount = b.pressCount = 0; b.pressPlays = NO; }
            LoadFramesLead(_tp, s[0], 2, b.lead, &b.spinFrames, &b.spinCount);      // the tool turns over and lands upright (its last frame is the rest picture)
            if (masked && b.spinCount) { uint32_t n = 0; LoadFramesLead(_tp, s[0], 3, b.lead, &b.spinMasks, &n); if (n != b.spinCount) { FreeFrames(b.spinMasks, n); b.spinMasks = NULL; } }
            if (b.spinCount < 4 || (masked && !b.spinMasks)) { FreeFrames(b.spinFrames, b.spinCount); FreeFrames(b.spinMasks, b.spinCount); b.spinFrames = b.spinMasks = NULL; b.spinCount = 0; }
            b.spinIdx = 0;      // it turns as the tray comes up, with its rest script's sound
            if (b.spinCount) { b.turnSound = CueSound(_tp, s[0], &b.turnCue); b.turnSounds = YES; [self startAnimTimer]; }
        } else if (b.idleFrames && b.idleCount >= 4 && mbtn != 678) {
            // the other tools of a tray (the spray can, the fill buckets, the erasers, the mixers): their rest script is the tool turning into
            // place too, with its own sound (the Mega Mixer's 18090 and its 18031), so as the tray comes up they turn over and sound as the
            // brushes do; drawn as they are, not tinted
            LoadFramesLead(_tp, s[0], 1, b.lead, &b.spinFrames, &b.spinCount);
            if (b.spinCount < 4) { FreeFrames(b.spinFrames, b.spinCount); b.spinFrames = NULL; b.spinCount = 0; }
            b.spinIdx = 0;
            if (b.spinCount) { b.turnSound = CueSound(_tp, s[0], &b.turnCue); b.turnSounds = YES; [self startAnimTimer]; }
        }
        _buttons[_count++] = b;
        made++;
    }
    if (!_trayTable) _trayTable = mbtn;
    [self setNeedsDisplay:YES];
    [self.window invalidateCursorRectsForView:self];
    return made;
}

- (NSArray *)trayMessages
{
    NSMutableArray *m = [NSMutableArray array];
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].tray && ![self hidesButton:i]) [m addObject:@(_buttons[i].message)];
    return m;
}

- (void)pressTrayMessage:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].tray && _buttons[i].message == message && ![self hidesButton:i]) {
        _lastTrayIndex = _buttons[i].position;      // as a release over it sets them: several tables share messages (the sizes are all 18200)
        _lastTrayTable = _buttons[i].table;
        if (trayHandler) trayHandler(message);
        return;
    }
}
// The n-th tray button (by its position, from 0) with that message, as a release over it: for the tables whose buttons share one message.
- (void)pressTrayMessage:(int)message position:(int)n
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].tray && _buttons[i].message == message && ![self hidesButton:i] && _buttons[i].position == n) {
        _lastTrayIndex = _buttons[i].position;
        _lastTrayTable = _buttons[i].table;
        if (trayHandler) trayHandler(message);
        return;
    }
}
- (NSUInteger)buttonCount { return _count; }
- (NSString *)lastSoundName { return _lastSound; }
- (void)setSoundEnabled:(BOOL)e { _sound = e; }

- (NSArray *)buttonMessages
{
    NSMutableArray *m = [NSMutableArray array];
    for (NSUInteger i = 0; i < _count; i++) [m addObject:@(_buttons[i].message)];
    return m;
}

- (NSRect)rectForMessage:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].message == message && ![self hidesButton:i]) return _buttons[i].rect;
    return NSZeroRect;
}

- (NSArray *)imagesOfScript:(int)script rect:(NSRect *)rect
{
    MHKPlayer *p = _archive ? MHKPlayerCreate(_archive, (uint16_t)script) : NULL;
    uint32_t n = p ? MHKPlayerFrameCount(p) : 0;
    if (p) MHKPlayerFree(p);
    NSMutableArray *frames = [NSMutableArray array];
    for (uint32_t f = 0; f < n; f++) {
        NSRect r = NSZeroRect;
        CGImageRef image = FrameImageN(_archive, (uint16_t)script, &r, NULL, f, NO);
        if (!image) continue;
        if (rect && ![frames count]) *rect = r;
        [frames addObject:(id)image];
        CGImageRelease(image);
    }
    return frames;
}

- (CGImageRef)copyImageOfScript:(int)script rect:(NSRect *)rect
{
    NSRect r = NSZeroRect;
    CGImageRef image = _archive ? FrameImage(_archive, (uint16_t)script, &r, NULL) : NULL;
    if (rect) *rect = r;
    return image;
}

static void DrawImage(CGImageRef img, NSRect r)
{
    if (!img) return;
    CGContextRef c = [[NSGraphicsContext currentContext] CGContext];
    CGContextSaveGState(c);
    CGFloat iw = (CGFloat)CGImageGetWidth(img), ih = (CGFloat)CGImageGetHeight(img);      // an image is as big as its art, which can pass its script's rectangle
    CGContextTranslateCTM(c, r.origin.x, r.origin.y + ih);      // the view is flipped: draw the image right way up
    CGContextScaleCTM(c, 1, -1);
    CGContextDrawImage(c, CGRectMake(0, 0, iw, ih), img);
    CGContextRestoreGState(c);
}

- (void)drawRect:(NSRect)dirty
{
    DrawImage(_background, _dialogSize.width ? NSMakeRect(0, 0, _dialogSize.width, _dialogSize.height) : NSMakeRect(0, 0, 1024, 768));
    DrawImage(_trayBackdrop, _trayBackdropRect);
    DrawImage(_splat, KPSplatRect);
    if (_guyPlaying && _guyIndex < _guyCount) DrawImage(_guyFrames[_guyIndex], _guyRect);
    else DrawImage(_guyIdle, _guyRect);
    for (int k = 0; k < 3; k++) if (_kidCount[k] && _kidIndex[k] < _kidCount[k]) DrawImage(_kidFrames[k][_kidIndex[k]], _kidRect[k]);
    for (NSUInteger i = 0; i < _count; i++) {
        if ([self hidesButton:i]) continue;
        EaselButton *b = &_buttons[i];
        CGImageRef img = ((NSInteger)i == _down || (b->chosen && b->chooses)) && b->pressed ? b->pressed : b->normal;
        if (b->disabled && b->disabledArt) img = b->disabledArt;
        else if (b->pressPlays) {
            if (b->seq == 1) img = b->pressFrames[MIN(b->idx, b->pressCount - 1)];
            else if ((NSInteger)i == _down) img = b->pressFrames[b->pressCount - 1];
        }
        else if (b->idleFrames) {
            if (b->seq == 1 && b->idx < b->pressCount) img = b->pressFrames[b->idx];
            else if (b->seq == 2 && b->idx < b->idleCount) img = b->idleFrames[b->idx];
            else if ((NSInteger)i == _down) img = b->pressFrames[b->pressCount - 1];
        }
        if (b->spinFrames && b->spinIdx < b->spinCount) {
            if (!b->base) { DrawImage(b->spinFrames[b->spinIdx], b->rect); continue; }      // not a brush: its own colours
            CGImageRef turn = BrushImage(b->spinFrames[b->spinIdx], b->spinMasks ? b->spinMasks[b->spinIdx] : NULL, _tint ?: [NSColor redColor]);
            DrawImage(turn, b->rect);
            CGImageRelease(turn);
            continue;
        }
        if ([self showsHover:i]) {
            CGImageRef frame = b->hoverFrames[MIN(b->hoverIdx, b->hoverCount - 1)];
            if (b->base) { CGImageRef tinted = BrushImage(frame, b->hoverMasks ? b->hoverMasks[MIN(b->hoverIdx, b->hoverCount - 1)] : NULL, _tint ?: [NSColor redColor]); DrawImage(tinted, b->rect); CGImageRelease(tinted); }
            else DrawImage(frame, b->rect);
            continue;
        }
        DrawImage(img, b->rect);
    }
    [self drawOptions];
    for (NSNumber *m in _labels) {
        BOOL shown = NO;
        for (NSUInteger i = 0; i < _count && !shown; i++) shown = _buttons[i].message == [m intValue] && ![self hidesButton:i];
        if (!shown) continue;
        NSAttributedString *text = _labels[m][0];
        NSRect r = [_labels[m][1] rectValue];
        NSRect used = [text boundingRectWithSize:NSMakeSize(r.size.width - 6, r.size.height) options:NSStringDrawingUsesLineFragmentOrigin];
        NSFont *font = [text length] ? [text attribute:NSFontAttributeName atIndex:0 effectiveRange:NULL] : nil;
        CGFloat top = NSMidY(r) - ceil(used.size.height) / 2;
        if (font && used.size.height < font.ascender - font.descender + font.leading + 2) top = round(NSMidY(r) + font.capHeight / 2) - font.ascender;      // one line: its capitals centred
        [NSGraphicsContext saveGraphicsState];
        NSRectClip(r);
        [text drawWithRect:NSMakeRect(r.origin.x + 3, top, r.size.width - 6, ceil(used.size.height)) options:NSStringDrawingUsesLineFragmentOrigin | NSStringDrawingTruncatesLastVisibleLine];
        [NSGraphicsContext restoreGraphicsState];
    }
    if (_flipbookCounter) [self drawFlipbookCounter];
    // Kid Pix 3D writes the page name on a plate that is part of its console picture; 3X's console has no plate and shows no name

    if (!_stripView) [self drawTextureStrip];
}

static const NSRect KPWheelRect = {{36, 640}, {114, 122}};      // the colour wheel at the bottom left

- (void)setPageName:(NSString *)name
{
    if (name == _pageName || [name isEqualToString:_pageName]) return;
    [_pageName release];
    _pageName = [name copy];
}

- (void)setFlipbookCounter:(NSString *)text
{
    if (text == _flipbookCounter || [text isEqualToString:_flipbookCounter]) return;
    [_flipbookCounter release];
    _flipbookCounter = [text copy];
    [self setNeedsDisplayInRect:[self rectForMessage:301]];
}

// The band under the can's glass is at (30...62, 68...98) of its art; the original writes small dark blue-grey words across it ("0 of 0") in Lucida Grande Bold.
- (void)drawFlipbookCounter
{
    NSRect can = [self rectForMessage:301];
    if (NSIsEmptyRect(can)) return;
    NSRect band = NSMakeRect(can.origin.x + 28, can.origin.y + 70, 38, 26);
    NSMutableParagraphStyle *centred = [[[NSMutableParagraphStyle alloc] init] autorelease];
    centred.alignment = NSTextAlignmentCenter;
    CGFloat size = [_flipbookCounter length] > 8 ? 9 : 11;
    NSFont *font = [NSFont fontWithName:@"LucidaGrande-Bold" size:size] ?: [NSFont boldSystemFontOfSize:size];      // the bold system font of 10.6, as the recording shows it
    NSDictionary *attrs = @{NSFontAttributeName: font, NSForegroundColorAttributeName: [NSColor colorWithDeviceRed:0.07 green:0.19 blue:0.27 alpha:1], NSParagraphStyleAttributeName: centred};
    CGFloat baseline = round(NSMidY(band) + font.capHeight / 2);
    [_flipbookCounter drawWithRect:NSMakeRect(band.origin.x - 6, baseline - font.ascender, band.size.width + 12, font.ascender - font.descender) options:NSStringDrawingUsesLineFragmentOrigin attributes:attrs];
}

- (void)chooseMessage:(int)message among:(NSArray *)messages
{
    for (NSUInteger i = 0; i < _count; i++) {
        if (_buttons[i].tray || ![messages containsObject:@(_buttons[i].message)]) continue;
        BOOL now = _buttons[i].message == message;
        if (now != _buttons[i].chosen) { _buttons[i].chosen = now; [self setNeedsDisplayInRect:_buttons[i].rect]; }
    }
}

- (BOOL)isMessageChosen:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (!_buttons[i].tray && _buttons[i].message == message && _buttons[i].chosen) return YES;
    return NO;
}

- (void)chooseTrayButton:(int)position ofTable:(int)table
{
    for (NSUInteger i = 0; i < _count; i++) {
        if (!_buttons[i].tray || _buttons[i].table != table) continue;
        BOOL now = _buttons[i].position == position;
        if (now != _buttons[i].chosen) { _buttons[i].chosen = now; [self setNeedsDisplayInRect:_buttons[i].rect]; }
    }
}

static const NSRect KPOptionPanel = {{430, 625}, {495, 145}};      // the cells, the arrows, the row number and the name field, for redrawing
enum { KPOptionRows = 0, KPOptionRed = 4, KPOptionUp = 11, KPOptionUpHeld, KPOptionDown, KPOptionDownHeld, KPOptionUpDim, KPOptionDownDim, KPOptionBox, KPOptionName };

// Cell slot of the option row: where that slot's red frame (Tp.MHK tSCR 18008 + slot) sits, 56 points square. The edition's art says where:
// Kid Pix 3D's row is at y 660 and Deluxe 3X's at 668, so a fixed rectangle put 3X's pictures 8 points above their frames.
- (NSRect)optionCell:(int)slot
{
    int k = KPOptionRed + MAX(0, MIN(slot, 6));
    if (_optionArt[k]) return NSMakeRect(_optionArtRect[k].origin.x, _optionArtRect[k].origin.y, 56, 56);
    return NSMakeRect(434 + 63 * slot, 660, 56, 56);
}

- (NSUInteger)optionCount { return [_options count]; }
- (NSInteger)optionChosen { return _optionChosen; }
- (NSInteger)optionRow { return _optionRow; }
- (NSInteger)optionsPerRow { return 7 - _optionSlot; }
- (NSInteger)optionRowCount { return ((NSInteger)[_options count] + [self optionsPerRow] - 1) / [self optionsPerRow]; }

- (void)setOptionRow:(NSInteger)row
{
    _optionRow = MAX(0, MIN(row, [self optionRowCount] - 1));
    [self setNeedsDisplayInRect:KPOptionPanel];
}

- (void)setOptions:(NSArray *)images firstSlot:(int)slot chosen:(NSInteger)chosen
{
    _optionActsOnRelease = NO;      // the caller turns it on again for the rows it wants (the library trays')
    if (!_options && ![images count]) return;
    if (images && _tp && !_optionArt[KPOptionName]) {
        static const uint16_t scripts[20] = {18015, 18020, 18019, 18023, 18008, 18009, 18010, 18011, 18012, 18013, 18014, 18028, 18030, 18031, 18033, 18275, 18276, 18277, 18037};
        for (int k = 0; k <= KPOptionName; k++) _optionArt[k] = FrameImage(_tp, scripts[k], &_optionArtRect[k], NULL);
    }
    [_options release];
    _options = [images count] ? [images copy] : nil;
    _optionSlot = MAX(0, MIN(slot, 3));
    _optionChosen = chosen >= 0 && chosen < (NSInteger)[_options count] ? chosen : -1;
    _optionRow = _optionChosen >= 0 ? _optionChosen / [self optionsPerRow] : 0;
    _optionArrow = 0;
    [_optionNames release];
    _optionNames = nil;
    [self setNeedsDisplayInRect:KPOptionPanel];
}

- (NSArray *)optionNames { return _optionNames; }
- (void)setOptionNames:(NSArray *)names
{
    [_optionNames release];
    _optionNames = [names copy];
    [self setNeedsDisplayInRect:KPOptionPanel];
}
- (NSString *)optionName { return _optionNames && _optionChosen >= 0 && _optionChosen < (NSInteger)[_optionNames count] ? _optionNames[(NSUInteger)_optionChosen] : nil; }

// A picture scaled into a cell, its proportions kept.
static void DrawImageIn(CGImageRef img, NSRect r)
{
    if (!img || (id)img == [NSNull null]) return;      // an item with no picture (a movie tool): its cell stays empty
    CGFloat iw = (CGFloat)CGImageGetWidth(img), ih = (CGFloat)CGImageGetHeight(img), k = MIN(r.size.width / iw, r.size.height / ih);
    NSRect f = NSMakeRect(NSMidX(r) - iw * k / 2, NSMidY(r) - ih * k / 2, iw * k, ih * k);
    CGContextRef c = [[NSGraphicsContext currentContext] CGContext];
    CGContextSaveGState(c);
    CGContextSetInterpolationQuality(c, kCGInterpolationHigh);
    CGContextTranslateCTM(c, f.origin.x, NSMaxY(f));
    CGContextScaleCTM(c, 1, -1);
    CGContextDrawImage(c, CGRectMake(0, 0, f.size.width, f.size.height), img);
    CGContextRestoreGState(c);
}

// The dark inside of a field's art (the name field under the option row), where it is drawn: the run of dark pixels along the art's middle row
// and, at the middle of that run, its middle column.
static NSRect DarkInside(CGImageRef art, NSRect at)
{
    if (!art) return NSZeroRect;
    size_t w = CGImageGetWidth(art), h = CGImageGetHeight(art);
    uint8_t *px = calloc(w * h, 4);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(px, w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedLast);
    CGContextDrawImage(c, CGRectMake(0, 0, w, h), art);      // rows top to bottom in the buffer
    #define DARK(x, y) (px[((y) * w + (x)) * 4 + 3] > 200 && px[((y) * w + (x)) * 4] + px[((y) * w + (x)) * 4 + 1] + px[((y) * w + (x)) * 4 + 2] < 150)
    size_t y = h / 2, x0 = 0, x1 = 0, best = 0;
    for (size_t x = 0; x < w;) {      // the longest dark run on the middle row
        if (!DARK(x, y)) { x++; continue; }
        size_t e = x;
        while (e + 1 < w && DARK(e + 1, y)) e++;
        if (e - x + 1 > best) { best = e - x + 1; x0 = x; x1 = e; }
        x = e + 1;
    }
    NSRect r = NSZeroRect;
    if (best) {
        size_t cx = (x0 + x1) / 2, y0 = y, y1 = y;
        while (y0 > 0 && DARK(cx, y0 - 1)) y0--;
        while (y1 + 1 < h && DARK(cx, y1 + 1)) y1++;
        r = NSMakeRect(at.origin.x + x0, at.origin.y + y0, x1 - x0 + 1, y1 - y0 + 1);
    }
    #undef DARK
    CGContextRelease(c); CGColorSpaceRelease(cs); free(px);
    return r;
}

- (void)loadLCDDigits
{
    if (_lcdDigits[0] || !_resources) return;
    MHKArchive *a = MHKArchiveOpen([KPResourcePath(_resources, @"en.lproj/Data/Easel.MHK") fileSystemRepresentation]);
    size_t n = 0;
    const uint8_t *d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'H'), 1000, &n) : NULL;
    if (d && n > 2) {
        size_t count = ((size_t)d[0] << 8) | d[1];
        CGImageRef *cels = calloc(count + 1, sizeof(CGImageRef));
        MHKImageCreateCels(d, n, NULL, cels, count);
        for (size_t k = 0; k < count; k++) {
            if (k >= 74 && k <= 83) _lcdDigits[k - 74] = cels[k];
            else if (cels[k]) CGImageRelease(cels[k]);
        }
        free(cels);
    }
    if (a) MHKArchiveClose(a);
}

- (void)drawOptions
{
    if (!_options) return;
    NSInteger per = [self optionsPerRow], last = [self optionRowCount] - 1;
    NSInteger shown = MIN(per, (NSInteger)[_options count] - _optionRow * per);      // past the last picture the original's row is the bare panel
    NSRect strip = _optionArtRect[KPOptionRows + _optionSlot];
    CGContextRef gc = [[NSGraphicsContext currentContext] CGContext];
    CGContextSaveGState(gc);
    if (shown < per) CGContextClipToRect(gc, NSMakeRect(NSMinX(strip), NSMinY(strip) - 8, MAX(0, NSMinX([self optionCell:_optionSlot + (int)shown]) - 3 - NSMinX(strip)), strip.size.height + 16));
    DrawImage(_optionArt[KPOptionRows + _optionSlot], strip);
    CGContextRestoreGState(gc);
    for (NSInteger k = 0; k < per; k++) {
        NSInteger i = _optionRow * per + k;
        if (i >= (NSInteger)[_options count]) break;
        NSRect cell = [self optionCell:_optionSlot + (int)k];
        DrawImageIn((CGImageRef)_options[(NSUInteger)i], NSInsetRect(cell, 4, 4));
        if (i == _optionChosen) DrawImage(_optionArt[KPOptionRed + _optionSlot + k], _optionArtRect[KPOptionRed + _optionSlot + k]);
    }
    int up = _optionRow <= 0 ? KPOptionUpDim : _optionArrow == 1 ? KPOptionUpHeld : KPOptionUp;
    int down = _optionRow >= last ? KPOptionDownDim : _optionArrow == 2 ? KPOptionDownHeld : KPOptionDown;
    DrawImage(_optionArt[up], _optionArtRect[up]);
    DrawImage(_optionArt[down], _optionArtRect[down]);
    DrawImage(_optionArt[KPOptionBox], _optionArtRect[KPOptionBox]);
    NSRect box = NSMakeRect(_optionArtRect[KPOptionBox].origin.x + 2, _optionArtRect[KPOptionBox].origin.y + 15, 44, 28);      // the box's art inside its script's rectangle
    NSString *number = [NSString stringWithFormat:@"%02ld", (long)(_optionRow + 1)];
    [self loadLCDDigits];
    if (_lcdDigits[0]) {      // the original's LCD digits, side by side in the middle of the box
        NSUInteger n = [number length];
        CGFloat w = CGImageGetWidth(_lcdDigits[0]), h = CGImageGetHeight(_lcdDigits[0]);
        CGFloat x = round(NSMidX(box) - w * n / 2), y = round(NSMidY(box) - h / 2);
        for (NSUInteger k = 0; k < n; k++) {
            unichar d = [number characterAtIndex:k];
            if (d >= '0' && d <= '9' && _lcdDigits[d - '0']) DrawImage(_lcdDigits[d - '0'], NSMakeRect(x + w * k, y, 0, 0));
        }
    } else {
        NSDictionary *attrs = @{NSFontAttributeName: [NSFont monospacedDigitSystemFontOfSize:18 weight:NSFontWeightBold], NSForegroundColorAttributeName: [NSColor colorWithDeviceRed:0.25 green:0.7 blue:1 alpha:1]};
        NSSize size = [number sizeWithAttributes:attrs];
        [number drawAtPoint:NSMakePoint(NSMidX(box) - size.width / 2, NSMidY(box) - size.height / 2) withAttributes:attrs];
    }
    NSString *name = _optionNames ? [self optionName] : nil;
    if (![name length]) return;      // the name field comes up with the first pick
    DrawImage(_optionArt[KPOptionName], _optionArtRect[KPOptionName]);      // the name field under the row (the user guide's Object Name) with the chosen one's name
    if (NSIsEmptyRect(_nameField)) _nameField = DarkInside(_optionArt[KPOptionName], _optionArtRect[KPOptionName]);
    NSRect field = NSInsetRect(_nameField, 8, 0);
    NSMutableParagraphStyle *centred = [[[NSMutableParagraphStyle alloc] init] autorelease];
    centred.alignment = NSTextAlignmentCenter;
    centred.lineBreakMode = NSLineBreakByTruncatingTail;
    NSFont *font = [NSFont fontWithName:@"LucidaGrande" size:12] ?: [NSFont systemFontOfSize:12];      // plain, as the recording's "Birthday", "Golden Retriever"
    NSDictionary *plain = @{NSFontAttributeName: font, NSForegroundColorAttributeName: [NSColor colorWithDeviceRed:0.6 green:0.8 blue:1 alpha:1], NSParagraphStyleAttributeName: centred};
    // the capitals' height centred in the field: the line's top is the baseline less the ascender (the view is flipped)
    CGFloat baseline = round(NSMidY(field) + font.capHeight / 2);
    [name drawInRect:NSMakeRect(field.origin.x, baseline - font.ascender, field.size.width, ceil(font.ascender - font.descender)) withAttributes:plain];
}

- (NSRect)rectForOption:(NSInteger)index
{
    NSInteger per = [self optionsPerRow];
    if (!_options || index < 0 || index >= (NSInteger)[_options count] || index / per != _optionRow) return NSZeroRect;
    return [self optionCell:_optionSlot + (int)(index % per)];
}

- (void)pressOption:(NSInteger)index
{
    if (index < 0 || index >= (NSInteger)[_options count]) return;
    _optionChosen = index;
    _optionRow = index / [self optionsPerRow];
    [self setNeedsDisplayInRect:KPOptionPanel];
    if (_optionHandler && !_optionActsOnRelease) _optionHandler(index);
}

// YES when the press was the option row's: a picture, or a row arrow (held until the release).
- (BOOL)pressOptionsAt:(NSPoint)p
{
    if (!_options) return NO;
    for (int a = 1; a <= 2; a++) {
        NSRect r = _optionArtRect[a == 1 ? KPOptionUp : KPOptionDown];
        if (!NSPointInRect(p, r)) continue;
        _optionArrow = a;
        NSInteger row = _optionRow + (a == 1 ? -1 : 1);
        if (row >= 0 && row < [self optionRowCount]) {      // the page turning: the sound the held arrow's own script cues
            _optionRow = row;
            [self playVoice:CueSound(_tp, a == 1 ? 18029 : 18032, NULL) tray:YES];
        }
        [self setNeedsDisplayInRect:KPOptionPanel];
        return YES;
    }
    for (NSInteger i = _optionRow * [self optionsPerRow]; i < (NSInteger)[_options count]; i++) {
        NSRect cell = [self rectForOption:i];
        if (NSIsEmptyRect(cell)) break;
        if (NSPointInRect(p, cell)) { [self pressOption:i]; _optionDrag = i; _optionDragFrom = p; _optionDragging = NO; return YES; }
    }
    return NO;
}

- (void)setLabel:(NSAttributedString *)text inRect:(NSRect)rect forMessage:(int)message
{
    if (!_labels) _labels = [[NSMutableDictionary alloc] init];
    NSArray *old = _labels[@(message)];
    if (old) [self setNeedsDisplayInRect:[old[1] rectValue]];
    if (text) _labels[@(message)] = @[[[text copy] autorelease], [NSValue valueWithRect:rect]]; else [_labels removeObjectForKey:@(message)];
    [self setNeedsDisplayInRect:rect];
}

static NSRect HoverRect(const EaselButton *b)
{
    return NSUnionRect(b->rect, NSMakeRect(b->rect.origin.x, b->rect.origin.y, b->hoverSize.width, b->hoverSize.height));
}

// The hover art shows on the button under the pointer while it is neither held, turning, playing its press nor showing its chosen art.
- (BOOL)showsHover:(NSUInteger)i
{
    const EaselButton *b = &_buttons[i];
    return (NSInteger)i == _hover && b->hoverCount && (NSInteger)i != _down && !(b->spinFrames && b->spinIdx < b->spinCount) && !b->seq && !(b->chosen && b->chooses && b->pressed);
}

// A sound over the others (a hover or a tool turning over): each gets a player of its own, kept until it ends.
- (void)playVoice:(int)sound tray:(BOOL)tray
{
    [self playVoice:sound archive:tray ? _tp : _archive];
}

// Every console sound takes a player of its own, as the engine's sounds each take one of its 16 slots (FUN_00159c76) and only the same
// sound again stops the one playing (FUN_00159059). Press sounds, the undo guy's and the firehose's had shared one player, so each
// cut off the last: a press's sound stopped by the guy's line it set off, or by the next quick press.
- (void)playVoice:(int)sound archive:(MHKArchive *)a
{
    if (!_sound || !a || !sound || getenv("KP3D_NOSOUND")) return;
    if (!_voices) _voices = [[NSMutableArray alloc] init];
    if (!_voiceFor) _voiceFor = [[NSMutableDictionary alloc] init];
    KPSoundPlayer *playing = _voiceFor[@(sound)];      // the same sound again starts over (a looping hover's sound longer than its loop)
    if (playing) { [playing stop]; [_voices removeObjectIdenticalTo:playing]; [_voiceFor removeObjectForKey:@(sound)]; }
    KPSoundPlayer *voice = [[[KPSoundPlayer alloc] init] autorelease];
    NSTimeInterval length = [voice playSound:(uint16_t)sound fromArchive:a];
    if (length <= 0) return;
    [_voices addObject:voice];
    _voiceFor[@(sound)] = voice;
    [_lastVoice release];
    _lastVoice = [[NSString stringWithFormat:@"%d", sound] retain];
    NSMutableArray *voices = _voices;
    NSMutableDictionary *byId = _voiceFor;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)((length + 0.1) * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
        [voices removeObjectIdenticalTo:voice];
        if (byId[@(sound)] == voice) [byId removeObjectForKey:@(sound)];
    });
}

// The pointer comes over button i (-1 none): the one it left goes back to rest, the new one starts its hover script from the first frame.
- (void)hoverButton:(NSInteger)i
{
    if (i == _hover) return;
    if (_hover >= 0 && _hover < (NSInteger)_count) { _buttons[_hover].hoverIdx = 0; [self setNeedsDisplayInRect:HoverRect(&_buttons[_hover])]; }
    _hover = i;
    if (i < 0 || !_buttons[i].hoverCount) return;
    _buttons[i].hoverIdx = 0;
    if (_buttons[i].hoverSound && !_buttons[i].hoverCue) [self playVoice:_buttons[i].hoverSound tray:_buttons[i].tray];
    [self setNeedsDisplayInRect:HoverRect(&_buttons[i])];
    [self startAnimTimer];
}

- (void)replayTrayTurn
{
    _turnsHeard = YES;
    BOOL any = NO;
    for (NSUInteger i = 0; i < _count; i++) {
        EaselButton *b = &_buttons[i];
        if (!b->tray || !b->spinCount) continue;
        b->spinIdx = 0;
        b->turnSounds = YES;
        any = YES;
        [self setNeedsDisplayInRect:b->rect];
    }
    if (any) [self startAnimTimer];
}

- (void)hoverMessage:(int)message
{
    NSInteger found = -1;
    for (NSUInteger i = 0; i < _count && found < 0; i++) if (_buttons[i].message == message && ![self hidesButton:i]) found = (NSInteger)i;
    [self hoverButton:found];
}
- (int)hoverFrameCountForMessage:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].message == message && ![self hidesButton:i]) return (int)_buttons[i].hoverCount;
    return 0;
}
- (int)hoverFrameForMessage:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].message == message && ![self hidesButton:i]) return (int)_buttons[i].hoverIdx;
    return 0;
}
- (NSString *)lastVoiceName { return _lastVoice; }

- (int)pressAnimationFramesForMessage:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].message == message && !_buttons[i].tray) return _buttons[i].pressPlays ? (int)_buttons[i].pressCount : 0;
    return 0;
}

- (void)updateTrackingAreas
{
    for (NSTrackingArea *t in [[self.trackingAreas copy] autorelease]) [self removeTrackingArea:t];
    [self addTrackingArea:[[[NSTrackingArea alloc] initWithRect:NSZeroRect options:NSTrackingMouseMoved | NSTrackingMouseEnteredAndExited | NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect owner:self userInfo:nil] autorelease]];
    [super updateTrackingAreas];
}

- (void)mouseExited:(NSEvent *)e
{
    [self hoverButton:-1];
    _overWheel = NO;
    _kidOver = -1;
    if (_helpMode) { [_helpTimer invalidate]; [_helpTimer release]; _helpTimer = nil; _helpButton = -1; if (!getenv("KP3D_CONSOLESHOT")) [self hideHelpBubble]; }      // (the screenshot runs' pointer is not over the window)
}

// The milliseconds a frame of a script stays (its op 4, as the engine's sprite step reads it); every script the console animates, in
// Easel.MHK, Picker.MHK and Tp.MHK, asks for 100 but two of Tp.MHK's the console does not play.
static NSTimeInterval FrameSeconds(MHKArchive *a, uint16_t script)
{
    MHKPlayer *p = a ? MHKPlayerCreate(a, script) : NULL;
    NSTimeInterval t = (p ? MHKPlayerFrameDelay(p, 0) : 100) / 1000.0;
    if (p) MHKPlayerFree(p);
    return t;
}

// The firehose: pressing plays its extend script, releasing plays the retract script back to rest (the scripts' 100 ms a frame).
- (void)startAnimTimer
{
    if (!_animTimer) _animTimer = [[NSTimer scheduledTimerWithTimeInterval:0.1 target:self selector:@selector(animTick) userInfo:nil repeats:YES] retain];
}

- (void)animTick
{
    BOOL busy = _guyPlaying;
    if (_guyPlaying) {
        _guyIndex++;
        if (_guyIndex == _guyCue) [self playGuySound];
        if (_guyIndex >= _guyCount) _guyPlaying = NO;
        [self setNeedsDisplayInRect:_guyRect];
    }
    for (NSUInteger i = 0; i < _count; i++) {
        EaselButton *b = &_buttons[i];
        if (b->spinFrames && b->spinIdx < b->spinCount) {
            if (b->turnSounds && _turnsHeard && b->turnSound && b->spinIdx == b->turnCue) [self playVoice:b->turnSound tray:b->tray];     // the frame shown since the last tick
            b->spinIdx++;
            if (b->spinIdx >= b->spinCount) b->turnSounds = NO;
            busy = YES;
            [self setNeedsDisplayInRect:b->rect];
        }
        if ((NSInteger)i == _hover && b->hoverCount && (b->hoverIdx + 1 < b->hoverCount || b->hoverLoops)) {
            b->hoverIdx = b->hoverIdx + 1 < b->hoverCount ? b->hoverIdx + 1 : 0;     // a looping sprite goes from its last frame straight to its first
            if (b->hoverSound && b->hoverIdx == b->hoverCue) [self playVoice:b->hoverSound tray:b->tray];
            busy = YES;
            [self setNeedsDisplayInRect:HoverRect(b)];
        }
        if ((!b->idleFrames && !b->pressPlays) || !b->seq) continue;
        busy = YES;
        b->idx++;
        if (b->pressPlays) { if (b->idx >= b->pressCount) { b->seq = 0; b->idx = 0; } }
        else if (b->seq == 1 && b->idx >= b->pressCount) {
            if ((NSInteger)i == _down) b->idx = b->pressCount;       // held out until the release
            else { b->seq = 2; b->idx = 0; }
        } else if (b->seq == 2 && b->idx >= b->idleCount) { b->seq = 0; b->idx = 0; }
        [self setNeedsDisplayInRect:b->rect];
    }
    if (!busy) { [_animTimer invalidate]; [_animTimer release]; _animTimer = nil; }
}

// The firehose's canister: an image's strongly red pixels (the canister's body and its valve wheel), as a bitmap of the image's size, top row first.
static uint8_t *RedMask(CGImageRef img, size_t *w, size_t *h, CGPoint *centroid)
{
    if (!img) return NULL;
    size_t W = CGImageGetWidth(img), H = CGImageGetHeight(img);
    uint8_t *px = calloc(W * H, 4), *mask = calloc(W * H, 1);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(px, W, H, 8, W * 4, cs, kCGImageAlphaPremultipliedLast);
    CGContextDrawImage(c, CGRectMake(0, 0, W, H), img);
    double sx = 0, sy = 0, n = 0;
    for (size_t y = 0; y < H; y++) for (size_t x = 0; x < W; x++) {
        const uint8_t *q = px + (y * W + x) * 4;
        if (q[3] > 200 && q[0] > 170 && q[1] < 70 && q[2] < 70) { mask[y * W + x] = 1; sx += x; sy += y; n++; }
    }
    CGContextRelease(c); CGColorSpaceRelease(cs); free(px);
    if (!n) { free(mask); return NULL; }
    *w = W; *h = H; *centroid = CGPointMake(sx / n, sy / n);
    return mask;
}

// Where an image goes (its top left, in the console's coordinates) for its canister to lie on the console's canister (`base`, drawn at `baseAt`):
// the offset, near the one the red centroids give, at which the most red pixels of the two coincide. The hose crosses the canister differently in
// each frame, which pulls a centroid a few points off; the overlap is not. NO if either has no red.
static BOOL CanisterPlace(CGImageRef base, NSPoint baseAt, CGImageRef img, NSPoint *out)
{
    size_t bw = 0, bh = 0, fw = 0, fh = 0;
    CGPoint bc, fc;
    uint8_t *bm = RedMask(base, &bw, &bh, &bc);
    uint8_t *fm = bm ? RedMask(img, &fw, &fh, &fc) : NULL;
    if (!bm || !fm) { free(bm); return NO; }
    // the base's red pixels as a list: the overlap at an offset counts only those (comparing every pixel of the base took a second a jet)
    size_t n = 0;
    for (size_t k = 0; k < bw * bh; k++) n += bm[k];
    int32_t *pts = malloc(2 * n * sizeof(int32_t));
    for (size_t y = 0, j = 0; y < bh; y++) for (size_t x = 0; x < bw; x++) if (bm[y * bw + x]) { pts[j++] = (int32_t)x; pts[j++] = (int32_t)y; }
    long gx = lround(baseAt.x + bc.x - fc.x), gy = lround(baseAt.y + bc.y - fc.y);      // the centroids' guess: the image's top left
    long bestX = gx, bestY = gy, best = -1;
    for (long dy = -24; dy <= 24; dy++) for (long dx = -24; dx <= 24; dx++) {
        long ox = gx + dx - (long)baseAt.x, oy = gy + dy - (long)baseAt.y;      // the image's top left in the base's pixels
        long hits = 0;
        for (size_t k = 0; k < n; k++) {
            long fx = pts[2 * k] - ox, fy = pts[2 * k + 1] - oy;
            if (fx >= 0 && fx < (long)fw && fy >= 0 && fy < (long)fh && fm[(size_t)fy * fw + (size_t)fx]) hits++;
        }
        if (hits > best || (hits == best && labs(dx) + labs(dy) < labs(bestX - gx) + labs(bestY - gy))) { best = hits; bestX = gx + dx; bestY = gy + dy; }
    }
    free(pts); free(bm); free(fm);
    *out = NSMakePoint(bestX, bestY);
    return YES;
}

// The jet's frames are each a different size (the first is only the hose, the rest the whole sweep): drawn where the script puts them on the console
// (its rectangle's origin plus each cel's offset), all into one stage-sized box, they line up with the console's canister and fly across the page.
// The jet's frames hold the whole extinguisher, the hose lifted and sweeping, but not where the console's stands: the script's own coordinates
// put it up and left of it, and in 3X its first frame (the hose at rest, cel 1) lies the set's hot spot (296, -326) away from the others. So
// each frame is laid where its canister covers the console's (worked out once, and kept with the frames).
- (BOOL)loadJet
{
    if (_jetFrames) return YES;
    CFAbsoluteTime t0 = CFAbsoluteTimeGetCurrent();
    MHKArchive *a = _resources ? MHKArchiveOpen([KPResourcePath(_resources, @"Data/Eraser.MHK") fileSystemRepresentation]) : NULL;
    MHKPlayer *p = a ? MHKPlayerCreate(a, 3900) : NULL;
    if (!p) { if (a) MHKArchiveClose(a); return NO; }
    _jetDelay = MHKPlayerFrameDelay(p, 0) / 1000.0;
    MHKPlayerFree(p);
    _jetStage = StageBounds(a, 3900);
    CGImageRef *frames = NULL;
    uint32_t count = 0;
    LoadFramesInStage(a, 3900, _jetStage, &frames, &count);
    MHKArchiveClose(a);
    if (!count) { FreeFrames(frames, count); return NO; }
    EaselButton *hb = NULL;
    for (NSUInteger k = 0; k < _count; k++) if (_buttons[k].message == 266) hb = &_buttons[k];
    _jetPlaces = calloc(count, sizeof(NSPoint));
    for (uint32_t k = 0; k < count; k++) {
        _jetPlaces[k] = _jetStage.origin;
        if (hb && !CanisterPlace(hb->normal, hb->rect.origin, frames[k], &_jetPlaces[k])) _jetPlaces[k] = k ? _jetPlaces[k - 1] : _jetStage.origin;
    }
    _jetFrames = frames;
    _jetCount = count;
    if (getenv("KP3D_VERBOSE")) fprintf(stderr, "firehose: %u jet frames placed in %.3f s\n", count, CFAbsoluteTimeGetCurrent() - t0);
    return YES;
}

- (void)playFirehoseOver:(NSView *)page wash:(void (^)(void))wash
{
    void (^done)(void) = [[wash copy] autorelease];
    if (!page.superview || ![self loadJet]) { if (done) done(); return; }
    CGImageRef *frames = _jetFrames;
    NSPoint *places = _jetPlaces;
    uint32_t count = _jetCount;
    NSTimeInterval delay = _jetDelay;
    if (_sound && !getenv("KP3D_NOSOUND")) {      // the bubbling
        static MHKArchive *sounds;
        if (!sounds) sounds = MHKArchiveOpen([KPResourcePath(_resources, @"en.lproj/Data/Tools/WackyBrushSounds.MHK") fileSystemRepresentation]);
        static int bubbling;      // the cfg's [WaterCleanerSnd] startSoundID: 7433 in 2.2.4; 2.2.2 numbers it 7434 (its 7433 is the rainbow's loop)
        if (!bubbling) {
            KPConfig *config = KPConfigCreateWithFile([KPResourcePath(_resources, @"en.lproj/KPD3.cfg") fileSystemRepresentation]);
            bubbling = config ? KPConfigGetInt(config, "WaterCleanerSnd", "startSoundID", 7433) : 7433;
            if (config) KPConfigFree(config);
        }
        if (sounds) [self playVoice:bubbling archive:sounds];
    }
    KPSprayView *spray = [[[KPSprayView alloc] initWithFrame:self.frame] autorelease];
    // the console's own extinguisher is taken away while the jet plays: drawn under it, it showed a second hose
    [self setMessage:266 hidden:YES];
    // the first frame is up with the press (it had waited a frame's time, the console's extinguisher already gone)
    spray.at = places[0];
    spray.image = frames[0];
    [page.superview addSubview:spray positioned:NSWindowAbove relativeTo:page];
    __block uint32_t i = 1;
    __block BOOL washed = NO;
    if (count == 1 && done) { washed = YES; done(); }
    [NSTimer scheduledTimerWithTimeInterval:delay repeats:YES block:^(NSTimer *t) {
        if (i >= count) {
            [t invalidate];
            [spray removeFromSuperview];
            [self setMessage:266 hidden:NO];      // the console's extinguisher back where the jet's ended
            if (!washed && done) done();
            return;
        }
        spray.at = places[i];
        spray.image = frames[i];
        [spray setNeedsDisplay:YES];
        if (i == count / 2 && done) { washed = YES; done(); }      // the jet is over the middle of the page
        i++;
    }];
}

// Help (the "?" button): the clip a button's help id names. ExtendedHelp.plist gives each row of each MBTN table a help id, HelpSounds.strings each
// help id a sound, and the sound is tWAV 20000 + that number of en.lproj/Data/EaselHelp.MHK.
- (int)helpIdForButton:(NSInteger)i
{
    static NSDictionary *rows;
    if (!rows && _resources) rows = [[NSDictionary dictionaryWithContentsOfFile:[_resources stringByAppendingPathComponent:@"ExtendedHelp.plist"]] retain];
    if (i < 0 || i >= (NSInteger)_count) return -1;
    NSArray *table = rows[[NSString stringWithFormat:@"%d", _buttons[i].helpTable]];
    if (![table isKindOfClass:[NSArray class]] || _buttons[i].row < 0 || _buttons[i].row >= (int)[table count]) return -1;
    return [table[(NSUInteger)_buttons[i].row] intValue];
}

- (uint16_t)helpSoundForButton:(NSInteger)i
{
    static NSDictionary *sounds;
    if (!sounds && _resources) sounds = [[[NSString stringWithContentsOfFile:KPResourcePath(_resources, @"en.lproj/HelpSounds.strings") encoding:NSUTF8StringEncoding error:NULL] propertyListFromStringsFileFormat] retain];
    int help = [self helpIdForButton:i];
    NSString *sound = help >= 0 ? sounds[[NSString stringWithFormat:@"%d", help]] : nil;
    return sound ? (uint16_t)(20000 + [sound intValue]) : 0;
}

- (BOOL)helpMode { return _helpMode; }
- (void)setHelpMode:(BOOL)on
{
    _helpMode = on;
    [_helpTimer invalidate]; [_helpTimer release]; _helpTimer = nil;
    _helpButton = -1;
    [self hideHelpBubble];
}

- (NSString *)helpTextForButton:(NSInteger)i
{
    static NSDictionary *strings;
    if (!strings && _resources) strings = [[[NSString stringWithContentsOfFile:KPResourcePath(_resources, @"en.lproj/Localizable.strings") encoding:NSUTF8StringEncoding error:NULL] propertyListFromStringsFileFormat] retain];
    int help = [self helpIdForButton:i];
    NSString *t = help >= 0 ? strings[[NSString stringWithFormat:@"HelpStrings.%d", help]] : nil;
    return [t length] ? t : nil;
}

- (NSString *)helpBubbleText { return _helpBubble && !_helpBubble.hidden ? _helpBubble.text : nil; }

- (void)hideHelpBubble
{
    if (!_helpBubble || _helpBubble.hidden) return;
    _helpBubble.hidden = YES;
}

// The splat goes to the left of a button on the right half of the console and to the right of one on the left half, its top 34 below
// the button's middle as the original's by the "?" (its drips toward the button), drawn at 0.86 of the cel's size; the smallest splat the words fit is used.
- (void)showHelpBubbleForButton:(NSInteger)i
{
    NSString *text = [self helpTextForButton:i];
    if (!text) { [self hideHelpBubble]; return; }
    if (!_helpSplats[0] && _resources) {
        MHKArchive *a = MHKArchiveOpen([KPResourcePath(_resources, @"en.lproj/Data/EaselHelp.MHK") fileSystemRepresentation]);
        size_t n = 0;
        const uint8_t *d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'H'), 20000, &n) : NULL;
        if (d && n > 2) {
            size_t count = ((size_t)d[0] << 8) | d[1];
            CGImageRef *cels = calloc(count + 1, sizeof(CGImageRef));
            MHKImageCreateCels(d, n, NULL, cels, count);
            for (size_t k = 0; k < count; k++) {
                if (k >= 13 && k <= 17) _helpSplats[k - 13] = cels[k];
                else if (cels[k]) CGImageRelease(cels[k]);
            }
            free(cels);
        }
        if (a) MHKArchiveClose(a);
    }
    // the opaque body of each splat (the cel less its drips), in the cel's pixels
    static const NSRect body[5] = {{{23, 56}, {223, 157}}, {{12, 53}, {271, 192}}, {{7, 54}, {344, 243}}, {{10, 53}, {400, 270}}, {{0, 55}, {400, 306}}};
    const CGFloat scale = 0.86;
    NSDictionary *attrs = [KPHelpBubbleView attributes];
    int pick = -1;
    NSRect inner = NSZeroRect;
    for (int k = 0; k < 5 && pick < 0; k++) {
        if (!_helpSplats[k]) continue;
        inner = NSInsetRect(body[k], NSWidth(body[k]) * 0.12, NSHeight(body[k]) * 0.2);
        NSRect need = [text boundingRectWithSize:NSMakeSize(NSWidth(inner) * scale, 1e4) options:NSStringDrawingUsesLineFragmentOrigin attributes:attrs];
        if (NSHeight(need) <= NSHeight(inner) * scale || k == 4) pick = k;
    }
    if (pick < 0) { [self hideHelpBubble]; return; }
    CGImageRef img = _helpSplats[pick];
    NSSize cel = NSMakeSize(CGImageGetWidth(img) * scale, CGImageGetHeight(img) * scale);
    NSRect b = _buttons[i].rect, view = self.bounds;
    NSRect bodyAt = NSMakeRect(0, 0, NSWidth(body[pick]) * scale, NSHeight(body[pick]) * scale);
    bodyAt.origin.x = NSMidX(b) > NSMidX(view) ? NSMidX(b) - 26 - NSWidth(bodyAt) : NSMidX(b) + 26;
    bodyAt.origin.y = NSMidY(b) + 34;
    bodyAt.origin.x = MAX(8, MIN(bodyAt.origin.x, NSMaxX(view) - 8 - NSWidth(bodyAt)));
    bodyAt.origin.y = MAX(8, MIN(bodyAt.origin.y, NSMaxY(view) - 8 - NSHeight(bodyAt)));
    NSRect splat = NSMakeRect(NSMinX(bodyAt) - NSMinX(body[pick]) * scale, NSMinY(bodyAt) - NSMinY(body[pick]) * scale, cel.width, cel.height);
    NSRect textBox = NSMakeRect(NSMinX(splat) + NSMinX(inner) * scale, NSMinY(splat) + NSMinY(inner) * scale, NSWidth(inner) * scale, NSHeight(inner) * scale);
    NSRect need = [text boundingRectWithSize:NSMakeSize(NSWidth(textBox), 1e4) options:NSStringDrawingUsesLineFragmentOrigin attributes:attrs];
    textBox.origin.y += MAX(0, (NSHeight(textBox) - NSHeight(need)) / 2 - 6);      // the words in the middle of the splat
    textBox.size.height = MAX(NSHeight(textBox), NSHeight(need));
    // over the page as well as the console: the page lies over the console in their window, so the bubble goes above both there
    NSView *host = self.superview && self.window.contentView != self ? self.superview : self;
    if (!_helpBubble) _helpBubble = [[KPHelpBubbleView alloc] initWithFrame:view];
    if (_helpBubble.superview != host || host.subviews.lastObject != _helpBubble) {
        [_helpBubble retain];
        [_helpBubble removeFromSuperview];
        [host addSubview:_helpBubble positioned:NSWindowAbove relativeTo:nil];
        [_helpBubble release];
    }
    _helpBubble.frame = host == self ? view : self.frame;
    _helpBubble.image = img;
    _helpBubble.text = text;
    _helpBubble.splatRect = splat;
    _helpBubble.textRect = textBox;
    _helpBubble.hidden = NO;
    [_helpBubble setNeedsDisplay:YES];
}

- (BOOL)speakHelpForMessage:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].message == message) {
        if (_helpMode) _helpButton = (NSInteger)i;      // the pointer on it does not give it again
        return [self speakHelpForButton:(NSInteger)i];
    }
    return NO;
}

- (BOOL)speakHelpForButton:(NSInteger)i
{
    if (_helpMode) [self showHelpBubbleForButton:i];
    uint16_t sound = i >= 0 && i < (NSInteger)_count ? [self helpSoundForButton:i] : 0;
    if (!sound || getenv("KP3D_NOSOUND")) return sound != 0;
    NSString *archive = _buttons[i].helpTable == 888 ? @"en.lproj/Data/PickerHelp.MHK" : @"en.lproj/Data/EaselHelp.MHK";     // the slide show console's help is in its own archive
    if (!_helpSounds && _resources) _helpSounds = MHKArchiveOpen([KPResourcePath(_resources, archive) fileSystemRepresentation]);
    if (!_helpSounds || !MHKArchiveResourceData(_helpSounds, MHK_TYPE('t', 'W', 'A', 'V'), sound, NULL)) return NO;
    if (!_player) _player = [[KPSoundPlayer alloc] init];
    [_player playSound:sound fromArchive:_helpSounds];
    return YES;
}

- (void)mouseMoved:(NSEvent *)e
{
    NSPoint at = [self convertPoint:e.locationInWindow fromView:nil];
    NSInteger i = [self buttonAtPoint:at];
    if (_down < 0) [self hoverButton:i];      // a held button keeps its pressed art
    if (_kidCount[0] || _kidCount[1] || _kidCount[2]) [self trackDomeAt:at];
    BOOL wheel = NSPointInRect(at, KPWheelRect) && !NSIsEmptyRect(_drawingRect);      // the Paint Zone's wheel (the slide show's console has none)
    if (wheel && !_overWheel && !_helpMode && _down < 0 && _wheelHoverHandler) _wheelHoverHandler();
    _overWheel = wheel;
    if (!_helpMode) return;
    if (i == _helpButton) return;
    _helpButton = i;
    [_helpTimer invalidate]; [_helpTimer release]; _helpTimer = nil;
    [self hideHelpBubble];
    if (i < 0) return;
    _helpTimer = [[NSTimer scheduledTimerWithTimeInterval:0.6 repeats:NO block:^(NSTimer *t) { [self speakHelpForButton:_helpButton]; }] retain];     // a moment's rest, not a pass over it
}

// The dome's girl (0), boy (1) and dog (2): each drawn in the rectangle all of its art covers, at rest on its rest script's first frame.
static const int KPDomeRest[3] = {5248, 5257, 5244};

- (void)restKid:(int)k
{
    if (NSIsEmptyRect(_kidRect[k])) {
        NSRect all = StageBounds(_archive, (uint16_t)KPDomeRest[k]);
        // its hot spot is the sprite's rectangle after its first step, its first frame's cels (FUN_00073f94 takes it when the spot has none)
        MHKPlayer *p = MHKPlayerCreate(_archive, (uint16_t)KPDomeRest[k]);
        if (p) {
            CGRect cb = MHKPlayerFrameCount(p) ? MHKPlayerContentBounds(p, 0) : CGRectNull;
            CGPoint o = MHKPlayerOrigin(p);
            if (!CGRectIsNull(cb)) _kidHot[k] = NSMakeRect(o.x + cb.origin.x, o.y + cb.origin.y, cb.size.width, cb.size.height);
            MHKPlayerFree(p);
        }
        if (k == 2) for (int s = 5245; s <= 5246; s++) { NSRect r = StageBounds(_archive, (uint16_t)s); if (!NSIsEmptyRect(r)) all = NSIsEmptyRect(all) ? r : NSUnionRect(all, r); }
        if (NSIsEmptyRect(all)) return;
        _kidRect[k] = all;
    }
    FreeFrames(_kidFrames[k], _kidCount[k]);
    LoadFramesInStage(_archive, (uint16_t)KPDomeRest[k], _kidRect[k], &_kidFrames[k], &_kidCount[k]);
    _kidIndex[k] = 0;
    _kidPlaying[k] = NO;
    [self setNeedsDisplayInRect:_kidRect[k]];
}

// One of them plays its script once (FUN_00160eae on its sprite); one already playing goes on.
- (void)playKid:(int)k
{
    if (k < 0 || k > 2 || _kidPlaying[k] || NSIsEmptyRect(_kidRect[k])) return;
    uint16_t script = (uint16_t)(k == 2 ? 5245 + (int)arc4random_uniform(2) : KPDomeRest[k]);
    FreeFrames(_kidFrames[k], _kidCount[k]);
    LoadFramesInStage(_archive, script, _kidRect[k], &_kidFrames[k], &_kidCount[k]);
    _kidIndex[k] = 0;
    _kidPlaying[k] = _kidCount[k] > 1;
    if (!_kidTimer && _kidPlaying[k]) _kidTimer = [[NSTimer scheduledTimerWithTimeInterval:FrameSeconds(_archive, script) target:self selector:@selector(kidTick) userInfo:nil repeats:YES] retain];
    [self setNeedsDisplayInRect:_kidRect[k]];
}

- (void)kidTick
{
    BOOL busy = NO;
    for (int k = 0; k < 3; k++) {
        if (!_kidPlaying[k]) continue;
        if (_kidIndex[k] + 1 < _kidCount[k]) { _kidIndex[k]++; busy = YES; }
        else _kidPlaying[k] = NO;      // the sprite stops at its end (0x800000), its last frame left up
        [self setNeedsDisplayInRect:_kidRect[k]];
    }
    if (!busy) { [_kidTimer invalidate]; [_kidTimer release]; _kidTimer = nil; }
}

// The 'TOut' timer: 3 to 7 seconds (FUN_0014ddac(.., 3000, 7000)), then one of the three at random (FUN_00018659(0, 2)).
- (void)armDomeTimer
{
    [_domeTimer invalidate]; [_domeTimer release];
    __block KPEaselView *me = self;      // not retained: dealloc stops the timer
    _domeTimer = [[NSTimer scheduledTimerWithTimeInterval:(3000 + arc4random_uniform(4001)) / 1000.0 repeats:NO block:^(NSTimer *t) { [me domeTimeout]; }] retain];
}

- (void)domeTimeout
{
    if (self.window) [self playKid:(int)arc4random_uniform(3)];
    [self armDomeTimer];
}

- (BOOL)domeFigurePlaying:(int)k { return k >= 0 && k < 3 && _kidPlaying[k]; }
- (NSRect)domeFigureRect:(int)k { return k >= 0 && k < 3 ? _kidHot[k] : NSZeroRect; }
- (void)pointDomeAt:(NSPoint)p { [self trackDomeAt:p]; }
- (BOOL)undoGuyPlaying { return _guyPlaying; }
- (NSRect)undoGuyRect { return _guyRect; }

// The pointer coming over the girl, the boy or the dog plays that one.
- (void)trackDomeAt:(NSPoint)at
{
    int over = -1;
    for (int k = 0; k < 3; k++) if (!NSIsEmptyRect(_kidHot[k]) && NSPointInRect(at, _kidHot[k])) over = k;
    if (over != _kidOver && over >= 0) [self playKid:over];
    _kidOver = over;
}

// Whether an image has no visible pixel at all.
static BOOL ImageIsBlank(CGImageRef img)
{
    if (!img) return YES;
    size_t w = CGImageGetWidth(img), h = CGImageGetHeight(img);
    if (!w || !h) return YES;
    uint8_t *px = calloc(w * h, 4);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(px, w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedLast);
    CGContextDrawImage(c, CGRectMake(0, 0, w, h), img);
    BOOL blank = YES;
    for (size_t k = 0; k < w * h && blank; k++) blank = px[k * 4 + 3] <= 16;
    CGContextRelease(c); CGColorSpaceRelease(cs); free(px);
    return blank;
}

// One of the undo guy's moves (scripts 1095 to 1115 of Easel.MHK, each with a sound op), the way the original's guy reacts to an undo or redo.
- (void)playUndoGuy
{
    if (!_guyIdle || _guyPlaying) return;
    MHKArchive *a = _guyArchive ? _guyArchive : _archive;
    uint16_t script = _guyMoves ? (uint16_t)(_guyFirst + arc4random_uniform(_guyMoves)) : (uint16_t)(1095 + arc4random_uniform(21));
    MHKPlayer *p = MHKPlayerCreate(a, script);
    if (!p) return;
    if (_guyFrames) { for (uint32_t i = 0; i < _guyCount; i++) CGImageRelease(_guyFrames[i]); free(_guyFrames); _guyFrames = NULL; }
    LoadFrames(a, script, NO, &_guyFrames, &_guyCount);
    // a frame with no cels (one that only cues a sound or waits) keeps the guy's last picture, as the engine leaves the sprite drawn: drawn
    // empty, the guy would vanish from his pod for that frame
    for (uint32_t i = 0; i < _guyCount; i++) {
        if (!CGRectIsNull(MHKPlayerContentBounds(p, i))) continue;
        CGImageRef held = i ? _guyFrames[i - 1] : _guyIdle;
        CGImageRelease(_guyFrames[i]);
        _guyFrames[i] = CGImageRetain(held);
    }
    MHKPlayerFree(p);
    // a frame with nothing in it (the moves have a few) would wipe the guy off his pod for that tick: the one before it stays
    for (uint32_t i = 0; i < _guyCount; i++) {
        if (!ImageIsBlank(_guyFrames[i])) continue;
        CGImageRef keep = i > 0 ? _guyFrames[i - 1] : _guyIdle;
        CGImageRetain(keep);
        CGImageRelease(_guyFrames[i]);
        _guyFrames[i] = keep;
    }
    uint32_t frame = 0;
    _guySound = CueSound(a, script, &frame);
    _guyCue = frame;
    _guyIndex = 0;
    _guyPlaying = _guyCount > 0;
    if (_guyPlaying && _guyCue == 0) [self playGuySound];      // a sound op before the first frame end plays with the first frame
    [self startAnimTimer];
}

- (void)playGuySound
{
    if (!_guySound || !_sound || getenv("KP3D_NOSOUND")) return;
    [self playVoice:_guySound archive:_guyArchive ? _guyArchive : _archive];
}

// The colour well's splat and the tray's brushes in the current colour.
- (void)setSplatColor:(NSColor *)color
{
    [_tint release];
    _tint = [color retain];
    if (_splatPixels) {
        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        CGContextRef c = CGBitmapContextCreate(_splatPixels, 64, 62, 8, 64 * 4, cs, kCGImageAlphaPremultipliedLast);
        CGImageRef base = CGBitmapContextCreateImage(c);
        CGContextRelease(c); CGColorSpaceRelease(cs);
        CGImageRelease(_splat);
        _splat = TintedImage(base, color);
        CGImageRelease(base);
        [self setNeedsDisplayInRect:KPSplatRect];
    }
    for (NSUInteger i = 0; i < _count; i++) {
        if (!_buttons[i].base) continue;
        CGImageRelease(_buttons[i].normal);
        _buttons[i].normal = BrushImage(_buttons[i].base, _buttons[i].mask, color);
        [self setNeedsDisplayInRect:_buttons[i].rect];
    }
}

- (BOOL)hidesButton:(NSUInteger)i
{
    return [_hidden containsObject:@(_buttons[i].message)] || (_buttons[i].group && _buttons[i].group != _trayGroup);
}

- (int)trayGroup { return _trayGroup; }
- (void)setTrayGroup:(int)group
{
    _trayGroup = group;
    _down = -1;
    [self setNeedsDisplay:YES];
    [self.window invalidateCursorRectsForView:self];
}

- (void)setMessage:(int)message disabled:(BOOL)disabled
{
    for (NSUInteger i = 0; i < _count; i++) {
        EaselButton *b = &_buttons[i];
        if (b->message != message || b->disabled == disabled) continue;
        if (disabled && !b->disabledArt && b->disabledScript && _archive) {
            MHKPlayer *p = MHKPlayerCreate(_archive, (uint16_t)b->disabledScript);
            if (p) { uint32_t n = MHKPlayerFrameCount(p); b->disabledArt = RenderFrameLead(p, n ? n - 1 : 0, NO, b->lead); MHKPlayerFree(p); }
        }
        b->disabled = disabled;
        [self setNeedsDisplayInRect:NSInsetRect(b->rect, -8, -8)];
    }
}

- (void)setMessage:(int)message restScript:(int)script
{
    MHKPlayer *p = _archive ? MHKPlayerCreate(_archive, (uint16_t)script) : NULL;
    if (!p) return;
    uint32_t n = MHKPlayerFrameCount(p);
    for (NSUInteger i = 0; i < _count; i++) {
        EaselButton *b = &_buttons[i];
        if (b->message != message) continue;
        CGImageRef rest = RenderFrameLead(p, n ? n - 1 : 0, NO, b->lead);
        if (!rest) continue;
        CGImageRelease(b->normal);
        b->normal = rest;
        FreeFrames(b->idleFrames, b->idleCount); b->idleFrames = NULL; b->idleCount = 0;
        FreeFrames(b->pressFrames, b->pressCount); b->pressFrames = NULL; b->pressCount = 0; b->pressPlays = NO;
        b->seq = 0;
    }
    MHKPlayerFree(p);
    [self setNeedsDisplay:YES];
}

- (void)setMessage:(int)message hidden:(BOOL)hidden
{
    if (hidden) [_hidden addObject:@(message)]; else [_hidden removeObject:@(message)];
    [self setNeedsDisplay:YES];
}

- (NSInteger)buttonAtPoint:(NSPoint)p
{
    for (NSInteger i = (NSInteger)_count - 1; i >= 0; i--) {
        NSRect r = _buttons[i].rect;
        if (!NSPointInRect(p, r) || [self hidesButton:(NSUInteger)i]) continue;
        // only where the art is not transparent
        CGImageRef img = _buttons[i].normal;
        size_t x = (size_t)(p.x - r.origin.x), y = (size_t)(p.y - r.origin.y);
        uint8_t px[4] = {0, 0, 0, 0};
        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        CGContextRef c = CGBitmapContextCreate(px, 1, 1, 8, 4, cs, kCGImageAlphaPremultipliedLast);
        CGContextDrawImage(c, CGRectMake(-(CGFloat)x, -(CGFloat)(CGImageGetHeight(img) - 1 - y), CGImageGetWidth(img), CGImageGetHeight(img)), img);
        CGContextRelease(c); CGColorSpaceRelease(cs);
        if (px[3] > 16) return i;
    }
    return -1;
}

- (void)playArchiveSound:(int)sound
{
    if (!_sound || !_archive || getenv("KP3D_NOSOUND")) return;
    [_lastSound release];
    _lastSound = [[NSString stringWithFormat:@"%d", sound] retain];
    [self playVoice:sound archive:_archive];
}

- (void)playSoundForButton:(NSUInteger)i
{
    if (!_sound || !_buttons[i].pressSound || getenv("KP3D_NOSOUND")) return;
    [_lastSound release];
    _lastSound = [[NSString stringWithFormat:@"%d", _buttons[i].pressSound] retain];
    [self playVoice:_buttons[i].pressSound archive:_buttons[i].tray ? _tp : _archive];
}

- (void)mouseDown:(NSEvent *)e
{
    if (_stripState && [self pressTextureStripAt:[self convertPoint:e.locationInWindow fromView:nil]]) return;
    _optionDrag = -1;
    if ([self pressOptionsAt:[self convertPoint:e.locationInWindow fromView:nil]]) return;
    _down = [self buttonAtPoint:[self convertPoint:e.locationInWindow fromView:nil]];
    _guyPressed = _down < 0 && _guyIdle && NSPointInRect([self convertPoint:e.locationInWindow fromView:nil], _guyRect);
    if (_guyPressed) return;
    if (_down >= 0 && _buttons[_down].disabled) { _down = -1; return; }      // greyed: no press
    if (_down >= 0) {
        [self playSoundForButton:(NSUInteger)_down];
        if (_buttons[_down].idleFrames || _buttons[_down].pressPlays) { _buttons[_down].seq = 1; _buttons[_down].idx = 0; [self startAnimTimer]; }
        if (_buttons[_down].spinFrames && _buttons[_down].base) { _buttons[_down].spinIdx = 0; _buttons[_down].turnSounds = NO; [self startAnimTimer]; }     // a brush turns over when it is picked (with its press sound only)
        [self setNeedsDisplayInRect:_buttons[_down].rect];
    }
    else if (pictureHandler) pictureHandler([self convertPoint:e.locationInWindow fromView:nil]);
}

- (void)mouseDragged:(NSEvent *)e
{
    if (_optionDrag < 0 || !_optionDragHandler) return;
    NSPoint p = [self convertPoint:e.locationInWindow fromView:nil];
    if (!_optionDragging && hypot(p.x - _optionDragFrom.x, p.y - _optionDragFrom.y) < 4) return;
    _optionDragging = YES;
    _optionDragHandler(_optionDrag, e.locationInWindow, NO);
}

- (void)mouseUp:(NSEvent *)e
{
    if (_optionDrag >= 0) {
        NSInteger was = _optionDrag;
        BOOL dragged = _optionDragging;
        _optionDrag = -1;
        _optionDragging = NO;
        if (dragged && _optionDragHandler) _optionDragHandler(was, e.locationInWindow, YES);
        else if (!dragged && _optionActsOnRelease && _optionHandler) _optionHandler(was);
    }
    if (_stripArrow) { _stripArrow = 0; [self stripNeedsDisplay]; }
    if (_optionArrow) { _optionArrow = 0; [self setNeedsDisplayInRect:KPOptionPanel]; }
    if (_guyPressed) {      // the undo guy is a button too: a click on him undoes, and he reacts as on the arrow
        _guyPressed = NO;
        if (NSPointInRect([self convertPoint:e.locationInWindow fromView:nil], _guyRect)) {
            [self playUndoGuy];
            if (messageHandler) messageHandler(302);
        }
        return;
    }
    NSInteger was = _down;
    _down = -1;
    if (was < 0) return;
    [self setNeedsDisplayInRect:_buttons[was].rect];
    if (_buttons[was].idleFrames && _buttons[was].seq == 1 && _buttons[was].idx >= _buttons[was].pressCount) { _buttons[was].seq = 2; _buttons[was].idx = 0; }
    if ([self buttonAtPoint:[self convertPoint:e.locationInWindow fromView:nil]] == was ) {
        if (_buttons[was].tray) {
            _lastTrayIndex = _buttons[was].position;
            _lastTrayTable = _buttons[was].table;
            if (trayHandler) trayHandler(_buttons[was].message);
        } else {
            int m = _buttons[was].message;
            if (m == 302 || m == 303) [self playUndoGuy];
            if (messageHandler) messageHandler(m);
        }
    }
}

// The Paper Texture Canister's strip. Script 1055 (six frames) unrolls it leftwards from the canister over the rectangle (394, 499, 539, 134); out,
// its seven cells are scripts 1057 to 1063 at (403 + 65 n, 546) with the red frames 1064 to 1070 for the chosen texture (the picker's
// list of FUN_0008fc2a: cells 0x421, selected 0x428), the swatches tBMP 17021 to 17041 inside them, and the page arrows 1071 (up) and
// 1074 (down) at (877, 544) and (877, 588), the second frame of each (1072, 1075) while held. The page opened is the current texture's (FUN_0009013c:
// the texture over 7).
// 3X places them lower (the strip at (397, 509), the cells at y 556, the arrows at (874, 555) and (874, 602)), so the places are read from the
// scripts' own origins when the strip loads.
static NSRect KPStripRect = {{394, 499}, {539, 134}};
static NSPoint KPStripCellOrigin = {403, 546};
static NSRect KPStripCell(int k) { return NSMakeRect(KPStripCellOrigin.x + 65 * k, KPStripCellOrigin.y, 66, 67); }
static NSRect KPStripUp = {{877, 544}, {17, 21}}, KPStripDown = {{877, 588}, {17, 21}};
static NSRect KPStripArrows = {{860, 540}, {50, 75}};

static NSPoint ScriptOrigin(MHKArchive *a, uint16_t script, NSPoint fallback)
{
    MHKPlayer *p = MHKPlayerCreate(a, script);
    if (!p) return fallback;
    CGPoint o = MHKPlayerOrigin(p);
    MHKPlayerFree(p);
    return NSMakePoint(o.x, o.y);
}

- (BOOL)loadTextureStrip
{
    if (_stripFrames) return YES;
    if (!_archive) return NO;
    NSPoint o = ScriptOrigin(_archive, 1055, KPStripRect.origin);
    KPStripRect = NSMakeRect(o.x, o.y, 933 - o.x, 134);
    KPStripCellOrigin = ScriptOrigin(_archive, 1057, KPStripCellOrigin);
    KPStripUp.origin = ScriptOrigin(_archive, 1071, KPStripUp.origin);
    KPStripDown.origin = ScriptOrigin(_archive, 1074, KPStripDown.origin);
    KPStripArrows = NSMakeRect(KPStripUp.origin.x - 17, KPStripUp.origin.y - 4, 50, NSMaxY(KPStripDown) - KPStripUp.origin.y + 10);
    LoadFramesInStage(_archive, 1055, KPStripRect, &_stripFrames, &_stripCount);
    if (!_stripCount) return NO;
    _stripCells = FrameImage(_archive, 1056, NULL, NULL);
    for (int k = 0; k < 7; k++) _stripRed[k] = FrameImage(_archive, (uint16_t)(1064 + k), NULL, NULL);
    NSRect arrows = KPStripArrows;
    CGImageRef *f; uint32_t n;
    for (int k = 0; k < 2; k++) {
        LoadFramesInStage(_archive, (uint16_t)(1071 + k), arrows, &f, &n); if (n) { _stripUp[k] = CGImageRetain(f[0]); } FreeFrames(f, n);
        LoadFramesInStage(_archive, (uint16_t)(1074 + k), arrows, &f, &n); if (n) { _stripDown[k] = CGImageRetain(f[0]); } FreeFrames(f, n);
    }
    size_t pl = 0, n2 = 0;
    const uint8_t *pd = MHKArchiveResourceData(_archive, MHK_TYPE('t', 'P', 'A', 'L'), 17000, &pl);
    uint8_t pal[768];
    if (pd) MHKPaletteExpand(pd, pl, pal);
    for (int k = 0; k < 21; k++) {
        const uint8_t *d = MHKArchiveResourceData(_archive, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(17021 + k), &n2);
        _swatches[k] = d ? MHKImageCreate(d, n2, pd ? pal : NULL) : NULL;
    }
    return YES;
}

- (BOOL)texturePickerOpen { return _stripState == 2; }

- (void)toggleTexturePicker:(int)current chosen:(void (^)(int))chosen
{
    if (_stripState == 1 || _stripState == 2) { [self rollTextureStrip:NO]; return; }
    if (![self loadTextureStrip]) return;
    [_stripHandler release];
    _stripHandler = [chosen copy];
    _stripChosen = MAX(0, MIN(20, current));
    _stripPage = _stripChosen / 7;
    [self rollTextureStrip:YES];
}

- (void)stripNeedsDisplay
{
    [self setNeedsDisplayInRect:KPStripRect];
    [_stripView setNeedsDisplayInRect:KPStripRect];
}

- (void)rollTextureStrip:(BOOL)out
{
    if (out && !_stripView && self.superview && self.window.contentView != self) {      // a console alone in its window has no page over it
        _stripView = [[KPStripView alloc] initWithFrame:self.frame];
        _stripView.easel = self;
        [self.superview addSubview:_stripView positioned:NSWindowAbove relativeTo:nil];
    }
    _stripState = out ? 1 : 3;
    if (out) _stripIndex = 0;
    [self setMessage:238 hidden:YES];        // the strip's own canister stands in for the button while it is out
    [_stripTimer invalidate]; [_stripTimer release];
    _stripTimer = [[NSTimer scheduledTimerWithTimeInterval:FrameSeconds(_archive, 1055) target:self selector:@selector(stripTick) userInfo:nil repeats:YES] retain];
    [self stripNeedsDisplay];
}

- (void)stripTick
{
    if (_stripState == 1 && ++_stripIndex >= _stripCount - 1) { _stripIndex = _stripCount - 1; _stripState = 2; }
    else if (_stripState == 3) {
        if (_stripIndex == 0) { _stripState = 0; [self setMessage:238 hidden:NO]; [_stripView removeFromSuperview]; [_stripView release]; _stripView = nil; }
        else _stripIndex--;
    }
    if (_stripState == 0 || _stripState == 2) { [_stripTimer invalidate]; [_stripTimer release]; _stripTimer = nil; }
    [self stripNeedsDisplay];
}

- (void)drawTextureStrip
{
    if (!_stripState || _stripIndex >= _stripCount) return;
    DrawImage(_stripFrames[_stripIndex], KPStripRect);
    if (_stripState != 2) return;
    DrawImage(_stripCells, KPStripCell(0));
    for (int k = 0; k < 7; k++) {
        int t = _stripPage * 7 + k;
        NSRect cell = KPStripCell(k);
        if (t == _stripChosen) DrawImage(_stripRed[k], cell);
        if (t < 21) DrawImage(_swatches[t], NSMakeRect(cell.origin.x + 3, cell.origin.y + 3, 61, 61));
    }
    DrawImage(_stripUp[_stripArrow == 1071], NSMakeRect(KPStripArrows.origin.x, KPStripArrows.origin.y, 0, 0));
    DrawImage(_stripDown[_stripArrow == 1074], NSMakeRect(KPStripArrows.origin.x, KPStripArrows.origin.y, 0, 0));
}

// YES when the press was the strip's; a press off the strip rolls it back and goes on to what is under it.
- (BOOL)pressTextureStripAt:(NSPoint)p
{
    if (!NSPointInRect(p, KPStripRect)) { [self rollTextureStrip:NO]; return NO; }
    if (_stripState != 2) return YES;
    if (NSPointInRect(p, KPStripUp) || NSPointInRect(p, KPStripDown)) {
        BOOL up = NSPointInRect(p, KPStripUp);
        int page = MAX(0, MIN(2, _stripPage + (up ? -1 : 1)));
        _stripArrow = up ? 1071 : 1074;
        if (page != _stripPage) { _stripPage = page; [self playVoice:CueSound(_archive, up ? 1072 : 1075, NULL) tray:NO]; }    // the pressed arrow's own sound (1030)
        [self stripNeedsDisplay];
        return YES;
    }
    for (int k = 0; k < 7; k++) if (NSPointInRect(p, KPStripCell(k)) && _stripPage * 7 + k < 21) { [self chooseTextureSwatch:_stripPage * 7 + k]; return YES; }
    [self rollTextureStrip:NO];
    return YES;
}

- (void)chooseTextureSwatch:(int)index
{
    if (index < 0 || index > 20) return;
    _stripChosen = index;
    _stripPage = index / 7;
    [self stripNeedsDisplay];
    if (_stripHandler) _stripHandler(index);
    if (_stripState) [self rollTextureStrip:NO];
}

- (void)playSoundForMessage:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].message == message) { [self playSoundForButton:i]; return; }
}

- (void)pressMessage:(int)message
{
    for (NSUInteger i = 0; i < _count; i++) if (_buttons[i].message == message) {
        [self playSoundForButton:i];
        if (messageHandler) messageHandler(message);
        return;
    }
}

- (void)dealloc
{
    [_stripView removeFromSuperview];
    [_stripView release];
    [_flipbookCounter release];
    [_pageName release];
    [_wheelHoverHandler release];
    [_voices release];
    [_voiceFor release];
    [_lastVoice release];
    [_labels release];
    [_optionNames release];
    [_options release];
    [_optionHandler release];
    [_optionDragHandler release];
    for (int k = 0; k < 20; k++) CGImageRelease(_optionArt[k]);
    [_animTimer invalidate]; [_animTimer release];
    [_stripTimer invalidate]; [_stripTimer release]; [_stripHandler release];
    FreeFrames(_stripFrames, _stripCount); CGImageRelease(_stripCells);
    FreeFrames(_jetFrames, _jetCount); free(_jetPlaces);
    for (int k = 0; k < 7; k++) CGImageRelease(_stripRed[k]);
    for (int k = 0; k < 2; k++) { CGImageRelease(_stripUp[k]); CGImageRelease(_stripDown[k]); }
    for (int k = 0; k < 21; k++) CGImageRelease(_swatches[k]);
    for (NSUInteger i = 0; i < _count; i++) FreeButton(&_buttons[i]);
    [_kidTimer invalidate]; [_kidTimer release]; [_domeTimer invalidate]; [_domeTimer release]; if (_guyArchive) MHKArchiveClose(_guyArchive);
    [_helpTimer invalidate]; [_helpTimer release];
    [_helpBubble removeFromSuperview];
    [_helpBubble release];
    for (int k = 0; k < 5; k++) if (_helpSplats[k]) CGImageRelease(_helpSplats[k]);
    for (int k = 0; k < 10; k++) if (_lcdDigits[k]) CGImageRelease(_lcdDigits[k]);
    if (_helpSounds) MHKArchiveClose(_helpSounds);
    for (int k = 0; k < 3; k++) FreeFrames(_kidFrames[k], _kidCount[k]);
    FreeFrames(_guyFrames, _guyCount); CGImageRelease(_guyIdle); CGImageRelease(_splat); free(_splatPixels); [_tint release]; [_hidden release];
    free(_buttons);
    CGImageRelease(_background);
    CGImageRelease(_trayBackdrop);
    if (_tp) MHKArchiveClose(_tp);
    [_resources release];
    if (_archive) MHKArchiveClose(_archive);
    [_player release]; [_lastSound release]; [pictureHandler release]; [messageHandler release];
    [super dealloc];
}
@end

@interface KPEaselView (Strip)
- (void)drawTextureStrip;
@end

@implementation KPStripView
@synthesize easel;
- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent *)e { return YES; }
- (NSView *)hitTest:(NSPoint)p { return NSPointInRect([self convertPoint:p fromView:self.superview], KPStripRect) ? self : nil; }
- (void)drawRect:(NSRect)dirty { [easel drawTextureStrip]; }
- (void)resetCursorRects { [self addCursorRect:KPStripRect cursor:[NSCursor arrowCursor]]; }      // over the page, the strip's and not the tool's
- (void)mouseDown:(NSEvent *)e { [easel mouseDown:e]; }
- (void)mouseDragged:(NSEvent *)e { [easel mouseDragged:e]; }
- (void)mouseUp:(NSEvent *)e { [easel mouseUp:e]; }
@end

@implementation KPHelpBubbleView
@synthesize image, text, splatRect, textRect;
- (BOOL)isFlipped { return YES; }
- (NSView *)hitTest:(NSPoint)p { return nil; }      // the console and the page still take the presses
- (void)drawRect:(NSRect)dirty
{
    if (!self.image || !self.text) return;
    CGContextRef c = [[NSGraphicsContext currentContext] CGContext];
    CGContextSaveGState(c);
    CGContextTranslateCTM(c, NSMinX(self.splatRect), NSMaxY(self.splatRect));
    CGContextScaleCTM(c, 1, -1);
    CGContextSetInterpolationQuality(c, kCGInterpolationHigh);
    CGContextDrawImage(c, CGRectMake(0, 0, NSWidth(self.splatRect), NSHeight(self.splatRect)), self.image);
    CGContextRestoreGState(c);
    [self.text drawWithRect:self.textRect options:NSStringDrawingUsesLineFragmentOrigin attributes:[KPHelpBubbleView attributes]];
}
+ (NSDictionary *)attributes
{
    static NSDictionary *a;
    if (!a) {
        NSMutableParagraphStyle *ps = [[[NSMutableParagraphStyle alloc] init] autorelease];
        ps.alignment = NSTextAlignmentCenter;
        NSFont *f = [NSFont fontWithName:@"Jester" size:16] ?: [NSFont fontWithName:@"Marker Felt" size:16] ?: [NSFont systemFontOfSize:16];
        a = [@{NSFontAttributeName: f, NSParagraphStyleAttributeName: ps, NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.10 green:0.12 blue:0.45 alpha:1]} retain];
    }
    return a;
}
- (void)dealloc { [text release]; [super dealloc]; }
@end

@implementation KPSprayView
- (BOOL)isFlipped { return YES; }
- (NSView *)hitTest:(NSPoint)p { return nil; }      // presses go through to the page and the console
- (void)drawRect:(NSRect)dirty { DrawImage(self.image, NSMakeRect(self.at.x, self.at.y, 0, 0)); }
@end
