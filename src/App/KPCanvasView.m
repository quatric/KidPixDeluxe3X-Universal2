#import "KPPaths.h"
#import "KPCanvasView.h"
#import "KPToolSound.h"
#import <ImageIO/ImageIO.h>
#import <AVFoundation/AVFoundation.h>
#import "KPSoundPlayer.h"
#import "KPPreferences.h"
#include "../MHK/MHKScript.h"
#import "../MHK/MHKPlayer.h"
#include "../MHK/MHKRegion.h"
#include "../MHK/MHK3DA.h"
#include "../QuickDraw/QDMovie.h"
#include "../QuickDraw/QDGWorld.h"
#include "../MHK/MHKWriter.h"
#import "../MHK/MHKImage.h"
#include "../QuickDraw/QDTextEdit.h"
#include "../QuickDraw/QDEvent.h"
#include "../QuickDraw/QDWindow.h"
#include "../Effects/KPWarpEffects.h"
#import "../Effects/KPColorEffects.h"
#include "../Effects/KPConfig.h"
#include "../Effects/KPPads.h"
#include "../Effects/KPRealBrush.h"
#include "../Effects/KPBlurBrush.h"
#include "../Effects/KPSmearBrush.h"
#include "../Effects/KPExtrusionBrush.h"
#include "../Effects/KPGradient.h"
#include "../Effects/KPRainbow.h"
#include "../MHK/MHK.h"
#include "../Engine/RParticleSystem.h"
#include "../Engine/KPEnginePage.h"
#import "../MHK/MHKImage.h"

// The engine's random number in lo...hi (FUN_00018659): round-half-up of lo + (hi - lo) * u.
static int KPRandomRange(int lo, int hi)
{
    return (int)((float)(hi - lo) * (float)drand48() + 0.5f) + lo;
}

// The modifier keys the tools look at. The original polled the keyboard (FUN_00218f3e), so this reads the physical state; the tests pin it
// (KPCanvasSetModifierFlagsOverride) so that a key held on the machine running them cannot change what a tool paints.
static BOOL kpModifierOverride;
static NSEventModifierFlags kpModifierOverrideFlags;
void KPCanvasSetModifierFlagsOverride(BOOL enabled, NSEventModifierFlags flags)
{
    kpModifierOverride = enabled;
    kpModifierOverrideFlags = flags;
}
static NSEventModifierFlags KPModifierFlags(void) { return kpModifierOverride ? kpModifierOverrideFlags : [NSEvent modifierFlags]; }

static BOOL KPIsWarpTool(KPTool tool)
{
    return (tool >= KPToolPinch && tool <= KPToolFlipV) || tool == KPToolKaleidoscope || tool == KPToolWavelet || tool == KPToolBurlap || tool == KPToolBubbles || tool == KPToolColorCycle;
}

// The colour effects the Mega Mixer runs over the whole picture (see wholePicture).
static BOOL KPIsWholePictureEffectTool(KPTool t)
{
    return t == KPToolXRay || t == KPToolNuclear || t == KPToolEmboss || t == KPToolLighten || t == KPToolSepia || t == KPToolColorize ||
           t == KPToolStripColor || t == KPToolPointilize || t == KPToolPosterize || t == KPToolSolarize;
}

static BOOL KPIsRealBrushTool(KPTool t)
{
    return t == KPToolCustomBrush || t == KPToolMarker || t == KPToolCrayon || t == KPToolChalk || t == KPToolDrippy;
}

static BOOL KPIsRectTool(KPTool t)
{
    return t == KPToolLine || t == KPToolSquare || t == KPToolCircle || t == KPToolGradient || t == KPToolPattern || t == KPToolRainbow || t == KPToolDoor || t == KPToolDoorPlain || t == KPToolWindow || t == KPToolRoof || t == KPToolSquareOutline || t == KPToolCircleOutline || t == KPToolColorTile || t == KPToolCutSquare || t == KPToolCutCircle || t == KPToolCurve;
}

// The box pens whose slot 19 draws the whole shape from the press to the pointer at every move, over the picture as the press found it
// (RColorTile FUN_0011bbc2 puts its rectangle back from the copy made at the press, FUN_00120482, before laying the tile again; RRainbow,
// RWindow, RRoof and the doors are on the same start, FUN_0012088c): what shows while dragging is the shape itself, not an outline.
static BOOL KPIsLiveBoxTool(KPTool t)
{
    return t == KPToolRainbow || t == KPToolColorTile || t == KPToolWindow || t == KPToolRoof || t == KPToolDoor || t == KPToolDoorPlain;
}

// RTree's recursive branch (FUN_0013f3bc), in the engine's top-down coordinates with y mapped up: two limbs leave (x, y)
// at angles a - spread and a + spread (in degrees, length plus or minus 5 jitter, ends jittered by a random in -5...5), each
// a line of width len / 7; when the next length (0.9 of this one) is above the stop length (10) both limbs branch again.
static void KPTreeBranch(CGContextRef ctx, int x, int y, int len, int angle, int spread, int stop, BOOL shift, CGFloat *rgb)
{
    if (shift) {
        rgb[0] = KPRandomRange(0, 255) / 255.0; rgb[1] = KPRandomRange(0, 255) / 255.0; rgb[2] = KPRandomRange(0, 255) / 255.0;
        CGContextSetRGBStrokeColor(ctx, rgb[0], rgb[1], rgb[2], 1);
    }
    double r1 = (angle - spread) * 0.01745, r2 = (angle + spread) * 0.01745;
    int x1 = (int)((KPRandomRange(-5, 5) + len) * cos(r1)) + x, y1 = (int)((KPRandomRange(-5, 5) + len) * sin(r1)) + y;
    int x2 = (int)((KPRandomRange(-5, 5) + len) * cos(r2)) + x, y2 = (int)((KPRandomRange(-5, 5) + len) * sin(r2)) + y;
    CGContextSetLineWidth(ctx, MAX(len / 7, 1));
    CGContextBeginPath(ctx);
    CGContextMoveToPoint(ctx, x, y); CGContextAddLineToPoint(ctx, x1, y1);
    CGContextMoveToPoint(ctx, x, y); CGContextAddLineToPoint(ctx, x2, y2);
    CGContextStrokePath(ctx);
    int next = (int)(len * 0.9f);
    if (stop < next) {
        KPTreeBranch(ctx, x1, y1, next, (angle - spread) - KPRandomRange(-20, 20), spread, stop, shift, rgb);
        KPTreeBranch(ctx, x2, y2, next, spread + angle, spread, stop, shift, rgb);
    }
}

static double KPUniformRandom(void) { return drand48(); }

// RParticle's landing (FUN_00134ef0): the particle's colour, clamped to 0...1, is set at its pixel (engine coordinates run
// down from the top left, like the rows of the bitmap).
static int KPParticleScale = 1;      // the particles move in the engine's pixels; each is this many of the page's pixels on a side
static void KPParticleDeposit(void *context, int x, int y, float r, float g, float b)
{
    CGContextRef ctx = *(CGContextRef *)context;
    long w = (long)CGBitmapContextGetWidth(ctx), h = (long)CGBitmapContextGetHeight(ctx);
    for (int j = 0; j < KPParticleScale; j++)
        for (int i = 0; i < KPParticleScale; i++) {
            long px_ = (long)x * KPParticleScale + i, py_ = (long)y * KPParticleScale + j;
            if (px_ < 0 || py_ < 0 || px_ >= w || py_ >= h) continue;
            uint8_t *px = (uint8_t *)CGBitmapContextGetData(ctx) + (size_t)py_ * CGBitmapContextGetBytesPerRow(ctx) + (size_t)px_ * 4;
            px[0] = (uint8_t)lroundf(r * 255); px[1] = (uint8_t)lroundf(g * 255); px[2] = (uint8_t)lroundf(b * 255); px[3] = 255;
        }
}

// A tool setting that the original takes from its three sizes: `base` at the middle size (brush size 12), half at Small, double at Large, at least 1.
// A pad of 8-bit coverages enlarged by a whole factor, each old pixel a block of the new (malloc'd; the caller frees it).
static uint8_t *KPScalePad(const uint8_t *pad, int w, int h, int scale)
{
    int W = w * scale, H = h * scale;
    uint8_t *out = malloc((size_t)W * H);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) out[y * W + x] = pad[(y / scale) * w + x / scale];      // each of the original's pixels a block: a speck stays whole
    return out;
}

CGImageRef KPTintGreyTile(CGImageRef tile, const uint8_t rgb[3])
{
    size_t tw = CGImageGetWidth(tile), th = CGImageGetHeight(tile);
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef cx = CGBitmapContextCreate(NULL, tw, th, 8, tw * 4, space, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    if (!cx) return NULL;
    CGContextSetRGBFillColor(cx, 1, 1, 1, 1);
    CGContextFillRect(cx, CGRectMake(0, 0, tw, th));
    CGContextDrawImage(cx, CGRectMake(0, 0, tw, th), tile);
    uint8_t *px = CGBitmapContextGetData(cx);
    for (size_t i = 0; i < tw * th; i++) {
        int g = (px[i * 4] + px[i * 4 + 1] + px[i * 4 + 2]) / 3;
        for (int k = 0; k < 3; k++) px[i * 4 + k] = (uint8_t)(255 + ((int)rgb[k] - 255) * g / 255);
        px[i * 4 + 3] = 255;
    }
    CGImageRef out = CGBitmapContextCreateImage(cx);
    CGContextRelease(cx);
    return out;
}

// The engine's size table (slot 0, FUN_0013b1c6) is 5, 10, 20: the tray's small, middle and large sizes (8, 18, 32) are half, one and two
// times a tool's base value. Other sizes (12, the canvas's own default) scale it linearly from 12.
static int KPSizeScaled(int base, CGFloat brushSize)
{
    double f = brushSize >= 25 ? 2 : brushSize >= 16 ? 1 : brushSize <= 8 ? 0.5 : brushSize / 12.0;      // the shell's large size is 32 (25 and up)
    int n = (int)lround(base * f);
    return n < 1 ? 1 : n;
}

// The underlay's answer is a BOOL: undeclared, it was read as a pointer whose upper bits are not set by the callee.
@protocol KPUnderlayButtons
- (BOOL)hasButtonAtPoint:(NSPoint)p;
@end


// One of a sticker's round buttons (0 to 3 the Scale handles at the corners, 4 Path Animation, 5 Loop Path, 6 and 7 the flips) in the rect `h`;
// `on` shows it pressed. A movie on the page wears the Scale handles too.
static void KPDrawStickerButton(NSRect h, int i, BOOL on)
{
    NSColor *blue = [NSColor colorWithDeviceRed:0.1 green:0.45 blue:0.9 alpha:1];
    NSGradient *face = on ? [[[NSGradient alloc] initWithStartingColor:[NSColor colorWithDeviceRed:0.62 green:0.68 blue:0.78 alpha:1] endingColor:[NSColor colorWithDeviceRed:0.82 green:0.86 blue:0.92 alpha:1]] autorelease]
                          : [[[NSGradient alloc] initWithStartingColor:[NSColor colorWithDeviceWhite:0.98 alpha:1] endingColor:[NSColor colorWithDeviceRed:0.78 green:0.82 blue:0.88 alpha:1]] autorelease];
    NSBezierPath *button = [NSBezierPath bezierPathWithRoundedRect:NSInsetRect(h, 0.5, 0.5) xRadius:3 yRadius:3];
    [face drawInBezierPath:button angle:-90];
    [[NSColor colorWithDeviceRed:0.55 green:0.6 blue:0.68 alpha:1] set];
    [button setLineWidth:1];
    [button stroke];
    NSRect g = NSInsetRect(h, NSWidth(h) * 0.24, NSHeight(h) * 0.24);
    NSBezierPath *glyph = [NSBezierPath bezierPath];
    [glyph setLineWidth:MAX(1.5, NSWidth(h) / 10)];
    [glyph setLineCapStyle:NSLineCapStyleRound];
    [glyph setLineJoinStyle:NSLineJoinStyleRound];
    CGFloat a = NSWidth(g) * 0.35;
    void (^arrowHead)(NSPoint, NSPoint) = ^(NSPoint tip, NSPoint from) {
        CGFloat ang = atan2(tip.y - from.y, tip.x - from.x);
        [glyph moveToPoint:NSMakePoint(tip.x - a * cos(ang - 0.6), tip.y - a * sin(ang - 0.6))];
        [glyph lineToPoint:tip];
        [glyph lineToPoint:NSMakePoint(tip.x - a * cos(ang + 0.6), tip.y - a * sin(ang + 0.6))];
    };
    if (i < 4) {      // a double arrow along the corner's diagonal
        BOOL falling = i == 0 || i == 3;
        NSPoint p = NSMakePoint(NSMinX(g), falling ? NSMaxY(g) : NSMinY(g)), q = NSMakePoint(NSMaxX(g), falling ? NSMinY(g) : NSMaxY(g));
        [glyph moveToPoint:p]; [glyph lineToPoint:q];
        arrowHead(p, q); arrowHead(q, p);
    } else if (i == 4) {      // the motion path: an S with dots at its ends
        [glyph moveToPoint:NSMakePoint(NSMinX(g), NSMinY(g) + NSHeight(g) * 0.2)];
        [glyph curveToPoint:NSMakePoint(NSMaxX(g), NSMaxY(g) - NSHeight(g) * 0.2) controlPoint1:NSMakePoint(NSMidX(g) + NSWidth(g) * 0.4, NSMinY(g) - NSHeight(g) * 0.2) controlPoint2:NSMakePoint(NSMidX(g) - NSWidth(g) * 0.4, NSMaxY(g) + NSHeight(g) * 0.2)];
    } else if (i == 5) {      // Loop Path: two arrows round a circle
        NSPoint c = NSMakePoint(NSMidX(g), NSMidY(g));
        CGFloat r = NSWidth(g) * 0.42;
        [glyph appendBezierPathWithArcWithCenter:c radius:r startAngle:20 endAngle:160];
        arrowHead(NSMakePoint(c.x - r * cos(20 * M_PI / 180), c.y + r * sin(20 * M_PI / 180)), NSMakePoint(c.x - r * cos(40 * M_PI / 180) + r, c.y + r));
        [glyph moveToPoint:NSMakePoint(c.x - r * cos(20 * M_PI / 180), c.y - r * sin(20 * M_PI / 180))];
        [glyph appendBezierPathWithArcWithCenter:c radius:r startAngle:200 endAngle:340];
        arrowHead(NSMakePoint(c.x + r * cos(20 * M_PI / 180), c.y - r * sin(20 * M_PI / 180)), NSMakePoint(c.x - r, c.y - r));
    } else {      // flip: an arrow up (6) or across (7)
        NSPoint p = i == 6 ? NSMakePoint(NSMidX(g), NSMinY(g)) : NSMakePoint(NSMinX(g), NSMidY(g));
        NSPoint q = i == 6 ? NSMakePoint(NSMidX(g), NSMaxY(g)) : NSMakePoint(NSMaxX(g), NSMidY(g));
        [glyph moveToPoint:p]; [glyph lineToPoint:q];
        arrowHead(q, p);
    }
    [blue set];
    [glyph stroke];
}

// A movie put on the page (the Sounds & Movies tray's movies, an imported movie file): it plays where it sits over the picture, a drag moves it
// about the page, the Scale handles at its corners (as a sticker's) size it, a click plays it again from the start, and Option-click takes it off the page. It draws its frames itself, taken from the
// player as they come due: an AVPlayerLayer showed nothing in the console scaled to the screen (the stage scales it through its bounds), nor
// in Play picture, which draws the page and these frames in its own view.
@interface KPPageMovieView : NSView
@property (nonatomic, retain) AVPlayer *player;
@property (nonatomic, readonly) CGImageRef frameImage;      // the frame shown, NULL until the first one
@end

@implementation KPPageMovieView {
    NSPoint _grab;
    BOOL _moved;
    int _handle;            // a Scale handle being dragged (1 to 4), 0 none
    NSRect _startFrame;     // the movie's frame when that drag began
    BOOL _hover;
    NSTrackingArea *_area;
    AVPlayerItemVideoOutput *_output;
    CGImageRef _frame;
    NSTimer *_timer;
}
- (instancetype)initWithFrame:(NSRect)frame asset:(AVAsset *)asset
{
    if (!(self = [super initWithFrame:frame])) return nil;
    AVPlayerItem *item = [AVPlayerItem playerItemWithAsset:asset];
    _output = [[AVPlayerItemVideoOutput alloc] initWithPixelBufferAttributes:@{(id)kCVPixelBufferPixelFormatTypeKey: @(kCVPixelFormatType_32BGRA)}];
    [item addOutput:_output];
    self.player = [AVPlayer playerWithPlayerItem:item];
    if (getenv("KP3D_NOSOUND")) self.player.muted = YES;
    return self;
}
- (void)dealloc { [_timer invalidate]; [_player pause]; [_player release]; [_output release]; CGImageRelease(_frame); [super dealloc]; }
- (CGImageRef)frameImage { return _frame; }
// the frames are fetched while the view is in a window (the timer would keep it alive otherwise)
- (void)viewDidMoveToWindow
{
    [_timer invalidate];
    _timer = nil;
    if (!self.window) return;
    _timer = [NSTimer timerWithTimeInterval:1.0 / 60 target:self selector:@selector(fetchFrame) userInfo:nil repeats:YES];
    [[NSRunLoop currentRunLoop] addTimer:_timer forMode:NSRunLoopCommonModes];
    [self fetchFrame];
}
- (BOOL)fetchFrame
{
    CMTime t = [self.player.currentItem currentTime];
    if (!_output || ![_output hasNewPixelBufferForItemTime:t]) return NO;
    CVPixelBufferRef pb = [_output copyPixelBufferForItemTime:t itemTimeForDisplay:NULL];
    if (!pb) return NO;
    CVPixelBufferLockBaseAddress(pb, kCVPixelBufferLock_ReadOnly);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(CVPixelBufferGetBaseAddress(pb), CVPixelBufferGetWidth(pb), CVPixelBufferGetHeight(pb), 8, CVPixelBufferGetBytesPerRow(pb),
                                           cs, kCGImageAlphaNoneSkipFirst | kCGBitmapByteOrder32Little);
    CGImageRef img = c ? CGBitmapContextCreateImage(c) : NULL;      // a copy: the buffer goes back to the player
    if (c) CGContextRelease(c);
    CGColorSpaceRelease(cs);
    CVPixelBufferUnlockBaseAddress(pb, kCVPixelBufferLock_ReadOnly);
    CVPixelBufferRelease(pb);
    if (!img) return NO;
    CGImageRelease(_frame);
    _frame = img;
    [self setNeedsDisplay:YES];
    return YES;
}
// the frame fitted to the view, its proportions kept (the view is made at the movie's own)
static NSRect KPMovieFit(CGImageRef img, NSRect r)
{
    CGFloat iw = CGImageGetWidth(img), ih = CGImageGetHeight(img), k = MIN(r.size.width / iw, r.size.height / ih);
    return NSMakeRect(r.origin.x + (r.size.width - iw * k) / 2, r.origin.y + (r.size.height - ih * k) / 2, iw * k, ih * k);
}
- (void)drawRect:(NSRect)dirty
{
    CGContextRef c = [[NSGraphicsContext currentContext] CGContext];
    if (!_frame) { CGContextSetRGBFillColor(c, 0, 0, 0, 1); CGContextFillRect(c, NSRectToCGRect(self.bounds)); }      // black until the first frame
    else {
        CGContextSetInterpolationQuality(c, kCGInterpolationHigh);
        CGContextDrawImage(c, NSRectToCGRect(KPMovieFit(_frame, self.bounds)), _frame);
    }
    if (_hover || _handle) for (int i = 0; i < 4; i++) KPDrawStickerButton([self scaleHandle:i], i, _handle == i + 1);
}
- (BOOL)acceptsFirstMouse:(NSEvent *)e { return YES; }

// The Scale handles a sticker wears at its corners, drawn inside the movie's corners (as large as the sticker's: the page's width over thirty),
// shown while the pointer is over the movie or a handle is being dragged. 0 top left, 1 top right, 2 bottom left, 3 bottom right.
- (NSRect)scaleHandle:(int)i
{
    NSRect b = self.bounds;
    CGFloat s = MIN(round(MAX(16, self.superview.bounds.size.width * 0.034)), MIN(b.size.width, b.size.height) / 3);
    return NSMakeRect(i & 1 ? NSMaxX(b) - s : NSMinX(b), i < 2 ? NSMaxY(b) - s : NSMinY(b), s, s);
}
- (int)scaleHandleAt:(NSPoint)p
{
    for (int i = 0; i < 4; i++) if (NSPointInRect(p, [self scaleHandle:i])) return i;
    return -1;
}
- (void)updateTrackingAreas
{
    [super updateTrackingAreas];
    if (_area) [self removeTrackingArea:_area];
    _area = [[[NSTrackingArea alloc] initWithRect:NSZeroRect options:NSTrackingMouseEnteredAndExited | NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect owner:self userInfo:nil] autorelease];
    [self addTrackingArea:_area];
}
- (void)mouseEntered:(NSEvent *)e { _hover = YES; [self setNeedsDisplay:YES]; }
- (void)mouseExited:(NSEvent *)e { _hover = NO; [self setNeedsDisplay:YES]; }
- (void)resetCursorRects
{
    [self addCursorRect:self.bounds cursor:[NSCursor openHandCursor]];
    for (int i = 0; i < 4; i++) [self addCursorRect:[self scaleHandle:i] cursor:[NSCursor crosshairCursor]];
}
- (void)mouseDown:(NSEvent *)e
{
    if ([e modifierFlags] & NSEventModifierFlagOption) { [self.player pause]; [self removeFromSuperview]; return; }
    int h = [self scaleHandleAt:[self convertPoint:[e locationInWindow] fromView:nil]];
    _grab = [self.superview convertPoint:[e locationInWindow] fromView:nil];
    _moved = NO;
    if (h >= 0) {      // a Scale handle: the movie grows or shrinks from the opposite corner, keeping its proportions
        _handle = h + 1;
        _startFrame = self.frame;
        return;
    }
    _handle = 0;
    [[NSCursor closedHandCursor] push];
}
- (void)mouseDragged:(NSEvent *)e
{
    NSPoint p = [self.superview convertPoint:[e locationInWindow] fromView:nil];
    NSRect f = self.frame, page = self.superview.bounds;
    if (_handle) {
        int c = _handle - 1;
        NSRect s = _startFrame;
        NSPoint anchor = NSMakePoint(c & 1 ? NSMinX(s) : NSMaxX(s), c < 2 ? NSMinY(s) : NSMaxY(s));
        CGFloat aspect = s.size.width / MAX(1, s.size.height);
        // it grows only as far as the page lets it: from the anchor out to the page's edge on the side the handle is on
        CGFloat roomW = c & 1 ? NSMaxX(page) - anchor.x : anchor.x - NSMinX(page), roomH = c < 2 ? NSMaxY(page) - anchor.y : anchor.y - NSMinY(page);
        CGFloat w = MAX(fabs(p.x - anchor.x), fabs(p.y - anchor.y) * aspect);
        w = MIN(w, MIN(roomW, roomH * aspect));
        w = MAX(w, MIN(48, s.size.width));
        CGFloat h = w / aspect;
        f = NSMakeRect(c & 1 ? anchor.x : anchor.x - w, c < 2 ? anchor.y : anchor.y - h, round(w), round(h));
        self.frame = f;
        [self.window invalidateCursorRectsForView:self];
        [self setNeedsDisplay:YES];
        _moved = YES;
        return;
    }
    f.origin.x += p.x - _grab.x;
    f.origin.y += p.y - _grab.y;
    // kept on the page: the whole of it stays over the picture (one larger than the page keeps to its middle)
    f.origin.x = MAX(MIN(f.origin.x, NSMaxX(page) - f.size.width), NSMinX(page));
    f.origin.y = MAX(MIN(f.origin.y, NSMaxY(page) - f.size.height), NSMinY(page));
    [self setFrameOrigin:f.origin];
    _grab = p;
    _moved = YES;
}
- (void)mouseUp:(NSEvent *)e
{
    if (_handle) { _handle = 0; [self setNeedsDisplay:YES]; return; }      // it keeps its new size, and plays on
    [NSCursor pop];
    if (!_moved) { [self.player seekToTime:kCMTimeZero]; [self.player play]; }
}
@end

// A point of a sticker's animation path: where the sticker is (its origin's offset from where it rests, bitmap pixels) at time t
// (seconds from the start of the drag that drew it; Play follows it at that speed).
typedef struct { float dx, dy, t; } KPPathPoint;

// Where a path puts its sticker `seconds` into Play: held at the end, or with the Loop Path button again and again (round a closed path,
// back and forth along an open one).
static CGPoint KPPathOffset(NSData *path, BOOL loop, double seconds)
{
    NSUInteger n = [path length] / sizeof(KPPathPoint);
    if (!n) return CGPointZero;
    const KPPathPoint *p = [path bytes];
    double total = p[n - 1].t;
    if (total <= 0) return CGPointMake(p[n - 1].dx, p[n - 1].dy);
    double t = seconds;
    if (loop) {
        BOOL closed = hypot(p[n - 1].dx - p[0].dx, p[n - 1].dy - p[0].dy) < 24;
        if (closed) t = fmod(t, total);
        else { t = fmod(t, 2 * total); if (t > total) t = 2 * total - t; }
    } else if (t > total) t = total;
    if (t >= total) return CGPointMake(p[n - 1].dx, p[n - 1].dy);
    NSUInteger i = 0;
    while (i + 1 < n && p[i + 1].t < t) i++;
    if (i + 1 >= n) return CGPointMake(p[n - 1].dx, p[n - 1].dy);
    double span = p[i + 1].t - p[i].t, f = span > 0 ? (t - p[i].t) / span : 0;
    return CGPointMake(p[i].dx + (p[i + 1].dx - p[i].dx) * f, p[i].dy + (p[i + 1].dy - p[i].dy) * f);
}

@implementation KPCanvasView {
    CGContextRef _paint;
    NSSize _pixelSize;
    NSPoint _last;
    BOOL _dragging;
    // Effect brushes touch each pixel once per stroke and read neighbours from the picture as it was when the stroke began.
    uint8_t *_snapshot;
    uint8_t *_touched;
    CGImageRef _stamp;
    NSMutableArray<NSDictionary *> *_stickerObjects;   // stickers set down on the page, over the paint: @"image" (CGImageRef), @"rect" (bitmap pixels)
    BOOL _cutSticker;             // the floating piece is a dropped sticker: it drags with any tool, and a press off it only puts it down
    BOOL _stampNatural;           // a sticker's stamp: laid at its own size (its pixels are the page's), not brushSize * 3 wide
    NSArray *_stampCels;
    NSPoint _lineStart;
    int _effectAlternate;
    // Spiral (RSpiral, FUN_001391e8 / FUN_0013996e): the pen circles the click point on a growing radius.
    float _spiralAngle, _spiralRadius;
    CGPoint _spiralCentre, _spiralPen;
    int _spiralColor;
    uint8_t _spiralPalette[2][16][3];
    NSTimer *_spiralTimer;
    CGFloat _loopAngle;     // RLoopingLine: the angle of the pen point round the pointer, and the last point drawn
    CGPoint _loopPoint;
    BOOL _loopHavePoint;
    CGFloat _leakyRadius;   // RLeakyPen: the blot's radius, back to the pen size at the press and whenever the pointer moves
    CGPoint _leakyPoint;    // where the pen is now (bitmap point): the timed stamp lays its blot here
    NSTimer *_timedToolTimer;   // the timed pens (Leaky pen every 40 ms, Dot to dot every 400) stamp from this while the button is down
    float _triSpinAngle;    // RTriSpin: the stamp turns by 6 degrees each time (a global in the engine)
    KPRealBrushSettings _custom;
    int _voiceAmplitudeBias;
    int _voiceFrequencyBias;
    uint8_t _voiceDotPad[100 * 100];     // the voice dot, at most 25 page pixels across, in bitmap pixels (up to 4 a page pixel)
    BOOL _customReady;
    int _customPadWidth, _customPadHeight;
    uint8_t *_customPads[3];      // working copies of the pad at the three size indexes (dry-out wears them down)
    uint8_t *_customOriginal[3];  // the pads as loaded, restored at the start of each stroke
    unsigned _customDry;
    NSString *_customSection;   // the section loaded for Marker, Crayon and Chalk
    KPToolSound *_toolSound;    // the tool sounds, created on first use
    NSString *_textFontName;    // the font the font button chose (PostScript name), nil for the default: new text boxes start in it
    CGPoint _soundLast;         // the bitmap point of the last pointer event of the stroke, for the direction sounds
    NSMutableArray *_movieEffects;   // the movie tool effects playing: player, frame, view point, when the frame is due to end
    MHKArchive *_movieAnims;         // Anims.MHK, where their sounds are
    NSMutableDictionary *_movieVoices;   // their sounds: a player for each tWAV id
    NSTimer *_movieTimer;
    int _movieToolIndex;
    int _cutShapeIndex;
    CGImageRef _gradientBase;   // the picture as the Gradient press found it: each move redraws the gradient over it
    uint8_t *_dragBase;         // the picture's bytes as the press found them: each move of a box pen (Window, Doors, Roof, Rainbow, Color tile) or the Poly pen redraws its shape over them
    NSPoint _dragNow;           // the pointer while a box or line tool is being dragged (its preview)
    NSPoint _polyHover;         // where the pointer is while a modifier polygon is being placed (its rubber band)
    BOOL _polyHoverValid;
    BOOL _cutPolygon;
    NSTimeInterval _fxNext;     // when the Drippy effect sound is next due
    NSTimeInterval _dripNext;   // when the Drippy's next drip is due
    int _dripBase, _dripCount;  // the drip scripts the press chose (Icons.MHK 3200 + ..., by the brush size)
    NSMutableArray *_drips;     // the drips running down: player, frame, due, point
    NSTimer *_dripTimer;
    int _customPadSizes[3][2];
    uint8_t *_blurPads[3];            // the blur brush's pads (brushID 1001), loaded on first use
    int _blurPadSizes[3][2];
    BOOL _blurTried, _blurReady;
    uint8_t *_brushLoad;        // the paint brush's load (RRealBrush's smear), one colour per pad pixel, filled at each press
    int _brushLoadW, _brushLoadH;
    BOOL _brushLoadFilled;
    uint8_t *_smearCarry;       // the smear brush's carried paint, kept through the stroke (NULL between strokes)
    int _smearPen, _smearLeft, _smearTop;
    long _smearX, _smearY;      // where the last segment ended (top-down bitmap pixels)
    uint8_t *_extPads[3], *_extGlints[3];   // the extrusion brush's pads (brushID 1013 + size) and glint pads (1028 + size)
    int _extPadSizes[3][2], _extGlintSizes[3][2];
    BOOL _extTried, _extReady;
    CGPoint _customLast;
    CGImageRef _bricks[7];   // RBricks: the six 40 x 20 brick bitmaps (tBMP 3613...3618 of en.lproj/Data/Tools/Icons.MHK)
    CGPoint _brickOrigin, _brickLast;
    BOOL _bricksLoaded;
    BOOL _logsLoaded;
    CGImageRef _cutImage;   // the piece the cut tools lifted out of the picture (or pasted), floating over it until it is laid down
    CGRect _cutRect;        // where it floats, in bitmap pixels (origin bottom left); empty while it has no place (held for a click)
    BOOL _cutMoving;        // a press on the piece is dragging it
    CGPoint _cutGrab;       // the press's offset from the piece's origin
    int _cutHandle;         // a sticker's corner handle being dragged (1 to 4), 0 none
    NSData *_cutPath;       // the floating sticker's animation path: KPPathPoint offsets from where it rests, with their times
    BOOL _cutLoop;          // its Loop Path button is on: Play runs the path again and again
    BOOL _pathMode, _pathRecording;     // the Path Animation button was pressed; a drag of the sticker is drawing its path
    NSMutableData *_pathDraft;
    NSDate *_pathStart;
    NSDate *_playStart;
    CGPoint _pathOrigin;
    CGRect _cutHandleStart; // the sticker's rect when that drag began
    uint8_t *_transitionSnapshot;
    NSTimer *_transitionTimer;
    RParticleSystem _particles;
    BOOL _particlesLive, _particleEmitting;
    NSTimer *_particleTimer;
    KPEnginePage _lingerPage;     // KP3D_ENGINE=1: the timer tool that keeps the particles / touchless brush going after the release
    BOOL _lingerLive;
    NSUInteger _threeDFrame;
    BOOL _exportReducedSize;
    NSUInteger _changeCount;
    BOOL _threeDGlasses;
    NSInteger _toonDragIndex;       // the placed toon being dragged (valid while _toonDragging)
    NSPoint _toonDragOffset;
    BOOL _toonDragging;
    NSCursor *_cursorBeforeSticker; // the tool's cursor while the sticker's hand (stickerCursor) shows over a floating sticker
    NSCursor *_cursorBeforeGrab;    // the tool's cursor while the grab hand (grabCursor) shows over a dragged placed object
    NSTimer *_threeDTimer;
    NSMutableArray<NSDictionary *> *_threeDObjects;   // @"data", @"point"
    NSMutableArray<NSDictionary *> *_soundObjects;     // @"pcm" (int16 samples), @"rate"
    KPSoundPlayer *_soundPlayer;
    NSMutableArray<NSDictionary *> *_textObjects;      // settled texts: @"bytes", @"style", @"box"
    NSMutableArray<NSDictionary *> *_undoStack, *_redoStack;   // whole-painting snapshots (@"paint" bytes, @"objects" the text list), oldest first
    uint8_t *_textSnapshot;       // the picture as it was before the text being edited went down (NULL when none is being edited)
    QDTERec *_te;                 // the text being edited (QDTextEdit, the shim of the original's TextEdit), drawn offscreen into _tePix
    QDPixMap _tePix;
    QDGrafPort _tePort;
    NSPoint _trailFrom, _trailTo;   // the segment the path tool's next step lays (view points, so the engine's integer vertices cost no precision)
    BOOL _trailPending;
    KPEnginePage _transitionPage; // KP3D_ENGINE=1: the transition's frames come from a timer tool of the page
    BOOL _transitionPageLive;
    NSDate *_transitionStart;
    NSTimeInterval _transitionSeconds;
    KPTransition _transitionKind;
    KPEnginePage _enginePage;   // KP3D_ENGINE=1: plain real brushes run on the reconstructed engine path (see engineStrokeFromBitmapPoint:)
    BOOL _engineStroke;
    NSPoint _engineDragEnd;   // the release point of a drag-box tool, for its commit
    int _engineX, _engineY;
    CGImageRef _patternTile;   // the Pattern tool's tile (RPatternFill), NULL for the shell's stripes
    CGImageRef _patternSource; // the tile as read (white kept), for a click's flood
    BOOL _patternGrey;         // a one-colour pattern (tBMP 20500 on): laid in the brush colour
    KPGradient _gradient;   // the picked gradient of the Gradient tool, when _gradientReady
    BOOL _gradientReady;
    uint8_t *_texture;
    int _textureWidth, _textureHeight;
    NSTimer *_touchlessTimer;
    CGPoint _touchlessPos, _touchlessVel, _touchlessAnchor;
    int _touchlessFrames;
    int _curvePhase;
    CGPoint _curveStart, _curveEnd;
    CGPoint _madonnaOrigin;
    CGFloat _madonnaColors[4][3];
    uint8_t *_madonnaBase;        // the picture as the Madonna's press found it: each move redraws the pyramid over it
    int _abcIndex;
    CGPoint _abcLast;
    CGFloat _abcAdvance;
    int _dotNumber;
    CGPoint _dotLast;
    BOOL _dotReady;                // RDotToDot + 0x32: the pointer has moved since the last dot, so the next timed stamp lays one
    NSMutableArray *_dotPoints;    // the dots of this drag (bitmap points): joined by a line over the view while the button is down
    NSTimeInterval _polyVertexTime;   // RPoly + 0x10d4: when the last corner went down
    NSMutableArray *_polyPoints;   // RPoly's vertex list (FUN_00141cc8: at most 1000 points)
    CGImageRef _windowImage, _roofImage;   // RWindow tBMP 3605 (613 x 613 frame), RRoof tBMP 3300 (64 x 32 tile)
    BOOL _frameImagesLoaded;
    CGImageRef _doors[5];   // RDoor tBMP 3600/3601, RDoorPlain tBMP 3602...3604
    BOOL _doorsLoaded;
    CGImageRef _logs[7];   // RLog: the seven 40 x 20 log bitmaps (tBMP 3606...3612)
    CGPoint _mirrorCentre;   // R8WayMirror: the point of the first click
    CGPoint _scratchLast;   // RScratchyPen: the previous (jittered) pen position
}
@synthesize toolCursor, eyeDropperHandler, grabCursor, stickerCursor;
- (NSDate *)playStart { return _playStart; }
- (void)setPlayStart:(NSDate *)d { [_playStart release]; _playStart = [d retain]; [self setNeedsDisplay:YES]; }

- (void)setToolCursor:(NSCursor *)c
{
    if (c == toolCursor) return;
    [toolCursor release];
    toolCursor = [c retain];
    [self.window invalidateCursorRectsForView:self];
}

- (void)resetCursorRects { if (toolCursor) [self addCursorRect:self.bounds cursor:toolCursor]; }

- (id)initWithFrame:(NSRect)frame size:(NSSize)pixelSize
{
    self = [super initWithFrame:frame];
    if (!self)
        return nil;
    _pixelSize = pixelSize;
    _voiceLevel = -1;
    _voicePitchBin = -1;
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    _paint = CGBitmapContextCreate(NULL, (size_t)pixelSize.width, (size_t)pixelSize.height, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    CGContextSetLineCap(_paint, kCGLineCapRound);
    CGContextSetLineJoin(_paint, kCGLineJoinRound);
    _tool = KPToolBrush;
    _color = [[NSColor colorWithCalibratedRed:0.9 green:0.1 blue:0.1 alpha:1] retain];
    _brushSize = 12;
    _polyVertexInterval = 1.0;
    return self;
}

- (void)dealloc
{
    [_toonsMovableHandler release];
    [_textChangeHandler release];
    _textChangeHandler = nil;      // the text settled below is the window's going away, not news
    [_pasteboard release];
    [self endEffectStroke];
    [self endEngineStroke];
    [self endTextEdit];
    [_toolSound release];
    [_textFontName release];
    if (_patternTile) CGImageRelease(_patternTile);
    for (int i = 0; i < 3; i++) { free(_blurPads[i]); free(_extPads[i]); free(_extGlints[i]); }
    free(_smearCarry);
    free(_brushLoad);
    CGImageRelease(_stamp);
    [_stampCels release];
    if (_gradientBase) CGImageRelease(_gradientBase);
    [_timedToolTimer invalidate];
    [_dotPoints release];
    free(_dragBase);
    free(_madonnaBase);
    [_movieTimer invalidate];
    [_dripTimer invalidate];
    for (NSDictionary *d in _drips) MHKPlayerFree([d[@"player"] pointerValue]);
    [_drips release];
    for (NSMutableDictionary *effect in _movieEffects) MHKPlayerFree([effect[@"player"] pointerValue]);
    [_movieEffects release];
    [_movieVoices release];
    CGContextRelease(_paint);
    [_threeDTimer invalidate];
    [_threeDObjects release];
    [_stickerObjects release];
    [_cutPath release]; [_pathDraft release]; [_pathStart release]; [_playStart release];
    [_soundObjects release];
    [_soundPlayer release];
    [_textObjects release];
    [_undoStack release];
    [_redoStack release];
    [_color release];
    [_backgroundImage release];
    [grabCursor release];
    [stickerCursor release];
    [_cursorBeforeSticker release];
    [eyeDropperHandler release];
    [super dealloc];
}

- (BOOL)isFlipped
{
    return NO;
}

- (int)styleRunBeforeCaret
{
    return _te ? QDTERunAt(_te, _te->selEnd > 0 ? _te->selEnd - 1 : 0) : 0;
}

- (BOOL)editingBold { return _te && strstr(_te->runFonts[[self styleRunBeforeCaret]][0] ? _te->runFonts[[self styleRunBeforeCaret]] : _te->baseFont, "Bold") != NULL; }
- (BOOL)editingItalic
{
    if (!_te) return NO;
    const char *f = _te->runFonts[[self styleRunBeforeCaret]][0] ? _te->runFonts[[self styleRunBeforeCaret]] : _te->baseFont;
    return strstr(f, "Oblique") != NULL || strstr(f, "Italic") != NULL;
}
- (double)pageScale { return self.bounds.size.width > 0 ? _pixelSize.width / self.bounds.size.width : 1; }
- (double)textSize { return _te ? [self editingSize] : _nextTextSize > 0 ? _nextTextSize : MAX(_brushSize * 4, 12); }

- (double)editingSize
{
    if (!_te) return 0;
    double size = _te->runSizes[[self styleRunBeforeCaret]];
    return size > 0 ? size : _te->baseSize;
}

// Applies a change to the style of the selection (all the text when nothing is selected), run by run: bold and italic are the
// Helvetica variants Helvetica-Bold, -Oblique and -BoldOblique; the size steps by `sizeStep` points (never below 8).
- (void)changeTextStyleBold:(int)bold italic:(int)italic sizeStep:(double)sizeStep
{
    if (!_te) return;
    int from = _te->selStart, to = _te->selEnd;
    if (from == to) { from = 0; to = _te->length; }
    if (from >= to) return;
    // collect the pieces first: setting a run's style splits the runs under the loop
    int count = 0;
    int starts[64], ends[64];
    char fonts[64][64];
    double sizes[64];
    for (int run = QDTERunAt(_te, from); run < _te->runCount && _te->runStarts[run] < to && count < 64; run++) {
        int a = MAX(from, _te->runStarts[run]);
        int b = MIN(to, run + 1 < _te->runCount ? _te->runStarts[run + 1] : _te->length);
        if (b <= a) continue;
        const char *font = _te->runFonts[run][0] ? _te->runFonts[run] : _te->baseFont;
        BOOL isBold = strstr(font, "Bold") != NULL, isItalic = strstr(font, "Oblique") != NULL || strstr(font, "Italic") != NULL;
        if (bold) isBold = !isBold;
        if (italic) isItalic = !isItalic;
        snprintf(fonts[count], 64, "Helvetica%s%s%s", (isBold || isItalic) ? "-" : "", isBold ? "Bold" : "", isItalic ? "Oblique" : "");
        double size = _te->runSizes[run] > 0 ? _te->runSizes[run] : _te->baseSize;
        sizes[count] = MAX(size + sizeStep, 8);
        starts[count] = a;
        ends[count] = b;
        count++;
    }
    for (int i = 0; i < count; i++) QDTESetRunStyle(_te, starts[i], ends[i], fonts[i], sizes[i]);
    [self drawTextBuffer];
}

// Changes the family of the selection (all the text when nothing is selected) to Helvetica, Times or Courier, run by run, keeping each run's bold,
// italic and size: `family` counts 0 Helvetica, 1 Times, 2 Courier (taken modulo 3).
- (void)changeTextFamily:(int)family
{
    if (!_te) return;
    family = ((family % 3) + 3) % 3;
    int from = _te->selStart, to = _te->selEnd;
    if (from == to) { from = 0; to = _te->length; }
    if (from >= to) return;
    int count = 0;
    int starts[64], ends[64];
    char fonts[64][64];
    double sizes[64];
    for (int run = QDTERunAt(_te, from); run < _te->runCount && _te->runStarts[run] < to && count < 64; run++) {
        int a = MAX(from, _te->runStarts[run]);
        int b = MIN(to, run + 1 < _te->runCount ? _te->runStarts[run + 1] : _te->length);
        if (b <= a) continue;
        const char *font = _te->runFonts[run][0] ? _te->runFonts[run] : _te->baseFont;
        BOOL isBold = strstr(font, "Bold") != NULL, isItalic = strstr(font, "Oblique") != NULL || strstr(font, "Italic") != NULL;
        if (family == 1) snprintf(fonts[count], 64, "Times-%s", isBold && isItalic ? "BoldItalic" : isBold ? "Bold" : isItalic ? "Italic" : "Roman");
        else snprintf(fonts[count], 64, "%s%s%s%s", family == 2 ? "Courier" : "Helvetica", (isBold || isItalic) ? "-" : "", isBold ? "Bold" : "", isItalic ? "Oblique" : "");
        sizes[count] = _te->runSizes[run] > 0 ? _te->runSizes[run] : _te->baseSize;
        starts[count] = a;
        ends[count] = b;
        count++;
    }
    for (int i = 0; i < count; i++) QDTESetRunStyle(_te, starts[i], ends[i], fonts[i], sizes[i]);
    [self drawTextBuffer];
}

// The font of the selection (all the text when nothing is selected) and of the text boxes made after, by PostScript name; each run keeps its size.
- (void)setTextFontName:(NSString *)name
{
    [_textFontName release];
    _textFontName = [name copy];
    if (!_te || !name) return;
    int from = _te->selStart, to = _te->selEnd;
    if (from == to) { from = 0; to = _te->length; }
    if (from >= to) { QDTESetStyle(_te, [name UTF8String], _te->runSizes[0] > 0 ? _te->runSizes[0] : _te->baseSize); [self drawTextBuffer]; return; }
    int count = 0, starts[64], ends[64];
    double sizes[64];
    for (int run = QDTERunAt(_te, from); run < _te->runCount && _te->runStarts[run] < to && count < 64; run++) {
        int a = MAX(from, _te->runStarts[run]);
        int b = MIN(to, run + 1 < _te->runCount ? _te->runStarts[run + 1] : _te->length);
        if (b <= a) continue;
        sizes[count] = _te->runSizes[run] > 0 ? _te->runSizes[run] : _te->baseSize;
        starts[count] = a;
        ends[count] = b;
        count++;
    }
    for (int i = 0; i < count; i++) QDTESetRunStyle(_te, starts[i], ends[i], [name UTF8String], sizes[i]);
    [self drawTextBuffer];
}

- (NSString *)textFontName { return _textFontName; }

// Underline on or off for the selection (all the text when nothing is selected): off when every run of it is underlined already. The runs'
// other face bits and colours stay.
- (void)toggleTextUnderline
{
    if (!_te) return;
    int from = _te->selStart, to = _te->selEnd;
    if (from == to) { from = 0; to = _te->length; }
    if (from >= to) return;
    int count = 0, starts[64], ends[64], faces[64];
    uint32_t colors[64];
    BOOL all = YES;
    for (int run = QDTERunAt(_te, from); run < _te->runCount && _te->runStarts[run] < to && count < 64; run++) {
        int a = MAX(from, _te->runStarts[run]);
        int b = MIN(to, run + 1 < _te->runCount ? _te->runStarts[run + 1] : _te->length);
        if (b <= a) continue;
        if (!(_te->runFaces[run] & 4)) all = NO;
        starts[count] = a; ends[count] = b; faces[count] = _te->runFaces[run]; colors[count] = _te->runColors[run];
        count++;
    }
    for (int i = 0; i < count; i++) QDTESetRunFace(_te, starts[i], ends[i], all ? (faces[i] & ~4) : (faces[i] | 4), colors[i]);
    [self drawTextBuffer];
}

// Left (0), centred (1) or right (2) lines in the text box.
- (void)setTextJustification:(int)just
{
    if (!_te) return;
    QDTESetJust(_te, just == 1 ? QDTEJustCenter : just == 2 ? QDTEJustRight : QDTEJustLeft);
    QDTECalText(_te);
    [self drawTextBuffer];
}

- (NSData *)editingStyleBlob
{
    size_t length = 0;
    uint8_t *bytes = QDTEGetStyleBlob(_te, &length);
    return bytes ? [NSData dataWithBytesNoCopy:bytes length:length freeWhenDone:YES] : nil;
}

- (BOOL)applyEditingStyleBlob:(NSData *)blob
{
    if (!_te || !blob || !QDTESetStyleBlob(_te, [blob bytes], [blob length])) return NO;
    [self drawTextBuffer];
    return YES;
}

- (NSString *)editingText
{
    if (!_te) return nil;
    return [[[NSString alloc] initWithBytes:_te->text length:(NSUInteger)_te->length encoding:NSMacOSRomanStringEncoding] autorelease];
}

- (void)endTextEdit
{
    if (_te) {
        if (_te->length > 0) {   // the settled text stays an object next to its pixels
            size_t styleLength = 0;
            uint8_t *style = QDTEGetStyleBlob(_te, &styleLength);
            NSRect box = NSMakeRect(_te->destRect.left, _te->destRect.top, _te->destRect.right - _te->destRect.left, QDTEGetHeight(_te));
            if (!_textObjects) _textObjects = [[NSMutableArray alloc] init];
            NSMutableDictionary *object = [NSMutableDictionary dictionaryWithDictionary:@{
                @"bytes": [NSData dataWithBytes:_te->text length:(NSUInteger)_te->length],
                @"style": style ? [NSData dataWithBytesNoCopy:style length:styleLength freeWhenDone:YES] : [NSData data],
                @"box": [NSValue valueWithRect:box]}];
            if (_textSnapshot) {   // the picture under the text and the colour it was laid in, so a click can take it back for editing
                object[@"under"] = [NSData dataWithBytes:_textSnapshot length:CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height];
                if (_color) object[@"color"] = _color;
            }
            [_textObjects addObject:object];
            for (NSInteger i = 0; i + 8 < (NSInteger)[_textObjects count]; i++) {   // only the newest 8 keep their picture (a full copy each)
                if (!_textObjects[(NSUInteger)i][@"under"]) continue;
                NSMutableDictionary *older = [NSMutableDictionary dictionaryWithDictionary:_textObjects[(NSUInteger)i]];
                [older removeObjectForKey:@"under"];
                _textObjects[(NSUInteger)i] = older;
            }
        }
        QDTEDispose(_te);
        _te = NULL;
        QDDisposePixMap(&_tePix);
    }
    free(_textSnapshot);   // after the object above took the picture under the text
    _textSnapshot = NULL;
    if (_textChangeHandler) _textChangeHandler();
}

// Opens the text record at a click (RText only posts the click, see mouseDown; the shell's frame is the QDTextEdit record): the box
// runs from the click to the right edge of the picture, the first line centred on the click, the size 4 times the brush size.
- (void)beginTextEditAt:(CGPoint)p string:(NSString *)string
{
    int w = (int)_pixelSize.width, h = (int)_pixelSize.height;
    QDRect bounds;
    QDSetRect(&bounds, 0, 0, (int16_t)w, (int16_t)h);
    if (!QDNewPixMap(&_tePix, &bounds)) return;
    QDOpenPort(&_tePort, &_tePix);
    double size = _nextTextSize > 0 ? _nextTextSize : MAX(_brushSize * 4, 12);
    QDTextSize(size);
    // the original's box runs across the page, a margin in from either edge, whatever the click's x; its first line sits on the click
    int margin = (int)lround(w * 0.025), left = margin, row = (int)(h - 1 - p.y);
    (void)p.x;
    QDRect dest;
    QDSetRect(&dest, (int16_t)left, (int16_t)row, (int16_t)(w - margin), (int16_t)(row + 1));
    _te = QDTENew(&_tePort, &dest);
    QDTESetStyle(_te, [_textFontName UTF8String], size);
    dest.top = (int16_t)(row - _te->lineHeight / 2);
    dest.bottom = (int16_t)(dest.top + 1);
    QDTESetDestRect(_te, &dest);
    NSData *data = [string dataUsingEncoding:NSMacOSRomanStringEncoding allowLossyConversion:YES];
    NSMutableData *z = [NSMutableData dataWithData:data];
    [z appendBytes:"" length:1];
    QDTESetText(_te, (const char *)[z bytes]);
}

// A click on a kept text (the newest one under the point that still has the picture under it) takes it back for editing: its object is
// removed, the picture under it is put back and the text opens in its box with its style runs and colour. Later strokes over the
// text go with the picture under it, so only the newest text is safe to re-edit.
- (BOOL)reeditTextObjectAtBitmapPoint:(CGPoint)p
{
    double row = _pixelSize.height - 1 - p.y;
    for (NSInteger i = (NSInteger)[_textObjects count] - 1; i >= 0; i--) {
        NSDictionary *object = _textObjects[(NSUInteger)i];
        NSRect box = [object[@"box"] rectValue];
        NSData *under = object[@"under"];
        if (!under || p.x < box.origin.x || p.x >= NSMaxX(box) || row < box.origin.y || row >= NSMaxY(box)) continue;
        size_t bytes = CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height;
        if ([under length] != bytes) continue;
        NSData *saved = [[object[@"bytes"] retain] autorelease];
        NSData *style = [[object[@"style"] retain] autorelease];
        NSColor *color = [[object[@"color"] retain] autorelease];
        [_textObjects removeObjectAtIndex:(NSUInteger)i];
        memcpy(CGBitmapContextGetData(_paint), [under bytes], bytes);
        _textSnapshot = malloc(bytes);
        if (_textSnapshot) memcpy(_textSnapshot, [under bytes], bytes);
        if (color) self.color = color;
        NSString *string = [[[NSString alloc] initWithData:saved encoding:NSMacOSRomanStringEncoding] autorelease];
        [self beginTextEditAt:CGPointMake(box.origin.x, _pixelSize.height - 1 - box.origin.y) string:string];
        if (_te) {
            QDRect dest = _te->destRect;
            dest.left = (int16_t)box.origin.x;
            dest.top = (int16_t)box.origin.y;
            QDTESetDestRect(_te, &dest);
            if ([style length]) QDTESetStyleBlob(_te, [style bytes], [style length]);
            _te->selStart = _te->selEnd = _te->length;
        }
        [self drawTextBuffer];
        [self setNeedsDisplay:YES];
        return YES;
    }
    return NO;
}

// Puts the text being edited down over the picture as it was before the edit began.
- (void)drawTextBuffer
{
    if (!_te) return;
    if (_textSnapshot) memcpy(CGBitmapContextGetData(_paint), _textSnapshot, CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height);
    QDEraseRect(&_tePort, &_tePix.bounds);
    int a = _te->selStart, b = _te->selEnd;
    _te->selStart = _te->selEnd = 0;   // the picture takes the letters, not the inverted selection
    QDTEUpdate(_te);
    _te->selStart = a;
    _te->selEnd = b;
    NSColor *rgbColor = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    uint8_t r = (uint8_t)lround([rgbColor redComponent] * 255), g = (uint8_t)lround([rgbColor greenComponent] * 255), bl = (uint8_t)lround([rgbColor blueComponent] * 255);
    uint8_t *pixels = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    int top = MAX(_te->destRect.top, 0), bottom = MIN(_te->destRect.top + QDTEGetHeight(_te) + QDFontDescent() + 2, (int)_pixelSize.height);
    int left = MAX(_te->destRect.left, 0), right = MIN((int)_te->destRect.right + 2, (int)_pixelSize.width);
    for (int y = top; y < bottom; y++)
        for (int x = left; x < right; x++) {
            if (*QDPixelAddr(&_tePix, (int16_t)x, (int16_t)y) == 0xffffffff) continue;
            uint8_t *px = pixels + (size_t)y * rowBytes + (size_t)x * 4;
            px[0] = r; px[1] = g; px[2] = bl; px[3] = 255;
        }
    [self setNeedsDisplay:YES];
    if (_textChangeHandler) _textChangeHandler();
}

// Typing: the Text tool edits the record it just opened (letters, Backspace, forward delete, the arrow keys; Return settles it);
// the ABC tool edits the string its letters are taken from.
- (void)keyDown:(NSEvent *)event
{
    [self postQDEvent:event];
    NSString *chars = [event characters];
    unichar k = [chars length] ? [chars characterAtIndex:0] : 0;
    if (_cutSticker && [self hasFloatingCutPiece] && !_te) {      // the chosen sticker: the arrows move it (Control farther), Delete takes it away (or, in Path Animation mode, its path)
        double step = MAX(1, round(_pixelSize.width / MAX(1, self.bounds.size.width))) * (([event modifierFlags] & NSEventModifierFlagControl) ? 10 : 1);
        CGPoint d = k == NSLeftArrowFunctionKey ? CGPointMake(-step, 0) : k == NSRightArrowFunctionKey ? CGPointMake(step, 0) : k == NSUpArrowFunctionKey ? CGPointMake(0, step) : k == NSDownArrowFunctionKey ? CGPointMake(0, -step) : CGPointZero;
        if (d.x || d.y) { _cutRect.origin.x += d.x; _cutRect.origin.y += d.y; [self setNeedsDisplay:YES]; return; }
        if (k == 0x7f || k == NSDeleteFunctionKey || k == NSBackspaceCharacter) {
            if (_pathMode) { [_cutPath release]; _cutPath = nil; _pathMode = NO; }
            else [self discardCutPiece];
            [self setNeedsDisplay:YES];
            return;
        }
    }
    BOOL editingText = _tool == KPToolText && _te;
    if (!editingText && _tool != KPToolABC) { [super keyDown:event]; return; }
    if (editingText && k == 27) {   // Escape takes the text back
        if (_textSnapshot) memcpy(CGBitmapContextGetData(_paint), _textSnapshot, CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height);
        _te->length = 0;   // taken back: not kept as an object
        [self endTextEdit];
        [self setNeedsDisplay:YES];
        return;
    }
    if (editingText && (k == '\r' || k == '\n' || k == 3)) { [self endTextEdit]; return; }
    if (editingText && ([event modifierFlags] & NSEventModifierFlagCommand)) {
        NSString *plain = [[event charactersIgnoringModifiers] lowercaseString];
        if ([plain isEqualToString:@"b"]) { [self changeTextStyleBold:1 italic:0 sizeStep:0]; return; }
        if ([plain isEqualToString:@"i"]) { [self changeTextStyleBold:0 italic:1 sizeStep:0]; return; }
        if ([plain isEqualToString:@"+"] || [plain isEqualToString:@"="]) { [self changeTextStyleBold:0 italic:0 sizeStep:4]; return; }
        if ([plain isEqualToString:@"-"]) { [self changeTextStyleBold:0 italic:0 sizeStep:-4]; return; }
        if ([plain isEqualToString:@"a"]) { QDTESetSelect(_te, 0, _te->length); return; }
    }
    if (editingText) {
        char control = 0;
        switch (k) {
        case 0x7f: case 8: control = 8; break;
        case NSDeleteFunctionKey: control = 127; break;
        case NSLeftArrowFunctionKey: control = 28; break;
        case NSRightArrowFunctionKey: control = 29; break;
        case NSUpArrowFunctionKey: control = 30; break;
        case NSDownArrowFunctionKey: control = 31; break;
        }
        if (control) {
            QDTEKey(_te, control);
        } else if ([chars length] && [chars rangeOfCharacterFromSet:[NSCharacterSet controlCharacterSet]].location == NSNotFound) {
            NSData *data = [chars dataUsingEncoding:NSMacOSRomanStringEncoding allowLossyConversion:YES];
            QDTEInsert(_te, (const char *)[data bytes], (int)[data length]);
        } else {
            return;
        }
        [self drawTextBuffer];
        return;
    }
    NSMutableString *target = [[(self.abcText ?: @"") mutableCopy] autorelease];
    if (k == 0x7f || k == 8) {
        if ([target length]) [target deleteCharactersInRange:NSMakeRange([target length] - 1, 1)];
    } else if ([chars length] && [chars rangeOfCharacterFromSet:[NSCharacterSet controlCharacterSet]].location == NSNotFound) {
        [target appendString:chars];
    } else {
        return;
    }
    self.abcText = target;
}

- (NSDictionary *)paintSnapshot
{
    NSData *paint = [NSData dataWithBytes:CGBitmapContextGetData(_paint) length:CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height];
    return @{@"paint": paint, @"objects": [[_textObjects copy] autorelease] ?: @[], @"sounds": [[_soundObjects copy] autorelease] ?: @[], @"threeD": [[_threeDObjects copy] autorelease] ?: @[], @"stickers": [[_stickerObjects copy] autorelease] ?: @[]};
}

- (void)restorePaint:(NSDictionary *)snapshot
{
    NSData *paint = snapshot[@"paint"];
    memcpy(CGBitmapContextGetData(_paint), [paint bytes], MIN([paint length], CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height));
    [_textObjects release];
    _textObjects = [snapshot[@"objects"] count] ? [snapshot[@"objects"] mutableCopy] : nil;
    [_soundObjects release];
    _soundObjects = [snapshot[@"sounds"] count] ? [snapshot[@"sounds"] mutableCopy] : nil;
    [_threeDObjects release];
    _threeDObjects = [snapshot[@"threeD"] count] ? [snapshot[@"threeD"] mutableCopy] : nil;
    [_stickerObjects release];
    _stickerObjects = [snapshot[@"stickers"] count] ? [snapshot[@"stickers"] mutableCopy] : nil;
    [self updateThreeDTimer];
    [self setNeedsDisplay:YES];
}

- (NSUInteger)changeCount { return _changeCount; }

- (void)beginUndoStep
{
    _changeCount++;
    if (!_undoStack) { _undoStack = [[NSMutableArray alloc] init]; _redoStack = [[NSMutableArray alloc] init]; }
    [_undoStack addObject:[self paintSnapshot]];
    if ([_undoStack count] > 20) [_undoStack removeObjectAtIndex:0];
    [_redoStack removeAllObjects];
}

- (BOOL)canUndo { return [_undoStack count] > 0; }
- (BOOL)canRedo { return [_redoStack count] > 0; }

- (BOOL)undo
{
    if (![_undoStack count]) return NO;
    [self endTextEdit];
    [self discardCutPiece];      // the picture comes back as it was, the piece in it or not yet cut
    _changeCount++;
    [_redoStack addObject:[self paintSnapshot]];
    [self restorePaint:[_undoStack lastObject]];
    [_undoStack removeLastObject];
    return YES;
}

- (BOOL)redo
{
    if (![_redoStack count]) return NO;
    [self endTextEdit];
    [self discardCutPiece];      // the picture comes back as it was, the piece in it or not yet cut
    _changeCount++;
    [_undoStack addObject:[self paintSnapshot]];
    [self restorePaint:[_redoStack lastObject]];
    [_redoStack removeLastObject];
    return YES;
}

- (NSUInteger)threeDObjectCount { return [_threeDObjects count]; }
- (NSUInteger)threeDFrame { return _threeDFrame; }
- (BOOL)exportReducedSize { return _exportReducedSize; }
- (void)setExportReducedSize:(BOOL)on { _exportReducedSize = on; }
- (BOOL)threeDGlasses { return _threeDGlasses; }
- (void)setThreeDGlasses:(BOOL)on { _threeDGlasses = on; [self setNeedsDisplay:YES]; }

// The picture of a toon's frame to show: the first one, or with the glasses on and two pictures, the red and cyan combination of both.
static CGImageRef KPToonFrameImage(MHK3DA *toon, size_t frame, BOOL glasses)
{
    CGImageRef left = MHK3DACreateImage(toon, frame, 0);
    if (!glasses || !left || MHK3DAPictureCount(toon) < 2) return left;
    CGImageRef right = MHK3DACreateImage(toon, frame, 1);
    if (!right) return left;
    size_t w = CGImageGetWidth(left), h = CGImageGetHeight(left);
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef a = CGBitmapContextCreate(NULL, w, h, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
    CGContextRef b = CGBitmapContextCreate(NULL, w, h, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    CGImageRef out = NULL;
    if (a && b) {
        CGContextDrawImage(a, CGRectMake(0, 0, w, h), left);
        CGContextDrawImage(b, CGRectMake(0, 0, w, h), right);
        uint8_t *pa = CGBitmapContextGetData(a), *pb = CGBitmapContextGetData(b);
        size_t rowA = CGBitmapContextGetBytesPerRow(a), rowB = CGBitmapContextGetBytesPerRow(b);
        for (size_t y = 0; y < h; y++)
            for (size_t x = 0; x < w; x++) {
                uint8_t *l = pa + y * rowA + x * 4, *r = pb + y * rowB + x * 4;
                l[1] = r[1];                                   // green and blue from the other eye
                l[2] = r[2];
                if (r[3] > l[3]) l[3] = r[3];
            }
        out = CGBitmapContextCreateImage(a);
    }
    if (a) CGContextRelease(a);
    if (b) CGContextRelease(b);
    CGImageRelease(left);
    CGImageRelease(right);
    return out;
}

- (NSInteger)threeDObjectIndexAtPoint:(NSPoint)p
{
    for (NSInteger i = (NSInteger)[_threeDObjects count] - 1; i >= 0; i--) {
        NSData *data = _threeDObjects[(NSUInteger)i][@"data"];
        MHK3DA *toon = MHK3DACreate([data bytes], [data length]);
        CGImageRef image = toon && MHK3DAFrameCount(toon) ? MHK3DACreateImage(toon, _threeDFrame % MHK3DAFrameCount(toon), 0) : NULL;
        MHK3DAFree(toon);
        if (!image) continue;
        size_t w = CGImageGetWidth(image), h = CGImageGetHeight(image);
        NSPoint at = [_threeDObjects[(NSUInteger)i][@"point"] pointValue];
        double scale = [self threeDObjectScaleAtIndex:(NSUInteger)i];
        double dx = (p.x - at.x) / scale + w / 2.0, dy = (p.y - at.y) / scale + h / 2.0;   // the picture's own pixel, top-left origin
        BOOL hit = NO;
        if (dx >= 0 && dy >= 0 && dx < (double)w && dy < (double)h) {   // a transparent pixel is not a hit: read its alpha through a 1 x 1 context
            uint8_t px[4] = {0, 0, 0, 0};
            CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
            CGContextRef one = CGBitmapContextCreate(px, 1, 1, 8, 4, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGColorSpaceRelease(space);
            CGContextDrawImage(one, CGRectMake(-floor(dx), -((double)h - 1 - floor(dy)), (double)w, (double)h), image);
            CGContextRelease(one);
            hit = px[3] > 8;
        }
        CGImageRelease(image);
        if (hit) return i;
    }
    return -1;
}

- (NSPoint)threeDPointForViewPoint:(NSPoint)viewPoint
{
    CGPoint b = [self bitmapPoint:viewPoint];
    return NSMakePoint(b.x, _pixelSize.height - b.y);
}

- (BOOL)moveThreeDObjectAtIndex:(NSUInteger)i toPoint:(NSPoint)point
{
    if (i >= [_threeDObjects count]) return NO;
    [self beginUndoStep];
    [self setThreeDObjectPointAtIndex:i toPoint:point];
    return YES;
}

- (void)setThreeDObjectPointAtIndex:(NSUInteger)i toPoint:(NSPoint)point
{
    NSMutableDictionary *object = [NSMutableDictionary dictionaryWithDictionary:_threeDObjects[i]];
    object[@"point"] = [NSValue valueWithPoint:point];
    _threeDObjects[i] = object;
    [self setNeedsDisplay:YES];
}

- (BOOL)removeSoundObjectAtIndex:(NSUInteger)i
{
    if (i >= [_soundObjects count]) return NO;
    [self beginUndoStep];
    [_soundObjects removeObjectAtIndex:i];
    return YES;
}

// The floating piece goes down where it floats (into the picture) and is let go.
- (void)dropCutPiece
{
    if (!_cutImage) return;
    if (!CGRectIsEmpty(_cutRect) && _cutSticker) {      // a sticker stays an object over the picture, as the original's: the hand can take it up again
        if (!_stickerObjects) _stickerObjects = [[NSMutableArray alloc] init];
        NSMutableDictionary *o = [NSMutableDictionary dictionaryWithObjectsAndKeys:(id)_cutImage, @"image", [NSValue valueWithRect:NSRectFromCGRect(_cutRect)], @"rect", @(_cutLoop), @"loop", nil];
        if ([_cutPath length]) o[@"path"] = _cutPath;
        [_stickerObjects addObject:o];
        [[self toolSound] playStartOf:@"CutShapeEndSnd"];
    } else if (!CGRectIsEmpty(_cutRect)) {
        CGContextDrawImage(_paint, _cutRect, _cutImage);
        [[self toolSound] playStartOf:@"CutShapeEndSnd"];     // the piece is put down
    }
    CGImageRelease(_cutImage);
    _cutImage = NULL;
    _cutRect = CGRectZero;
    if (_cutMoving) [[self toolSound] stopStartLoop];
    _cutMoving = NO;
    _cutSticker = NO;
    [self restoreToolCursorAfterSticker];
    [self setNeedsDisplay:YES];
}

// While a sticker floats the pointer is the hand, not the tool in hand's cursor (a pencil or a brush says nothing about the sticker); it
// goes back to the tool's when the sticker is set down. A tool chosen meanwhile has set its own cursor, which stays.
- (void)showStickerCursor
{
    if (!stickerCursor || toolCursor == stickerCursor) return;
    [_cursorBeforeSticker release];
    _cursorBeforeSticker = [toolCursor retain];
    self.toolCursor = stickerCursor;
}
- (void)restoreToolCursorAfterSticker
{
    if (_cursorBeforeSticker && toolCursor == stickerCursor) self.toolCursor = _cursorBeforeSticker;
    [_cursorBeforeSticker release];
    _cursorBeforeSticker = nil;
}

// A sticker dragged off the tray and let go over the page: it floats there at its own size (the image is drawn at twice its size, as the
// page's pixels are), centred on the pointer, to be dragged into place; a press off it puts it down into the picture.
- (void)floatSticker:(CGImageRef)image centredAt:(NSPoint)viewPoint
{
    if (!image) return;
    [self dropCutPiece];
    [self beginUndoStep];
    [self endTextEdit];
    CGPoint b = [self bitmapPoint:viewPoint];
    CGFloat w = CGImageGetWidth(image), h = CGImageGetHeight(image);
    [self floatCutPiece:image inRect:CGRectMake(round(b.x - w / 2), round(b.y - h / 2), w, h)];
    _cutSticker = YES;
    [self showStickerCursor];
    [[self toolSound] playStartOf:@"CutShapeEndSnd"];
}

- (CGFloat)pixelsPerPoint { return _pixelSize.width / MAX(1, self.bounds.size.width); }

// A piece lifted out of `box` (or pasted) floats where it is.
- (void)floatCutPiece:(CGImageRef)piece inRect:(CGRect)box
{
    if (_cutImage) CGImageRelease(_cutImage);
    _cutImage = CGImageRetain(piece);
    _cutRect = box;
    _cutMoving = NO;
    _cutSticker = NO;
    [_cutPath release]; _cutPath = nil;
    _cutLoop = NO; _pathMode = NO; _pathRecording = NO;
    [self setNeedsDisplay:YES];
}

- (BOOL)hasFloatingCutPiece { return _cutImage && !CGRectIsEmpty(_cutRect); }

- (NSUInteger)stickerObjectCount { return [_stickerObjects count]; }

// The topmost sticker object under a bitmap point, or -1.
- (NSInteger)stickerObjectAtBitmapPoint:(CGPoint)b
{
    for (NSInteger i = (NSInteger)[_stickerObjects count] - 1; i >= 0; i--)
        if (CGRectContainsPoint(NSRectToCGRect([_stickerObjects[(NSUInteger)i][@"rect"] rectValue]), b)) return i;
    return -1;
}

// A sticker object taken up again: it floats with its buttons, to be moved, sized, turned or flipped, and set down again.
- (void)liftStickerObject:(NSInteger)i
{
    if (i < 0 || i >= (NSInteger)[_stickerObjects count]) return;
    [self dropCutPiece];
    [self beginUndoStep];
    NSDictionary *o = [[_stickerObjects[(NSUInteger)i] retain] autorelease];
    [_stickerObjects removeObjectAtIndex:(NSUInteger)i];
    [self floatCutPiece:(CGImageRef)o[@"image"] inRect:NSRectToCGRect([o[@"rect"] rectValue])];
    _cutSticker = YES;
    [self showStickerCursor];
    [_cutPath release];
    _cutPath = [o[@"path"] retain];
    _cutLoop = [o[@"loop"] boolValue];
}

// The sticker objects painted into the picture (a cut or an effect over the picture works on what shows, stickers included).
- (void)bakeStickerObjects
{
    if (![_stickerObjects count]) return;
    for (NSDictionary *o in _stickerObjects) CGContextDrawImage(_paint, NSRectToCGRect([o[@"rect"] rectValue]), (CGImageRef)o[@"image"]);
    [_stickerObjects removeAllObjects];
    [self setNeedsDisplay:YES];
}

- (void)drawStickerObjectsIn:(CGContextRef)g scaleX:(double)sx y:(double)sy outlines:(BOOL)outlines
{
    for (NSDictionary *o in _stickerObjects) {
        CGRect r = NSRectToCGRect([o[@"rect"] rectValue]);
        if (_playStart && o[@"path"]) {      // Play: the sticker where its path has it by now
            CGPoint d = KPPathOffset(o[@"path"], [o[@"loop"] boolValue], -[_playStart timeIntervalSinceNow]);
            r.origin.x += d.x; r.origin.y += d.y;
        }
        CGRect v = CGRectMake(r.origin.x * sx, r.origin.y * sy, r.size.width * sx, r.size.height * sy);
        CGContextSetInterpolationQuality(g, kCGInterpolationHigh);
        CGContextDrawImage(g, v, (CGImageRef)o[@"image"]);
        if (outlines) {      // while a sticker is in hand the others show their boxes, as the original's do
            CGContextSaveGState(g);
            CGFloat dash[2] = {3, 3};
            CGContextSetLineDash(g, 0, dash, 2);
            CGContextSetLineWidth(g, 1);
            CGContextSetRGBStrokeColor(g, 0.1, 0.1, 0.1, 1);
            CGContextStrokeRect(g, CGRectInset(v, 0.5, 0.5));
            CGContextRestoreGState(g);
        }
    }
}

// A floating sticker's buttons, as the original frames a chosen sticker (the user guide's "Stickers Library"): a Scale handle off each corner (0 top
// left, 1 top right, 2 bottom left, 3 bottom right, their arrows along the diagonal), a pair centred above (4 Path Animation, 5 Loop Path) and a pair centred
// below (6 flip top to bottom, 7 flip left to right). In view points round `box`, the piece's rect in the view.
- (NSRect)stickerHandle:(int)i around:(NSRect)box
{
    CGFloat s = round(MAX(16, self.bounds.size.width * 0.034)), gap = round(s * 0.2);
    switch (i) {
        case 0: return NSMakeRect(NSMinX(box) - s - gap, NSMaxY(box) + gap, s, s);
        case 1: return NSMakeRect(NSMaxX(box) + gap, NSMaxY(box) + gap, s, s);
        case 2: return NSMakeRect(NSMinX(box) - s - gap, NSMinY(box) - s - gap, s, s);
        case 3: return NSMakeRect(NSMaxX(box) + gap, NSMinY(box) - s - gap, s, s);
        case 4: case 5: return NSMakeRect(round(NSMidX(box)) - s + (i - 4) * s, NSMaxY(box) + gap, s, s);
        default: return NSMakeRect(round(NSMidX(box)) - s + (i - 6) * s, NSMinY(box) - s - gap, s, s);
    }
}

- (NSRect)floatingPieceViewRect
{
    double sx = self.bounds.size.width / _pixelSize.width, sy = self.bounds.size.height / _pixelSize.height;
    return NSMakeRect(_cutRect.origin.x * sx, _cutRect.origin.y * sy, _cutRect.size.width * sx, _cutRect.size.height * sy);
}

- (int)stickerHandleAt:(NSPoint)viewPoint
{
    if (!_cutSticker || ![self hasFloatingCutPiece]) return -1;
    NSRect box = [self floatingPieceViewRect];
    for (int i = 0; i < 8; i++) if (NSPointInRect(viewPoint, [self stickerHandle:i around:box])) return i;
    return -1;
}

- (void)drawStickerHandlesAround:(NSRect)box
{
    NSData *path = _pathRecording ? _pathDraft : _cutPath;
    if ([path length] >= 2 * sizeof(KPPathPoint)) {      // the animation path, from the sticker's middle, as it is drawn and after
        const KPPathPoint *p = [path bytes];
        double sx = self.bounds.size.width / _pixelSize.width, sy = self.bounds.size.height / _pixelSize.height;
        CGPoint rest = _pathRecording ? _pathOrigin : _cutRect.origin;
        NSBezierPath *line = [NSBezierPath bezierPath];
        for (NSUInteger i = 0; i < [path length] / sizeof(KPPathPoint); i++) {
            NSPoint q = NSMakePoint((rest.x + p[i].dx + _cutRect.size.width / 2) * sx, (rest.y + p[i].dy + _cutRect.size.height / 2) * sy);
            if (i == 0) [line moveToPoint:q]; else [line lineToPoint:q];
        }
        [line setLineWidth:1];
        [[NSColor colorWithDeviceWhite:0.15 alpha:1] set];
        [line stroke];
    }
    NSBezierPath *outline = [NSBezierPath bezierPathWithRect:NSInsetRect(box, 0.5, 0.5)];
    CGFloat dash[2] = {3, 3};
    [outline setLineDash:dash count:2 phase:0];
    [outline setLineWidth:1];
    [[NSColor colorWithDeviceWhite:0.1 alpha:1] set];
    [outline stroke];
    for (int i = 0; i < 8; i++) KPDrawStickerButton([self stickerHandle:i around:box], i, (i == 4 && _pathMode) || (i == 5 && _cutLoop));      // Path Animation mode and Loop Path show pressed
}

// The floating sticker turned or mirrored in place: 5 a quarter turn clockwise, 6 top to bottom, 7 left to right.
- (void)transformFloatingSticker:(int)handle
{
    if (![self hasFloatingCutPiece]) return;
    size_t w = CGImageGetWidth(_cutImage), h = CGImageGetHeight(_cutImage);
    size_t ow = handle == 5 ? h : w, oh = handle == 5 ? w : h;
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef cx = CGBitmapContextCreate(NULL, ow, oh, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    if (!cx) return;
    if (handle == 5) { CGContextTranslateCTM(cx, 0, oh); CGContextRotateCTM(cx, -M_PI_2); }
    else if (handle == 6) { CGContextTranslateCTM(cx, 0, oh); CGContextScaleCTM(cx, 1, -1); }
    else { CGContextTranslateCTM(cx, ow, 0); CGContextScaleCTM(cx, -1, 1); }
    CGContextDrawImage(cx, CGRectMake(0, 0, w, h), _cutImage);
    CGImageRef turned = CGBitmapContextCreateImage(cx);
    CGContextRelease(cx);
    if (!turned) return;
    CGImageRelease(_cutImage);
    _cutImage = turned;
    if (handle == 5) {      // turned about its centre
        CGPoint c = CGPointMake(CGRectGetMidX(_cutRect), CGRectGetMidY(_cutRect));
        _cutRect = CGRectMake(round(c.x - _cutRect.size.height / 2), round(c.y - _cutRect.size.width / 2), _cutRect.size.height, _cutRect.size.width);
    }
    [[self toolSound] playStartOf:@"CutShapeEndSnd"];
    [self setNeedsDisplay:YES];
}

- (BOOL)makeStampFromCut
{
    if (!_cutImage) return NO;
    [self setStampImage:_cutImage];
    self.tool = KPToolStamp;
    return YES;
}

- (BOOL)copyCutPiece:(BOOL)drop
{
    if (!_cutImage) return NO;
    NSImage *image = [[[NSImage alloc] initWithCGImage:_cutImage size:NSZeroSize] autorelease];
    [(self.pasteboard ?: [NSPasteboard generalPasteboard]) clearContents];
    [(self.pasteboard ?: [NSPasteboard generalPasteboard]) writeObjects:@[image]];
    if (drop) { CGImageRelease(_cutImage); _cutImage = NULL; _cutRect = CGRectZero; _cutMoving = NO; _cutSticker = NO; [self restoreToolCursorAfterSticker]; [self setNeedsDisplay:YES]; }     // already out of the picture: cut is copy and let go
    return YES;
}

- (BOOL)pasteCutPiece
{
    NSImage *image = [[[NSImage alloc] initWithPasteboard:(self.pasteboard ?: [NSPasteboard generalPasteboard])] autorelease];
    CGImageRef cg = [image CGImageForProposedRect:NULL context:nil hints:nil];
    if (!cg) return NO;
    if (_tool != KPToolCutSquare && _tool != KPToolCutCircle && _tool != KPToolCutFree) self.tool = KPToolCutSquare;
    [self dropCutPiece];
    CGFloat w = CGImageGetWidth(cg), h = CGImageGetHeight(cg);
    [self floatCutPiece:cg inRect:CGRectMake(floor((_pixelSize.width - w) / 2), floor((_pixelSize.height - h) / 2), w, h)];     // floating in the middle of the page, to be dragged into place
    return YES;
}

- (BOOL)selectThreeDObjectStep:(int)step
{
    NSInteger n = (NSInteger)[_threeDObjects count];
    if (!n) return NO;
    _selectedThreeDObject = _selectedThreeDObject < 0 ? (step > 0 ? 0 : n - 1) : ((_selectedThreeDObject + step) % n + n) % n;
    [self setNeedsDisplay:YES];
    return YES;
}

- (BOOL)copyText:(BOOL)cut
{
    if (!_te || _te->selEnd <= _te->selStart) return NO;
    NSString *part = [[[NSString alloc] initWithBytes:_te->text + _te->selStart length:(NSUInteger)(_te->selEnd - _te->selStart) encoding:NSMacOSRomanStringEncoding] autorelease];
    [(self.pasteboard ?: [NSPasteboard generalPasteboard]) clearContents];
    [(self.pasteboard ?: [NSPasteboard generalPasteboard]) setString:part forType:NSPasteboardTypeString];
    if (cut) { QDTEDelete(_te); [self drawTextBuffer]; }
    return YES;
}

- (BOOL)pasteText
{
    NSString *text = [(self.pasteboard ?: [NSPasteboard generalPasteboard]) stringForType:NSPasteboardTypeString];
    if (!_te || !text.length) return NO;
    NSData *data = [text dataUsingEncoding:NSMacOSRomanStringEncoding allowLossyConversion:YES];
    QDTEInsert(_te, (const char *)[data bytes], (int)[data length]);
    [self drawTextBuffer];
    return YES;
}

- (NSString *)textToReadAloud
{
    if (_te && _te->length) return [self editingText];
    NSMutableArray *all = [NSMutableArray array];
    for (NSUInteger i = 0; i < self.textObjectCount; i++) [all addObject:[self textObjectTextAtIndex:i]];
    return [all count] ? [all componentsJoinedByString:@"\n"] : nil;
}

- (BOOL)reorderSelectedThreeDObject:(int)mode
{
    NSInteger from = _selectedThreeDObject, last = (NSInteger)[_threeDObjects count] - 1;
    if (from < 0 || from > last) return NO;
    NSInteger to = mode == 0 ? last : mode == 1 ? MIN(last, from + 1) : mode == 2 ? MAX(0, from - 1) : 0;
    if (to == from) return NO;
    [self beginUndoStep];
    NSDictionary *object = [[_threeDObjects[(NSUInteger)from] retain] autorelease];
    [_threeDObjects removeObjectAtIndex:(NSUInteger)from];
    [_threeDObjects insertObject:object atIndex:(NSUInteger)to];
    _selectedThreeDObject = to;
    [self setNeedsDisplay:YES];
    return YES;
}

- (BOOL)removeThreeDObjectAtIndex:(NSUInteger)i
{
    if (i >= [_threeDObjects count]) return NO;
    [self beginUndoStep];
    if (_selectedThreeDObject == (NSInteger)i) _selectedThreeDObject = -1;
    else if (_selectedThreeDObject > (NSInteger)i) _selectedThreeDObject--;
    [_threeDObjects removeObjectAtIndex:i];
    [self updateThreeDTimer];
    [self setNeedsDisplay:YES];
    return YES;
}

- (void)advanceThreeDFrame
{
    _threeDFrame++;
    if ([_threeDObjects count]) [self setNeedsDisplay:YES];
}

// The animation timer runs only while there are toons on the page.
- (void)updateThreeDTimer
{
    if ([_threeDObjects count] && !_threeDTimer) {
        _threeDTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 12 target:self selector:@selector(threeDTick:) userInfo:nil repeats:YES];
    } else if (![_threeDObjects count] && _threeDTimer) {
        [_threeDTimer invalidate];
        _threeDTimer = nil;
    }
}

- (void)threeDTick:(NSTimer *)timer { [self advanceThreeDFrame]; }

- (BOOL)addThreeDObject:(NSData *)data atPoint:(NSPoint)point { return [self addThreeDObject:data atPoint:point scale:1]; }

- (double)threeDObjectScaleAtIndex:(NSUInteger)i { return i < [_threeDObjects count] ? [_threeDObjects[i][@"scale"] doubleValue] ?: 1 : 1; }

- (BOOL)addThreeDObject:(NSData *)data atPoint:(NSPoint)point scale:(double)scale
{
    if (!data || [_threeDObjects count] >= 60000) return NO;
    NSData *copy = [[data copy] autorelease];
    MHK3DA *toon = MHK3DACreate([copy bytes], [copy length]);
    if (!toon) return NO;
    MHK3DAFree(toon);
    [self beginUndoStep];
    if (!_threeDObjects) _threeDObjects = [[NSMutableArray alloc] init];
    [_threeDObjects addObject:@{@"data": copy, @"point": [NSValue valueWithPoint:point], @"scale": @(MAX(0.1, MIN(10, scale)))}];
    _selectedThreeDObject = (NSInteger)[_threeDObjects count] - 1;
    [self updateThreeDTimer];
    [self setNeedsDisplay:YES];
    return YES;
}

- (NSData *)threeDObjectDataAtIndex:(NSUInteger)i { return i < [_threeDObjects count] ? _threeDObjects[i][@"data"] : nil; }
- (NSPoint)threeDObjectPointAtIndex:(NSUInteger)i { return i < [_threeDObjects count] ? [_threeDObjects[i][@"point"] pointValue] : NSZeroPoint; }
- (NSUInteger)threeDObjectFrameCountAtIndex:(NSUInteger)i
{
    if (i >= [_threeDObjects count]) return 0;
    NSData *data = _threeDObjects[i][@"data"];
    MHK3DA *toon = MHK3DACreate([data bytes], [data length]);
    NSUInteger frames = toon ? MHK3DAFrameCount(toon) : 0;
    MHK3DAFree(toon);
    return frames;
}

- (NSUInteger)soundObjectCount { return [_soundObjects count]; }

- (BOOL)addSoundSamples:(const int16_t *)samples count:(size_t)count rate:(unsigned)rate
{
    if (!samples || !count || !rate || rate > 0xffff || [_soundObjects count] >= 60000) return NO;
    [self beginUndoStep];
    if (!_soundObjects) _soundObjects = [[NSMutableArray alloc] init];
    [_soundObjects addObject:@{@"pcm": [NSData dataWithBytes:samples length:count * sizeof(int16_t)], @"rate": @(rate)}];
    return YES;
}

- (BOOL)addSoundFromFile:(NSString *)path
{
    if (!path) return NO;
    NSError *error = nil;
    AVAudioFile *file = [[[AVAudioFile alloc] initForReading:[NSURL fileURLWithPath:path] error:&error] autorelease];
    if (!file || file.length <= 0) return NO;
    unsigned rate = (unsigned)file.processingFormat.sampleRate;
    AVAudioFrameCount frames = (AVAudioFrameCount)MIN(file.length, (AVAudioFramePosition)rate * 300);
    AVAudioPCMBuffer *buffer = [[[AVAudioPCMBuffer alloc] initWithPCMFormat:file.processingFormat frameCapacity:frames] autorelease];
    if (!buffer || ![file readIntoBuffer:buffer frameCount:frames error:&error] || buffer.frameLength == 0 || !buffer.floatChannelData) return NO;
    NSUInteger channels = file.processingFormat.channelCount;
    NSMutableData *pcm = [NSMutableData dataWithLength:buffer.frameLength * sizeof(int16_t)];
    int16_t *out = [pcm mutableBytes];
    for (AVAudioFrameCount i = 0; i < buffer.frameLength; i++) {
        float sum = 0;
        for (NSUInteger ch = 0; ch < channels; ch++) sum += buffer.floatChannelData[ch][i];
        float v = sum / (float)channels;
        out[i] = (int16_t)lrintf(MAX(-1.0f, MIN(1.0f, v)) * 32767.0f);
    }
    return [self addSoundSamples:out count:buffer.frameLength rate:rate];
}

- (NSTimeInterval)soundObjectDurationAtIndex:(NSUInteger)i
{
    return i < [_soundObjects count] ? (NSTimeInterval)([_soundObjects[i][@"pcm"] length] / sizeof(int16_t)) / [_soundObjects[i][@"rate"] unsignedIntValue] : 0;
}
- (NSData *)soundObjectSamplesAtIndex:(NSUInteger)i { return i < [_soundObjects count] ? _soundObjects[i][@"pcm"] : nil; }
- (unsigned)soundObjectRateAtIndex:(NSUInteger)i { return i < [_soundObjects count] ? [_soundObjects[i][@"rate"] unsignedIntValue] : 0; }

- (NSTimeInterval)playSoundObjectAtIndex:(NSUInteger)i
{
    if (i >= [_soundObjects count]) return 0;
    if (!_soundPlayer) _soundPlayer = [[KPSoundPlayer alloc] init];
    NSData *pcm = _soundObjects[i][@"pcm"];
    return [_soundPlayer playSamples:[pcm bytes] count:[pcm length] / sizeof(int16_t) rate:[_soundObjects[i][@"rate"] unsignedIntValue]];
}

- (NSUInteger)textObjectCount { return [_textObjects count]; }
- (NSString *)textObjectTextAtIndex:(NSUInteger)i
{
    return i < [_textObjects count] ? [[[NSString alloc] initWithData:_textObjects[i][@"bytes"] encoding:NSMacOSRomanStringEncoding] autorelease] : nil;
}
- (NSData *)textObjectStyleBlobAtIndex:(NSUInteger)i { return i < [_textObjects count] ? _textObjects[i][@"style"] : nil; }
- (NSRect)textObjectBoxAtIndex:(NSUInteger)i { return i < [_textObjects count] ? [_textObjects[i][@"box"] rectValue] : NSZeroRect; }

// The page emptied by a screen transition (the Big Eraser's effects): the objects go at once, the paint as the transition takes it, with
// the effect's sound from the cfg.
- (void)clearWithTransition:(KPTransition)kind
{
    [self beginUndoStep];
    [self endTextEdit];
    [_textObjects removeAllObjects];
    [_soundObjects removeAllObjects];
    [_threeDObjects removeAllObjects];
    [_stickerObjects removeAllObjects];
    [self removeMovieObjects];
    [self updateThreeDTimer];
    [self discardCutPiece];
    NSString *section = [KPToolSound sectionForTransitionName:KPTransitionName(kind)];
    if (section && [[self toolSound] beginSection:section]) [[self toolSound] end];
    [self runTransition:kind duration:1.0];
}

- (void)clear
{
    [self beginUndoStep];
    [self endTextEdit];
    [_textObjects removeAllObjects];
    [_soundObjects removeAllObjects];
    [_threeDObjects removeAllObjects];
    [_stickerObjects removeAllObjects];
    [self removeMovieObjects];
    [self updateThreeDTimer];
    [self discardCutPiece];
    CGContextClearRect(_paint, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height));
    [self setNeedsDisplay:YES];
}

// The floating piece let go without being put down (Clear, undo and redo bring back pictures it does not belong to).
- (void)discardCutPiece
{
    [_cutPath release]; _cutPath = nil;
    _cutLoop = NO; _pathMode = NO; _pathRecording = NO;
    if (_cutImage) CGImageRelease(_cutImage);
    _cutImage = NULL;
    _cutRect = CGRectZero;
    _cutMoving = NO;
}

- (BOOL)savePictureToPath:(NSString *)path { return [self writePicture:path withToons:NO anaglyph:NO]; }
- (BOOL)exportPictureToPath:(NSString *)path anaglyph:(BOOL)anaglyph { return [self writePicture:path withToons:YES anaglyph:anaglyph]; }

// The painting flattened on white (a new image the caller releases), with the placed toons at their current frame when asked.
- (CGImageRef)flattenedPictureWithToons:(BOOL)withToons anaglyph:(BOOL)anaglyph
{
    size_t w = (size_t)_pixelSize.width, h = (size_t)_pixelSize.height;
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef flat = CGBitmapContextCreate(NULL, w, h, 8, 0, space, (CGBitmapInfo)kCGImageAlphaNoneSkipLast);
    CGColorSpaceRelease(space);
    if (!flat) return NULL;
    CGContextSetRGBFillColor(flat, 1, 1, 1, 1);
    CGContextFillRect(flat, CGRectMake(0, 0, w, h));
    if (_backgroundImage) {      // the background picture under the paint, as the page shows it (slides, exports and Flatten lost it before)
        NSGraphicsContext *saved = [NSGraphicsContext currentContext];
        [NSGraphicsContext setCurrentContext:[NSGraphicsContext graphicsContextWithCGContext:flat flipped:NO]];
        [_backgroundImage drawInRect:NSMakeRect(0, 0, w, h) fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:1.0];
        [NSGraphicsContext setCurrentContext:saved];
    }
    CGImageRef paint = CGBitmapContextCreateImage(_paint);
    CGContextDrawImage(flat, CGRectMake(0, 0, w, h), paint);
    CGImageRelease(paint);
    [self drawStickerObjectsIn:flat scaleX:1 y:1 outlines:NO];
    if ([self hasFloatingCutPiece]) CGContextDrawImage(flat, _cutRect, _cutImage);      // a floating piece is part of the page as it is seen
    for (NSDictionary *object in withToons ? _threeDObjects : nil) {   // the placed toons at bitmap scale: the point is the centre, origin top left
        NSData *data = object[@"data"];
        MHK3DA *toon = MHK3DACreate([data bytes], [data length]);
        CGImageRef toonImage = toon && MHK3DAFrameCount(toon) ? KPToonFrameImage(toon, _threeDFrame % MHK3DAFrameCount(toon), anaglyph) : NULL;
        if (toonImage) {
            NSPoint at = [object[@"point"] pointValue];
            double objectScale = [object[@"scale"] doubleValue] ?: 1;
            double tw = (double)CGImageGetWidth(toonImage) * objectScale, th = (double)CGImageGetHeight(toonImage) * objectScale;
            CGContextDrawImage(flat, CGRectMake(at.x - tw / 2, (double)h - at.y - th / 2, tw, th), toonImage);
            CGImageRelease(toonImage);
        }
        MHK3DAFree(toon);
    }
    CGImageRef flatImage = CGBitmapContextCreateImage(flat);
    CGContextRelease(flat);
    if (withToons && _exportReducedSize && flatImage) {   // the exports (those with toons) at half size
        size_t rw = MAX((size_t)2, w / 2), rh = MAX((size_t)2, h / 2);
        CGColorSpaceRef rs = CGColorSpaceCreateDeviceRGB();
        CGContextRef small = CGBitmapContextCreate(NULL, rw, rh, 8, 0, rs, (CGBitmapInfo)kCGImageAlphaNoneSkipLast);
        CGColorSpaceRelease(rs);
        if (small) {
            CGContextSetInterpolationQuality(small, kCGInterpolationHigh);
            CGContextDrawImage(small, CGRectMake(0, 0, rw, rh), flatImage);
            CGImageRelease(flatImage);
            flatImage = CGBitmapContextCreateImage(small);
            CGContextRelease(small);
        }
    }
    return flatImage;
}

// The sound objects played together from the start, each resampled to `rate` by linear interpolation and the sum clipped to 16 bits;
// an NSData of mono int16 samples as long as the longest sound (nil with no sound).
NSData *KPMixSounds(NSArray<NSDictionary *> *sounds, unsigned rate)
{
    size_t longest = 0;
    for (NSDictionary *s in sounds) {
        size_t n = [s[@"pcm"] length] / sizeof(int16_t);
        size_t out = (size_t)((double)n * rate / [s[@"rate"] unsignedIntValue]);
        if (out > longest) longest = out;
    }
    if (!longest) return nil;
    NSMutableData *mix = [NSMutableData dataWithLength:longest * sizeof(int16_t)];
    int16_t *m = [mix mutableBytes];
    for (NSDictionary *s in sounds) {
        const int16_t *in = [s[@"pcm"] bytes];
        size_t n = [s[@"pcm"] length] / sizeof(int16_t);
        double step = (double)[s[@"rate"] unsignedIntValue] / rate;
        for (size_t i = 0; i < longest; i++) {
            double at = (double)i * step;
            size_t k = (size_t)at;
            if (k >= n) break;
            double frac = at - (double)k, a = in[k], b = k + 1 < n ? in[k + 1] : in[k];
            int v = m[i] + (int)lrint(a + (b - a) * frac);
            m[i] = (int16_t)MAX(-32768, MIN(32767, v));
        }
    }
    return mix;
}

- (BOOL)exportMovieToPath:(NSString *)path frames:(int)frames anaglyph:(BOOL)anaglyph
{
    if (!path || frames < 1 || frames > 600 || ![_threeDObjects count]) return NO;
    int w = (int)(_exportReducedSize ? _pixelSize.width / 2 : _pixelSize.width) & ~1, h = (int)(_exportReducedSize ? _pixelSize.height / 2 : _pixelSize.height) & ~1;
    if (w < 2 || h < 2) return NO;
    QDRect bounds;
    QDSetRect(&bounds, 0, 0, (int16_t)w, (int16_t)h);
    QDGWorld *world = QDNewGWorld(&bounds);
    QDMovieWriter *writer = world ? QDMovieWriterNew([path fileSystemRepresentation], w, h) : NULL;
    BOOL ok = writer != NULL;
    NSString *soundFile = nil;
    if (ok && [_soundObjects count]) {   // the page's sounds mixed into one 44100 Hz track under the pictures (a temporary WAV for the writer)
        NSData *pcm = KPMixSounds(_soundObjects, 44100);
        soundFile = [NSTemporaryDirectory() stringByAppendingPathComponent:[NSString stringWithFormat:@"kp3d_movie_sound_%d.wav", (int)getpid()]];
        NSError *error = nil;
        AVAudioFormat *fmt = [[[AVAudioFormat alloc] initWithCommonFormat:AVAudioPCMFormatInt16 sampleRate:44100 channels:1 interleaved:YES] autorelease];
        AVAudioFile *file = [[AVAudioFile alloc] initForWriting:[NSURL fileURLWithPath:soundFile] settings:fmt.settings commonFormat:AVAudioPCMFormatInt16 interleaved:YES error:&error];
        AVAudioPCMBuffer *buffer = fmt ? [[[AVAudioPCMBuffer alloc] initWithPCMFormat:fmt frameCapacity:(AVAudioFrameCount)([pcm length] / sizeof(int16_t))] autorelease] : nil;
        if (file && buffer) {
            buffer.frameLength = buffer.frameCapacity;
            memcpy(buffer.int16ChannelData[0], [pcm bytes], [pcm length]);
            [file writeFromBuffer:buffer error:&error];
        }
        [file release];   // released, so the file is closed and complete before the writer reads it
        if (QDMovieWriterSetSoundFile(writer, [soundFile fileSystemRepresentation]) != QDMovieNoErr) { [[NSFileManager defaultManager] removeItemAtPath:soundFile error:nil]; soundFile = nil; }
    }
    NSUInteger savedFrame = _threeDFrame;
    for (int i = 0; ok && i < frames; i++) {
        _threeDFrame = savedFrame + (NSUInteger)i;
        CGImageRef image = [self flattenedPictureWithToons:YES anaglyph:anaglyph];
        QDPixMap *pm = QDGetGWorldPixMap(world);
        CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
        CGContextRef cx = image ? CGBitmapContextCreate(pm->pixels, (size_t)w, (size_t)h, 8, (size_t)pm->rowWords * 4, space, kCGBitmapByteOrder32Little | kCGImageAlphaPremultipliedFirst) : NULL;
        CGColorSpaceRelease(space);
        if (cx) {   // the picture's top rows go to the map's first rows: draw it with its own height so only a odd last row is cut
            CGContextDrawImage(cx, CGRectMake(0, (double)h - (double)CGImageGetHeight(image), (double)CGImageGetWidth(image), (double)CGImageGetHeight(image)), image);
            CGContextRelease(cx);
        }
        ok = cx != NULL && QDMovieWriterAddFrame(writer, world, 50) == QDMovieNoErr;   // 600 / 12 ticks
        if (image) CGImageRelease(image);
    }
    _threeDFrame = savedFrame;
    if (writer) ok = (QDMovieWriterFinish(writer) == QDMovieNoErr) && ok;
    if (soundFile) [[NSFileManager defaultManager] removeItemAtPath:soundFile error:nil];
    if (world) QDDisposeGWorld(world);
    if (!ok) [[NSFileManager defaultManager] removeItemAtPath:path error:nil];
    return ok;
}

- (BOOL)writePicture:(NSString *)path withToons:(BOOL)withToons anaglyph:(BOOL)anaglyph
{
    if (!path) return NO;
    NSString *ext = [[path pathExtension] lowercaseString];
    NSString *type = @"public.png";
    if ([ext isEqualToString:@"jpg"] || [ext isEqualToString:@"jpeg"]) type = @"public.jpeg";
    else if ([ext isEqualToString:@"tif"] || [ext isEqualToString:@"tiff"]) type = @"public.tiff";
    else if ([ext isEqualToString:@"gif"]) type = @"com.compuserve.gif";
    else if ([ext isEqualToString:@"bmp"]) type = @"com.microsoft.bmp";
    CGImageRef image = [self flattenedPictureWithToons:withToons anaglyph:anaglyph];
    if (!image) return NO;
    CGImageDestinationRef dest = CGImageDestinationCreateWithURL((CFURLRef)[NSURL fileURLWithPath:path], (CFStringRef)type, 1, NULL);
    BOOL ok = NO;
    if (dest) {
        CGImageDestinationAddImage(dest, image, NULL);
        ok = CGImageDestinationFinalize(dest);
        CFRelease(dest);
    }
    CGImageRelease(image);
    return ok;
}

// A tBMP resource holding an image as a PNG: u16 width, height, bytes per row, format 0x0f05 (32 bit, JPEG-or-PNG packing), "png\0", the PNG.
static NSData *KPBitmapResource(CGImageRef image)
{
    NSMutableData *png = [NSMutableData data];
    CGImageDestinationRef dest = CGImageDestinationCreateWithData((CFMutableDataRef)png, CFSTR("public.png"), 1, NULL);
    if (!dest) return nil;
    CGImageDestinationAddImage(dest, image, NULL);
    BOOL ok = CGImageDestinationFinalize(dest);
    CFRelease(dest);
    if (!ok) return nil;
    size_t w = CGImageGetWidth(image), h = CGImageGetHeight(image);
    uint8_t head[12] = {(uint8_t)(w >> 8), (uint8_t)w, (uint8_t)(h >> 8), (uint8_t)h, (uint8_t)((w * 4) >> 8), (uint8_t)(w * 4), 0x0f, 0x05, 'p', 'n', 'g', 0};
    NSMutableData *out = [NSMutableData dataWithBytes:head length:sizeof head];
    [out appendData:png];
    return out;
}

// The tRem resource of a document (the shipped .kpt templates carry one): u16 entry count, u16 0xfffd, u32 0, then 22 byte entries of
// 'kRem', the resource type, u16 id, u32 0, u16 width, u16 height, u32 0 for each picture the document holds (a sound has 0 x 0), the
// whole padded to 120 bytes as in the templates.
static NSData *KPRemoteTable(const uint32_t *types, const uint16_t *ids, const uint16_t *widths, const uint16_t *heights, int count)
{
    NSMutableData *d = [NSMutableData dataWithLength:120];
    uint8_t *p = [d mutableBytes];
    p[0] = 0; p[1] = (uint8_t)count; p[2] = 0xff; p[3] = 0xfd;
    for (int i = 0; i < count && i < 4; i++) {
        uint8_t *e = p + 8 + i * 22;
        memcpy(e, "kRem", 4);
        e[4] = (uint8_t)(types[i] >> 24); e[5] = (uint8_t)(types[i] >> 16); e[6] = (uint8_t)(types[i] >> 8); e[7] = (uint8_t)types[i];
        e[8] = (uint8_t)(ids[i] >> 8); e[9] = (uint8_t)ids[i];
        e[14] = (uint8_t)(widths[i] >> 8); e[15] = (uint8_t)widths[i];
        e[16] = (uint8_t)(heights[i] >> 8); e[17] = (uint8_t)heights[i];
    }
    return d;
}

- (BOOL)saveDocumentToPath:(NSString *)path
{
    if (!path) return NO;
    CGImageRef paint = CGBitmapContextCreateImage(_paint);
    if ([_stickerObjects count] && paint) {      // the stickers go into the saved picture
        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        CGContextRef cx = CGBitmapContextCreate(NULL, (size_t)_pixelSize.width, (size_t)_pixelSize.height, 8, 0, cs, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
        CGColorSpaceRelease(cs);
        if (cx) {
            CGContextDrawImage(cx, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height), paint);
            [self drawStickerObjectsIn:cx scaleX:1 y:1 outlines:NO];
            CGImageRelease(paint);
            paint = CGBitmapContextCreateImage(cx);
            CGContextRelease(cx);
        }
    }
    NSData *page = paint ? KPBitmapResource(paint) : nil;
    size_t tw = 96, th = MAX((size_t)1, (size_t)(96.0 * _pixelSize.height / _pixelSize.width + 0.5));
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef small = CGBitmapContextCreate(NULL, tw, th, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    NSData *thumb = nil;
    if (small && paint) {
        CGContextSetRGBFillColor(small, 1, 1, 1, 1);
        CGContextFillRect(small, CGRectMake(0, 0, tw, th));
        CGContextSetInterpolationQuality(small, kCGInterpolationHigh);
        CGContextDrawImage(small, CGRectMake(0, 0, tw, th), paint);
        CGImageRef t = CGBitmapContextCreateImage(small);
        thumb = KPBitmapResource(t);
        CGImageRelease(t);
    }
    if (small) CGContextRelease(small);
    CGImageRelease(paint);
    if (!page || !thumb) return NO;
    MHKWriter *w = MHKWriterNew();
    uint32_t remTypes[2] = {MHK_TYPE('t', 'B', 'M', 'P'), MHK_TYPE('t', 'T', 'H', 'M')};
    uint16_t remIDs[2] = {1, 1}, remW[2] = {(uint16_t)_pixelSize.width, (uint16_t)tw}, remH[2] = {(uint16_t)_pixelSize.height, (uint16_t)th};
    NSData *rem = KPRemoteTable(remTypes, remIDs, remW, remH, 2);
    BOOL ok = w && MHKWriterAdd(w, MHK_TYPE('t', 'R', 'e', 'm'), 1, [rem bytes], [rem length]) == 0
                && MHKWriterAdd(w, MHK_TYPE('t', 'B', 'M', 'P'), 1, [page bytes], [page length]) == 0
                && MHKWriterAdd(w, MHK_TYPE('t', 'T', 'H', 'M'), 1, [thumb bytes], [thumb length]) == 0;
    for (NSUInteger i = 0; ok && i < MIN([_textObjects count], (NSUInteger)60000); i++) {   // the texts: tTXT bytes and tSTL style under one id, the box in kPOS
        NSData *bytes = _textObjects[i][@"bytes"], *style = _textObjects[i][@"style"];
        NSRect box = [_textObjects[i][@"box"] rectValue];
        int16_t pos[4] = {(int16_t)box.origin.x, (int16_t)box.origin.y, (int16_t)box.size.width, (int16_t)box.size.height};
        uint8_t pos8[8];
        for (int k = 0; k < 4; k++) { pos8[2 * k] = (uint8_t)((uint16_t)pos[k] >> 8); pos8[2 * k + 1] = (uint8_t)pos[k]; }
        uint16_t id = (uint16_t)(i + 1);
        ok = MHKWriterAdd(w, MHK_TYPE('t', 'T', 'X', 'T'), id, [bytes bytes], [bytes length]) == 0
          && ([style length] == 0 || MHKWriterAdd(w, MHK_TYPE('t', 'S', 'T', 'L'), id, [style bytes], [style length]) == 0)
          && MHKWriterAdd(w, MHK_TYPE('k', 'P', 'O', 'S'), id, pos8, 8) == 0;
    }
    for (NSUInteger i = 0; ok && i < MIN([_soundObjects count], (NSUInteger)60000); i++) {   // the sounds: tWAV, PCM encoded
        NSData *pcm = _soundObjects[i][@"pcm"];
        size_t encodedLength = 0;
        uint8_t *encoded = MHKSoundEncode([pcm bytes], [pcm length] / sizeof(int16_t), [_soundObjects[i][@"rate"] unsignedIntValue], &encodedLength);
        ok = encoded && MHKWriterAdd(w, MHK_TYPE('t', 'W', 'A', 'V'), (uint16_t)(i + 1), encoded, encodedLength) == 0;
        free(encoded);
    }
    for (NSUInteger i = 0; ok && i < MIN([_threeDObjects count], (NSUInteger)60000); i++) {   // the 3D toons: t3DA as they are, the point in k3DP
        NSData *data = _threeDObjects[i][@"data"];
        NSPoint at = [_threeDObjects[i][@"point"] pointValue];
        int16_t xy[2] = {(int16_t)at.x, (int16_t)at.y};
        uint16_t thousandths = (uint16_t)lround(MAX(0.001, MIN(65, [self threeDObjectScaleAtIndex:i])) * 1000);
        uint8_t pos[6] = {(uint8_t)((uint16_t)xy[0] >> 8), (uint8_t)xy[0], (uint8_t)((uint16_t)xy[1] >> 8), (uint8_t)xy[1], (uint8_t)(thousandths >> 8), (uint8_t)thousandths};
        uint16_t id = (uint16_t)(i + 1);
        ok = MHKWriterAdd(w, MHK_TYPE('t', '3', 'D', 'A'), id, [data bytes], [data length]) == 0 && MHKWriterAdd(w, MHK_TYPE('k', '3', 'D', 'P'), id, pos, 6) == 0;
    }
    ok = ok && MHKWriterSave(w, [path fileSystemRepresentation]) == 0;
    MHKWriterFree(w);
    return ok;
}

- (BOOL)openDocumentAtPath:(NSString *)path
{
    if (!path) return NO;
    MHKArchive *archive = MHKArchiveOpen([path fileSystemRepresentation]);
    if (!archive) return NO;
    size_t length = 0;
    const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), 1, &length);
    CGImageRef image = data ? MHKImageCreate(data, length, NULL) : NULL;
    NSMutableArray *objects = [NSMutableArray array];
    for (uint16_t id = 1; image && id < 60000; id++) {   // the text objects: ids from 1 up while there is a tTXT
        size_t n = 0, styleLength = 0, posLength = 0;
        const uint8_t *bytes = MHKArchiveResourceData(archive, MHK_TYPE('t', 'T', 'X', 'T'), id, &n);
        if (!bytes) break;
        const uint8_t *style = MHKArchiveResourceData(archive, MHK_TYPE('t', 'S', 'T', 'L'), id, &styleLength);
        const uint8_t *pos = MHKArchiveResourceData(archive, MHK_TYPE('k', 'P', 'O', 'S'), id, &posLength);
        int16_t box[4] = {0, 0, 0, 0};
        for (int k = 0; pos && posLength >= 8 && k < 4; k++) box[k] = (int16_t)((pos[2 * k] << 8) | pos[2 * k + 1]);
        [objects addObject:@{@"bytes": [NSData dataWithBytes:bytes length:n], @"style": style ? [NSData dataWithBytes:style length:styleLength] : [NSData data],
                             @"box": [NSValue valueWithRect:NSMakeRect(box[0], box[1], box[2], box[3])]}];
    }
    NSMutableArray *sounds = [NSMutableArray array];
    for (uint16_t id = 1; image && id < 60000; id++) {   // the sound objects: ids from 1 up while there is a tWAV
        size_t n = 0;
        const uint8_t *wav = MHKArchiveResourceData(archive, MHK_TYPE('t', 'W', 'A', 'V'), id, &n);
        if (!wav) break;
        int16_t *samples = NULL;
        unsigned rate = 0;
        size_t count = MHKSoundDecode(wav, n, &samples, &rate);
        if (count && rate) [sounds addObject:@{@"pcm": [NSData dataWithBytes:samples length:count * sizeof(int16_t)], @"rate": @(rate)}];
        free(samples);
    }
    NSMutableArray *toons = [NSMutableArray array];
    for (uint16_t id = 1; image && id < 60000; id++) {   // the 3D objects: ids from 1 up while there is a t3DA
        size_t n = 0, posLength = 0;
        const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', '3', 'D', 'A'), id, &n);
        if (!data) break;
        const uint8_t *pos = MHKArchiveResourceData(archive, MHK_TYPE('k', '3', 'D', 'P'), id, &posLength);
        NSData *copy = [NSData dataWithBytes:data length:n];
        MHK3DA *toon = MHK3DACreate([copy bytes], [copy length]);
        if (!toon) continue;
        MHK3DAFree(toon);
        NSPoint at = posLength >= 4 ? NSMakePoint((int16_t)((pos[0] << 8) | pos[1]), (int16_t)((pos[2] << 8) | pos[3])) : NSZeroPoint;
        double scale = posLength >= 6 ? (double)((pos[4] << 8) | pos[5]) / 1000 : 1;
        [toons addObject:@{@"data": copy, @"point": [NSValue valueWithPoint:at], @"scale": @(scale > 0 ? scale : 1)}];
    }
    MHKArchiveClose(archive);
    if (!image) return NO;
    [self beginUndoStep];
    [self endTextEdit];
    [_stickerObjects removeAllObjects];      // an opened page has its stickers in its picture
    [_threeDObjects release];
    _threeDObjects = [toons count] ? [toons mutableCopy] : nil;
    [self updateThreeDTimer];
    [_soundObjects release];
    _soundObjects = [sounds count] ? [sounds mutableCopy] : nil;
    [_textObjects release];
    _textObjects = [objects count] ? [objects mutableCopy] : nil;
    CGContextClearRect(_paint, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height));
    CGContextDrawImage(_paint, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height), image);
    CGImageRelease(image);
    [self setNeedsDisplay:YES];
    return YES;
}

- (BOOL)setPaintingFromImage:(CGImageRef)image
{
    if (!image) return NO;
    [self beginUndoStep];
    [self endTextEdit];
    [_textObjects removeAllObjects];
    [_soundObjects removeAllObjects];
    [_threeDObjects removeAllObjects];
    [self removeMovieObjects];
    [self updateThreeDTimer];
    double iw = (double)CGImageGetWidth(image), ih = (double)CGImageGetHeight(image);
    double scale = MIN(_pixelSize.width / iw, _pixelSize.height / ih);
    CGRect dest = CGRectMake((_pixelSize.width - iw * scale) / 2, (_pixelSize.height - ih * scale) / 2, iw * scale, ih * scale);
    CGContextClearRect(_paint, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height));
    CGContextSetInterpolationQuality(_paint, kCGInterpolationHigh);
    CGContextDrawImage(_paint, dest, image);
    [self setNeedsDisplay:YES];
    return YES;
}

- (BOOL)openPictureAtPath:(NSString *)path
{
    if (!path) return NO;
    CGImageSourceRef source = CGImageSourceCreateWithURL((CFURLRef)[NSURL fileURLWithPath:path], NULL);
    if (!source) return NO;
    CGImageRef image = CGImageSourceCreateImageAtIndex(source, 0, NULL);
    CFRelease(source);
    if (!image) return NO;
    [self beginUndoStep];
    [self endTextEdit];
    [_textObjects removeAllObjects];
    [_soundObjects removeAllObjects];
    [_threeDObjects removeAllObjects];
    [self removeMovieObjects];
    [self updateThreeDTimer];
    double iw = (double)CGImageGetWidth(image), ih = (double)CGImageGetHeight(image);
    double scale = MIN(_pixelSize.width / iw, _pixelSize.height / ih);
    CGRect dest = CGRectMake((_pixelSize.width - iw * scale) / 2, (_pixelSize.height - ih * scale) / 2, iw * scale, ih * scale);
    CGContextClearRect(_paint, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height));
    CGContextSetInterpolationQuality(_paint, kCGInterpolationHigh);
    CGContextDrawImage(_paint, dest, image);
    CGImageRelease(image);
    [self setNeedsDisplay:YES];
    return YES;
}

// View points map to bitmap pixels by the ratio of the sizes.
- (NSPoint)viewPointFromBitmap:(CGPoint)p
{
    NSSize size = [self bounds].size;
    return NSMakePoint(p.x * size.width / _pixelSize.width, p.y * size.height / _pixelSize.height);
}

- (CGPoint)bitmapPoint:(NSPoint)p
{
    NSSize size = [self bounds].size;
    return CGPointMake(p.x * _pixelSize.width / size.width, p.y * _pixelSize.height / size.height);
}

- (CGImageRef)copyStampImage { return _stamp ? CGImageRetain(_stamp) : NULL; }
// The size a stamp of the stamp tool covers on the page, in the view's points (brushSize * 3 pixels wide, as strokeFrom: lays it); zero without one.
- (NSSize)stampViewSize
{
    if (!_stamp || !CGImageGetWidth(_stamp) || _pixelSize.width <= 0) return NSZeroSize;
    CGFloat w = (_stampNatural ? CGImageGetWidth(_stamp) : _brushSize * 3) * self.bounds.size.width / _pixelSize.width;
    return NSMakeSize(w, w * CGImageGetHeight(_stamp) / CGImageGetWidth(_stamp));
}

- (NSArray *)stampCels { return _stampCels; }
- (void)setStampCels:(NSArray *)cels
{
    if (cels == _stampCels) return;
    [_stampCels release];
    _stampCels = [cels count] ? [cels copy] : nil;
}

- (void)setStampImage:(CGImageRef)image natural:(BOOL)natural
{
    [self setStampImage:image];
    _stampNatural = natural && _stamp;
}

- (void)setStampImage:(CGImageRef)image
{
    self.stampCels = nil;
    _stampNatural = NO;
    CGImageRelease(_stamp);
    _stamp = NULL;
    if (!image)
        return;
    size_t w = CGImageGetWidth(image), h = CGImageGetHeight(image);
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef context = CGBitmapContextCreate(NULL, w, h, 8, w * 4, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    CGContextDrawImage(context, CGRectMake(0, 0, w, h), image);
    uint8_t *px = CGBitmapContextGetData(context);
    // Flood from every edge pixel through white pixels, clearing them.
    size_t *stack = malloc(w * h * sizeof(size_t));
    size_t top = 0;
    uint8_t *seen = calloc(w * h, 1);
    #define IS_WHITE(i) (px[(i) * 4] == 255 && px[(i) * 4 + 1] == 255 && px[(i) * 4 + 2] == 255 && px[(i) * 4 + 3] == 255)
    for (size_t i = 0; i < w * h; i++) {
        size_t x = i % w, y = i / w;
        if ((x == 0 || y == 0 || x == w - 1 || y == h - 1) && IS_WHITE(i) && !seen[i]) {
            seen[i] = 1;
            stack[top++] = i;
        }
    }
    while (top) {
        size_t i = stack[--top], x = i % w, y = i / w;
        memset(px + i * 4, 0, 4);
        size_t neighbours[4]; int n = 0;
        if (x > 0) neighbours[n++] = i - 1;
        if (x + 1 < w) neighbours[n++] = i + 1;
        if (y > 0) neighbours[n++] = i - w;
        if (y + 1 < h) neighbours[n++] = i + w;
        for (int k = 0; k < n; k++)
            if (!seen[neighbours[k]] && IS_WHITE(neighbours[k])) {
                seen[neighbours[k]] = 1;
                stack[top++] = neighbours[k];
            }
    }
    #undef IS_WHITE
    free(stack);
    free(seen);
    _stamp = CGBitmapContextCreateImage(context);
    CGContextRelease(context);
}

- (void)beginEffectStroke
{
    if (_snapshot)
        return;
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    size_t bytes = rowBytes * (size_t)_pixelSize.height;
    _snapshot = malloc(bytes);
    memcpy(_snapshot, CGBitmapContextGetData(_paint), bytes);
    _touched = calloc((size_t)_pixelSize.width * (size_t)_pixelSize.height, 1);
}

- (void)beginTransition
{
    free(_transitionSnapshot);
    size_t bytes = CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height;
    _transitionSnapshot = malloc(bytes);
    memcpy(_transitionSnapshot, CGBitmapContextGetData(_paint), bytes);
}

- (void)setTransitionProgress:(double)t kind:(KPTransition)kind
{
    if (!_transitionSnapshot) return;
    KPTransitionApply(kind, t, _transitionSnapshot, CGBitmapContextGetData(_paint), (long)_pixelSize.width, (long)_pixelSize.height, CGBitmapContextGetBytesPerRow(_paint));
    [self setNeedsDisplay:YES];
}

- (void)endTransition
{
    [_transitionTimer invalidate];
    _transitionTimer = nil;
    free(_transitionSnapshot);
    _transitionSnapshot = NULL;
}

static void KPEngineTransitionTick(void *context) { [(KPCanvasView *)context transitionFrame]; }
static bool KPEngineTransitionLingers(void *context) { return [(KPCanvasView *)context transitionRunning]; }
- (BOOL)transitionRunning { return _transitionTimer != nil; }

- (void)transitionFrame
{
    double t = [[NSDate date] timeIntervalSinceDate:_transitionStart] / _transitionSeconds;
    [self setTransitionProgress:t kind:_transitionKind];
    if (t >= 1) [self endTransition];
}

- (void)engineTransitionIdle
{
    if (!_transitionPageLive) return;
    KPEnginePageIdle(&_transitionPage);
    if (!_transitionTimer) { KPEnginePageFree(&_transitionPage); _transitionPageLive = NO; }
}

- (void)runTransition:(KPTransition)kind duration:(NSTimeInterval)seconds
{
    [self endTransition];
    [self beginTransition];
    if ([self engineCanDrawBrush]) {
        // KP3D_ENGINE=1: the frames are the ticks of a timer tool that lingers until the transition is over
        if (getenv("KP3D_ENGINE_TRACE")) fprintf(stderr, "engine: transition timer tool\n");
        if (_transitionPageLive) KPEnginePageFree(&_transitionPage);
        long h = (long)_pixelSize.height;
        KPEnginePageInit(&_transitionPage, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
        KPEnginePageSetTimer(&_transitionPage, NULL, KPEngineTransitionTick, NULL, self);
        KPEnginePageSetLingers(&_transitionPage, KPEngineTransitionLingers);
        KPEnginePageMouseDown(&_transitionPage, 0, 0);
        KPEnginePageMouseUp(&_transitionPage, 0, 0);
        _transitionPageLive = YES;
        [_transitionStart release];
        _transitionStart = [[NSDate date] retain];
        _transitionSeconds = seconds;
        _transitionKind = kind;
        _transitionTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 30 target:self selector:@selector(engineTransitionIdle) userInfo:nil repeats:YES];
        return;
    }
    NSDate *start = [NSDate date];
    _transitionTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 30 repeats:YES block:^(NSTimer *timer) {
        double t = [[NSDate date] timeIntervalSinceDate:start] / seconds;
        [self setTransitionProgress:t kind:kind];
        if (t >= 1) [self endTransition];
    }];
}

- (void)touchlessStep
{
    if (_touchlessFrames++ >= 180 || !_customReady) {
        [_touchlessTimer invalidate];
        _touchlessTimer = nil;
        return;
    }
    // The engine's step (FUN_00127188, with the pull from FUN_00126ab8): the velocity gains the sound's push (here a small random one,
    // the engine takes it from the microphone's frequency and level) and the pull toward the anchor (the pointer), gravityBias 30
    // x 0.001 x d^2 along the line to it once farther than gravityRange (1), times 0.1; each axis is clamped to -50 ... 50; damping
    // takes dampBias (1) / 100 off each axis that is beyond it; the position adds the velocity.
    if (_voiceLevel >= 0 && _voiceAmplitudeBias > 0) {
        // the microphone is live: slot 0x134 (FUN_001269a4) turns (amplitude, angle) into the push: the amplitude is the level cut to an
        // integer, the angle the hue-turn integer in degrees (the pitch bin x 10 scaled by frequencyBias percent, mod 360), and the
        // push is trunc(amplitude * cos(angle)), trunc(amplitude * sin(angle)) with the angle number given to cos and sin as it is
        // (as radians, not converted from degrees), each cut to an integer
        int amplitude = (int)(_voiceLevel * _voiceAmplitudeBias);
        int angle = _voicePitchBin >= 0 ? (int)(_voicePitchBin * 10.0 * _voiceFrequencyBias / 100.0) % 360 : 0;
        _touchlessVel.x += (int)(amplitude * cos((double)angle));
        _touchlessVel.y += (int)(amplitude * sin((double)angle));
    } else {
        _touchlessVel.x += (KPRandomRange(-100, 100) / 100.0) * 0.5;
        _touchlessVel.y += (KPRandomRange(-100, 100) / 100.0) * 0.5;
    }
    {
        double dx = _touchlessAnchor.x - _touchlessPos.x, dy = _touchlessAnchor.y - _touchlessPos.y, d = hypot(dx, dy);
        if (d > 1.0) {
            double pull = 30 * 0.001 * d * d * 0.1;
            _touchlessVel.x += pull * dx / d;
            _touchlessVel.y += pull * dy / d;
        }
        _touchlessVel.x = MAX(-50, MIN(50, _touchlessVel.x));
        _touchlessVel.y = MAX(-50, MIN(50, _touchlessVel.y));
        const double damp = 1 * 0.01;
        if (_touchlessVel.x > damp) _touchlessVel.x -= damp; else if (_touchlessVel.x < -damp) _touchlessVel.x += damp;
        if (_touchlessVel.y > damp) _touchlessVel.y -= damp; else if (_touchlessVel.y < -damp) _touchlessVel.y += damp;
    }
    _touchlessPos.x += _touchlessVel.x; _touchlessPos.y += _touchlessVel.y;
    if (_touchlessPos.x < 0) _touchlessPos.x += _pixelSize.width; else if (_touchlessPos.x >= _pixelSize.width) _touchlessPos.x -= _pixelSize.width;
    if (_touchlessPos.y < 0) _touchlessPos.y += _pixelSize.height; else if (_touchlessPos.y >= _pixelSize.height) _touchlessPos.y -= _pixelSize.height;
    [self customStampAtBitmapPoint:_touchlessPos];
    [self setNeedsDisplay:YES];
}

- (void)particleStep
{
    if (!_particlesLive) return;
    if (_particleEmitting)
        RParticleSystem_Frame(&_particles);
    else
        RParticleSystem_Step(&_particles);
    [self setNeedsDisplay:YES];
    if (!_particleEmitting && _particles.count == 0) {
        [_particleTimer invalidate];
        _particleTimer = nil;
        RParticleSystem_Free(&_particles);
        _particlesLive = NO;
    }
}

- (void)finishCutFree
{
    if ([_polyPoints count] >= 3) {
        CGMutablePathRef path = CGPathCreateMutable();
        for (NSUInteger i = 0; i < [_polyPoints count]; i++) {
            NSPoint p = [[_polyPoints objectAtIndex:i] pointValue];
            if (i == 0) CGPathMoveToPoint(path, NULL, p.x, p.y); else CGPathAddLineToPoint(path, NULL, p.x, p.y);
        }
        CGPathCloseSubpath(path);
        CGRect box = CGRectIntegral(CGRectIntersection(CGPathGetBoundingBox(path), CGRectMake(0, 0, _pixelSize.width, _pixelSize.height)));
        if (box.size.width >= 1 && box.size.height >= 1) {
            CGImageRef whole = CGBitmapContextCreateImage(_paint);
            CGContextRef piece = CGBitmapContextCreate(NULL, (size_t)box.size.width, (size_t)box.size.height, 8, 0, CGColorSpaceCreateDeviceRGB(), (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGContextTranslateCTM(piece, -box.origin.x, -box.origin.y);
            CGContextAddPath(piece, path);
            CGContextEOClip(piece);
            CGContextDrawImage(piece, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height), whole);
            CGImageRelease(whole);
            CGImageRef lifted = CGBitmapContextCreateImage(piece);
            [self floatCutPiece:lifted inRect:box];
            CGImageRelease(lifted);
            [[self toolSound] playStartOf:@"CutShapeActiveSnd"];  // a piece is lifted out
            CGContextRelease(piece);
            CGContextSaveGState(_paint);
            CGContextAddPath(_paint, path);
            CGContextEOClip(_paint);
            CGContextClearRect(_paint, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height));
            CGContextRestoreGState(_paint);
            [self setNeedsDisplay:YES];
        }
        CGPathRelease(path);
    }
    [_polyPoints removeAllObjects];
}

- (void)modifierPolyPressAtBitmapPoint:(CGPoint)b
{
    if (!_polyPoints) _polyPoints = [[NSMutableArray alloc] init];
    if ([_polyPoints count]) {
        NSPoint first = [[_polyPoints objectAtIndex:0] pointValue];
        if (fabs(b.x - first.x) < 9.5 && fabs(b.y - first.y) < 9.5) {
            if ([_polyPoints count] >= 2) {
                NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
                CGContextSaveGState(_paint);
                CGContextSetRGBFillColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
                CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
                CGContextSetLineWidth(_paint, KPSizeScaled(10, _brushSize));
                CGContextSetLineJoin(_paint, kCGLineJoinRound);
                CGContextBeginPath(_paint);
                for (NSUInteger i = 0; i < [_polyPoints count]; i++) {
                    NSPoint p = [[_polyPoints objectAtIndex:i] pointValue];
                    if (i == 0) CGContextMoveToPoint(_paint, p.x, p.y); else CGContextAddLineToPoint(_paint, p.x, p.y);
                }
                CGContextClosePath(_paint);
                if (_tool == KPToolPolyFilled) CGContextEOFillPath(_paint); else CGContextStrokePath(_paint);
                CGContextRestoreGState(_paint);
                [self setNeedsDisplay:YES];
            }
            [_polyPoints removeAllObjects];
            _polyHoverValid = NO;
            [self setNeedsDisplay:YES];
            return;
        }
    }
    if ([_polyPoints count] < 1000) [_polyPoints addObject:[NSValue valueWithPoint:NSPointFromCGPoint(b)]];
}

- (void)finishPoly
{
    if (_tool == KPToolCutFree) { [self finishCutFree]; return; }
    // RPoly's release (FUN_00136494) only empties the corner list: the shape stays as the last move drew it
    [self dropDragBase];
    [_polyPoints removeAllObjects];
}

- (void)endEffectStroke
{
    free(_snapshot);
    free(_touched);
    _snapshot = NULL;
    _touched = NULL;
}

// Effect brushes change the pixels of the picture itself, so the background
// is first merged into the paint layer (the first time an effect is used).
// The clear parts of the paint become the white paper they show, so an effect over the whole picture changes them as well.
- (void)flattenOntoPaper
{
    CGImageRef paint = CGBitmapContextCreateImage(_paint);
    CGRect all = CGRectMake(0, 0, _pixelSize.width, _pixelSize.height);
    CGContextSaveGState(_paint);
    CGContextSetBlendMode(_paint, kCGBlendModeCopy);
    CGContextSetRGBFillColor(_paint, 1, 1, 1, 1);
    CGContextFillRect(_paint, all);
    CGContextSetBlendMode(_paint, kCGBlendModeNormal);
    CGContextDrawImage(_paint, all, paint);
    CGContextRestoreGState(_paint);
    CGImageRelease(paint);
}

- (void)bakeBackground
{
    [self bakeStickerObjects];      // an effect over the picture takes the stickers that show on it too
    if (!_backgroundImage)
        return;
    CGImageRef paint = CGBitmapContextCreateImage(_paint);
    CGRect all = CGRectMake(0, 0, _pixelSize.width, _pixelSize.height);
    CGContextClearRect(_paint, all);
    NSGraphicsContext *saved = [NSGraphicsContext currentContext];
    [NSGraphicsContext setCurrentContext:[NSGraphicsContext graphicsContextWithCGContext:_paint flipped:NO]];
    [_backgroundImage drawInRect:NSMakeRect(0, 0, _pixelSize.width, _pixelSize.height) fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:1.0];
    [NSGraphicsContext setCurrentContext:saved];
    CGContextDrawImage(_paint, all, paint);
    CGImageRelease(paint);
    [_backgroundImage release];
    _backgroundImage = nil;
}

- (void)applyEffect:(KPEffect)effect atBitmapPoint:(CGPoint)center radius:(CGFloat)radius
{
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    // The bitmap's rows run top down; the point is in the lower-left coordinate system.
    long cx = (long)center.x, cy = h - 1 - (long)center.y, r = (long)radius;
    for (long y = cy - r; y <= cy + r; y++) {
        for (long x = cx - r; x <= cx + r; x++) {
            if (x < 0 || y < 0 || x >= w || y >= h || (x - cx) * (x - cx) + (y - cy) * (y - cy) > r * r)
                continue;
            uint8_t *px = data + (size_t)y * rowBytes + (size_t)x * 4;
            if (px[3] == 0 || _touched[y * w + x])
                continue;
            _touched[y * w + x] = 1;
            // Premultiplied: undo the alpha, apply the effect, redo it.
            uint8_t red = (uint8_t)(px[0] * 255 / px[3]), green = (uint8_t)(px[1] * 255 / px[3]), blue = (uint8_t)(px[2] * 255 / px[3]);
            KPApplyEffect(effect, _effectAlternate, &red, &green, &blue);
            px[0] = (uint8_t)(red * px[3] / 255);
            px[1] = (uint8_t)(green * px[3] / 255);
            px[2] = (uint8_t)(blue * px[3] / 255);
        }
    }
}

// The emboss and edge brushes read each pixel's neighbour two to the right and
// two below from the picture as it was before the stroke segment.
- (void)applyNeighborEffect:(KPNeighborEffect)effect atBitmapPoint:(CGPoint)center radius:(CGFloat)radius
{
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long cx = (long)center.x, cy = h - 1 - (long)center.y, r = (long)radius;
    for (long y = MAX(cy - r, 0); y <= MIN(cy + r, h - 1); y++) {
        for (long x = MAX(cx - r, 0); x <= MIN(cx + r, w - 1); x++) {
            if ((x - cx) * (x - cx) + (y - cy) * (y - cy) > r * r || _touched[y * w + x])
                continue;
            long nx = MIN(x + 2, w - 1), ny = MIN(y + 2, h - 1);
            const uint8_t *n = _snapshot + (size_t)ny * rowBytes + (size_t)nx * 4;
            const uint8_t *own = _snapshot + (size_t)y * rowBytes + (size_t)x * 4;
            if (!n[3] || !own[3])
                continue;
            _touched[y * w + x] = 1;
            uint8_t *px = data + (size_t)y * rowBytes + (size_t)x * 4;
            uint8_t red = (uint8_t)(own[0] * 255 / own[3]), green = (uint8_t)(own[1] * 255 / own[3]), blue = (uint8_t)(own[2] * 255 / own[3]);
            KPApplyNeighborEffect(effect, (uint8_t)(n[0] * 255 / n[3]), (uint8_t)(n[1] * 255 / n[3]), (uint8_t)(n[2] * 255 / n[3]), &red, &green, &blue);
            px[0] = (uint8_t)(red * px[3] / 255);
            px[1] = (uint8_t)(green * px[3] / 255);
            px[2] = (uint8_t)(blue * px[3] / 255);
        }
    }
}

// Mosaic: every pixel under the brush takes the average of its 8x8 block, so the picture
// turns into flat tiles. Blocks are aligned to the bitmap, not to the brush.
- (void)applyMosaicAtBitmapPoint:(CGPoint)center radius:(CGFloat)radius
{
    enum { Block = 8 };
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long cx = (long)center.x, cy = h - 1 - (long)center.y, r = (long)radius;
    for (long y = MAX(cy - r, 0); y <= MIN(cy + r, h - 1); y++) {
        for (long x = MAX(cx - r, 0); x <= MIN(cx + r, w - 1); x++) {
            if ((x - cx) * (x - cx) + (y - cy) * (y - cy) > r * r || _touched[y * w + x])
                continue;
            long bx = x / Block * Block, by = y / Block * Block;
            unsigned long sum[4] = {0, 0, 0, 0}, n = 0;
            for (long yy = by; yy < MIN(by + Block, h); yy++)
                for (long xx = bx; xx < MIN(bx + Block, w); xx++, n++)
                    for (int c = 0; c < 4; c++)
                        sum[c] += _snapshot[(size_t)yy * rowBytes + (size_t)xx * 4 + c];
            _touched[y * w + x] = 1;
            uint8_t *px = data + (size_t)y * rowBytes + (size_t)x * 4;
            for (int c = 0; c < 4; c++)
                px[c] = (uint8_t)((sum[c] + n / 2) / n);
        }
    }
}

// Smear: pixels under the brush take the colour the pixel one segment behind had, which drags
// the picture along the stroke.
- (void)applySmearAtBitmapPoint:(CGPoint)center radius:(CGFloat)radius offset:(CGPoint)offset
{
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long cx = (long)center.x, cy = h - 1 - (long)center.y, r = (long)radius;
    long ox = (long)offset.x, oy = -(long)offset.y;
    size_t side = (size_t)(2 * r + 1);
    uint8_t *copy = malloc(side * side * 4);
    for (long y = cy - r; y <= cy + r; y++)
        for (long x = cx - r; x <= cx + r; x++) {
            long sx = MIN(MAX(x - ox, 0), w - 1), sy = MIN(MAX(y - oy, 0), h - 1);
            memcpy(copy + ((size_t)(y - cy + r) * side + (size_t)(x - cx + r)) * 4, data + (size_t)sy * rowBytes + (size_t)sx * 4, 4);
        }
    for (long y = MAX(cy - r, 0); y <= MIN(cy + r, h - 1); y++)
        for (long x = MAX(cx - r, 0); x <= MIN(cx + r, w - 1); x++)
            if ((x - cx) * (x - cx) + (y - cy) * (y - cy) <= r * r)
                memcpy(data + (size_t)y * rowBytes + (size_t)x * 4, copy + ((size_t)(y - cy + r) * side + (size_t)(x - cx + r)) * 4, 4);
    free(copy);
}

- (void)engineEffectStroke:(KPEffect)effect neighbor:(int)neighbor from:(CGPoint)a to:(CGPoint)b
{
    long h = (long)_pixelSize.height;
    int ax = (int)a.x, ay = (int)(h - 1 - (long)a.y), bx = (int)b.x, by = (int)(h - 1 - (long)b.y);
    if (_engineStroke && (_engineX != ax || _engineY != ay || (ax == bx && ay == by))) [self endEngineStroke];
    if (!_engineStroke) {
        KPEnginePageInit(&_enginePage, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
        if (neighbor >= 0) KPEnginePageSetNeighborFx(&_enginePage, (KPNeighborEffect)neighbor, (int)_brushSize);
        else KPEnginePageSetPixelFx(&_enginePage, effect, _effectAlternate, (int)_brushSize);
        KPEnginePageMouseDown(&_enginePage, ax, ay);
        _engineStroke = YES;
    }
    if (bx != ax || by != ay) KPEnginePageMouseDragged(&_enginePage, bx, by);
    _engineX = bx;
    _engineY = by;
}

- (void)strokeEffect:(KPEffect)effect from:(CGPoint)a to:(CGPoint)b
{
    [self bakeBackground];
    if ([self engineCanDrawBrush]) {
        // the effect runs as a base tool under the tool manager (RPixelFxTool); a stroke is one press with its own touched mask
        [self engineEffectStroke:effect neighbor:-1 from:a to:b];
        [self setNeedsDisplay:YES];
        return;
    }
    [self beginEffectStroke];
    CGFloat radius = _brushSize, dx = b.x - a.x, dy = b.y - a.y;
    int steps = (int)(sqrt(dx * dx + dy * dy) / (radius / 2)) + 1;
    for (int i = 0; i <= steps; i++)
        [self applyEffect:effect atBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps) radius:radius];
    if (!_dragging)
        [self endEffectStroke];
    [self setNeedsDisplay:YES];
}

// Fill: every pixel connected to the clicked one whose bytes are all within tolerance of it takes
// the brush colour.
// The pixels the bucket would fill from a point (same colour within 24 per channel, 4-connected); a calloc'd w * h mask (rows from
// the top), NULL when the point is off the page.
- (uint8_t *)floodRegionAtBitmapPoint:(CGPoint)point
{
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long sx = (long)point.x, sy = h - 1 - (long)point.y;
    if (sx < 0 || sy < 0 || sx >= w || sy >= h) return NULL;
    uint8_t target[4];
    memcpy(target, data + (size_t)sy * rowBytes + (size_t)sx * 4, 4);
    uint8_t *seen = calloc((size_t)(w * h), 1);
    long *stack = malloc((size_t)(w * h) * sizeof(long));
    long top = 0;
    stack[top++] = sy * w + sx;
    seen[sy * w + sx] = 1;
    while (top) {
        long i = stack[--top], x = i % w, y = i / w;
        long next[4] = {x > 0 ? i - 1 : -1, x + 1 < w ? i + 1 : -1, y > 0 ? i - w : -1, y + 1 < h ? i + w : -1};
        for (int k = 0; k < 4; k++) {
            long j = next[k];
            if (j < 0 || seen[j]) continue;
            const uint8_t *q = data + (size_t)(j / w) * rowBytes + (size_t)(j % w) * 4;
            BOOL same = YES;
            for (int c = 0; c < 4; c++) if (abs((int)q[c] - (int)target[c]) > 24) same = NO;
            if (same) { seen[j] = 1; stack[top++] = j; }
        }
    }
    free(stack);
    return seen;
}

// The pattern laid over the bucket's region at a point: the tile repeats from the page's corner at the original page's pixel size
// (scale times larger here), a grey one in the brush colour.
- (void)patternFloodAtBitmapPoint:(CGPoint)point
{
    uint8_t *mask = [self floodRegionAtBitmapPoint:point];
    if (!mask) return;
    CGImageRef tile = CGImageRetain(_patternSource);
    if (_patternGrey) {
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        uint8_t c[3] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255)};
        CGImageRef t = KPTintGreyTile(tile, c);
        if (t) { CGImageRelease(tile); tile = t; }
    }
    long k = MAX(1, lround(_pixelSize.width / MAX(1, self.bounds.size.width)));
    size_t tw = CGImageGetWidth(tile) * k, th = CGImageGetHeight(tile) * k;
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef cx = CGBitmapContextCreate(NULL, tw, th, 8, tw * 4, space, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    if (cx) {
        CGContextSetRGBFillColor(cx, 1, 1, 1, 1);      // the tile's white is paint here: the region is filled
        CGContextFillRect(cx, CGRectMake(0, 0, tw, th));
        CGContextSetInterpolationQuality(cx, kCGInterpolationNone);
        CGContextDrawImage(cx, CGRectMake(0, 0, tw, th), tile);
        const uint8_t *src = CGBitmapContextGetData(cx);
        uint8_t *data = CGBitmapContextGetData(_paint);
        size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
        long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
        for (long y = 0; y < h; y++)
            for (long x = 0; x < w; x++)
                if (mask[y * w + x]) memcpy(data + (size_t)y * rowBytes + (size_t)x * 4, src + (size_t)(y % (long)th) * tw * 4 + (size_t)(x % (long)tw) * 4, 4);
        CGContextRelease(cx);
    }
    CGImageRelease(tile);
    free(mask);
}

- (void)floodFillAtBitmapPoint:(CGPoint)point
{
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long sx = (long)point.x, sy = h - 1 - (long)point.y;
    if (sx < 0 || sy < 0 || sx >= w || sy >= h)
        return;
    NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    uint8_t fill[4] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255), 255};
    uint8_t target[4];
    memcpy(target, data + (size_t)sy * rowBytes + (size_t)sx * 4, 4);
    if (!memcmp(target, fill, 4))
        return;
    uint8_t *seen = calloc((size_t)(w * h), 1);
    long *stack = malloc((size_t)(w * h) * sizeof(long));
    long top = 0;
    stack[top++] = sy * w + sx;
    seen[sy * w + sx] = 1;
    while (top) {
        long i = stack[--top], x = i % w, y = i / w;
        memcpy(data + (size_t)y * rowBytes + (size_t)x * 4, fill, 4);
        long next[4] = {x > 0 ? i - 1 : -1, x + 1 < w ? i + 1 : -1, y > 0 ? i - w : -1, y + 1 < h ? i + w : -1};
        for (int k = 0; k < 4; k++) {
            long j = next[k];
            if (j < 0 || seen[j])
                continue;
            const uint8_t *q = data + (size_t)(j / w) * rowBytes + (size_t)(j % w) * 4;
            BOOL same = YES;
            for (int c = 0; c < 4; c++)
                if (abs((int)q[c] - (int)target[c]) > 24) same = NO;
            if (same) {
                seen[j] = 1;
                stack[top++] = j;
            }
        }
    }
    free(stack);
    free(seen);
}

// Spray: scatters brushSize * 4 dots of the brush colour over a circle of radius brushSize * 1.5.
- (void)sprayAtBitmapPoint:(CGPoint)center
{
    NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    CGContextSetRGBFillColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
    int dots = (int)(_brushSize * 4);
    for (int i = 0; i < dots; i++) {
        double angle = drand48() * 2 * M_PI, radius = sqrt(drand48()) * _brushSize * 1.5;
        CGContextFillRect(_paint, CGRectMake(center.x + cos(angle) * radius, center.y + sin(angle) * radius, 2, 2));
    }
}

// Blur: each pixel under the brush becomes the average of the 3x3 pixels around it before the stroke.
- (void)applyBlurAtBitmapPoint:(CGPoint)center radius:(CGFloat)radius
{
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long cx = (long)center.x, cy = h - 1 - (long)center.y, r = (long)radius;
    for (long y = MAX(cy - r, 0); y <= MIN(cy + r, h - 1); y++) {
        for (long x = MAX(cx - r, 0); x <= MIN(cx + r, w - 1); x++) {
            if ((x - cx) * (x - cx) + (y - cy) * (y - cy) > r * r || _touched[y * w + x])
                continue;
            unsigned sum[4] = {0, 0, 0, 0}, n = 0;
            for (long yy = MAX(y - 1, 0); yy <= MIN(y + 1, h - 1); yy++)
                for (long xx = MAX(x - 1, 0); xx <= MIN(x + 1, w - 1); xx++, n++)
                    for (int c = 0; c < 4; c++)
                        sum[c] += _snapshot[(size_t)yy * rowBytes + (size_t)xx * 4 + c];
            _touched[y * w + x] = 1;
            for (int c = 0; c < 4; c++)
                data[(size_t)y * rowBytes + (size_t)x * 4 + c] = (uint8_t)((sum[c] + n / 2) / n);
        }
    }
}

// The picture effects of the engine work on the whole canvas: a click makes the paint warp around the
// clicked point (Shear moves each row by chance instead).
- (void)applyWarpTool:(KPTool)tool atBitmapPoint:(CGPoint)point
{
    [self bakeBackground];
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    int w = (int)_pixelSize.width, h = (int)_pixelSize.height;
    if (tool == KPToolColorCycle) {
        // RColorCycle (class 0x345ac8, slot 53 FUN_00016fc0 over the whole picture, per pixel FUN_000171f2 / FUN_0001712a): the pixel's
        // colour goes through HSV, its hue turns by 30 degrees (330, that is -30, when the flag at this + 0x1ca is set; the shell
        // takes Option for that flag) and comes back with alpha 255.
        int turn = (KPModifierFlags() & NSEventModifierFlagOption) ? 330 : 30;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                uint8_t *px = data + (size_t)y * rowBytes + (size_t)x * 4;
                if (px[3] == 0) continue;
                int16_t hh, ss, vv;
                KPRGBToHSV(px[0], px[1], px[2], &hh, &ss, &vv);
                hh = (int16_t)((hh + turn) % 360);
                KPHSVToRGB(hh, ss, vv, &px[0], &px[1], &px[2]);
                px[3] = 255;
            }
        [self setNeedsDisplay:YES];
        return;
    }
    if ([self engineCanDrawBrush]) {
        // the effect runs as a base tool under the tool manager (RWarpTool): a press applies it to the whole picture around the point
        [self endEngineStroke];
        RWarpKind kind = tool == KPToolShear ? RWarpShear : (tool == KPToolFlip || tool == KPToolFlipV) ? RWarpFlip : RWarpGeometric;
        KPWarp warp = KPWarpPinch;
        int strength = 1, alternate = tool == KPToolFlipV;
        if (kind == RWarpShear) { strength = 2; }
        else if (kind == RWarpGeometric) {
            static const KPWarp warps[] = {KPWarpPinch, KPWarpSpherize, KPWarpRipple, KPWarpWhirl};
            static const int strengths[] = {1, 1, 2, 1};
            warp = tool == KPToolBubbles ? KPWarpBubbles : tool == KPToolBurlap ? KPWarpBurlap : tool == KPToolWavelet ? KPWarpWavelet : tool == KPToolKaleidoscope ? KPWarpKaleidoscope : tool == KPToolPulse ? KPWarpPulse : warps[tool - KPToolPinch];
            strength = KPSizeScaled(tool == KPToolBubbles ? 6 : tool == KPToolBurlap ? 2 : (tool == KPToolKaleidoscope || tool == KPToolWavelet) ? 3 : tool == KPToolPulse ? 1 : strengths[tool - KPToolPinch], _brushSize);
        }
        KPEnginePage page;
        KPEnginePageInit(&page, data, w, h, rowBytes);
        if (getenv("KP3D_ENGINE_TRACE")) fprintf(stderr, "engine: warp tool\n");
        KPEnginePageSetWarp(&page, kind, warp, strength, alternate, drand48);
        KPEnginePageMouseDown(&page, (int)point.x, h - 1 - (int)point.y);
        KPEnginePageMouseUp(&page, (int)point.x, h - 1 - (int)point.y);
        KPEnginePageFree(&page);
        [self setNeedsDisplay:YES];
        return;
    }
    size_t rowWords = rowBytes / 4;
    uint32_t *copy = malloc(rowBytes * (size_t)h);
    memcpy(copy, data, rowBytes * (size_t)h);
    if (tool == KPToolShear) {
        KPShearImage(copy, (uint32_t *)data, w, h, rowWords, 2, 0, drand48);
    } else if (tool == KPToolFlip || tool == KPToolFlipV) {
        KPFlipImage(copy, (uint32_t *)data, w, h, rowWords, tool == KPToolFlipV);
    } else {
        static const KPWarp warps[] = {KPWarpPinch, KPWarpSpherize, KPWarpRipple, KPWarpWhirl};
        static const int strength[] = {1, 1, 2, 1};
        KPWarp warp = tool == KPToolBubbles ? KPWarpBubbles : tool == KPToolBurlap ? KPWarpBurlap : tool == KPToolWavelet ? KPWarpWavelet : tool == KPToolKaleidoscope ? KPWarpKaleidoscope : tool == KPToolPulse ? KPWarpPulse : warps[tool - KPToolPinch];
        int n = KPSizeScaled(tool == KPToolBubbles ? 6 : tool == KPToolBurlap ? 2 : (tool == KPToolKaleidoscope || tool == KPToolWavelet) ? 3 : tool == KPToolPulse ? 1 : strength[tool - KPToolPinch], _brushSize);
        KPWarpImage(copy, (uint32_t *)data, w, h, rowWords, warp, n, 0, (int)point.x, h - 1 - (int)point.y, 0);
    }
    free(copy);
    [self setNeedsDisplay:YES];
}

// Airbrush: a real brush whose hooks make it grainy. A pixel under the brush is painted with probability
// 1 / (m + 1) and then with the factor 254 / (255 * k), k random in 1...n + 1. The engine keeps m and n
// in the brush (this + 0x186 and + 0x188); their defaults are not known, the shell uses m = 1 (spatter) and n = 4 (densityBias) from KPD3.cfg.
// Bristle (RBristleBrush) has the same two hooks: it paints a pixel when a random number in 0...m is 0 and
// uses the denominator 254 * k; the shell guesses m = 1, k = 1 (the hooks read this + 0x19c and + 0x188).
- (void)airbrushAtBitmapPoint:(CGPoint)center radius:(CGFloat)radius
{
    [self brushAtBitmapPoint:center radius:radius skip:1 spread:4 bristle:NO];
}

- (void)brushAtBitmapPoint:(CGPoint)center radius:(CGFloat)radius skip:(int)m spread:(int)n bristle:(BOOL)bristle
{
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long cx = (long)center.x, cy = h - 1 - (long)center.y, r = (long)radius;
    NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    uint8_t brush[4] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255), 255};
    for (long y = MAX(cy - r, 0); y <= MIN(cy + r, h - 1); y++)
        for (long x = MAX(cx - r, 0); x <= MIN(cx + r, w - 1); x++) {
            if ((x - cx) * (x - cx) + (y - cy) * (y - cy) > r * r)
                continue;
            if ((int)((float)(m - 1 + 1 - 0) * (float)drand48() + 0.5f) != 0)
                continue;
            float denominator = bristle ? 254.0f * n : (float)((int)((float)n * (float)drand48() + 0.5f) + 1) * 255.0f;
            float f = KPBrushFactor(254, denominator);
            uint8_t *px = data + (size_t)y * rowBytes + (size_t)x * 4;
            for (int c = 0; c < 3; c++)
                px[c] = KPBlendBrushChannel(brush[c], px[c], f);   // premultiplied: the brush is opaque
            px[3] = KPBlendBrushChannel(255, px[3], f);
        }
}


// Splat (RSplat, FUN_00139dbe): six shapes per click. Each takes a random colour, or the brush colour when
// Shift is held. Without Option the shape is a circle of radius 3s..8s (s is the brush size) centred up to
// twice its radius away from the click, filled, or outlined with line width s when Command is held. With
// Option it is a triangle of points scattered up to 5s, 11s and 17s around the click.
- (void)splatAtBitmapPoint:(CGPoint)click
{
    NSEventModifierFlags flags = KPModifierFlags();
    BOOL shift = flags & NSEventModifierFlagShift, option = flags & NSEventModifierFlagOption, command = flags & NSEventModifierFlagCommand;
    // the engine's size field (this + 0x3a) is the size index plus one (the original's bubbles at the middle size have radii of 6 to 16 of
    // its page's pixels), in this page's pixels (scale times as many)
    int size = (KPPadSizeIndex(_brushSize) + 1) * MAX(1, (int)lround(_pixelSize.width / MAX(1, self.bounds.size.width)));
    NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    for (int i = 0; i < 6; i++) {
        CGFloat color[3];
        if (shift) {
            color[0] = [rgb redComponent]; color[1] = [rgb greenComponent]; color[2] = [rgb blueComponent];
        } else {
            for (int c = 0; c < 3; c++) color[c] = KPRandomRange(0, 255) / 255.0;
        }
        CGContextSaveGState(_paint);
        CGContextSetRGBFillColor(_paint, color[0], color[1], color[2], 1);
        CGContextSetRGBStrokeColor(_paint, color[0], color[1], color[2], 1);
        CGContextSetLineWidth(_paint, size);
        CGContextSetLineJoin(_paint, kCGLineJoinRound);
        CGContextSetLineCap(_paint, kCGLineCapRound);
        CGContextBeginPath(_paint);
        if (!option) {
            int radius = KPRandomRange(size * 3, size * 8);
            int ox = KPRandomRange(-radius * 2, radius * 2), oy = KPRandomRange(-radius * 2, radius * 2);
            CGContextAddArc(_paint, click.x + ox, click.y + oy, radius, 0, 2 * M_PI, 1);
        } else {
            CGPoint points[3];
            int reach[3] = {size * 5, size * 11, size * 17};
            for (int k = 0; k < 3; k++)
                points[k] = CGPointMake(click.x - KPRandomRange(-reach[k], reach[k]), click.y - KPRandomRange(-reach[k], reach[k]));
            CGContextAddLines(_paint, points, 3);
            CGContextClosePath(_paint);
        }
        if (command)
            CGContextStrokePath(_paint);
        else
            CGContextEOFillPath(_paint);
        CGContextRestoreGState(_paint);
    }
}

- (BOOL)selectCustomBrush:(int)number resourcesPath:(NSString *)path
{
    return [self selectRealBrushSection:[NSString stringWithFormat:@"CustomBrush%d", number] resourcesPath:path];
}

- (BOOL)selectRealBrushSection:(NSString *)sectionName resourcesPath:(NSString *)path
{
    _customReady = NO;
    _voiceAmplitudeBias = 0;
    _voiceFrequencyBias = 0;
    [_customSection release];
    _customSection = nil;
    NSString *cfg = KPResourcePath(path, @"en.lproj/KPD3.cfg");
    NSString *pads = KPResourcePath(path, @"Data/Tools/Brushes.MHK");
    KPConfig *config = KPConfigCreateWithFile([cfg fileSystemRepresentation]);
    if (!config)
        return NO;
    const char *section = [sectionName UTF8String];
    BOOL ok = KPConfigHasSection(config, section) && KPPadsOpen([pads fileSystemRepresentation]) == 0;
    if (ok) {
        KPRealBrushSettingsFromConfig(config, section, &_custom);
        // distances are the original's page pixels too (the pads are enlarged below); the dry-out counts touched pixels, scale squared as many
        int scale = MAX(1, (int)lround(_pixelSize.width / MAX(1, self.bounds.size.width)));
        _custom.spacing *= scale; _custom.oscillation *= scale; _custom.shadowOffset *= scale; _custom.glintOffset *= scale;
        _custom.dryOutRate *= scale * scale;
        // the Crayon and the Marker classes have stamps of their own (KPRealBrush.h), the Marker's press 1.5 times the spacing
        if ([sectionName isEqualToString:@"Crayon"]) _custom.style = KPRealBrushCrayon;
        if ([sectionName isEqualToString:@"Marker"]) { _custom.style = KPRealBrushMarker; _custom.spacing = (int)(_custom.spacing * 1.5f); }
        _voiceAmplitudeBias = KPConfigGetInt(config, section, "amplitudeBias", 0);
        _voiceFrequencyBias = KPConfigGetInt(config, section, "frequencyBias", 0);
        for (int i = 0; i < 3; i++) {
            free(_customPads[i]);
            _customPads[i] = NULL;
            KPPad pad;
            if (KPPadForBrush(_custom.brushID, i, &pad) == 0) {
                // the pads are the original's page pixels: this page has scale times as many each way, so they are enlarged to match
                int pw = pad.width * scale, ph = pad.height * scale;
                uint8_t *big = KPScalePad(pad.coverage, pad.width, pad.height, scale);
                _customPads[i] = malloc((size_t)pw * ph);
                memcpy(_customPads[i], big, (size_t)pw * ph);
                free(_customOriginal[i]);
                _customOriginal[i] = big;
                _customPadSizes[i][0] = pw;
                _customPadSizes[i][1] = ph;
            }
        }
        KPPadsClose();
        _customReady = _customPads[0] != NULL;
        [_customSection release];
        _customSection = [sectionName copy];
    }
    KPConfigFree(config);
    if (_voiceInputHandler) _voiceInputHandler(_customReady && _voiceAmplitudeBias > 0 && (_tool == KPToolCustomBrush || _tool == KPToolTouchless));
    return _customReady;
}

- (int)voiceAmplitudeBias { return _voiceAmplitudeBias; }
- (int)voiceFrequencyBias { return _voiceFrequencyBias; }
- (NSString *)activeBrushSection { return _customReady ? _customSection : nil; }

- (KPToolSound *)toolSound
{
    if (![KPPreferences boolForTag:KPPrefToolSounds]) return nil;   // Preferences > Drawing > Tool Sounds
    if (!_toolSound) {
        const char *root = getenv("KP3D_RESOURCES");
        if (!root) return nil;
        _toolSound = [[KPToolSound alloc] initWithResourcesPath:[NSString stringWithUTF8String:root]];
        if (getenv("KP3D_NOSOUND") || getenv("KP3D_CLICKTEST")) {
            _toolSound.play = ^NSTimeInterval(uint16_t soundID, BOOL loop) { return 0; };
            _toolSound.stopLoop = ^{};
        }
    }
    return _toolSound;
}

- (void)toolSoundBeginAt:(NSPoint)viewPoint
{
    KPToolSound *sound = [self toolSound];
    if (!sound) return;
    int custom = 0;
    if (_tool == KPToolCustomBrush && [_customSection hasPrefix:@"CustomBrush"]) custom = [[_customSection substringFromIndex:11] intValue];
    NSString *section = [KPToolSound sectionForTool:_tool custom:custom wholePicture:_wholePicture];
    if (_tool == KPToolStamp && [_stampCels count]) section = @"CyclicBitmapSnd";      // Paint Shapes is the RCyclic tool, whose section is silent
    if (_tool == KPToolCutFree && _cutPolygon) section = @"ModifierCutPolySnd";      // the polygon cut is RCutPoly, not RCutFree
    if (!section) { [sound end]; return; }
    _soundLast = [self bitmapPoint:viewPoint];
    _fxNext = 0;
    [sound beginSection:section];
}

// RDrippy's drips. Its press (FUN_00120cfe) picks the drip scripts of Icons.MHK by the brush size (+0x15c below 3: 3200, 8 of them; below
// 5: 3208, 16; else 3224, 16) and clears the wait; its slot 12 (FUN_00120c22), at each pointer event once the wait (+0x1e8) is over, sets
// the next wait 100 to 150 ms on and starts a random one of them (FUN_00120adc) as a sprite at the pointer in the current colour, whose
// draw callback (FUN_001209a4, and FUN_00120a68 at its end) lays each frame into the picture: a drop hangs from the pointer and runs down,
// and stays. The art is cyan on a pure green key, as the tray's brushes are.
static MHKArchive *KPDripArchive(void)
{
    static MHKArchive *icons;
    static BOOL tried;
    if (!tried) {
        tried = YES;
        const char *root = getenv("KP3D_RESOURCES");
        if (root) icons = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:root], @"en.lproj/Data/Tools/Icons.MHK") fileSystemRepresentation]);
    }
    return icons;
}

- (void)beginDrips
{
    _dripBase = _brushSize < 12 ? 3200 : _brushSize < 25 ? 3208 : 3224;      // the tray's three sizes (8, 18, 32) stand for the engine's size steps
    _dripCount = _dripBase == 3200 ? 8 : 16;
    _dripNext = 0;
    [self dripAt:_last];
}

- (NSUInteger)dripCount { return [_drips count]; }

- (void)dripAt:(NSPoint)viewPoint
{
    NSTimeInterval now = [NSDate timeIntervalSinceReferenceDate];
    if (now < _dripNext || !_dripCount) return;
    MHKArchive *icons = KPDripArchive();
    if (!icons) return;
    _dripNext = now + KPRandomRange(100, 150) / 1000.0;
    MHKPlayer *player = MHKPlayerCreate(icons, (uint16_t)(_dripBase + (int)KPRandomRange(0, _dripCount - 1) % _dripCount));
    if (!player || !MHKPlayerFrameCount(player)) { if (player) MHKPlayerFree(player); return; }
    if (!_drips) _drips = [[NSMutableArray alloc] init];
    NSMutableDictionary *drip = [NSMutableDictionary dictionaryWithObjectsAndKeys:[NSValue valueWithPointer:player], @"player", @0, @"frame",
                                 [NSValue valueWithPoint:viewPoint], @"point", [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]] ?: [NSColor blackColor], @"color", nil];
    [_drips addObject:drip];
    [self layDrip:drip];
    if (!_dripTimer) {
        _dripTimer = [NSTimer timerWithTimeInterval:0.1 target:self selector:@selector(stepDrips) userInfo:nil repeats:YES];
        [[NSRunLoop currentRunLoop] addTimer:_dripTimer forMode:NSRunLoopCommonModes];
    }
}

// Each drip's next frame (the scripts' frames stay 100 ms); a drip whose last frame is laid is done.
- (void)stepDrips
{
    for (NSInteger i = (NSInteger)[_drips count] - 1; i >= 0; i--) {
        NSMutableDictionary *drip = _drips[(NSUInteger)i];
        MHKPlayer *player = [drip[@"player"] pointerValue];
        int frame = [drip[@"frame"] intValue] + 1;
        if (frame >= (int)MHKPlayerFrameCount(player)) { MHKPlayerFree(player); [_drips removeObjectAtIndex:(NSUInteger)i]; continue; }
        drip[@"frame"] = @(frame);
        [self layDrip:drip];
    }
    if (![_drips count]) { [_dripTimer invalidate]; _dripTimer = nil; }
}

// A drip's frame into the picture: its script's rectangle hangs from the pointer as the sprite's from the stage's middle (512, 384), the
// green key left out and the cyan in the drip's colour, its shading kept.
- (void)layDrip:(NSDictionary *)drip
{
    MHKPlayer *player = [drip[@"player"] pointerValue];
    CGSize size = MHKPlayerSize(player);
    CGPoint origin = MHKPlayerOrigin(player);
    size_t w = (size_t)ceil(size.width), h = (size_t)ceil(size.height);
    if (!w || !h || !_paint) return;
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(NULL, w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(cs);
    if (!c) return;
    MHKPlayerDrawFrameAt(player, (uint32_t)[drip[@"frame"] intValue], c, 0, 0, size.height);
    NSColor *color = drip[@"color"];
    double cr = color.redComponent, cg = color.greenComponent, cb = color.blueComponent;
    uint8_t *px = CGBitmapContextGetData(c);
    for (size_t i = 0; i < w * h; i++) {
        uint8_t *q = px + i * 4;
        if (!q[3]) continue;
        double a = q[3] / 255.0, r = q[0] / 255.0 / a, g = q[1] / 255.0 / a, b = q[2] / 255.0 / a;
        double art = 1;
        if (g > 0.7 && r < 0.2 && b < 0.85) art = MAX(0, b / 0.85);      // the key and the art's edge blended into it: the cyan's share
        if (art <= 0.02) { q[0] = q[1] = q[2] = q[3] = 0; continue; }
        double lum = art < 1 ? 0.55 : 0.3 * r + 0.59 * g + 0.11 * b, k = lum / 0.55;
        double shade = MIN(1.0, k), white = MIN(0.4, MAX(0.0, (k - 1.0) * 0.6));
        double out = a * art;
        q[0] = (uint8_t)lround(255 * out * MIN(1.0, cr * shade + white));
        q[1] = (uint8_t)lround(255 * out * MIN(1.0, cg * shade + white));
        q[2] = (uint8_t)lround(255 * out * MIN(1.0, cb * shade + white));
        q[3] = (uint8_t)lround(255 * out);
    }
    CGImageRef img = CGBitmapContextCreateImage(c);
    CGContextRelease(c);
    if (!img) return;
    // stage points to the page's pixels: the page's points are the stage's, its bitmap _pixelSize over its bounds
    CGFloat k = _pixelSize.width / MAX(1, self.bounds.size.width);
    CGPoint at = [self bitmapPoint:[drip[@"point"] pointValue]];
    CGRect r = CGRectMake(at.x + (origin.x - 512) * k, at.y - (origin.y - 384) * k - size.height * k, size.width * k, size.height * k);
    CGContextSaveGState(_paint);
    CGContextSetInterpolationQuality(_paint, kCGInterpolationHigh);
    CGContextDrawImage(_paint, r, img);
    CGContextRestoreGState(_paint);
    CGImageRelease(img);
    [self setNeedsDisplay:YES];
}

- (void)toolSoundMoveTo:(NSPoint)viewPoint
{
    if (!_toolSound || !_toolSound.active) return;
    CGPoint b = [self bitmapPoint:viewPoint];
    [_toolSound moveByX:b.x - _soundLast.x y:_soundLast.y - b.y];       // bitmap points run up; the sounds' y is down
    _soundLast = b;
    if (_tool == KPToolDrippy) {                    // RDrippy (FUN_00120c22): every 100 to 150 ticks the effect sound, unless it is still sounding
        NSTimeInterval now = [NSDate timeIntervalSinceReferenceDate];
        if (now >= _fxNext) {
            [_toolSound playSpecialFx:YES];
            _fxNext = now + KPRandomRange(100, 150) / 60.0;
        }
    }
}

// The engine's level (this + 0x5ac): the spectrum's peak times amplitudeBias / 100. The shell's loudness 0...1 stands for a peak of 100.
- (double)voiceEngineLevel
{
    return _voiceLevel < 0 ? 0 : _voiceLevel * 100.0 * _voiceAmplitudeBias / 100.0;
}

// A voice stamp as the engine lays it (CustomVoiceBrush slot 19, FUN_00123c7c): not the pad but a PaintOval of the hue-turned colour,
// its half size random up to (pitch term + 100) / 100 (at most 4 times the size index 1...3), the place scattered by the slot 65
// jitter (FUN_0012d372: a radius random below min(level * size index, oscillation), a random direction) once the level is not 0.
// Returns the oval as a pad in _voiceDotPad and its offset from the stroke point.
- (void)voiceDotPad:(uint8_t **)pad width:(int *)width height:(int *)height offsetX:(int *)dx offsetY:(int *)dy
{
    int sizeIndex = KPPadSizeIndex(_brushSize) + 1;
    double level = [self voiceEngineLevel];
    if (level < 5) level = 0;
    double pitch = (level > 0 && _voicePitchBin >= 0) ? _voicePitchBin * 10.0 * _voiceFrequencyBias / 100.0 : 0;
    int range = MAX((int)((pitch + 100.0) / 100.0), 1);
    int half = MIN((int)(random() % range) + 1, sizeIndex * 4);
    // the engine's sizes are the original page's pixels: the shell's page is finer, so the dot and its scatter are scaled up to its pixels
    // (drawn as they are, a quiet voice laid a hairline of one-pixel dots)
    int k = MAX(1, MIN(4, (int)lround(_pixelSize.width / MAX(1.0, self.bounds.size.width))));
    int side = (2 * half + 1) * k;
    double r0 = (half + 0.5) * k, c0 = (side - 1) / 2.0;
    for (int y = 0; y < side; y++)
        for (int x = 0; x < side; x++) {
            double ox = (x - c0) / r0, oy = (y - c0) / r0;
            _voiceDotPad[y * side + x] = (ox * ox + oy * oy <= 1) ? 255 : 0;
        }
    int radius = MIN((int)level * sizeIndex, _custom.oscillation);
    *dx = *dy = 0;
    if (level > 0 && radius > 0) {
        int r = (int)(random() % radius);
        double angle = (random() % 360) * 0.017453292;
        *dx = (int)(cos(angle) * r) * k;
        *dy = (int)(sin(angle) * r) * k;
    }
    *pad = _voiceDotPad;
    *width = *height = side;
}

- (void)voiceTurnColor:(uint8_t *)rgb
{
    // FUN_0012d79e: the level (peak magnitude times amplitudeBias) must reach 5 on the engine's scale and the shifted pitch exceed 10,
    // else the colour stays
    if (_voiceAmplitudeBias <= 0 || _voiceFrequencyBias <= 0 || _voiceLevel < 0 || _voicePitchBin < 0) return;
    if ([self voiceEngineLevel] < 5) return;
    double shift = _voicePitchBin * 10.0 * _voiceFrequencyBias / 100.0;
    if (shift <= 10) return;
    NSColor *base = [NSColor colorWithDeviceRed:rgb[0] / 255.0 green:rgb[1] / 255.0 blue:rgb[2] / 255.0 alpha:1];
    CGFloat hue, sat, bri, alpha;
    [base getHue:&hue saturation:&sat brightness:&bri alpha:&alpha];
    double degrees = fmod(hue * 360.0 + shift, 360.0);
    NSColor *turned = [NSColor colorWithDeviceHue:degrees / 360.0 saturation:sat brightness:bri alpha:1];
    rgb[0] = (uint8_t)lround([turned redComponent] * 255);
    rgb[1] = (uint8_t)lround([turned greenComponent] * 255);
    rgb[2] = (uint8_t)lround([turned blueComponent] * 255);
}

- (void)setTool:(KPTool)tool
{
    _movieToolIndex = 0;   // choosing a tool turns a movie tool off
    _grabHand = _bigEraser = NO;   // and the trays' grab hand and Big Eraser: the shell sets them again after choosing their tool
    if (tool != _tool) [self endTextEdit];
    if (tool != _tool) [self endEngineStroke];   // a stroke on the engine path belongs to the tool that began it
    if (tool != _tool && tool != KPToolCutSquare && tool != KPToolCutCircle && tool != KPToolCutFree && tool != KPToolStamp) [self dropCutPiece];      // a floating piece goes down when another tool is taken (Make Sticker keeps it)
    _tool = tool;
    if (_voiceInputHandler) _voiceInputHandler(_voiceAmplitudeBias > 0 && (tool == KPToolCustomBrush || tool == KPToolTouchless));
}

// One stamp of the custom brush: the pad is picked by size, shifted by a random amount up to `oscillation` pixels
// either way (the engine's oscillation setting: how far the pad varies from the centre) and laid down with the
// shadow, glint and paint passes of the real brush.
- (BOOL)selectPattern:(int)index resourcesPath:(NSString *)path
{
    if (index < 0) {   // back to the shell's stripes
        if (_patternTile) CGImageRelease(_patternTile);
        _patternTile = NULL;
        return YES;
    }
    NSString *file = KPResourcePath(path, @"en.lproj/Data/Tools/Tp.MHK");
    MHKArchive *archive = MHKArchiveOpen([file fileSystemRepresentation]);
    if (!archive) return NO;
    size_t length = 0;
    // The palette (FUN_000f3b98) lists the 48 x 48 swatches tBMP 21400 + i (colour) and 21500 + i (grey); the fill takes the pattern id
    // minus 1000 (the same function lowers it by 1000 after listing), i.e. the full tiles 20400 + i and 20500 + i.
    uint16_t base = index < 49 ? 20400 + index : 20500 + index - 49;
    _patternGrey = index >= 49;
    const uint8_t *data = MHKArchiveResourceData(archive, 'tBMP', base, &length);
    if (!data) data = MHKArchiveResourceData(archive, 'tBMP', (uint16_t)(base + 1000), &length);
    CGImageRef tile = data ? MHKImageCreate(data, length, NULL) : NULL;
    MHKArchiveClose(archive);
    if (!tile) return NO;
    if (_patternSource) CGImageRelease(_patternSource);
    _patternSource = CGImageRetain(tile);
    // The fill blits its tiles with the engine's mode 8, which the port's blit maps to QuickDraw's transparent mode (table at 0x296d16,
    // entry 8 = 36): source pixels equal to the background colour (white) are not drawn, so the tile is keyed on white.
    {
        size_t tw = CGImageGetWidth(tile), th = CGImageGetHeight(tile);
        CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
        CGContextRef cx = CGBitmapContextCreate(NULL, tw, th, 8, tw * 4, space, kCGImageAlphaPremultipliedLast);
        CGColorSpaceRelease(space);
        if (cx) {
            CGContextDrawImage(cx, CGRectMake(0, 0, tw, th), tile);
            uint8_t *px = CGBitmapContextGetData(cx);
            for (size_t i = 0; i < tw * th; i++)
                if (px[i * 4] == 255 && px[i * 4 + 1] == 255 && px[i * 4 + 2] == 255 && px[i * 4 + 3] == 255) memset(px + i * 4, 0, 4);
            CGImageRef keyed = CGBitmapContextCreateImage(cx);
            CGContextRelease(cx);
            if (keyed) { CGImageRelease(tile); tile = keyed; }
        }
    }
    if (_patternTile) CGImageRelease(_patternTile);
    _patternTile = tile;
    return YES;
}

- (BOOL)selectGradient:(int)index resourcesPath:(NSString *)path
{
    NSString *file = KPResourcePath(path, @"en.lproj/Data/Tools/Tp.MHK");
    MHKArchive *archive = MHKArchiveOpen([file fileSystemRepresentation]);
    if (!archive) return NO;
    size_t length = 0;
    const uint8_t *data = MHKArchiveResourceData(archive, 'grad', 21300, &length);
    KPGradient g;
    BOOL ok = data && KPGradientRead(data, length, index, &g) == 0;
    if (ok) {
        _gradient = g;
        _gradientReady = YES;
    }
    MHKArchiveClose(archive);
    return ok;
}

- (BOOL)selectTexture:(int)index resourcesPath:(NSString *)path
{
    free(_texture);
    _texture = NULL;
    if (index <= 0) return YES;
    MHKArchive *archive = MHKArchiveOpen([KPResourcePath(path, @"Data/Tools/TextureMaps.MHK") fileSystemRepresentation]);
    if (!archive) return NO;
    size_t length;
    const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(12300 + index), &length);
    if (data && length > 8) {
        int w = (data[0] << 8) | data[1], h = (data[2] << 8) | data[3], rowBytes = (data[4] << 8) | data[5];
        if (w > 0 && h > 0 && rowBytes >= w && length >= (size_t)8 + (size_t)rowBytes * h) {
            _texture = malloc((size_t)w * h);
            for (int y = 0; y < h; y++) memcpy(_texture + (size_t)y * w, data + 8 + (size_t)y * rowBytes, (size_t)w);
            _textureWidth = w;
            _textureHeight = h;
        }
    }
    MHKArchiveClose(archive);
    return _texture != NULL;
}

// The blur brush's pads: [BlurBrush] of KPD3.cfg is only brushID = 1001, so its pads are the round ones 1001's three sizes. Needs
// KP3D_RESOURCES; without it the shell blurs the circle itself.
- (BOOL)loadBlurPads
{
    if (_blurTried) return _blurReady;
    _blurTried = YES;
    const char *root = getenv("KP3D_RESOURCES");
    if (!root) return NO;
    NSString *file = KPResourcePath([NSString stringWithUTF8String:root], @"Data/Tools/Brushes.MHK");
    if (KPPadsOpen([file fileSystemRepresentation]) != 0) return NO;
    int scale = MAX(1, (int)lround(_pixelSize.width / MAX(1, self.bounds.size.width)));
    for (int i = 0; i < 3; i++) {
        KPPad pad;
        if (KPPadForBrush(1001, i, &pad) == 0) {
            // the original's page pixels, enlarged to this page's as the real brushes' pads are (selectRealBrushSection:)
            _blurPads[i] = KPScalePad(pad.coverage, pad.width, pad.height, scale);
            _blurPadSizes[i][0] = pad.width * scale;
            _blurPadSizes[i][1] = pad.height * scale;
        }
    }
    KPPadsClose();
    _blurReady = _blurPads[0] != NULL;
    return _blurReady;
}

// A smear stroke from a to b (the engine's RSmearBrush, see KPSmearBrush.h): the square carries the picture under it a step at a
// time, one step every `spacing` = 2 pixels of [SmearBrush] in KPD3.cfg (brushID 1001, the round pads of the blur brush).
// The carried paint goes on from one segment to the next of the same drag (the original's brush keeps it from the press to the
// release); a segment that does not start where the last one ended, or a new press, starts a fresh carry.
- (void)smearStrokeFromBitmapPoint:(CGPoint)a to:(CGPoint)b
{
    int index = KPPadSizeIndex(_brushSize);
    while (index > 0 && !_blurPads[index]) index--;
    int pw = _blurPadSizes[index][0], ph = _blurPadSizes[index][1], pen = MAX(pw, ph);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long ax = lround(a.x), ay = h - 1 - lround(a.y), bx = lround(b.x), by = h - 1 - lround(b.y);
    if (!_smearCarry || _smearPen != pen || _smearX != ax || _smearY != ay) {
        [self endSmear];
        _smearCarry = malloc((size_t)pen * (size_t)pen * 4);
        if (!_smearCarry) return;
        _smearPen = pen;
        KPSmearBrushReset(_smearCarry, pen);
        _smearLeft = (int)ax - pen / 2;
        _smearTop = (int)ay - pen / 2;
    }
    long longest = MAX(labs(bx - ax), labs(by - ay));
    int steps = (int)(longest / 2) + 1;
    long px = ax, py = ay;
    for (int i = 1; i <= steps; i++) {
        long tx = ax + (bx - ax) * i / steps, ty = ay + (by - ay) * i / steps;
        KPSmearBrushStep(CGBitmapContextGetData(_paint), (int)w, (int)h, CGBitmapContextGetBytesPerRow(_paint),
                         _smearCarry, _blurPads[index], pw, ph, pen, &_smearLeft, &_smearTop, (int)(tx - px), (int)(ty - py));
        px = tx; py = ty;
    }
    _smearX = bx;
    _smearY = by;
}

- (void)endSmear
{
    free(_smearCarry);
    _smearCarry = NULL;
}

// One stamp of the blur brush (the engine's RBlurBrush slot 19, see KPBlurBrush.h).
- (void)blurStampAtBitmapPoint:(CGPoint)center
{
    int index = KPPadSizeIndex(_brushSize);
    while (index > 0 && !_blurPads[index]) index--;
    int pw = _blurPadSizes[index][0], ph = _blurPadSizes[index][1];
    long h = (long)_pixelSize.height;
    KPBlurBrushStamp(CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)_pixelSize.height, CGBitmapContextGetBytesPerRow(_paint),
                     _blurPads[index], pw, ph, (int)center.x - pw / 2, (int)(h - 1 - center.y) - ph / 2);
}

// KP3D_ENGINE=1: the real brushes are drawn by the reconstructed engine: the page turns the host's press, drags and release into the tool
// manager's messages and the real brush tool (src/Engine) stamps the pads. The state the original's brush keeps itself (voice sized pad,
// oscillation, texture map) is supplied per stamp by `engineBeforeStamp:`. A stroke goes on while each segment starts where the last
// one ended; otherwise a new one starts.
- (BOOL)engineCanDrawBrush
{
    return getenv("KP3D_ENGINE") != NULL;
}

static void KPEngineSpiralStart(void *context, int x, int y)
{
    (void)x; (void)y;
    KPCanvasView *v = (KPCanvasView *)context;
    [v beginSpiralAt:[v engineLastPoint]];
}

static void KPEngineSpiralTick(void *context) { [(KPCanvasView *)context spiralStep]; }

- (NSPoint)engineLastPoint { return _last; }

static void KPEngineLingerTick(void *context)
{
    KPCanvasView *v = (KPCanvasView *)context;
    if ([v lingerHasParticles]) [v particleStep];
    if ([v lingerHasTouchless]) [v touchlessStep];
}

static bool KPEngineLingers(void *context)
{
    KPCanvasView *v = (KPCanvasView *)context;
    return [v lingerHasParticles] || [v lingerHasTouchless];
}

- (BOOL)lingerHasParticles { return _particleTimer != nil; }
- (BOOL)lingerHasTouchless { return _touchlessTimer != nil; }

// KP3D_ENGINE=1: the particle emitter and the touchless brushes are a timer tool of the page that goes on ticking after the release
// (`lingers`) until the shell's own step says it is done.
- (void)engineLingerBeginAt:(CGPoint)b ending:(BOOL)particles
{
    if (particles) { [_touchlessTimer invalidate]; _touchlessTimer = nil; }
    else { [_particleTimer invalidate]; _particleTimer = nil; if (_particlesLive) { RParticleSystem_Free(&_particles); _particlesLive = NO; } }
    if (getenv("KP3D_ENGINE_TRACE")) fprintf(stderr, "engine: lingering timer tool\n");
    if (_lingerLive) KPEnginePageFree(&_lingerPage);
    long h = (long)_pixelSize.height;
    KPEnginePageInit(&_lingerPage, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
    KPEnginePageSetTimer(&_lingerPage, NULL, KPEngineLingerTick, NULL, self);
    KPEnginePageSetLingers(&_lingerPage, KPEngineLingers);
    KPEnginePageMouseDown(&_lingerPage, (int)b.x, (int)(h - 1 - (long)b.y));
    _lingerLive = YES;
}

- (void)engineLingerIdle
{
    if (!_lingerLive) return;
    KPEnginePageIdle(&_lingerPage);
    if (![self lingerHasParticles] && ![self lingerHasTouchless]) {
        KPEnginePageFree(&_lingerPage);
        _lingerLive = NO;
    }
}

- (void)engineIdle
{
    if (_engineStroke) KPEnginePageIdle(&_enginePage);
}

static void KPEngineDragCommit(RDragTool *tool, void *context)
{
    (void)tool;
    [(KPCanvasView *)context engineDragCommit];
}

- (void)engineDragCommit
{
    if (getenv("KP3D_ENGINE_TRACE")) fprintf(stderr, "engine: drag-box commit\n");
    [self strokeFrom:_lineStart to:_engineDragEnd];
}

static void KPEnginePathCommit(RPathTool *tool, void *context)
{
    [(KPCanvasView *)context enginePathCommit:tool];
}

// The path tool's release: the vertices come back as the shell's polygon list (bitmap points, row 0 at the bottom) and the shell fills
// or cuts them.
- (void)enginePathCommit:(RPathTool *)tool
{
    if (getenv("KP3D_ENGINE_TRACE")) fprintf(stderr, "engine: path commit, %d vertices\n", tool->count);
    long h = (long)_pixelSize.height;
    if (!_polyPoints) _polyPoints = [[NSMutableArray alloc] init];
    [_polyPoints removeAllObjects];
    for (int i = 0; i < tool->count; i++)
        [_polyPoints addObject:[NSValue valueWithPoint:NSMakePoint(tool->x[i], h - 1 - tool->y[i])]];
    [self finishPoly];
}

// The stroke tools whose paint stays the shell's own per-segment code: under KP3D_ENGINE=1 their press, moves and release still go
// through the path tool of the page, whose per-vertex step lays each segment.
static BOOL KPIsTrailTool(KPTool t)
{
    switch (t) {
    case KPToolStamp: case KPToolABC: case KPToolPencil: case KPToolBrush: case KPToolEraser: case KPToolMosaic: case KPToolSpray:
    case KPToolAirbrush: case KPToolSplat: case KPToolLeakyPen: case KPToolLoopingLine: case KPToolLoopingLine2: case KPToolScratchyPen:
    case KPToolGarland: case KPToolWhispyCircle: case KPToolTriSpin: case KPToolMirror8: case KPToolBricks:
    case KPToolLog: case KPToolTree: case KPToolDotToDot: case KPToolMadonna: case KPToolPoly:
        return YES;
    default:
        return NO;
    }
}

static void KPEngineTrailStep(RPathTool *tool, void *context)
{
    [(KPCanvasView *)context engineTrailStep:tool];
}

// The path tool's per-vertex step for the trail tools (stamp, letters): the shell paints the segment from the previous vertex to the new
// one; the release's repeat of the last point is not a new vertex.
- (void)engineTrailStep:(RPathTool *)tool
{
    if (tool->count == 1) { [self strokeFrom:_last to:_last]; return; }
    if (!_trailPending) return;   // the release repeats the last vertex: not a new segment
    _trailPending = NO;
    [self strokeFrom:_trailFrom to:_trailTo];
}

static void KPEngineBeforeStamp(RRealBrushTool *tool, void *context)
{
    [(KPCanvasView *)context engineBeforeStamp:tool];
}

- (void)engineBeforeStamp:(RRealBrushTool *)tool
{
    if (_voiceAmplitudeBias > 0 && _voiceLevel >= 0) {
        // a voice brush with a microphone: the engine's oval dot, without the pad's shadow, glint or spatter, nor a texture
        uint8_t *dot;
        [self voiceDotPad:&dot width:&tool->padWidth height:&tool->padHeight offsetX:&tool->offsetX offsetY:&tool->offsetY];
        tool->pad = dot;
        memset(&tool->settings, 0, sizeof tool->settings);
        tool->settings.spacing = _custom.spacing;
        tool->settings.textureBias = 1;
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        tool->rgb[0] = (uint8_t)lround([rgb redComponent] * 255);
        tool->rgb[1] = (uint8_t)lround([rgb greenComponent] * 255);
        tool->rgb[2] = (uint8_t)lround([rgb blueComponent] * 255);
        [self voiceTurnColor:tool->rgb];
        tool->texture = NULL;
        return;
    }
    int oscillation = _custom.oscillation;
    int index = KPPadSizeIndex(_brushSize);
    while (index > 0 && !_customPads[index]) index--;
    tool->pad = _customPads[index];
    tool->padWidth = _customPadSizes[index][0];
    tool->padHeight = _customPadSizes[index][1];
    tool->offsetX = oscillation ? KPRandomRange(-oscillation, oscillation) : 0;
    tool->offsetY = oscillation ? KPRandomRange(-oscillation, oscillation) : 0;
    tool->texture = _texture;
    tool->textureWidth = _textureWidth;
    tool->textureHeight = _textureHeight;
    tool->textureInvert = (KPModifierFlags() & NSEventModifierFlagOption) != 0;
}

- (void)endEngineStroke
{
    if (!_engineStroke) return;
    if (getenv("KP3D_ENGINE_TRACE")) fprintf(stderr, "engine: stroke end\n");
    KPEnginePageMouseUp(&_enginePage, _engineX, _engineY);
    KPEnginePageFree(&_enginePage);
    _engineStroke = NO;
}

- (void)engineStrokeFromBitmapPoint:(CGPoint)a to:(CGPoint)b
{
    [self engineStrokeKind:-1 from:a to:b];
}

// kind: -1 the real brush, else an RPadBrushKind (blur or smear, on the blur pads)
- (void)engineStrokeKind:(int)kind from:(CGPoint)a to:(CGPoint)b
{
    long h = (long)_pixelSize.height;
    int ax = (int)a.x, ay = (int)(h - 1 - (long)a.y), bx = (int)b.x, by = (int)(h - 1 - (long)b.y);
    // a click (a segment of no length) is a press of its own, as repeated clicks at one place pile up
    if (_engineStroke && (_engineX != ax || _engineY != ay || (ax == bx && ay == by))) [self endEngineStroke];
    if (!_engineStroke) {
        KPEnginePageInit(&_enginePage, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
        if (kind == RPadBrushExtrusion) {
            int index = KPPadSizeIndex(_brushSize);
            while (index > 0 && !_extPads[index]) index--;
            KPEnginePageSetPadBrush(&_enginePage, RPadBrushExtrusion, _extPads[index], _extPadSizes[index][0], _extPadSizes[index][1]);
            NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
            uint8_t color[3] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255)};
            RPadBrushToolSetExtrusion(&_enginePage.padBrush, _extGlints[index], _extGlintSizes[index][0], _extGlintSizes[index][1], index > 0 ? 2 : 1, color);
        } else if (kind >= 0) {
            int index = KPPadSizeIndex(_brushSize);
            while (index > 0 && !_blurPads[index]) index--;
            KPEnginePageSetPadBrush(&_enginePage, (RPadBrushKind)kind, _blurPads[index], _blurPadSizes[index][0], _blurPadSizes[index][1]);
        } else {
            int index = KPPadSizeIndex(_brushSize);
            while (index > 0 && !_customPads[index]) index--;
            NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
            uint8_t color[3] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255)};
            KPEnginePageSetRealBrush(&_enginePage, _customOriginal[index], _customPadSizes[index][0], _customPadSizes[index][1], &_custom, color, drand48);
            KPEnginePageBrush(&_enginePage)->beforeStamp = KPEngineBeforeStamp;
            KPEnginePageBrush(&_enginePage)->context = self;
        }
        KPEnginePageMouseDown(&_enginePage, ax, ay);
        _engineStroke = YES;
    }
    if (bx != ax || by != ay) KPEnginePageMouseDragged(&_enginePage, bx, by);
    _engineX = bx;
    _engineY = by;
}

- (void)customStampAtBitmapPoint:(CGPoint)center
{
    long h = (long)_pixelSize.height;
    NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    uint8_t color[3] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255)};
    if (_voiceAmplitudeBias > 0 && _voiceLevel >= 0) {
        // a voice brush with a microphone lays the engine's oval dot (see voiceDotPad), not the section's pad
        uint8_t *dot;
        int pw, ph, dx, dy;
        [self voiceDotPad:&dot width:&pw height:&ph offsetX:&dx offsetY:&dy];
        [self voiceTurnColor:color];
        KPRealBrushSettings plain;
        memset(&plain, 0, sizeof plain);
        plain.textureBias = 1;
        unsigned dry = 0;
        KPRealBrushStamp(CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)_pixelSize.height, CGBitmapContextGetBytesPerRow(_paint),
                         dot, pw, ph, (int)center.x - pw / 2 + dx, (int)(h - 1 - center.y) - ph / 2 + dy, &plain, color, drand48, &dry);
        return;
    }
    int oscillation = _custom.oscillation;
    int index = KPPadSizeIndex(_brushSize);
    while (index > 0 && !_customPads[index]) index--;
    int pw = _customPadSizes[index][0], ph = _customPadSizes[index][1];
    int dx = oscillation ? KPRandomRange(-oscillation, oscillation) : 0;
    int dy = oscillation ? KPRandomRange(-oscillation, oscillation) : 0;
    KPRealBrushSetTexture(_texture, _textureWidth, _textureHeight, (KPModifierFlags() & NSEventModifierFlagOption) != 0);   // Option inverts the texture (the flag at +0x17c)
    if (_tool == KPToolBrush && _custom.smearBias > 0) {      // the paint brush's load: the colour at the press, muddied as it goes
        if (!_brushLoad || _brushLoadW != pw || _brushLoadH != ph || !_brushLoadFilled) {
            free(_brushLoad);
            _brushLoad = malloc((size_t)pw * ph * 3);
            _brushLoadW = pw; _brushLoadH = ph; _brushLoadFilled = YES;
            for (size_t i = 0; _brushLoad && i < (size_t)pw * ph; i++) memcpy(_brushLoad + i * 3, color, 3);
        }
        KPRealBrushSetCarry(_brushLoad, _custom.smearBias);
    }
    KPRealBrushStamp(CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)_pixelSize.height, CGBitmapContextGetBytesPerRow(_paint),
                     _customPads[index], pw, ph, (int)center.x - pw / 2 + dx, (int)(h - 1 - center.y) - ph / 2 + dy, &_custom, color, drand48, &_customDry);
    KPRealBrushSetCarry(NULL, 0);
    KPRealBrushSetTexture(NULL, 0, 0, 0);
}

- (void)beginSpiralAt:(NSPoint)point
{
    CGPoint b = [self bitmapPoint:point];
    _spiralAngle = 0; _spiralRadius = 1.5f;
    _spiralCentre = b; _spiralPen = b; _spiralColor = 0;
    for (int p = 0; p < 2; p++)
        for (int i = 0; i < 16; i++)
            for (int c = 0; c < 3; c++) _spiralPalette[p][i][c] = (uint8_t)KPRandomRange(0, 255);
}

// While the button is held the engine steps the spiral as fast as it is called (FUN_0013996e, one step a call, from the hold loop), far more
// often than a 60 a second timer: eight steps a tick, or it grew a few points a second and looked like nothing.
- (void)spiralTick
{
    for (int i = 0; i < 8; i++) [self spiralStep];
}

// One step of the spiral, from the pen position to the next point (see the comment on _spiralAngle).
- (void)spiralStep
{
    NSEventModifierFlags flags = KPModifierFlags();
    BOOL control = flags & NSEventModifierFlagControl, shift = flags & NSEventModifierFlagShift, option = flags & NSEventModifierFlagOption;
    int palette = (!control && shift) ? 1 : 0;
    float growth = control ? 0.2f : shift ? 0.075f : 0.08f;
    if (!option)
        _spiralColor = (_spiralColor + 1) % 16;
    // the engine's page pixels are the page's points: the radius and the pen are scaled to this page's pixels (twice as many), or the
    // spiral came out half its size
    CGFloat k = _pixelSize.width / MAX(1, self.bounds.size.width);
    CGPoint next = CGPointMake(_spiralCentre.x + cosf(_spiralAngle) * _spiralRadius * k, _spiralCentre.y + sinf(_spiralAngle) * _spiralRadius * k);
    const uint8_t *rgb = _spiralPalette[palette][_spiralColor];
    CGContextSaveGState(_paint);
    CGContextSetLineWidth(_paint, k);           // the pen width field (this + 0x30) is 1 from the base constructor FUN_0013bb40 and the spiral never changes it
    CGContextSetLineJoin(_paint, kCGLineJoinRound);
    CGContextSetLineCap(_paint, kCGLineCapRound);
    CGContextSetRGBStrokeColor(_paint, rgb[0] / 255.0, rgb[1] / 255.0, rgb[2] / 255.0, 1);
    CGContextBeginPath(_paint);
    CGContextMoveToPoint(_paint, _spiralPen.x, _spiralPen.y);
    CGContextAddLineToPoint(_paint, next.x, next.y);
    CGContextStrokePath(_paint);
    CGContextRestoreGState(_paint);
    _spiralAngle = _spiralAngle >= 6.2831855f ? 0 : _spiralAngle + 0.19634955f;
    _spiralRadius += growth;
    _spiralPen = next;
    [self setNeedsDisplay:YES];
}

// The extrusion brush's pads: [ExtrusionBrush] brushID = 1013 (1013 to 1015) and the glint pads tBMP 0x406 + size with the engine's size 2...4 for our index 0...2 (1028 to 1030: 15, 19 and 25 pixels beside the pads' 12, 19 and 26; size above 2 moves the glint 2 pixels, else 1).
// Needs KP3D_RESOURCES; without it the shell stamps a synthetic round pad.
- (BOOL)loadExtrusionPads
{
    if (_extTried) return _extReady;
    _extTried = YES;
    const char *root = getenv("KP3D_RESOURCES");
    if (!root) return NO;
    NSString *file = KPResourcePath([NSString stringWithUTF8String:root], @"Data/Tools/Brushes.MHK");
    if (KPPadsOpen([file fileSystemRepresentation]) != 0) return NO;
    for (int i = 0; i < 3; i++) {
        KPPad pad;
        if (KPPadGet(1013 + i, &pad) == 0) {
            _extPads[i] = malloc((size_t)pad.width * pad.height);
            memcpy(_extPads[i], pad.coverage, (size_t)pad.width * pad.height);
            _extPadSizes[i][0] = pad.width;
            _extPadSizes[i][1] = pad.height;
        }
        if (KPPadGet(0x406 - 2 + i, &pad) == 0) {
            _extGlints[i] = malloc((size_t)pad.width * pad.height);
            memcpy(_extGlints[i], pad.coverage, (size_t)pad.width * pad.height);
            _extGlintSizes[i][0] = pad.width;
            _extGlintSizes[i][1] = pad.height;
        }
    }
    KPPadsClose();
    _extReady = _extPads[0] != NULL;
    return _extReady;
}

- (void)extrusionPadStampAtBitmapPoint:(CGPoint)center
{
    int index = KPPadSizeIndex(_brushSize);
    while (index > 0 && !_extPads[index]) index--;
    int pw = _extPadSizes[index][0], ph = _extPadSizes[index][1];
    long h = (long)_pixelSize.height;
    NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    uint8_t brush[3] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255)};
    KPExtrusionBrushStamp(CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)_pixelSize.height, CGBitmapContextGetBytesPerRow(_paint),
                          _extPads[index], pw, ph, _extGlints[index], _extGlintSizes[index][0], _extGlintSizes[index][1],
                          index > 0 ? 2 : 1, brush, (int)center.x - pw / 2, (int)(h - 1 - center.y) - ph / 2);
}

// Extrusion (RExtrusionBrush, FUN_0012597e): the brush's pad is an 8-bit mask. Each stamp does three passes over the
// pad's rectangle: a shadow at (+3, +3) darkening by mask * 0.0001968504 (at most 5%); a highlight at (+1, +1)
// ((+2, +2) for pads past the second size), limited to the upper left half of the pad plus two pixels, blending
// towards white by mask * 0.001968504 (at most about half); then the pad in the brush colour with the weight
// mask * 0.003937008 (full at 254). The engine loads its pads from resources `tBMP` 0x406 + size (BrushPads);
// the shell uses a round pad with a soft edge, the same for all three passes.
- (void)extrusionStampAtBitmapPoint:(CGPoint)center
{
    uint8_t *data = CGBitmapContextGetData(_paint);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
    long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
    long size = MAX((long)(_brushSize / 2), 3);                 // pad diameter
    long left = (long)center.x - size / 2, top = h - 1 - (long)center.y - size / 2;
    NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    uint8_t brush[3] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255)};
    long offsets[3] = {3, size > 6 ? 2 : 1, 0};
    for (int pass = 0; pass < 3; pass++)
        for (long iy = 0; iy < size; iy++)
            for (long ix = 0; ix < size; ix++) {
                double dist = hypot(ix + 0.5 - size / 2.0, iy + 0.5 - size / 2.0);
                double cover = fmin(fmax(size / 2.0 - dist + 0.5, 0), 1);
                int mask = (int)lround(cover * 254);
                if (!mask) continue;
                if (pass == 1 && (iy >= size / 2 + 2 || ix >= size / 2 + 2)) continue;
                long x = left + ix + offsets[pass], y = top + iy + offsets[pass];
                if (x < 0 || y < 0 || x >= w || y >= h) continue;
                uint8_t *px = data + (size_t)y * rowBytes + (size_t)x * 4;
                if (pass == 0) {
                    float f = 1.0f - mask * 0.0001968504f;
                    for (int c = 0; c < 3; c++) px[c] = (uint8_t)(px[c] * f);
                } else if (pass == 1) {
                    float f = mask * 0.001968504f, g = 1 - f;
                    for (int c = 0; c < 3; c++) px[c] = (uint8_t)(px[c] * g + f * 255 + 0.5f);
                } else {
                    float f = mask * 0.003937008f, g = 1 - f;
                    for (int c = 0; c < 3; c++) px[c] = (uint8_t)fminf(brush[c] * f + px[c] * g + 0.5f, 255);
                    px[3] = (uint8_t)fminf(255 * f + px[3] * g + 0.5f, 255);
                }
            }
}

// A tool that acts once, on the click's release, instead of along the drag: the warps and the Mega Mixer's colour effects.
- (BOOL)isClickTool
{
    return KPIsWarpTool(_tool) || (_wholePicture && KPIsWholePictureEffectTool(_tool));
}

// The Mega Mixer's colour effects (RPixelFX slot 53, RSepia FUN_00019d14, RLighten FUN_00017834): every pixel of the picture goes through the
// effect once. Option is the alternate mode as for the brushes (Lighten darkens, Strip Color takes one step of saturation off).
- (void)applyEffectToWholePicture
{
    [self bakeBackground];
    [self flattenOntoPaper];      // the original's picture is opaque: its white paper takes the effect too (X-ray turns it black, Emboss grey)
    BOOL option = (KPModifierFlags() & NSEventModifierFlagOption) != 0;
    CGFloat w = _pixelSize.width, h = _pixelSize.height, r = ceil(hypot(w, h) / 2) + 1;
    CGPoint mid = CGPointMake(w / 2, h / 2);
    [self beginEffectStroke];
    if (_tool == KPToolEmboss) [self applyNeighborEffect:KPNeighborEmboss atBitmapPoint:mid radius:r];
    else {
        KPEffect effect = _tool == KPToolXRay ? KPEffectXRay : _tool == KPToolNuclear ? KPEffectNuclear : _tool == KPToolLighten ? KPEffectLighten :
                          _tool == KPToolSepia ? KPEffectSepia : _tool == KPToolColorize ? KPEffectColorize : _tool == KPToolStripColor ? KPEffectStripColor :
                          _tool == KPToolPointilize ? KPEffectPointilize : _tool == KPToolPosterize ? KPEffectPosterize : KPEffectSolarize;
        if (effect == KPEffectColorize) {
            NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
            KPSetBrushColor((uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255));
        }
        _effectAlternate = (effect == KPEffectLighten || effect == KPEffectStripColor) && option;
        [self applyEffect:effect atBitmapPoint:mid radius:r];
    }
    [self endEffectStroke];
    [self setNeedsDisplay:YES];
}

// How many of this page's pixels make one of the engine's, a whole number: the engine's page is the size of the view, this one finer (twice
// in the app). The pens' sizes read from the engine (radii, line widths, dots, speeds) are in its pixels.
- (CGFloat)enginePixel
{
    return MAX(1, round(_pixelSize.width / MAX(1, self.bounds.size.width)));
}

// The picture's bytes kept at the press for the pens that redraw their shape at every move (the engine's FUN_00120452 copies the picture
// to the tool's own buffer and FUN_00120482 puts it back). The bytes are copied, not kept as an image of the context: the Rainbow and
// the Color tile write the picture's memory directly, which an image made from the context would share.
- (void)takeDragBase
{
    size_t n = CGBitmapContextGetBytesPerRow(_paint) * CGBitmapContextGetHeight(_paint);
    free(_dragBase);
    _dragBase = malloc(n);
    if (_dragBase) memcpy(_dragBase, CGBitmapContextGetData(_paint), n);
}

- (void)restoreDragBase
{
    if (_dragBase) memcpy(CGBitmapContextGetData(_paint), _dragBase, CGBitmapContextGetBytesPerRow(_paint) * CGBitmapContextGetHeight(_paint));
}

- (void)dropDragBase
{
    free(_dragBase);
    _dragBase = NULL;
}

// RPoly slot 19 (FUN_001366ee): the picture goes back to the copy made at the press, the pointer is pushed onto the corner list
// (FUN_00141b52), the list is drawn (FUN_00141d58: with fewer than three points, or with Shift held, a line 1 wide through them at the
// half pixel; else the shape they close, filled even-odd in the pen colour) and the pointer is popped again (FUN_00141b86).
- (void)drawPolyToBitmapPoint:(CGPoint)b
{
    [self restoreDragBase];
    NSUInteger n = [_polyPoints count];
    if (!n) return;
    BOOL stroke = n + 1 < 3 || (KPModifierFlags() & NSEventModifierFlagShift) != 0;
    CGFloat o = stroke ? 0.5 : 0;
    NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    CGContextSaveGState(_paint);
    CGContextSetRGBFillColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
    CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
    CGContextSetLineWidth(_paint, [self enginePixel]);      // 1 of the engine's pixels
    CGContextSetLineJoin(_paint, kCGLineJoinRound);
    CGContextSetLineCap(_paint, kCGLineCapRound);
    CGContextBeginPath(_paint);
    for (NSUInteger i = 0; i < n; i++) {
        NSPoint p = [[_polyPoints objectAtIndex:i] pointValue];
        if (i == 0) CGContextMoveToPoint(_paint, p.x + o, p.y + o); else CGContextAddLineToPoint(_paint, p.x + o, p.y + o);
    }
    CGContextAddLineToPoint(_paint, b.x + o, b.y + o);
    if (stroke) CGContextStrokePath(_paint); else CGContextEOFillPath(_paint);
    CGContextRestoreGState(_paint);
    [self setNeedsDisplay:YES];
}

// RDotToDot's stamp (FUN_0012014c): a 5 x 5 dot in the brush colour at the pointer and its number (counting up from 1) in the rectangle
// from (x - 2, y - 2) to (x + 22, y + 22), then the section's effect sound. The dot joins the list whose line shows while the button is
// down (FUN_00141d58 draws it over the picture and the next stamp or the release, FUN_0012004a, takes it off again: drawRect draws it
// over the view instead).
- (void)layDotAtBitmapPoint:(CGPoint)b
{
    NSColor *rgbColor = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
    CGFloat k = [self enginePixel];
    CGContextSaveGState(_paint);
    CGContextSetRGBFillColor(_paint, [rgbColor redComponent], [rgbColor greenComponent], [rgbColor blueComponent], 1);
    CGContextFillEllipseInRect(_paint, CGRectMake(b.x - 2 * k, b.y - 2 * k, 5 * k, 5 * k));
    CGContextRestoreGState(_paint);
    NSGraphicsContext *saved = [NSGraphicsContext currentContext];
    [NSGraphicsContext setCurrentContext:[NSGraphicsContext graphicsContextWithCGContext:_paint flipped:NO]];
    NSDictionary *attributes = @{NSFontAttributeName: [NSFont boldSystemFontOfSize:12 * k], NSForegroundColorAttributeName: rgbColor};
    [[NSString stringWithFormat:@"%d", _dotNumber++] drawAtPoint:NSMakePoint(b.x + 4 * k, b.y - 18 * k) withAttributes:attributes];
    [NSGraphicsContext setCurrentContext:saved];
    if (!_dotPoints) _dotPoints = [[NSMutableArray alloc] init];
    if ([_dotPoints count] < 1000) [_dotPoints addObject:[NSValue valueWithPoint:NSPointFromCGPoint(b)]];
    [_toolSound playSpecialFx:NO];                      // FUN_0012014c plays the effect sound after each dot
    [self setNeedsDisplay:YES];
}

// The timed pens' stamp (slot 12, FUN_0013aefe: while the button is down the stamp, slot 19, comes round every `this + 0xf0`
// milliseconds at the pointer, moved or not). The Leaky pen (40 ms, FUN_00131ef6) grows its radius by 0.5 and fills a blot of that x radius
// and 0.8 of it in y in the pen colour; Dot to dot (400 ms) lays its next dot when the pointer has moved since the last one.
- (void)timedToolTick
{
    if (_tool == KPToolLeakyPen) {
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        _leakyRadius += 0.5 * [self enginePixel];
        CGContextSaveGState(_paint);
        CGContextSetRGBFillColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
        CGContextFillEllipseInRect(_paint, CGRectMake(_leakyPoint.x - _leakyRadius, _leakyPoint.y - _leakyRadius * 0.8, _leakyRadius * 2, _leakyRadius * 1.6));
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
    } else if (_tool == KPToolDotToDot && _dotReady) {
        _dotReady = NO;
        [self layDotAtBitmapPoint:_dotLast];
    }
}

- (void)startTimedTool:(NSTimeInterval)interval
{
    [_timedToolTimer invalidate];
    _timedToolTimer = [NSTimer timerWithTimeInterval:interval target:self selector:@selector(timedToolTick) userInfo:nil repeats:YES];
    [[NSRunLoop currentRunLoop] addTimer:_timedToolTimer forMode:NSRunLoopCommonModes];
}

- (void)stopTimedTool
{
    [_timedToolTimer invalidate];
    _timedToolTimer = nil;
}

- (void)strokeFrom:(NSPoint)from to:(NSPoint)to
{
    CGPoint a = [self bitmapPoint:from], b = [self bitmapPoint:to];
    _effectAlternate = 0;
    if (_wholePicture && KPIsWholePictureEffectTool(_tool)) {
        if (CGPointEqualToPoint(a, b))
            [self applyEffectToWholePicture];
        return;
    }
    if (KPIsWarpTool(_tool)) {
        if (CGPointEqualToPoint(a, b))
            [self applyWarpTool:_tool atBitmapPoint:b];
        return;
    }
    if (_tool == KPToolFill) {
        if (CGPointEqualToPoint(a, b)) {
            [self bakeBackground]; // a template's line art bounds the fill
            [self floodFillAtBitmapPoint:b];
            [self setNeedsDisplay:YES];
        }
        return;
    }
    if (_tool == KPToolSpray) {
        [self sprayAtBitmapPoint:b];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolBlur && [self engineCanDrawBrush] && [self loadBlurPads]) {
        [self bakeBackground];
        [self engineStrokeKind:RPadBrushBlur from:a to:b];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolBlur && [self loadBlurPads]) {
        [self bakeBackground];
        CGFloat dx = b.x - a.x, dy = b.y - a.y, length = sqrt(dx * dx + dy * dy);
        int steps = (int)(length / 1) + 1;                                   // the real brush's default spacing is 1
        for (int i = 0; i <= steps; i++)
            [self blurStampAtBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps)];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolBlur) {
        [self bakeBackground];
        [self beginEffectStroke];
        CGFloat dx = b.x - a.x, dy = b.y - a.y;
        int steps = (int)(sqrt(dx * dx + dy * dy) / (_brushSize / 2)) + 1;
        for (int i = 0; i <= steps; i++)
            [self applyBlurAtBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps) radius:_brushSize];
        if (!_dragging)
            [self endEffectStroke];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolSplat) {
        [self splatAtBitmapPoint:b];
        [self setNeedsDisplay:YES];
        return;
    }
    // The bristle brush (RBristleBrush) is a real brush with its own section ([BristleBrush]: brushID 1022, dry-out 20, spatter 0, so
    // both of its hooks reduce to the plain blend); without the resources the shell keeps its synthetic bristles.
    // The airbrush (RAirbrush, slot 19 is the real brush stamp FUN_001297a8) is one too: [Airbrush] has pad 1001, density 4, spatter 1,
    // oscillation 2 and a shadow bias of 7; without the resources the shell keeps its synthetic spray.
    // The paint brush (RRealBrush, the Realistic row's first, the glob) is the plain real brush: [RealBrush] has pad 1004, a dry-out
    // of 100 down to 64 and a smear bias of 2, so its paint runs thin and grainy along a long stroke; without the resources the shell
    // keeps its plain line.
    BOOL realBristle = NO;
    if (_tool == KPToolBristle || _tool == KPToolAirbrush || _tool == KPToolBrush) {
        const char *root = getenv("KP3D_RESOURCES");
        NSString *own = _tool == KPToolBristle ? @"BristleBrush" : _tool == KPToolBrush ? @"RealBrush" : @"Airbrush";
        realBristle = root && ([_customSection isEqualToString:own] ||
                               [self selectRealBrushSection:own resourcesPath:[NSString stringWithUTF8String:root]]);
    }
    if ((KPIsRealBrushTool(_tool) && _tool != KPToolCustomBrush) || realBristle) {
        // The same real-brush machinery with the tool's own section; loaded on first use from KP3D_RESOURCES.
        NSString *section = _tool == KPToolBristle ? @"BristleBrush" : _tool == KPToolBrush ? @"RealBrush" : _tool == KPToolAirbrush ? @"Airbrush" : _tool == KPToolMarker ? @"Marker" : _tool == KPToolCrayon ? @"Crayon" : _tool == KPToolDrippy ? @"Drippy" : @"Chalk";
        if (![_customSection isEqualToString:section]) {
            const char *root = getenv("KP3D_RESOURCES");
            if (!root || ![self selectRealBrushSection:section resourcesPath:[NSString stringWithUTF8String:root]])
                return;
        }
    }
    if (KPIsRealBrushTool(_tool) || realBristle) {
        if (!_customReady)
            return;
        if (_tool == KPToolMarker) [self bakeBackground];      // the marker's ink darkens what shows, the background too
        if ([self engineCanDrawBrush]) {
            [self engineStrokeFromBitmapPoint:a to:b];
            [self setNeedsDisplay:YES];
            return;
        }
        // Pads are laid down `spacing` pad-widths apart along the stroke (0: at every step, a constant spray).
        CGFloat dx = b.x - a.x, dy = b.y - a.y, length = sqrt(dx * dx + dy * dy);
        CGFloat step = _custom.spacing > 0 ? _custom.spacing : 1;
        int steps = (int)(length / step) + 1;
        for (int i = 0; i <= steps; i++)
            [self customStampAtBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps)];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolExtrusion && [self engineCanDrawBrush] && [self loadExtrusionPads]) {
        [self engineStrokeKind:RPadBrushExtrusion from:a to:b];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolExtrusion && [self loadExtrusionPads]) {
        CGFloat dx = b.x - a.x, dy = b.y - a.y;
        int steps = (int)(sqrt(dx * dx + dy * dy) / 2) + 1;
        for (int i = 0; i <= steps; i++)
            [self extrusionPadStampAtBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps)];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolExtrusion) {
        CGFloat dx = b.x - a.x, dy = b.y - a.y;
        int steps = (int)(sqrt(dx * dx + dy * dy) / 2) + 1;
        for (int i = 0; i <= steps; i++)
            [self extrusionStampAtBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps)];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolTriSpin) {
        // RTriSpin (FUN_0013fbb6 stamps, FUN_0013fb00 the triangle): a triangle with the corners (1, 1) red,
        // (-1, -1) blue and (1, -1) yellow, colours blended smoothly, scaled by s (2 s with Option), turned by an
        // angle that grows 6 degrees per stamp, drawn at the pointer with alpha 0.3 (0.65 with Control held,
        // 0.085 with Shift). s is a setting at this + 0x3a (unknown; the shell uses the brush size).
        NSEventModifierFlags flags = KPModifierFlags();
        float scale = KPSizeScaled(10, _brushSize) * ((flags & NSEventModifierFlagOption) ? 2 : 1);     // s = the size table value 5, 10, 20 (this + 0x3a)
        scale *= (float)MAX(1, lround(_pixelSize.width / MAX(1, self.bounds.size.width)));      // in the original page's pixels
        float alpha = (flags & NSEventModifierFlagControl) ? 0.65f : (flags & NSEventModifierFlagShift) ? 0.085f : 0.3f;
        float cs = cosf(_triSpinAngle * (float)M_PI / 180), sn = sinf(_triSpinAngle * (float)M_PI / 180);
        uint8_t *data = CGBitmapContextGetData(_paint);
        size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
        long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
        long reach = (long)ceilf(scale * 1.5f) + 1;
        for (long y = MAX((long)b.y - reach, 0); y <= MIN((long)b.y + reach, h - 1); y++)
            for (long x = MAX((long)b.x - reach, 0); x <= MIN((long)b.x + reach, w - 1); x++) {
                // The pixel centre in the triangle's own space (undo the translation, the turn and the scale).
                float dx = (x + 0.5f - b.x) / scale, dy = (y + 0.5f - b.y) / scale;
                float u = dx * cs + dy * sn, v = -dx * sn + dy * cs;
                // Barycentric weights for A (1, 1), B (-1, -1), C (1, -1).
                float wB = (1 - u) / 2, wA = (v + 1) / 2 - wB;
                float wC = 1 - wA - wB;
                if (wA < 0 || wB < 0 || wC < 0)
                    continue;
                float r = wA + wC, g = wC, bl = wB;   // red, yellow = red + green, blue
                uint8_t *px = data + (size_t)(h - 1 - y) * rowBytes + (size_t)x * 4;
                px[0] = (uint8_t)lroundf(r * 255 * alpha + px[0] * (1 - alpha));
                px[1] = (uint8_t)lroundf(g * 255 * alpha + px[1] * (1 - alpha));
                px[2] = (uint8_t)lroundf(bl * 255 * alpha + px[2] * (1 - alpha));
                px[3] = (uint8_t)lroundf(255 * alpha + px[3] * (1 - alpha));
            }
        _triSpinAngle += 6;
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolParticle) {
        // RParticle (constructor FUN_00135242 sets the emitter, mouse down FUN_00135d8a changes it): a fountain at the click, 10
        // to 14 particles per frame with a life of 60 to 74 steps, speed 3 to 4, aimed up with a spread of the brush size in
        // degrees (azimuth anywhere), gravity -0.1 on z; the start colour is the complement of the brush colour and the end
        // colour the brush colour (plus up to 0.1 of noise). The emitter sits 150 above the picture and a particle leaves its
        // colour at its pixel where it dies. The emitter follows the pointer.
        long h = (long)_pixelSize.height;
        float pk = (float)[self enginePixel];      // the emitter and its particles are in the engine's pixels
        KPParticleScale = (int)pk;
        if (CGPointEqualToPoint(a, b) || !_particlesLive) {
            if (_particlesLive) RParticleSystem_Free(&_particles);
            NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
            float c[3] = {(float)[rgb redComponent], (float)[rgb greenComponent], (float)[rgb blueComponent]};
            REmitter e = {{(float)b.x / pk, (float)(h - b.y) / pk, 150}, 1.5707964f, 0.2617994f, 0, 6.2831855f, 3, 1, 1000, 10, 5, 60, 15,
                {1 - c[0], 1 - c[1], 1 - c[2]}, {0, 0, 0}, {c[0], c[1], c[2]}, {0.1f, 0.1f, 0.1f}, {0, 0, -0.1f}};
            e.elevSpread = (float)(MAX(_brushSize, 1) * 3.1415927 / 180);
            RParticleSystem_Init(&_particles, &e, KPUniformRandom, KPParticleDeposit, &_paint);
            _particlesLive = YES;
            _particleEmitting = YES;
            [_particleTimer invalidate];
            if ([self engineCanDrawBrush]) {
                [self engineLingerBeginAt:b ending:YES];
                _particleTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 60 target:self selector:@selector(engineLingerIdle) userInfo:nil repeats:YES];
            } else
                _particleTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 60 target:self selector:@selector(particleStep) userInfo:nil repeats:YES];
        } else {
            _particles.emitter.origin[0] = (float)b.x / pk;
            _particles.emitter.origin[1] = (float)(h - b.y) / pk;
        }
        return;
    }
    if (_tool == KPToolTouchless) {
        // RTouchless1 to 10 (KPD3.cfg [Touchless1..10]: the brush of the section, oscillation, wrap, gravityBias 30, gravityTime
        // 80, acceleratonBias 10, dampBias 1): a brush that moves without the mouse. The engine's motion code was not read; the
        // shell lets the pad move for 3 seconds from the click: see touchlessStep (random push in place of the microphone, the pull
        // toward the click point, the velocity limit and the damping), wrapping at the edges.
        if (!CGPointEqualToPoint(a, b) || !_customReady) return;
        _touchlessPos = b;
        _touchlessAnchor = b;
        _touchlessVel = CGPointMake(KPRandomRange(-30, 30) / 10.0, KPRandomRange(-30, 30) / 10.0);
        _touchlessFrames = 0;
        [_touchlessTimer invalidate];
        if ([self engineCanDrawBrush]) {
            [self engineLingerBeginAt:b ending:NO];
            _touchlessTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 60 target:self selector:@selector(engineLingerIdle) userInfo:nil repeats:YES];
        } else
            _touchlessTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 60 target:self selector:@selector(touchlessStep) userInfo:nil repeats:YES];
        [self customStampAtBitmapPoint:b];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolCurve) {
        // RCurve (FUN_0011ccbe, the curve FUN_0011cbb4 / FUN_0011c934): the first drag only fixes the two ends (the first
        // release sets the end point and the tool's flag at +0x13c), the second drag moves the control point, and its release
        // draws the curve: the engine subdivides a spline with tangents 0.75 (control - end) until the tangents are below its
        // threshold and draws the pieces as lines with the wrapped tool. The shell draws a quadratic Bezier through the ends
        // with the pointer as control point, in the brush colour, as wide as the brush.
        if (_curvePhase == 0) {
            _curveStart = a;
            _curveEnd = b;
            _curvePhase = 1;
            return;
        }
        NSColor *rgbColor = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGContextSaveGState(_paint);
        CGContextSetRGBStrokeColor(_paint, [rgbColor redComponent], [rgbColor greenComponent], [rgbColor blueComponent], 1);
        CGContextSetLineWidth(_paint, MAX(_brushSize, 1));
        CGContextSetLineCap(_paint, kCGLineCapRound);
        CGContextBeginPath(_paint);
        CGContextMoveToPoint(_paint, _curveStart.x, _curveStart.y);
        CGContextAddQuadCurveToPoint(_paint, b.x, b.y, _curveEnd.x, _curveEnd.y);
        CGContextStrokePath(_paint);
        CGContextRestoreGState(_paint);
        _curvePhase = 0;
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolMadonna) {
        // RMadonna (FUN_00132e74 mouse down, FUN_00132d0c move, FUN_00141d58 draws a polyline): four polylines, one per side of a square
        // of half-size r (the brush size, +0x3a) around the click (top, right, bottom, left), each in a random colour. The press keeps
        // the picture (the drag tool's FUN_0012088c → FUN_00120452), and every pointer event first copies the last drawn rectangle back
        // from it (FUN_00120482), then pushes the pointer onto each side's polyline, fills it (even-odd: a triangle from the side's two
        // corners to the pointer) and pops it again. The sides go in the order of the byte table at 0x2946a0 (0, 1, 3, 2) xor the side the
        // pointer's main direction faces (|dx| < |dy|: top moving up, bottom moving down; else left for dx < 0, right): the facing side
        // first, the opposite one last. So a pyramid seen from above follows the pointer, its apex there, and the last one stays at the
        // release; each move had laid one more triangle into the page.
        size_t bytes = CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height;
        if (CGPointEqualToPoint(a, b)) {
            _madonnaOrigin = b;
            for (int i = 0; i < 4; i++)
                for (int k = 0; k < 3; k++) _madonnaColors[i][k] = KPRandomRange(0, 255) / 255.0;
            free(_madonnaBase);
            _madonnaBase = malloc(bytes);
            if (_madonnaBase) memcpy(_madonnaBase, CGBitmapContextGetData(_paint), bytes);
        } else if (_madonnaBase) {
            memcpy(CGBitmapContextGetData(_paint), _madonnaBase, bytes);
        }
        // +0x3a is the size table's 5, 10 or 20 engine pixels (the page's points), twice as many of this page's pixels; it had been the brush
        // size in pixels, a quarter to a half of that, so the pyramid was a thin wedge
        CGFloat r = KPSizeScaled(10, _brushSize) * _pixelSize.width / MAX(1, self.bounds.size.width);
        CGFloat dx = b.x - _madonnaOrigin.x, dyDown = -(b.y - _madonnaOrigin.y);
        int side = fabs(dx) < fabs(dyDown) ? (dyDown >= 0 ? 2 : 0) : (dx < 0 ? 3 : 1);
        CGFloat ox = _madonnaOrigin.x, oy = _madonnaOrigin.y;   // paint space: y up, so top is +r
        CGPoint corners[4] = {{ox - r, oy + r}, {ox + r, oy + r}, {ox + r, oy - r}, {ox - r, oy - r}};   // top left, top right, bottom right, bottom left
        static const int order[4] = {0, 1, 3, 2};
        CGContextSaveGState(_paint);
        for (int n = 0; n < 4; n++) {
            int s = order[n] ^ side;
            CGPoint p1 = corners[s], p2 = corners[(s + 1) % 4];
            CGContextSetRGBFillColor(_paint, _madonnaColors[s][0], _madonnaColors[s][1], _madonnaColors[s][2], 1);
            CGContextBeginPath(_paint);
            CGContextMoveToPoint(_paint, p1.x, p1.y);
            CGContextAddLineToPoint(_paint, p2.x, p2.y);
            CGContextAddLineToPoint(_paint, b.x, b.y);
            CGContextEOFillPath(_paint);
        }
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolText) {
        // RText (FUN_0013ae70) only posts an event (0xeb, with the click point) asking the document's text frame (RTextEditFrame,
        // 70 slots) to open an editable text object there; the frame's own code is not ported. The shell puts the string (the ABC
        // string, default "Text") down at the click in the brush colour, left edge at the click, size 4 times the brush size, and
        // keeps the picture from before it so that typing (keyDown:) changes the text in place until Return, a click elsewhere or
        // another tool settles it, and Escape takes it back.
        if (!CGPointEqualToPoint(a, b)) return;
        if (_te) {
            // a click inside the text being edited puts the caret there; elsewhere it settles the text and opens another
            if ([self textBoxContains:b]) {
                QDPoint at;
                at.h = (int16_t)b.x;
                at.v = (int16_t)(_pixelSize.height - 1 - b.y);
                QDTEClick(_te, at, (KPModifierFlags() & NSEventModifierFlagShift) != 0);
                [self setNeedsDisplay:YES];
                return;
            }
        }
        [self endTextEdit];
        if ([self reeditTextObjectAtBitmapPoint:b]) return;
        size_t bytes = CGBitmapContextGetBytesPerRow(_paint) * (size_t)_pixelSize.height;
        _textSnapshot = malloc(bytes);
        if (_textSnapshot) memcpy(_textSnapshot, CGBitmapContextGetData(_paint), bytes);
        [self beginTextEditAt:b string:(self.abcText.length ? self.abcText : @"Text")];
        [self drawTextBuffer];
        return;
    }
    if (_tool == KPToolABC) {
        // RABC (FUN_0011a510 start: the letters come from the typed string, start at its first; FUN_0011a6f2 stamps one):
        // the next letter of the string (cycling) is drawn at the pointer in the brush colour in the "Jester" font at the
        // brush size, and the pointer must then move on by the width of the letter before the next one is laid. Jester comes
        // from the original's Fonts folder (registered at launch); the string is General.DefaultABCString until one is typed.
        NSString *text = self.abcText.length ? self.abcText : @"Kid Pix is fun!";
        if (CGPointEqualToPoint(a, b)) {
            _abcIndex = 0;
            _abcLast = CGPointMake(-1e9, -1e9);
            _abcAdvance = 0;
        }
        if (hypot(b.x - _abcLast.x, b.y - _abcLast.y) < _abcAdvance) return;
        NSString *letter = [text substringWithRange:NSMakeRange((NSUInteger)_abcIndex % [text length], 1)];
        _abcIndex++;
        [_toolSound playSpecialFx:NO];                      // RABC slot 22 (FUN_0011aa28) plays the effect sound for each letter
        NSColor *rgbColor = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGFloat points = MAX(_brushSize * 3, 12);      // the middle size's letters stand as tall as the recording's (a K 2.6 per cent of the page wide)
        NSFont *font = [NSFont fontWithName:@"Jester" size:points] ?: [NSFont fontWithName:@"Marker Felt" size:points] ?: [NSFont boldSystemFontOfSize:points];
        NSDictionary *attributes = @{NSFontAttributeName: font, NSForegroundColorAttributeName: rgbColor};
        NSGraphicsContext *saved = [NSGraphicsContext currentContext];
        [NSGraphicsContext setCurrentContext:[NSGraphicsContext graphicsContextWithCGContext:_paint flipped:NO]];
        [letter drawAtPoint:NSMakePoint(b.x, b.y - [font ascender] / 2) withAttributes:attributes];
        [NSGraphicsContext setCurrentContext:saved];
        _abcAdvance = MAX([letter sizeWithAttributes:attributes].width, 4);
        _abcLast = b;
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolDotToDot) {
        // RDotToDot is a timed pen (slot 12 FUN_0013aefe, every 400 ms, set by FUN_0011ff8e): the press (FUN_001200c4) sets the counter to 1
        // and the ready flag (+0x32), every moved point sets the flag again (slot 9, FUN_0012040c), and the timed stamp (slot 19,
        // FUN_0012014c) lays a dot only when the flag is up, taking it down: one dot every 400 ms of a drag, none while the pointer
        // rests. The shell lays the first dot at the press (the engine 400 ms into it); see timedToolTick for the rest.
        if (CGPointEqualToPoint(a, b)) {
            _dotNumber = 1;
            if (!_dotPoints) _dotPoints = [[NSMutableArray alloc] init];
            [_dotPoints removeAllObjects];
            _dotLast = b;
            [self layDotAtBitmapPoint:b];
            _dotReady = NO;
            return;
        }
        _dotLast = b;
        _dotReady = YES;
        if (!_timedToolTimer) [self timedToolTick];      // not from a held button (a script's stroke): the stamp comes with the move
        return;
    }
    if (_tool == KPToolTree) {
        // RTree (FUN_0013f7fe): a click grows a tree from the pointer. The trunk is a line up of 18 to 22 (25 to 31 with
        // Option, 21 to 25 with Shift, which also draws every limb in a random colour) and 1.5 times that / 7 wide, then
        // FUN_0013f3bc branches from the trunk's top with a spread of 5 to 30 degrees, stopping at length 10.
        // The shell draws it on the click only (a drag does nothing).
        if (!CGPointEqualToPoint(a, b)) return;
        NSEventModifierFlags flags = KPModifierFlags();
        BOOL shift = flags & NSEventModifierFlagShift, option = flags & NSEventModifierFlagOption;
        int lo = shift ? 21 : (option ? 25 : 18), hi = shift ? 25 : (option ? 31 : 22);
        int h = KPRandomRange(lo, hi);
        NSColor *rgbColor = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGFloat rgb[3] = {[rgbColor redComponent], [rgbColor greenComponent], [rgbColor blueComponent]};
        CGContextSaveGState(_paint);
        CGContextSetLineCap(_paint, kCGLineCapRound);
        if (shift) {
            rgb[0] = KPRandomRange(0, 255) / 255.0; rgb[1] = KPRandomRange(0, 255) / 255.0; rgb[2] = KPRandomRange(0, 255) / 255.0;
        }
        CGContextSetRGBStrokeColor(_paint, rgb[0], rgb[1], rgb[2], 1);
        int width = MAX((h + (h >> 1)) / 7, 1);
        // the engine's lengths are its page's pixels: drawn scale times larger about the click on this finer page
        CGFloat k = MAX(1, round(_pixelSize.width / MAX(1, self.bounds.size.width)));
        CGContextTranslateCTM(_paint, b.x, b.y);
        CGContextScaleCTM(_paint, k, k);
        CGContextTranslateCTM(_paint, -b.x, -b.y);
        CGContextSetLineWidth(_paint, width);
        CGContextBeginPath(_paint);
        CGContextMoveToPoint(_paint, b.x, b.y);
        CGContextAddLineToPoint(_paint, b.x, b.y + h + 2);
        CGContextStrokePath(_paint);
        CGContextSetRGBStrokeColor(_paint, rgb[0], rgb[1], rgb[2], 1);
        // angles run clockwise on screen in the engine, so the paint space's up is negative sine: pass y mirrored
        // by drawing into a flipped frame around the trunk's top.
        CGContextTranslateCTM(_paint, 0, b.y + h);
        CGContextScaleCTM(_paint, 1, -1);
        KPTreeBranch(_paint, (int)b.x, 0, h, 270, KPRandomRange(5, 30), 10, shift, rgb);
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolPoly) {
        // RPoly: the press (FUN_00136614) puts down the first corner (FUN_00141cc8), notes the time and copies the picture; each moved
        // point (slot 9, FUN_00136412) puts down another corner at the pointer when more than 1000 ms have gone by since the last one,
        // then slot 19 draws the shape from the corners to the pointer over the picture as the press found it (drawPolyToBitmapPoint:).
        // The release (FUN_00136494) only empties the list: the picture keeps the shape as the last move drew it.
        if (!_polyPoints) _polyPoints = [[NSMutableArray alloc] init];
        NSTimeInterval now = [NSDate timeIntervalSinceReferenceDate];
        if (CGPointEqualToPoint(a, b) || [_polyPoints count] == 0) {
            [_polyPoints removeAllObjects];
            [_polyPoints addObject:[NSValue valueWithPoint:NSPointFromCGPoint(a)]];
            _polyVertexTime = now;
            [self takeDragBase];
            if (CGPointEqualToPoint(a, b)) return;
        }
        if (now - _polyVertexTime > _polyVertexInterval && [_polyPoints count] < 1000) {
            [_polyPoints addObject:[NSValue valueWithPoint:NSPointFromCGPoint(b)]];
            _polyVertexTime = now;
        }
        [self drawPolyToBitmapPoint:b];
        return;
    }
    if (_tool == KPToolCutFree) {
        // Freehand cut (RCutFree / RCutPoly, code not read): the pointer path is recorded and, when the stroke ends, the
        // picture inside it is lifted out like the box and oval cuts and floats there.
        if (!_polyPoints) _polyPoints = [[NSMutableArray alloc] init];
        if ([_polyPoints count] == 0) [_polyPoints addObject:[NSValue valueWithPoint:a]];
        if ([_polyPoints count] < 1000) [_polyPoints addObject:[NSValue valueWithPoint:b]];
        return;
    }
    if (_tool == KPToolCutSquare || _tool == KPToolCutCircle) {
        // The cut tools of the modifier group (RCutSquare, RCutCircle; their code was not read): a drag over a box lifts the
        // picture inside it (the ellipse for the circle) out of the canvas, leaving it empty; the piece floats there, outlined,
        // a drag on it moves it and a press off it puts it down (see mouseDown).
        CGRect box = CGRectIntegral(CGRectIntersection(CGRectMake(MIN(a.x, b.x), MIN(a.y, b.y), fabs(b.x - a.x), fabs(b.y - a.y)), CGRectMake(0, 0, _pixelSize.width, _pixelSize.height)));
        if (box.size.width < 1 || box.size.height < 1) return;
        CGImageRef whole = CGBitmapContextCreateImage(_paint);
        CGImageRef piece = CGImageCreateWithImageInRect(whole, CGRectMake(box.origin.x, _pixelSize.height - CGRectGetMaxY(box), box.size.width, box.size.height));
        CGImageRelease(whole);
        if (!piece) return;
        CGContextRef mask = CGBitmapContextCreate(NULL, (size_t)box.size.width, (size_t)box.size.height, 8, 0, CGColorSpaceCreateDeviceRGB(), kCGImageAlphaPremultipliedLast);
        uint8_t *shape = [self cutShapeMaskWidth:(int)box.size.width height:(int)box.size.height];   // a chosen cut shape replaces the box or the ellipse
        if (_tool == KPToolCutCircle && !shape) {
            CGContextAddEllipseInRect(mask, CGRectMake(0, 0, box.size.width, box.size.height));
            CGContextClip(mask);
        }
        CGContextDrawImage(mask, CGRectMake(0, 0, box.size.width, box.size.height), piece);
        CGImageRelease(piece);
        if (shape) {   // pixels outside the shape are cleared from the piece (memory row 0 is the top)
            uint8_t *bits = CGBitmapContextGetData(mask);
            size_t stride = CGBitmapContextGetBytesPerRow(mask);
            for (int y = 0; y < (int)box.size.height; y++)
                for (int x = 0; x < (int)box.size.width; x++)
                    if (!shape[(size_t)y * (size_t)box.size.width + (size_t)x]) memset(bits + (size_t)y * stride + (size_t)x * 4, 0, 4);
        }
        CGImageRef lifted = CGBitmapContextCreateImage(mask);
        [self floatCutPiece:lifted inRect:box];
        CGImageRelease(lifted);
        [[self toolSound] playStartOf:@"CutShapeActiveSnd"];      // a piece is lifted out
        CGContextRelease(mask);
        if (shape) {   // and from the picture, only inside the shape
            uint8_t *bits = CGBitmapContextGetData(_paint);
            size_t stride = CGBitmapContextGetBytesPerRow(_paint);
            int top = (int)(_pixelSize.height - CGRectGetMaxY(box));
            for (int y = 0; y < (int)box.size.height; y++)
                for (int x = 0; x < (int)box.size.width; x++)
                    if (shape[(size_t)y * (size_t)box.size.width + (size_t)x]) memset(bits + (size_t)(top + y) * stride + (size_t)(box.origin.x + x) * 4, 0, 4);
            free(shape);
        } else {
            CGContextSaveGState(_paint);
            if (_tool == KPToolCutCircle) {
                CGContextAddEllipseInRect(_paint, box);
                CGContextClip(_paint);
            }
            CGContextClearRect(_paint, box);
            CGContextRestoreGState(_paint);
        }
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolSquareOutline || _tool == KPToolCircleOutline) {
        // The outlined square and circle of the modifier tools (shape names in the engine's tool table, 103 to 114; the
        // rest of their code is not ported): the outline in the brush colour, as wide as the brush.
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGFloat lw = MAX(_brushSize, 1);
        CGRect box = CGRectMake(MIN(a.x, b.x), MIN(a.y, b.y), fabs(b.x - a.x), fabs(b.y - a.y));
        box = CGRectInset(box, lw / 2, lw / 2);
        if (box.size.width < 0 || box.size.height < 0) return;
        CGContextSaveGState(_paint);
        CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
        CGContextSetLineWidth(_paint, lw);
        if (_tool == KPToolSquareOutline)
            CGContextStrokeRect(_paint, box);
        else
            CGContextStrokeEllipseInRect(_paint, box);
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolWindow || _tool == KPToolRoof) {
        // RWindow draws its 613 x 613 frame (tBMP 3605, FUN_001406f0) scaled into the dragged rectangle. RRoof (FUN_00137528)
        // fills the trapezoid whose top edge is inset by a quarter of the width on each side, with the 64 x 32 roof tile
        // (tBMP 3300, repeated from the rectangle's top left corner), then outlines it in black.
        if (!_frameImagesLoaded) {
            const char *root = getenv("KP3D_RESOURCES");
            if (!root) return;
            NSString *icons = KPResourcePath([NSString stringWithUTF8String:root], @"en.lproj/Data/Tools/Icons.MHK");
            MHKArchive *archive = MHKArchiveOpen([icons fileSystemRepresentation]);
            if (!archive) return;
            size_t length;
            const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), 3605, &length);
            _windowImage = data ? MHKImageCreate(data, length, NULL) : NULL;
            data = MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), 3300, &length);
            _roofImage = data ? MHKImageCreate(data, length, NULL) : NULL;
            MHKArchiveClose(archive);
            _frameImagesLoaded = YES;
        }
        CGRect box = CGRectMake(floor(MIN(a.x, b.x)), floor(MIN(a.y, b.y)), floor(fabs(b.x - a.x)), floor(fabs(b.y - a.y)));
        if (box.size.width < 1 || box.size.height < 1) return;
        CGContextSaveGState(_paint);
        if (_tool == KPToolWindow) {
            if (_windowImage) {
                CGContextSetInterpolationQuality(_paint, kCGInterpolationHigh);
                CGContextDrawImage(_paint, box, _windowImage);
            }
        } else if (_roofImage) {
            CGFloat inset = floor(box.size.width / 4);
            CGMutablePathRef path = CGPathCreateMutable();
            CGPathMoveToPoint(path, NULL, box.origin.x + inset, CGRectGetMaxY(box));
            CGPathAddLineToPoint(path, NULL, CGRectGetMaxX(box) - inset, CGRectGetMaxY(box));
            CGPathAddLineToPoint(path, NULL, CGRectGetMaxX(box), box.origin.y);
            CGPathAddLineToPoint(path, NULL, box.origin.x, box.origin.y);
            CGPathCloseSubpath(path);
            CGContextSaveGState(_paint);
            CGContextAddPath(_paint, path);
            CGContextClip(_paint);
            CGFloat tw = CGImageGetWidth(_roofImage), th = CGImageGetHeight(_roofImage);
            CGContextDrawTiledImage(_paint, CGRectMake(box.origin.x, CGRectGetMaxY(box) - th, tw, th), _roofImage);
            CGContextRestoreGState(_paint);
            CGContextAddPath(_paint, path);
            CGContextSetRGBStrokeColor(_paint, 0, 0, 0, 1);
            CGContextSetLineWidth(_paint, 1);
            CGContextStrokePath(_paint);
            CGPathRelease(path);
        }
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolDoor || _tool == KPToolDoorPlain) {
        // RDoor (FUN_0011f674 gradient, FUN_0011f7e6 panels) and RDoorPlain (FUN_0011fc00): dragged over a rectangle.
        // The door is a cream-to-white gradient (RDoorPlain: flat 204, 102, 51) with panel bitmaps tiled in it; the door adds
        // a knob (tBMP 3601) on the right edge at mid height. The plain door lays rows of panels of the three heights
        // 3602, 3603, 3604 in turn.
        if (!_doorsLoaded) {
            const char *root = getenv("KP3D_RESOURCES");
            if (!root) return;
            NSString *icons = KPResourcePath([NSString stringWithUTF8String:root], @"en.lproj/Data/Tools/Icons.MHK");
            MHKArchive *archive = MHKArchiveOpen([icons fileSystemRepresentation]);
            if (!archive) return;
            for (int i = 0; i < 5; i++) {
                size_t length;
                const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(3600 + i), &length);
                _doors[i] = data ? MHKImageCreate(data, length, NULL) : NULL;
            }
            MHKArchiveClose(archive);
            _doorsLoaded = YES;
        }
        CGRect box = CGRectMake(floor(MIN(a.x, b.x)), floor(MIN(a.y, b.y)), floor(fabs(b.x - a.x)), floor(fabs(b.y - a.y)));
        const long W = (long)box.size.width, H = (long)box.size.height;
        const CGFloat top = box.origin.y + box.size.height;   // paint space has y up; the engine's offsets run down from the top
        CGContextSaveGState(_paint);
        if (_tool == KPToolDoor) {
            CGColorSpaceRef rgbSpace = CGColorSpaceCreateDeviceRGB();
            CGFloat colors[8] = {1, 1, 207 / 255.0, 1, 1, 1, 1, 1};
            CGGradientRef gradient = CGGradientCreateWithColorComponents(rgbSpace, colors, NULL, 2);
            CGContextClipToRect(_paint, box);
            CGContextDrawLinearGradient(_paint, gradient, CGPointMake(box.origin.x, top), CGPointMake(box.origin.x, box.origin.y), 0);
            CGGradientRelease(gradient);
            CGColorSpaceRelease(rgbSpace);
            CGContextResetClip(_paint);
            if (_doors[0] && _doors[1]) {
                const long bw = (long)CGImageGetWidth(_doors[0]), bh = (long)CGImageGetHeight(_doors[0]);
                const long kw = (long)CGImageGetWidth(_doors[1]), kh = (long)CGImageGetHeight(_doors[1]);
                CGContextDrawImage(_paint, CGRectMake(box.origin.x + W - kw - 2, top - (H / 2 - bh) - kh, kw, kh), _doors[1]);
                long cols = (W - 18) / (bw + 2), rows = (H - 40) / (bh + 2);
                long slack = W - (cols * (bw + 2) - 2);
                for (long c = 0; c < cols; c++)
                    for (long r = 0; r < rows; r++)
                        CGContextDrawImage(_paint, CGRectMake(box.origin.x + slack / 2 + c * (bw + 2), top - (10 + r * (bh + 2)) - bh, bw, bh), _doors[0]);
            }
        } else {
            CGContextSetRGBFillColor(_paint, 204 / 255.0, 102 / 255.0, 51 / 255.0, 1);
            CGContextFillRect(_paint, box);
            if (_doors[2] && _doors[3] && _doors[4]) {
                const long bw = (long)CGImageGetWidth(_doors[2]);
                long cols = (W - 12) / (bw + 8);
                long slack = W - (cols * (bw + 8) - 8);
                long idx = 0, y = 10;
                for (;;) {
                    const long ph = (long)CGImageGetHeight(_doors[2 + idx]);
                    if (ph + y >= H - 20) break;
                    for (long c = 0; c < cols; c++)
                        CGContextDrawImage(_paint, CGRectMake(box.origin.x + slack / 2 + c * (bw + 8), top - y - ph, bw, ph), _doors[2 + idx]);
                    y += 8 + ph;
                    idx = (idx + 1) % 3;
                }
            }
        }
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolLog) {
        // RLog shares RBricks' grid (FUN_0011acaa) and stamp (FUN_0011ad72) with its own seven bitmaps (slots 49/50 return
        // tBMP 3606 to 3612) and no half-brick shift on alternate rows (slot 51 FUN_0011b042 returns 0).
        if (!_logsLoaded) {
            const char *root = getenv("KP3D_RESOURCES");
            if (!root) return;
            NSString *icons = KPResourcePath([NSString stringWithUTF8String:root], @"en.lproj/Data/Tools/Icons.MHK");
            MHKArchive *archive = MHKArchiveOpen([icons fileSystemRepresentation]);
            if (!archive) return;
            for (int i = 0; i < 7; i++) {
                size_t length;
                const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(3606 + i), &length);
                _logs[i] = data ? MHKImageCreate(data, length, NULL) : NULL;
            }
            MHKArchiveClose(archive);
            _logsLoaded = YES;
        }
        if (!_logs[0]) return;
        if (CGPointEqualToPoint(a, b)) {
            _brickOrigin = b;
            _brickLast = CGPointMake(-1e9, -1e9);
        }
        const int ks = MAX(1, (int)lround(_pixelSize.width / MAX(1, self.bounds.size.width)));      // the bitmaps are the original page's pixels
        const int lw = (int)CGImageGetWidth(_logs[0]) * ks, lh = (int)CGImageGetHeight(_logs[0]) * ks;
        CGPoint cell = CGPointMake(_brickOrigin.x + floor((b.x - _brickOrigin.x) / lw) * lw, _brickOrigin.y + floor((b.y - _brickOrigin.y) / lh) * lh);
        if (!CGPointEqualToPoint(cell, _brickLast)) {
            _brickLast = cell;
            CGImageRef log = _logs[KPRandomRange(0, 6)];
            if (!log) log = _logs[0];
            CGContextDrawImage(_paint, CGRectMake(cell.x, cell.y, lw, lh), log);
            [_toolSound playSpecialFx:NO];                       // the shared stamp (FUN_0011ad72) plays the effect sound for each log
            [self setNeedsDisplay:YES];
        }
        return;
    }
    if (_tool == KPToolBricks) {
        // RBricks (FUN_0011ad72, grid FUN_0011acaa): the first click is the origin of a grid of bricks 40 x 20 (the size of
        // the first brick bitmap); every other row is shifted left by half a brick unless Shift is held (FUN_0011b148), and
        // when the pointer enters a new cell a random one of the six brick bitmaps is laid in it.
        if (!_bricksLoaded) {
            const char *root = getenv("KP3D_RESOURCES");
            if (!root) return;
            NSString *icons = KPResourcePath([NSString stringWithUTF8String:root], @"en.lproj/Data/Tools/Icons.MHK");
            MHKArchive *archive = MHKArchiveOpen([icons fileSystemRepresentation]);
            if (!archive) return;
            for (int i = 0; i < 6; i++) {
                size_t length;
                const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(3613 + i), &length);
                _bricks[i] = data ? MHKImageCreate(data, length, NULL) : NULL;
            }
            MHKArchiveClose(archive);
            _bricksLoaded = YES;
        }
        if (!_bricks[0]) return;
        if (CGPointEqualToPoint(a, b)) {
            _brickOrigin = b;
            _brickLast = CGPointMake(-1e9, -1e9);
        }
        const int ks = MAX(1, (int)lround(_pixelSize.width / MAX(1, self.bounds.size.width)));      // the bitmaps are the original page's pixels
        const int bw = (int)CGImageGetWidth(_bricks[0]) * ks, bh = (int)CGImageGetHeight(_bricks[0]) * ks;
        long row = (long)floor((b.y - _brickOrigin.y) / bh);
        long shift = (!(row & 1) && !(KPModifierFlags() & NSEventModifierFlagShift)) ? -bw / 2 : 0;
        long col = (long)floor((b.x - _brickOrigin.x - shift) / bw);
        CGPoint cell = CGPointMake(_brickOrigin.x + shift + col * bw, _brickOrigin.y + row * bh);
        if (!CGPointEqualToPoint(cell, _brickLast)) {
            _brickLast = cell;
            CGImageRef brick = _bricks[KPRandomRange(0, 5)];
            if (!brick) brick = _bricks[0];
            CGContextDrawImage(_paint, CGRectMake(cell.x, cell.y, bw, bh), brick);
            [_toolSound playSpecialFx:NO];                       // ... and for each brick
            [self setNeedsDisplay:YES];
        }
        return;
    }
    if (_tool == KPToolColorTile) {
        // RColorTile (FUN_0011bbc2): the tool keeps the press point (this + 0x104), and at every move resets its rectangle to that
        // point, grows it to take in the pointer (FUN_0014e2d2), clips it to the picture (FUN_0024296e) and lays it over the
        // picture with OpenGL's blend (GL_ONE, factor) in the brush colour with alpha 100 (207 for a bright colour, one whose
        // channels add up to 450 or more), 10 less with Control held; the destination is scaled by 1 - alpha, or by 1 - source
        // colour with Shift held. So it is a dragged box, laid down at the release here (the engine redraws it while dragging).
        NSEventModifierFlags flags = KPModifierFlags();
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        float c[3] = {(float)lround([rgb redComponent] * 255), (float)lround([rgb greenComponent] * 255), (float)lround([rgb blueComponent] * 255)};
        int alpha = (c[0] + c[1] + c[2] < 450) ? 100 : 207;
        if (flags & NSEventModifierFlagControl) alpha -= 10;
        BOOL screen = flags & NSEventModifierFlagShift;
        long w = (long)_pixelSize.width, h = (long)_pixelSize.height;
        long x0 = MAX((long)floor(MIN(a.x, b.x)), 0), x1 = MIN((long)floor(MAX(a.x, b.x)), w);
        long y0 = MAX((long)floor(h - MAX(a.y, b.y)), 0), y1 = MIN((long)floor(h - MIN(a.y, b.y)), h);       // rows run top down
        uint8_t *data = CGBitmapContextGetData(_paint);
        size_t rowBytes = CGBitmapContextGetBytesPerRow(_paint);
        for (long y = y0; y < y1; y++)
            for (long x = x0; x < x1; x++) {
                uint8_t *px = data + (size_t)y * rowBytes + (size_t)x * 4;
                float a = alpha / 255.0f;
                for (int k = 0; k < 4; k++) {
                    float src = k < 3 ? c[k] : (float)alpha;
                    float factor = screen ? 1 - src / 255.0f : 1 - a;
                    px[k] = (uint8_t)fminf(src + px[k] * factor + 0.5f, 255);
                }
            }
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolMirror8) {
        // R8WayMirror (FUN_0011a04e): the pen is mirrored in the eight symmetries of the square about the first click:
        // a movement (dx, dy) is made as (dx, dy), (-dx, dy), (-dy, dx), (-dy, -dx), (-dx, -dy), (dx, -dy), (dy, -dx) and
        // (dy, dx) by eight pens, each drawing a line from its old to its new position in the brush colour.
        if (CGPointEqualToPoint(a, b))
            _mirrorCentre = a;
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGFloat ux = a.x - _mirrorCentre.x, uy = a.y - _mirrorCentre.y, vx = b.x - _mirrorCentre.x, vy = b.y - _mirrorCentre.y;
        CGContextSaveGState(_paint);
        CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
        // the pen field (this + 0x30) is 1, 2 for the move while Option is held (FUN_00218f3e(8)); with Control held (FUN_00218f3e(2))
        // each of the eight lines runs from the centre to the pen's old position instead of from the old to the new one
        NSEventModifierFlags mirrorFlags = KPModifierFlags();
        CGContextSetLineWidth(_paint, (mirrorFlags & NSEventModifierFlagOption) ? 2 : 1);
        CGContextSetLineCap(_paint, kCGLineCapRound);
        for (int i = 0; i < 8; i++) {
            #define T(x, y) ((CGPoint[8]){{(x), (y)}, {-(x), (y)}, {-(y), (x)}, {-(y), -(x)}, {-(x), -(y)}, {(x), -(y)}, {(y), -(x)}, {(y), (x)}}[i])
            CGPoint p0 = T(ux, uy), p1 = T(vx, vy);
            #undef T
            if (mirrorFlags & NSEventModifierFlagControl) {
                CGContextMoveToPoint(_paint, _mirrorCentre.x, _mirrorCentre.y);
                CGContextAddLineToPoint(_paint, _mirrorCentre.x + p0.x, _mirrorCentre.y + p0.y);
                continue;
            }
            CGContextMoveToPoint(_paint, _mirrorCentre.x + p0.x, _mirrorCentre.y + p0.y);
            CGContextAddLineToPoint(_paint, _mirrorCentre.x + p1.x, _mirrorCentre.y + p1.y);
        }
        CGContextStrokePath(_paint);
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolWhispyCircle) {
        // RWhispyCircle (FUN_00140056 builds, FUN_001401d2 stamps, FUN_0013ff78 draws the ring): at each pointer
        // position a ring of radius R = 10 s - 5 is blended in two thin bands: from R - 3 to R - 2 in the brush
        // colour with every channel halved and inverted, and from R - 1 to R in the brush colour, with alpha 60 of
        // 255 (25 with Shift held). s is the size setting (float at the constructor's third argument).
        // The engine draws these with OpenGL disks; the shell strokes circles of the same bands.
        int s = _brushSize < 9 ? 1 : _brushSize < 18 ? 2 : 3;       // Small, Medium, Large of the S/M/L control; FUN_00140056 sets its size field to start argument * 10 - 5, the argument being 1, 2, 3
        CGFloat k = _pixelSize.width / MAX(1, self.bounds.size.width);      // the engine's pixels are the page's points: twice as many here
        CGFloat R = (s * 10 - 5) * k;
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        uint8_t c[3] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255)};
        CGFloat alpha = ((KPModifierFlags() & NSEventModifierFlagShift) ? 25 : 60) / 255.0;
        CGContextSaveGState(_paint);
        CGContextSetLineWidth(_paint, k);
        CGFloat inner = R - 2.5 * k, outer = R - 0.5 * k;
        CGContextSetRGBStrokeColor(_paint, (uint8_t)~(c[0] >> 1) / 255.0, (uint8_t)~(c[1] >> 1) / 255.0, (uint8_t)~(c[2] >> 1) / 255.0, alpha);
        CGContextStrokeEllipseInRect(_paint, CGRectMake(b.x - inner, b.y - inner, 2 * inner, 2 * inner));
        CGContextSetRGBStrokeColor(_paint, c[0] / 255.0, c[1] / 255.0, c[2] / 255.0, alpha);
        CGContextStrokeEllipseInRect(_paint, CGRectMake(b.x - outer, b.y - outer, 2 * outer, 2 * outer));
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolGarland) {
        // RGarland (FUN_00130706): at every pointer position eleven lines of length r go out from the point at
        // random angles (the engine passes the integer 0...360 to cosf and sinf as radians, and so does this),
        // each in a random colour, or all in the brush colour with Shift held; the pen is 2 wide.
        // r is a setting at this + 0x3a, unknown; the shell uses 20.
        const int r = KPSizeScaled(20, _brushSize);        // the size table doubled for the Garland: 10, 20, 40 at Small, Medium, Large
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        BOOL shift = KPModifierFlags() & NSEventModifierFlagShift;
        CGContextSaveGState(_paint);
        CGContextSetLineWidth(_paint, 2);
        CGContextSetLineJoin(_paint, kCGLineJoinRound);
        CGContextSetLineCap(_paint, kCGLineCapRound);
        for (int i = 0; i < 11; i++) {
            float angle = (float)KPRandomRange(0, 360);
            CGPoint end = CGPointMake((int16_t)(cosf(angle) * r + (int)b.x), (int16_t)(r * sinf(angle) + (int)b.y));
            if (shift)
                CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
            else
                CGContextSetRGBStrokeColor(_paint, KPRandomRange(0, 255) / 255.0, KPRandomRange(0, 255) / 255.0, KPRandomRange(0, 255) / 255.0, 1);
            CGContextBeginPath(_paint);
            CGContextMoveToPoint(_paint, (int)b.x, (int)b.y);
            CGContextAddLineToPoint(_paint, end.x, end.y);
            CGContextStrokePath(_paint);
        }
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolScratchyPen) {
        // RScratchyPen (FUN_00137a8a): every pointer position is shaken by a random -j...j on both axes, a line is
        // drawn to it from the previous shaken position in the brush colour (a random colour with Shift held),
        // width from the field at this + 0x30. j is the size field at this + 0x3a, which the size slot (13, FUN_0013b1e0) fills
        // with table[size index], the table 5, 10, 20 of FUN_0013b1c6 (the decompiler lost that lookup; the disassembly has
        // movswl 0x3c(%ecx,%eax,2)). A click only sets the start position (which is not shaken) and draws its first line from there.
        const int jitter = KPSizeScaled(10, _brushSize);
        CGPoint to = CGPointMake(b.x + KPRandomRange(-jitter, jitter), b.y + KPRandomRange(-jitter, jitter));
        if (CGPointEqualToPoint(a, b)) _scratchLast = a;
        CGFloat rgbv[3];
        if (KPModifierFlags() & NSEventModifierFlagShift) {
            for (int c = 0; c < 3; c++) rgbv[c] = KPRandomRange(0, 255) / 255.0;
        } else {
            NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
            rgbv[0] = [rgb redComponent]; rgbv[1] = [rgb greenComponent]; rgbv[2] = [rgb blueComponent];
        }
        CGContextSaveGState(_paint);
        CGContextSetRGBStrokeColor(_paint, rgbv[0], rgbv[1], rgbv[2], 1);
        CGContextSetLineWidth(_paint, 1);           // this + 0x30, the base constructor's 1
        CGContextSetLineJoin(_paint, kCGLineJoinRound);
        CGContextSetLineCap(_paint, kCGLineCapRound);
        CGContextMoveToPoint(_paint, _scratchLast.x, _scratchLast.y);
        CGContextAddLineToPoint(_paint, to.x, to.y);
        CGContextStrokePath(_paint);
        CGContextRestoreGState(_paint);
        _scratchLast = to;
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolLeakyPen) {
        // RLeakyPen is a timed pen (slot 12 FUN_0013aefe, every 40 ms, set by FUN_00131eb4): the press (FUN_00131e2a) and every moved
        // point (slot 9, FUN_001322a2) put the radius back to the pen size, which its slot 0 (FUN_00131e68) halves to 2, 5 and 10; the
        // timed stamp (slot 19, FUN_00131ef6, see timedToolTick) grows it by 0.5 and fills the blot at the pointer. So a moving pen
        // leaves a row of small dots, one every 40 ms, and a resting one a blot that swells for as long as it rests.
        _leakyRadius = KPSizeScaled(5, _brushSize) * [self enginePixel];
        _leakyPoint = b;
        return;
    }
    if (_tool == KPToolLoopingLine || _tool == KPToolLoopingLine2) {
        // RLoopingLine slot 19 (FUN_00132774): the pen point sits on a circle of the pen size round the pointer; each stamp moves it on by
        // 0.4 radians (3 for LoopingLine2, the 'Loops 2' tool) and joins the old and new points with a line 2 pixels wide in the pen colour, so a drag leaves
        // a chain of loops (with Shift held each stamp takes a random colour). The engine counts the angle from 0 at the start of a stroke and starts without a line (a flag set at start).
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGContextSaveGState(_paint);
        CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
        CGFloat loopScale = [self enginePixel];
        CGContextSetLineWidth(_paint, 2 * loopScale);
        CGContextSetLineCap(_paint, kCGLineCapRound);
        // One stamp for each moved point, at the pointer (slot 12 FUN_0013cb4a passes a point that differs from the last one to slot 9,
        // FUN_0013b0f8, which calls slot 19 once): the farther the pointer goes between two events the wider the loops open. The press
        // itself lays nothing (the start, FUN_00132720, only raises the no-line flag).
        if (!CGPointEqualToPoint(a, b)) {
            CGPoint pt = CGPointMake(b.x + cos(_loopAngle) * KPSizeScaled(10, _brushSize) * loopScale, b.y + sin(_loopAngle) * KPSizeScaled(10, _brushSize) * loopScale);
            _loopAngle += _tool == KPToolLoopingLine ? 0.4 : 3.0;
            if (_loopAngle > 6.2831855) _loopAngle -= 6.2831855;
            if (KPModifierFlags() & NSEventModifierFlagShift)   // FUN_00218f3e(4) is the Shift key: a random colour per stamp
                CGContextSetRGBStrokeColor(_paint, drand48(), drand48(), drand48(), 1);
            if (_loopHavePoint) {
                CGContextMoveToPoint(_paint, _loopPoint.x, _loopPoint.y);
                CGContextAddLineToPoint(_paint, pt.x, pt.y);
                CGContextStrokePath(_paint);
            }
            _loopPoint = pt;
            _loopHavePoint = YES;
        }
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolRainbow) {
        // RRainbow (FUN_00136d16): dragging a rectangle draws a rainbow arch standing on its bottom edge, see KPRainbow.h. Option makes the band
        // thinner (inner edge at 0.85 instead of 0.7), Command makes it opaque and Shift faint (alpha 1.0 and 0.3, else 0.6).
        NSEventModifierFlags flags = KPModifierFlags();
        double alpha = (flags & NSEventModifierFlagShift) ? 0.3 : (flags & NSEventModifierFlagCommand) ? 1.0 : 0.6;
        long h = (long)_pixelSize.height;
        KPRainbowDraw(CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint),
                      (int)lround(MIN(a.x, b.x)), (int)(h - lround(MAX(a.y, b.y))), (int)lround(MAX(a.x, b.x)), (int)(h - lround(MIN(a.y, b.y))),
                      (flags & NSEventModifierFlagOption) ? 0.85 : 0.7, alpha);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolBristle) {
        CGFloat dx = b.x - a.x, dy = b.y - a.y;
        int steps = (int)(sqrt(dx * dx + dy * dy) / (_brushSize / 4)) + 1;
        for (int i = 0; i <= steps; i++)
            [self brushAtBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps) radius:_brushSize skip:1 spread:1 bristle:YES];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolAirbrush) {
        CGFloat dx = b.x - a.x, dy = b.y - a.y;
        int steps = (int)(sqrt(dx * dx + dy * dy) / (_brushSize / 2)) + 1;
        for (int i = 0; i <= steps; i++)
            [self airbrushAtBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps) radius:_brushSize * 1.5];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolColorize) {
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        KPSetBrushColor((uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255));
        [self strokeEffect:KPEffectColorize from:a to:b];
        return;
    }
    if (_tool == KPToolPointilize) {
        [self strokeEffect:KPEffectPointilize from:a to:b];
        return;
    }
    if (_tool == KPToolSepia) {
        [self strokeEffect:KPEffectSepia from:a to:b];
        return;
    }
    if (_tool == KPToolLighten || _tool == KPToolDarken) {
        _effectAlternate = _tool == KPToolDarken;
        [self strokeEffect:KPEffectLighten from:a to:b];
        return;
    }
    if (_tool == KPToolStripColor) {
        // RStripColor (FUN_0001aaae): saturation to 0; with Option held (the key test at stroke start) one step down instead.
        _effectAlternate = (KPModifierFlags() & NSEventModifierFlagOption) != 0;
        [self strokeEffect:KPEffectStripColor from:a to:b];
        return;
    }
    if (_tool == KPToolXRay) {
        [self strokeEffect:KPEffectXRay from:a to:b];
        return;
    }
    if (_tool == KPToolSquare || _tool == KPToolCircle) {
        // A filled rectangle or ellipse spanning the two points (drawn when the mouse is released).
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGContextSaveGState(_paint);
        CGContextSetRGBFillColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
        CGRect box = CGRectMake(MIN(a.x, b.x), MIN(a.y, b.y), fabs(b.x - a.x), fabs(b.y - a.y));
        if (_tool == KPToolSquare)
            CGContextFillRect(_paint, box);
        else
            CGContextFillEllipseInRect(_paint, box);
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolPattern && _patternSource && CGPointEqualToPoint(a, b)) {
        // a click floods the region under it with the pattern, as the bucket's patterns do in the original (a whole page of one colour
        // takes it all, a gradient's bands one at a time)
        [self bakeBackground];
        [self patternFloodAtBitmapPoint:b];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolPattern && _patternTile) {
        // RPatternFill (FUN_0013625c): the tile is copied at every step of its own size over the box, lined up with the first point (white
        // pixels of the tile are transparent, see selectPattern).
        CGRect box = CGRectMake(MIN(a.x, b.x), MIN(a.y, b.y), fabs(b.x - a.x), fabs(b.y - a.y));
        CGFloat tw = CGImageGetWidth(_patternTile), th = CGImageGetHeight(_patternTile);
        CGContextSaveGState(_paint);
        CGContextClipToRect(_paint, box);
        CGFloat x0 = a.x - ceil((a.x - box.origin.x) / tw) * tw, y0 = a.y - th - ceil((a.y - th - box.origin.y) / th) * th;
        for (CGFloat y = y0; y < box.origin.y + box.size.height; y += th)
            for (CGFloat x = x0; x < box.origin.x + box.size.width; x += tw)
                CGContextDrawImage(_paint, CGRectMake(x, y, tw, th), _patternTile);
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolPattern) {
        // A diagonal-stripe pattern in the brush colour over the box between the two points, stripes 8
        // pixels wide with gaps of 8 (the engine's RPatternFill is not ported).
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGRect box = CGRectMake(MIN(a.x, b.x), MIN(a.y, b.y), fabs(b.x - a.x), fabs(b.y - a.y));
        CGContextSaveGState(_paint);
        CGContextClipToRect(_paint, box);
        CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
        CGContextSetLineWidth(_paint, 8);
        for (CGFloat d = -box.size.height; d < box.size.width + box.size.height; d += 16) {
            CGContextMoveToPoint(_paint, box.origin.x + d, box.origin.y);
            CGContextAddLineToPoint(_paint, box.origin.x + d + box.size.height, box.origin.y + box.size.height);
        }
        CGContextStrokePath(_paint);
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolGradient && _gradientReady) {
        // RGradientFill (FUN_001312b0, FUN_00130f9a, FUN_00130dba): the picked gradient of the 'grad' table fills the whole picture, laid behind
        // the existing paint like the shell's plain gradient; the pointer (the second point) moves the middle of a linear one, and pulls the
        // rings of a radial one (round the picture's centre, out to the corner plus 2) toward itself. See KPGradient.h.
        CGFloat W = _pixelSize.width, H = _pixelSize.height;
        double positions[KPGRADIENT_MAX_STOPS];
        int sources[KPGRADIENT_MAX_STOPS], n = 0;
        CGFloat comps[KPGRADIENT_MAX_STOPS * 4];
        CGFloat locations[KPGRADIENT_MAX_STOPS];
        if (_gradient.type == 0) {
            for (int i = 0; i < _gradient.stops; i++) { positions[i] = _gradient.position[i]; sources[i] = i; }
            n = _gradient.stops;
        } else {
            double f = _gradient.type == 2 ? b.x / W : 1.0 - b.y / H;
            n = KPGradientWarp(&_gradient, fmin(fmax(f, 0), 1), positions, sources);
        }
        for (int i = 0; i < n; i++) {
            locations[i] = positions[i] / 100.0;
            for (int k = 0; k < 4; k++) comps[i * 4 + k] = _gradient.color[sources[i]][k] / 255.0;
        }
        if (n >= 2) {
            CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
            CGGradientRef gradient = CGGradientCreateWithColorComponents(space, comps, locations, (size_t)n);
            CGContextSaveGState(_paint);
            // The GL buffer's setup slot (FUN_0025dd52) turns blending on with (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA): the gradient goes
            // over the picture with its own alpha (normal blending), not behind it.
            CGContextSetBlendMode(_paint, kCGBlendModeNormal);
            if (_gradient.type == 0) {
                CGFloat radius = sqrt((W / 2 + 2) * (W / 2 + 2) + (H / 2 + 2) * (H / 2 + 2));
                CGContextDrawRadialGradient(_paint, gradient, b, 0, CGPointMake(W / 2, H / 2), radius, 0);
            } else if (_gradient.type == 2) {
                CGContextDrawLinearGradient(_paint, gradient, CGPointMake(0, 0), CGPointMake(W, 0), kCGGradientDrawsAfterEndLocation);
            } else {
                CGContextDrawLinearGradient(_paint, gradient, CGPointMake(0, H), CGPointMake(0, 0), kCGGradientDrawsAfterEndLocation);
            }
            CGContextRestoreGState(_paint);
            CGGradientRelease(gradient);
            CGColorSpaceRelease(space);
            [self setNeedsDisplay:YES];
            return;
        }
    }
    if (_tool == KPToolGradient) {
        // A linear gradient from the brush colour at the first point to white at the second, laid behind the
        // existing paint over the whole picture (the engine's RGradientFill draws through OpenGL textures).
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGFloat comps[8] = {[rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1, 1, 1, 1, 1};
        CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
        CGGradientRef gradient = CGGradientCreateWithColorComponents(space, comps, NULL, 2);
        CGContextSaveGState(_paint);
        CGContextSetBlendMode(_paint, kCGBlendModeDestinationOver);
        CGContextDrawLinearGradient(_paint, gradient, a, b, kCGGradientDrawsBeforeStartLocation | kCGGradientDrawsAfterEndLocation);
        CGContextRestoreGState(_paint);
        CGGradientRelease(gradient);
        CGColorSpaceRelease(space);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolLine) {
        // A straight line in the brush colour: on screen it is drawn when the mouse is released.
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGContextSaveGState(_paint);
        CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], 1);
        CGContextSetLineWidth(_paint, MAX(_brushSize / 4, 1));
        CGContextSetLineCap(_paint, kCGLineCapRound);
        CGContextMoveToPoint(_paint, a.x, a.y);
        CGContextAddLineToPoint(_paint, b.x, b.y);
        CGContextStrokePath(_paint);
        CGContextRestoreGState(_paint);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolStamp) {
        // The stamp is drawn about brushSize * 3 pixels wide, centred on the end of the segment; a Paint Shapes cel at its own size (the
        // page's points), a random one of the set each time (RCyclic: the next frame is random).
        if ([_stampCels count]) {
            CGImageRef cel = (CGImageRef)_stampCels[arc4random_uniform((uint32_t)[_stampCels count])];
            CGFloat k = _pixelSize.width / MAX(1, self.bounds.size.width);
            CGFloat w = CGImageGetWidth(cel) * k, h = CGImageGetHeight(cel) * k;
            CGContextSetInterpolationQuality(_paint, kCGInterpolationHigh);
            CGContextDrawImage(_paint, CGRectMake(b.x - w / 2, b.y - h / 2, w, h), cel);
            [self setNeedsDisplay:YES];
        } else if (_stamp) {
            CGFloat scale = _stampNatural ? 1 : _brushSize * 3 / (CGFloat)CGImageGetWidth(_stamp);
            CGFloat w = CGImageGetWidth(_stamp) * scale, h = CGImageGetHeight(_stamp) * scale;
            CGContextSetInterpolationQuality(_paint, _stampNatural ? kCGInterpolationHigh : kCGInterpolationNone);
            CGContextDrawImage(_paint, CGRectMake(b.x - w / 2, b.y - h / 2, w, h), _stamp);
            [self setNeedsDisplay:YES];
        }
        return;
    }
    if (_tool == KPToolMosaic) {
        [self bakeBackground];
        [self beginEffectStroke];
        CGFloat dx = b.x - a.x, dy = b.y - a.y;
        int steps = (int)(sqrt(dx * dx + dy * dy) / (_brushSize / 2)) + 1;
        for (int i = 0; i <= steps; i++)
            [self applyMosaicAtBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps) radius:_brushSize];
        if (!_dragging)
            [self endEffectStroke];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolSmear && [self engineCanDrawBrush] && [self loadBlurPads]) {
        [self bakeBackground];
        [self engineStrokeKind:RPadBrushSmear from:a to:b];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolSmear && [self loadBlurPads]) {
        [self bakeBackground];
        [self smearStrokeFromBitmapPoint:a to:b];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolSmear) {
        [self bakeBackground];
        CGFloat dx = b.x - a.x, dy = b.y - a.y;
        if (dx != 0 || dy != 0)
            [self applySmearAtBitmapPoint:b radius:_brushSize offset:CGPointMake(dx, dy)];
        [self setNeedsDisplay:YES];
        return;
    }
    if ((_tool == KPToolEmboss || _tool == KPToolEdge) && [self engineCanDrawBrush]) {
        [self bakeBackground];
        [self engineEffectStroke:KPEffectGreyscale neighbor:_tool == KPToolEmboss ? KPNeighborEmboss : KPNeighborEdge from:a to:b];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolEmboss || _tool == KPToolEdge) {
        [self bakeBackground];
        [self beginEffectStroke];
        CGFloat dx = b.x - a.x, dy = b.y - a.y;
        int steps = (int)(sqrt(dx * dx + dy * dy) / (_brushSize / 2)) + 1;
        for (int i = 0; i <= steps; i++)
            [self applyNeighborEffect:_tool == KPToolEmboss ? KPNeighborEmboss : KPNeighborEdge atBitmapPoint:CGPointMake(a.x + dx * i / steps, a.y + dy * i / steps) radius:_brushSize];
        if (!_dragging)
            [self endEffectStroke];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool >= KPToolGreyscale && _tool <= KPToolNuclear) {
        // An effect only needs to touch a pixel once per stroke segment, but repeated passes are harmless for the greyscale tool.
        static const KPEffect effects[] = {KPEffectGreyscale, KPEffectSolarize, KPEffectPosterize, KPEffectHueShift, KPEffectNuclear};
        [self strokeEffect:effects[_tool - KPToolGreyscale] from:a to:b];
        return;
    }
    CGContextSaveGState(_paint);
    CGFloat width = _brushSize;
    if (_tool == KPToolEraser) {
        CGContextSetBlendMode(_paint, kCGBlendModeClear);
        width = _brushSize * 2;
        CGContextSetLineCap(_paint, _roundEraser ? kCGLineCapRound : kCGLineCapButt);      // the square one's ends are squares laid square to the page (below)
    } else {
        NSColor *rgb = [_color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        CGFloat alpha = _tool == KPToolPencil ? 1.0 : 0.85;
        CGContextSetRGBStrokeColor(_paint, [rgb redComponent], [rgb greenComponent], [rgb blueComponent], alpha);
        if (_tool == KPToolPencil) {      // the lead: a solid round line the brush size across (3 pixels at the least)
            width = MAX(3.0, _brushSize);
            CGContextSetLineCap(_paint, kCGLineCapRound);
            CGContextSetLineJoin(_paint, kCGLineJoinRound);
        }
    }
    CGContextSetLineWidth(_paint, width);
    CGContextMoveToPoint(_paint, a.x, a.y);
    CGContextAddLineToPoint(_paint, b.x, b.y);
    CGContextStrokePath(_paint);
    if (_tool == KPToolEraser && !_roundEraser) {      // a square cap would turn with the line, and a press without a drag has no direction at all
        CGContextFillRect(_paint, CGRectMake(a.x - width / 2, a.y - width / 2, width, width));
        CGContextFillRect(_paint, CGRectMake(b.x - width / 2, b.y - width / 2, width, width));
    }
    CGContextRestoreGState(_paint);
    [self setNeedsDisplay:YES];
}

- (NSColor *)paintColorAtPoint:(NSPoint)point
{
    CGPoint p = [self bitmapPoint:point];
    size_t x = (size_t)p.x, y = (size_t)p.y;
    if (x >= (size_t)_pixelSize.width || y >= (size_t)_pixelSize.height)
        return nil;
    const uint8_t *data = CGBitmapContextGetData(_paint);
    const uint8_t *pixel = data + (size_t)(_pixelSize.height - 1 - y) * CGBitmapContextGetBytesPerRow(_paint) + x * 4;
    CGFloat alpha = pixel[3] / 255.0;
    if (alpha == 0)
        return [NSColor colorWithDeviceRed:0 green:0 blue:0 alpha:0];
    return [NSColor colorWithDeviceRed:pixel[0] / 255.0 / alpha green:pixel[1] / 255.0 / alpha blue:pixel[2] / 255.0 / alpha alpha:alpha];
}

- (void)drawRect:(NSRect)dirty
{
    NSRect bounds = [self bounds];
    [[NSColor whiteColor] set];
    NSRectFill(bounds);
    if (_backgroundImage)
        [_backgroundImage drawInRect:bounds fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:1.0];
    CGImageRef paint = CGBitmapContextCreateImage(_paint);
    CGContextDrawImage([[NSGraphicsContext currentContext] CGContext], NSRectToCGRect(bounds), paint);
    CGImageRelease(paint);
    [self drawStickerObjectsIn:[[NSGraphicsContext currentContext] CGContext] scaleX:bounds.size.width / _pixelSize.width y:bounds.size.height / _pixelSize.height outlines:_cutSticker && [self hasFloatingCutPiece]];
    for (NSDictionary *object in _threeDObjects) {   // the placed 3D toons: the current frame's first picture, centred on the point
        NSData *data = object[@"data"];
        MHK3DA *toon = MHK3DACreate([data bytes], [data length]);
        CGImageRef image = toon && MHK3DAFrameCount(toon) ? KPToonFrameImage(toon, _threeDFrame % MHK3DAFrameCount(toon), _threeDGlasses) : NULL;
        if (image) {
            NSPoint at = [object[@"point"] pointValue];
            double sx = bounds.size.width / _pixelSize.width, sy = bounds.size.height / _pixelSize.height;
            double objectScale = [object[@"scale"] doubleValue] ?: 1;
            double w = (double)CGImageGetWidth(image) * sx * objectScale, h = (double)CGImageGetHeight(image) * sy * objectScale;
            CGRect r = CGRectMake(at.x * sx - w / 2, bounds.size.height - at.y * sy - h / 2, w, h);
            CGContextDrawImage([[NSGraphicsContext currentContext] CGContext], r, image);
            CGImageRelease(image);
        }
        MHK3DAFree(toon);
    }
    [self drawMovieEffects];
    if ([self hasFloatingCutPiece]) {      // the floating piece over the picture, in a dashed outline
        double sx = bounds.size.width / _pixelSize.width, sy = bounds.size.height / _pixelSize.height;
        NSRect r = NSMakeRect(_cutRect.origin.x * sx, _cutRect.origin.y * sy, _cutRect.size.width * sx, _cutRect.size.height * sy);
        CGContextRef g = [[NSGraphicsContext currentContext] CGContext];
        CGContextSetInterpolationQuality(g, kCGInterpolationHigh);
        CGContextDrawImage(g, NSRectToCGRect(r), _cutImage);
        if (_cutSticker) [self drawStickerHandlesAround:r];
        NSBezierPath *outline = [NSBezierPath bezierPathWithRect:NSInsetRect(r, 0.5, 0.5)];
        CGFloat dash[2] = {4, 3};
        [outline setLineDash:dash count:2 phase:0];
        [[NSColor whiteColor] set];
        [outline setLineWidth:1];
        [outline stroke];
        [outline setLineDash:dash count:2 phase:3.5];
        [[NSColor blackColor] set];
        [outline stroke];
    }
    if (_particlesLive) {
        // RParticle's frame (FUN_00135458) steps every particle and then draws the live ones as GL points in their colour of the moment
        // (FUN_0013518e, mode 0); only a particle that lands is set into the picture (FUN_00134ef0). So the fountain shows while it flies:
        // drawn over the view, a point of the engine's page each.
        double sx = bounds.size.width / _pixelSize.width * KPParticleScale, sy = bounds.size.height / _pixelSize.height * KPParticleScale;
        for (int i = 0; i < _particles.emitter.maxParticles; i++) {
            const RParticle *q = &_particles.particles[i];
            if (!q->alive) continue;
            [[NSColor colorWithDeviceRed:MAX(0, MIN(1, q->color[0])) green:MAX(0, MIN(1, q->color[1])) blue:MAX(0, MIN(1, q->color[2])) alpha:1] set];
            NSRectFill(NSMakeRect(floor(q->pos[0]) * sx, bounds.size.height - (floor(q->pos[1]) + 1) * sy, sx, sy));
        }
    }
    if (_dragging && _tool == KPToolDotToDot && [_dotPoints count] >= 2) {
        // the line through the dots of this drag (FUN_00141d58, 1 wide in the pen colour): over the view only, gone at the release
        NSBezierPath *line = [NSBezierPath bezierPath];
        for (NSUInteger i = 0; i < [_dotPoints count]; i++) {
            NSPoint v = [self viewPointFromBitmap:NSPointToCGPoint([[_dotPoints objectAtIndex:i] pointValue])];
            if (i == 0) [line moveToPoint:v]; else [line lineToPoint:v];
        }
        [_color set];
        [line setLineWidth:1];
        [line stroke];
    }
    if (_dragging && KPIsRectTool(_tool) && _tool != KPToolGradient && _tool != KPToolPattern && !KPIsLiveBoxTool(_tool)) {
        // the drag preview of the box and line tools (their move slots, FUN_001323bc for the line, FUN_00134b1a for the squares and
        // FUN_00133a4e for the circles, are shared by the outline and the filled variants, so what shows while dragging is the outline of
        // the shape from the first point to the pointer): drawn over the view only, never into the picture
        NSBezierPath *shape;
        NSRect box = NSMakeRect(MIN(_lineStart.x, _dragNow.x), MIN(_lineStart.y, _dragNow.y), fabs(_dragNow.x - _lineStart.x), fabs(_dragNow.y - _lineStart.y));
        if (_tool == KPToolLine || _tool == KPToolCurve) {
            shape = [NSBezierPath bezierPath];
            [shape moveToPoint:_lineStart];
            [shape lineToPoint:_dragNow];
        } else if (_tool == KPToolCircle || _tool == KPToolCircleOutline || _tool == KPToolCutCircle) {
            shape = [NSBezierPath bezierPathWithOvalInRect:box];
        } else {
            shape = [NSBezierPath bezierPathWithRect:box];
        }
        [(_tool == KPToolCutSquare || _tool == KPToolCutCircle ? [NSColor blackColor] : _color) set];
        [shape setLineWidth:1];
        if (_tool == KPToolCutSquare || _tool == KPToolCutCircle) { CGFloat dash[2] = {4, 3}; [shape setLineDash:dash count:2 phase:0]; }
        [shape stroke];
    }
    if ((_tool == KPToolPolyOutline || _tool == KPToolPolyFilled || (_tool == KPToolCutFree && _cutPolygon)) && [_polyPoints count]) {
        // the rubber band of the modifier polygons (FUN_0013435c pushes the pointer onto the vertex list, draws the segments and pops
        // it): the vertices so far and a line to the pointer, drawn over the view only, never into the picture
        NSBezierPath *band = [NSBezierPath bezierPath];
        for (NSUInteger i = 0; i < [_polyPoints count]; i++) {
            NSPoint v = [self viewPointFromBitmap:NSPointToCGPoint([[_polyPoints objectAtIndex:i] pointValue])];
            if (i == 0) [band moveToPoint:v]; else [band lineToPoint:v];
        }
        if (_polyHoverValid) [band lineToPoint:_polyHover];
        [_color set];
        [band setLineWidth:1];
        [band stroke];
    }
    if (_te) {
        // the open box as the original frames it: a dashed outline round the lines, a blue bar along its top and a resize handle
        // at each corner, drawn over the view only
        double k = _pixelSize.width / self.bounds.size.width;
        int lines = MAX(QDTEGetHeight(_te), _te->lineHeight);
        NSPoint a = [self viewPointFromBitmap:CGPointMake(_te->destRect.left - 2 * k, _pixelSize.height - 1 - (_te->destRect.top - 2 * k))];
        NSPoint b = [self viewPointFromBitmap:CGPointMake(_te->destRect.right + 2 * k, _pixelSize.height - 1 - (_te->destRect.top + lines + 6 * k))];
        NSRect box = NSMakeRect(MIN(a.x, b.x), MIN(a.y, b.y), fabs(b.x - a.x), fabs(b.y - a.y));
        NSBezierPath *outline = [NSBezierPath bezierPathWithRect:NSInsetRect(box, 0.5, 0.5)];
        CGFloat dash[2] = {2, 2};
        [outline setLineDash:dash count:2 phase:0];
        [outline setLineWidth:1];
        [[NSColor colorWithDeviceWhite:0.45 alpha:1] set];
        [outline stroke];
        [[NSColor colorWithDeviceRed:0.25 green:0.1 blue:0.95 alpha:1] set];
        NSRectFill(NSMakeRect(NSMinX(box), NSMaxY(box) - 3, NSWidth(box), 3));
        for (int c = 0; c < 4; c++) {
            NSPoint at = NSMakePoint(c & 1 ? NSMaxX(box) + 7 : NSMinX(box) - 7, c & 2 ? NSMinY(box) - 7 : NSMaxY(box) + 7);
            NSRect handle = NSMakeRect(at.x - 6, at.y - 6, 12, 12);
            [[NSColor colorWithDeviceWhite:0.93 alpha:1] set];
            NSRectFill(handle);
            [[NSColor colorWithDeviceWhite:0.6 alpha:1] set];
            NSFrameRect(handle);
            NSBezierPath *arrow = [NSBezierPath bezierPath];
            [arrow moveToPoint:NSMakePoint(NSMinX(handle) + 3, NSMinY(handle) + 3)];
            [arrow lineToPoint:NSMakePoint(NSMaxX(handle) - 3, NSMaxY(handle) - 3)];
            [arrow setLineWidth:1.5];
            [[NSColor colorWithDeviceRed:0.2 green:0.35 blue:0.85 alpha:1] set];
            [arrow stroke];
        }
    }
    if (_te && _te->selStart == _te->selEnd) {
        // the caret: the line of the insertion point, in black, drawn over the view and never into the picture
        QDRect line;
        QDTECaretRect(_te, _te->selEnd, &line);
        NSPoint top = [self viewPointFromBitmap:CGPointMake(line.left, _pixelSize.height - 1 - line.top)];
        NSPoint bottom = [self viewPointFromBitmap:CGPointMake(line.left, _pixelSize.height - 1 - line.bottom)];
        [[NSColor blackColor] set];
        NSRectFill(NSMakeRect(top.x, bottom.y, 1, top.y - bottom.y));
    }
}

- (void)updateTrackingAreas
{
    [super updateTrackingAreas];
    for (NSTrackingArea *area in [self trackingAreas]) if ([area owner] == self) [self removeTrackingArea:area];
    [self addTrackingArea:[[[NSTrackingArea alloc] initWithRect:NSZeroRect options:NSTrackingMouseMoved | NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect owner:self userInfo:nil] autorelease]];
}

- (void)mouseMoved:(NSEvent *)event
{
    if ((_tool == KPToolPolyOutline || _tool == KPToolPolyFilled || (_tool == KPToolCutFree && _cutPolygon)) && [_polyPoints count]) {
        _polyHover = [self convertPoint:[event locationInWindow] fromView:nil];
        _polyHoverValid = YES;
        [self setNeedsDisplay:YES];
    }
}

- (BOOL)acceptsFirstResponder
{
    return YES;
}

// Whether a bitmap point lies in the box of the text being edited.
- (BOOL)textBoxContains:(CGPoint)b
{
    if (!_te) return NO;
    long row = (long)(_pixelSize.height - 1 - b.y);
    return b.x >= _te->destRect.left && b.x < _te->destRect.right && row >= _te->destRect.top && row < _te->destRect.top + QDTEGetHeight(_te);
}

// The shell feeds the Event Manager shim (QDEvent) from its own events, as the original's Carbon event loop does for the engine: a
// press, a release and a key go into the queue with the point (the canvas's pixels, row 0 on top, as QuickDraw's local coordinates),
// the Mac modifier bits (command 0x100, shift 0x200, caps lock 0x400, option 0x800, control 0x1000) and ticks (1/60 s); a key's
// message is its MacRoman character with the key code above it (0xff00 mask). The queue keeps the last 64.
- (void)postQDEvent:(NSEvent *)event
{
    uint16_t what;
    switch ([event type]) {
    case NSEventTypeLeftMouseDown: what = QDMouseDown; break;
    case NSEventTypeLeftMouseUp: what = QDMouseUp; break;
    case NSEventTypeKeyDown: what = [event isARepeat] ? QDAutoKey : QDKeyDown; break;
    case NSEventTypeKeyUp: what = QDKeyUp; break;
    default: return;
    }
    NSEventModifierFlags f = [event modifierFlags];
    uint16_t mods = (uint16_t)(((f & NSEventModifierFlagCommand) ? 0x100 : 0) | ((f & NSEventModifierFlagShift) ? 0x200 : 0) |
                               ((f & NSEventModifierFlagCapsLock) ? 0x400 : 0) | ((f & NSEventModifierFlagOption) ? 0x800 : 0) |
                               ((f & NSEventModifierFlagControl) ? 0x1000 : 0));
    QDPoint where = {0, 0};
    uint32_t message = 0;
    if (what == QDMouseDown || what == QDMouseUp) {
        CGPoint b = [self bitmapPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        where.h = (int16_t)b.x;
        where.v = (int16_t)(_pixelSize.height - 1 - b.y);
    } else {
        NSString *chars = [event characters];
        NSData *data = [chars length] ? [chars dataUsingEncoding:NSMacOSRomanStringEncoding allowLossyConversion:YES] : nil;
        message = ([data length] ? ((const uint8_t *)[data bytes])[0] : 0) | ((uint32_t)([event keyCode] & 0xff) << 8);
    }
    QDPostEvent(what, message, where, mods, (uint32_t)([event timestamp] * 60.0));
}

- (void)restoreGradientBase
{
    if (!_gradientBase) return;
    CGContextSaveGState(_paint);
    CGContextSetBlendMode(_paint, kCGBlendModeCopy);
    CGContextDrawImage(_paint, CGRectMake(0, 0, _pixelSize.width, _pixelSize.height), _gradientBase);
    CGContextRestoreGState(_paint);
}

// The movie tools: Data/Tools/Anims.MHK holds 20 animations (tBMH cel sets 24000, 24100, ... 25900); each has many tSCR variants with ids from
// its set's number up, which place the same cels along different paths (rectangles 93 x 163 and the like, the balloons of 24000 inflate at the
// bottom and float away, ending on empty frames). A press plays one variant at the pointer, its bottom centre on the click, each frame for the
// milliseconds of its script's op 4, with the sounds its op 3s cue at their frames.

// The movies on the page (KPPageMovieView), in the order they were put there.
- (NSArray *)movieObjects
{
    NSMutableArray *movies = [NSMutableArray array];
    for (NSView *v in self.subviews) if ([v isKindOfClass:[KPPageMovieView class]]) [movies addObject:v];
    return movies;
}
- (NSUInteger)movieObjectCount { return [[self movieObjects] count]; }
- (NSView *)movieObjectAtIndex:(NSUInteger)i { NSArray *m = [self movieObjects]; return i < [m count] ? m[i] : nil; }

- (BOOL)hasPlayableObjects
{
    for (NSDictionary *o in _stickerObjects) if (o[@"path"]) return YES;      // a sticker with an animation path
    return [_textObjects count] || [_soundObjects count] || [_threeDObjects count] || [[self movieObjects] count] || _te || (_cutSticker && [_cutPath length]);
}

// The movies' frames drawn where they sit, for a view that shows the page at another size (Play picture): `page` is where the whole page goes.
- (void)drawMovieObjectsInPageRect:(NSRect)page
{
    NSRect b = self.bounds;
    if (b.size.width <= 0 || b.size.height <= 0) return;
    CGFloat kx = page.size.width / b.size.width, ky = page.size.height / b.size.height;
    CGContextRef c = [[NSGraphicsContext currentContext] CGContext];
    CGContextSetInterpolationQuality(c, kCGInterpolationHigh);
    for (KPPageMovieView *v in [self movieObjects]) {
        NSRect f = v.frame, r = NSMakeRect(page.origin.x + (f.origin.x - b.origin.x) * kx, page.origin.y + (f.origin.y - b.origin.y) * ky, f.size.width * kx, f.size.height * ky);
        CGContextSaveGState(c);
        CGContextClipToRect(c, NSRectToCGRect(page));
        if (v.frameImage) CGContextDrawImage(c, NSRectToCGRect(KPMovieFit(v.frameImage, r)), v.frameImage);
        else { CGContextSetRGBFillColor(c, 0, 0, 0, 1); CGContextFillRect(c, NSRectToCGRect(r)); }
        CGContextRestoreGState(c);
    }
}

// Play picture plays the page's movies from their start, with its sounds and toons.
- (void)restartMovieObjects
{
    for (KPPageMovieView *v in [self movieObjects]) { [v.player seekToTime:kCMTimeZero toleranceBefore:kCMTimeZero toleranceAfter:kCMTimeZero]; [v.player play]; }
}

- (CGImageRef)movieObjectFrameAtIndex:(NSUInteger)i { KPPageMovieView *v = (KPPageMovieView *)[self movieObjectAtIndex:i]; return v.frameImage; }

- (void)removeMovieObjects
{
    for (KPPageMovieView *v in [self movieObjects]) { [v.player pause]; [v removeFromSuperview]; }
}

// A movie goes on the page at its middle, as large as its picture up to half the page each way, and plays; a later one sits a little lower
// and to the right of the last so that it does not hide it.
- (NSView *)addMovieObjectWithAsset:(id)asset
{
    if (!asset) return nil;
    NSSize size = NSMakeSize(320, 240);
    AVAssetTrack *track = [[asset tracksWithMediaType:AVMediaTypeVideo] firstObject];
    if (track) {
        CGSize n = CGSizeApplyAffineTransform(track.naturalSize, track.preferredTransform);
        n = CGSizeMake(fabs(n.width), fabs(n.height));
        if (n.width > 0 && n.height > 0) size = NSMakeSize(n.width, n.height);
    }
    NSRect page = self.bounds;
    CGFloat k = MIN(1, MIN(page.size.width / 2 / size.width, page.size.height / 2 / size.height));
    size = NSMakeSize(round(size.width * k), round(size.height * k));
    CGFloat step = 24 * (CGFloat)[[self movieObjects] count];
    NSRect r = NSMakeRect(round(NSMidX(page) - size.width / 2 + step), round(NSMidY(page) - size.height / 2 - step), size.width, size.height);
    r.origin.x = MAX(NSMinX(page), MIN(r.origin.x, NSMaxX(page) - r.size.width));      // a later one does not step off the page
    r.origin.y = MAX(NSMinY(page), MIN(r.origin.y, NSMaxY(page) - r.size.height));
    KPPageMovieView *v = [[[KPPageMovieView alloc] initWithFrame:r asset:asset] autorelease];
    [self addSubview:v];
    [v.player play];
    return v;
}

- (int)movieToolIndex { return _movieToolIndex; }
- (void)setMovieToolIndex:(int)index { _movieToolIndex = index >= 0 && index <= 20 ? index : 0; }
- (NSUInteger)movieEffectCount { return [_movieEffects count]; }

- (BOOL)addMovieEffectAtViewPoint:(NSPoint)point
{
    const char *root = getenv("KP3D_RESOURCES");
    if (_movieToolIndex < 1 || !root) return NO;
    static MHKArchive *anims;
    static uint16_t *scripts;
    static uint32_t scriptCount;
    if (!anims) {
        anims = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:root], @"Data/Tools/Anims.MHK") fileSystemRepresentation]);
        if (anims) {
            uint32_t total = MHKArchiveResourceCount(anims, MHK_TYPE('t', 'S', 'C', 'R'));
            scripts = malloc(sizeof(uint16_t) * (total ? total : 1));
            scriptCount = MHKArchiveResourceIDs(anims, MHK_TYPE('t', 'S', 'C', 'R'), scripts, total);
        }
    }
    if (!anims) return NO;
    uint16_t base = (uint16_t)(24000 + 100 * (_movieToolIndex - 1)), variants[100];
    uint32_t count = 0;
    for (uint32_t i = 0; i < scriptCount && count < 100; i++) if (scripts[i] >= base && scripts[i] < base + 100) variants[count++] = scripts[i];
    if (!count) return NO;
    uint16_t script = variants[arc4random_uniform(count)];
    MHKPlayer *player = MHKPlayerCreate(anims, script);
    if (!player || !MHKPlayerFrameCount(player)) { if (player) MHKPlayerFree(player); return NO; }
    if (!_movieEffects) _movieEffects = [[NSMutableArray alloc] init];
    _movieAnims = anims;
    NSMutableDictionary *effect = [NSMutableDictionary dictionaryWithObjectsAndKeys:[NSValue valueWithPointer:player], @"player", @0, @"frame",
                                   [NSValue valueWithPoint:point], @"point", @(CFAbsoluteTimeGetCurrent() + MHKPlayerFrameDelay(player, 0) / 1000.0), @"due", nil];
    [_movieEffects addObject:effect];
    [self playMovieEffectCues:effect];
    if (!_movieTimer) _movieTimer = [[NSTimer scheduledTimerWithTimeInterval:1.0 / 60 target:self selector:@selector(tickMovieEffects) userInfo:nil repeats:YES] retain];
    [self setNeedsDisplay:YES];
    return YES;
}

// The sounds a variant starts with the frame it is on: each sound op's tWAV (its argument + the set's number; a balloon's pops come at the
// frames they burst on, and a few variants cue two or three sounds as they go).
- (void)playMovieEffectCues:(NSDictionary *)effect
{
    if (getenv("KP3D_NOSOUND") || getenv("KP3D_CLICKTEST") || !_movieAnims) return;
    uint16_t sounds[4];
    uint32_t n = MHKPlayerSoundsAtFrame([effect[@"player"] pointerValue], (uint32_t)[effect[@"frame"] intValue], sounds, 4);
    // a voice of each sound, so one effect's sound does not cut another's; the same sound again starts over in its voice, as the engine's
    // player takes the slot already playing that tWAV (FUN_00159c76, FUN_00159059); 16 slots, the oldest given up past them
    if (!_movieVoices) _movieVoices = [[NSMutableDictionary alloc] init];
    for (uint32_t i = 0; i < n && i < 4; i++) {
        KPSoundPlayer *voice = _movieVoices[@(sounds[i])];
        if (!voice) {
            if ([_movieVoices count] >= 16) [_movieVoices removeObjectForKey:[[_movieVoices allKeys] firstObject]];
            voice = [[[KPSoundPlayer alloc] init] autorelease];
            _movieVoices[@(sounds[i])] = voice;
        }
        [voice playSound:sounds[i] fromArchive:_movieAnims];      // playing stops what the voice had
    }
}

// Each effect steps on its own clock, its frames staying as long as its script's op 4 asks (100 ms, 66 for some sets), as the engine's sprites do.
- (void)tickMovieEffects
{
    [self tickMovieEffectsAt:CFAbsoluteTimeGetCurrent()];
}

- (void)tickMovieEffectsAt:(CFAbsoluteTime)now
{
    BOOL changed = NO;
    for (NSInteger i = (NSInteger)[_movieEffects count] - 1; i >= 0; i--) {
        NSMutableDictionary *effect = _movieEffects[i];
        MHKPlayer *player = [effect[@"player"] pointerValue];
        CFAbsoluteTime due = [effect[@"due"] doubleValue];
        int frame = [effect[@"frame"] intValue];
        BOOL gone = NO;
        while (now >= due) {
            if ((uint32_t)++frame >= MHKPlayerFrameCount(player)) { gone = YES; break; }
            effect[@"frame"] = @(frame);
            [self playMovieEffectCues:effect];
            due += MHKPlayerFrameDelay(player, (uint32_t)frame) / 1000.0;
            changed = YES;
        }
        if (gone) {
            MHKPlayerFree(player);
            [_movieEffects removeObjectAtIndex:(NSUInteger)i];
            changed = YES;
        } else effect[@"due"] = @(due);
    }
    if (![_movieEffects count]) { [_movieTimer invalidate]; [_movieTimer release]; _movieTimer = nil; }      // the voices play out
    if (changed) [self setNeedsDisplay:YES];
}

- (void)drawMovieEffects
{
    CGContextRef context = [[NSGraphicsContext currentContext] CGContext];
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    for (NSDictionary *effect in _movieEffects) {
        MHKPlayer *player = [effect[@"player"] pointerValue];
        CGSize size = MHKPlayerSize(player);
        if (size.width < 1 || size.height < 1) continue;
        CGContextRef frame = CGBitmapContextCreate(NULL, (size_t)size.width, (size_t)size.height, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
        MHKPlayerDrawFrame(player, (uint32_t)[effect[@"frame"] intValue], frame);
        CGImageRef image = CGBitmapContextCreateImage(frame);
        NSPoint at = [effect[@"point"] pointValue];
        CGContextDrawImage(context, CGRectMake(at.x - size.width / 2, at.y, size.width, size.height), image);
        CGImageRelease(image);
        CGContextRelease(frame);
    }
    CGColorSpaceRelease(space);
}

// The cut shape mask (MRGN 13004 + cutShapeIndex - 1 of Data/Tools/CutRgns.MHK) scaled to width x height by nearest pixel, 255 inside, row 0 at the
// top; NULL when no shape is chosen or the original's resources are missing.
- (int)cutShapeIndex { return _cutShapeIndex; }
- (void)setCutShapeIndex:(int)index { _cutShapeIndex = index >= 0 && index <= 10 ? index : 0; }

- (uint8_t *)cutShapeMaskWidth:(int)width height:(int)height
{
    const char *root = getenv("KP3D_RESOURCES");
    if (_cutShapeIndex < 1 || !root || width < 1 || height < 1) return NULL;
    static MHKArchive *shapes;
    if (!shapes) shapes = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:root], @"Data/Tools/CutRgns.MHK") fileSystemRepresentation]);
    size_t length = 0;
    const uint8_t *data = shapes ? MHKArchiveResourceData(shapes, MHK_TYPE('M', 'R', 'G', 'N'), (uint16_t)(13004 + _cutShapeIndex - 1), &length) : NULL;
    int sw = 0, sh = 0;
    uint8_t *source = data ? MHKRegionMask(data, length, &sw, &sh) : NULL;
    if (!source) return NULL;
    uint8_t *scaled = malloc((size_t)width * (size_t)height);
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++) scaled[(size_t)y * width + x] = source[(size_t)(y * sh / height) * sw + (x * sw / width)];
    free(source);
    return scaled;
}

- (BOOL)acceptsFirstMouse:(NSEvent *)event { return YES; }

- (NSView *)hitTest:(NSPoint)point
{
    NSView *hit = [super hitTest:point];
    NSView *under = self.underlay;
    if (hit && under && [under respondsToSelector:@selector(hasButtonAtPoint:)]) {
        NSPoint q = [under convertPoint:point fromView:[self superview]];
        if ([(id<KPUnderlayButtons>)under hasButtonAtPoint:q]) return under;
    }
    return hit;
}

- (void)mouseDown:(NSEvent *)event
{
    if (_customReady && _voiceAmplitudeBias > 0 && (_tool == KPToolCustomBrush || _tool == KPToolTouchless))
        [[NSNotificationCenter defaultCenter] postNotificationName:@"KPVoiceBrushPressed" object:self];
    if (self.eyeDropper) {
        NSColor *c = [self paintColorAtPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        self.color = (c && [c alphaComponent] > 0.5) ? c : [NSColor colorWithDeviceRed:1 green:1 blue:1 alpha:1];
        self.eyeDropper = NO;
        if (self.eyeDropperHandler) self.eyeDropperHandler();
        return;
    }
    if (_movieToolIndex) {   // a movie tool: the press plays its animation and paints nothing
        [self addMovieEffectAtViewPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        return;
    }
    [self postQDEvent:event];
    _toonDragging = NO;
    if (_bigEraser) {      // the Big Eraser: one click and the page is empty, all at once or by the effect chosen in its row
        if (_bigEraserEffect > 0) [self clearWithTransition:(KPTransition)(_bigEraserEffect - 1)];
        else [self clear];
        return;
    }
    if ((_grabHand || _toonsMovable || (_toonsMovableHandler && _toonsMovableHandler()) || (KPModifierFlags() & NSEventModifierFlagCommand)) && [_threeDObjects count]) {   // Command, the grab hand or the 3D Animations tray on a placed toon: drag it (with Option: remove it)
        NSPoint view = [self convertPoint:[event locationInWindow] fromView:nil];
        CGPoint b = [self bitmapPoint:view];
        NSPoint top = NSMakePoint(b.x, _pixelSize.height - b.y);   // the toons' points have the origin at the top left
        NSInteger hit = [self threeDObjectIndexAtPoint:top];
        if (hit >= 0) {
            if (KPModifierFlags() & NSEventModifierFlagOption) {
                [self removeThreeDObjectAtIndex:(NSUInteger)hit];
            } else {
                NSPoint at = [_threeDObjects[(NSUInteger)hit][@"point"] pointValue];
                [self beginUndoStep];
                _toonDragIndex = hit;
                _selectedThreeDObject = hit;
                _toonDragOffset = NSMakePoint(at.x - top.x, at.y - top.y);
                _toonDragging = YES;
                if (self.grabCursor) { _cursorBeforeGrab = [toolCursor retain]; self.toolCursor = self.grabCursor; }
            }
            return;
        }
    }
    BOOL cutTool = _tool == KPToolCutSquare || _tool == KPToolCutCircle || _tool == KPToolCutFree;
    if ([self hasFloatingCutPiece] && (cutTool || _grabHand || _cutSticker)) {
        // a press on the floating piece drags it; a press off it puts it down and (with a cut tool) starts a new cut there
        CGPoint b = [self bitmapPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        int handle = [self stickerHandleAt:[self convertPoint:[event locationInWindow] fromView:nil]];
        if (handle >= 0 && handle < 4) {      // a Scale handle: the sticker grows or shrinks from the opposite corner
            _cutHandle = handle + 1;
            _cutHandleStart = _cutRect;
            return;
        }
        if (handle == 4) { _pathMode = YES; [self setNeedsDisplay:YES]; return; }      // Path Animation: the next drag of the sticker draws its path
        if (handle == 5) { _cutLoop = !_cutLoop; [[self toolSound] playStartOf:@"CutShapeEndSnd"]; [self setNeedsDisplay:YES]; return; }      // Loop Path
        if (handle >= 6) { [self transformFloatingSticker:handle]; return; }
        if (_pathMode && _cutSticker) {      // in Path Animation mode a drag of the sticker draws its path; a press elsewhere leaves the mode
            if (CGRectContainsPoint(_cutRect, b)) {
                _pathRecording = YES;
                _cutMoving = YES;
                _cutGrab = CGPointMake(b.x - _cutRect.origin.x, b.y - _cutRect.origin.y);
                _pathOrigin = _cutRect.origin;
                [_pathStart release]; _pathStart = [[NSDate date] retain];
                [_pathDraft release]; _pathDraft = [[NSMutableData alloc] init];
                KPPathPoint first = {0, 0, 0};
                [_pathDraft appendBytes:&first length:sizeof first];
            } else _pathMode = NO;
            [self setNeedsDisplay:YES];
            return;
        }
        if (CGRectContainsPoint(_cutRect, b)) {      // moving it is part of the cut's undo step: an undo puts the picture back as before the cut
            _cutMoving = YES;
            _cutGrab = CGPointMake(b.x - _cutRect.origin.x, b.y - _cutRect.origin.y);
            [[self toolSound] loopStartOf:@"CutShapeDragSnd"];      // over and over while the piece is carried, as 3X's scissors and glove do
            return;
        }
        BOOL sticker = _cutSticker;
        if ((sticker || _grabHand) && [self stickerObjectAtBitmapPoint:b] >= 0) {      // a press on another sticker sets this one down and takes that one up
            NSInteger hit = [self stickerObjectAtBitmapPoint:b];
            [self liftStickerObject:hit];
            _cutMoving = YES;
            _cutGrab = CGPointMake(b.x - _cutRect.origin.x, b.y - _cutRect.origin.y);
            [[self toolSound] loopStartOf:@"CutShapeDragSnd"];
            return;
        }
        [self dropCutPiece];
        if (sticker) return;      // a press beside a dropped sticker only sets it down
    }
    if (_grabHand || cutTool) {      // the hand takes up a sticker under it; a cut lays the stickers into the picture first, and cuts what shows
        CGPoint b = [self bitmapPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        NSInteger hit = _grabHand ? [self stickerObjectAtBitmapPoint:b] : -1;
        if (hit >= 0) {
            [self liftStickerObject:hit];
            _cutMoving = YES;
            _cutGrab = CGPointMake(b.x - _cutRect.origin.x, b.y - _cutRect.origin.y);
            [[self toolSound] loopStartOf:@"CutShapeDragSnd"];      // over and over while the piece is carried, as 3X's scissors and glove do
            return;
        }
        if (cutTool && [_stickerObjects count]) { [self beginUndoStep]; [self bakeStickerObjects]; }
    }
    if (_grabHand) return;     // the hand only moves objects: it never paints
    // a press inside the text being edited keeps it open (mouseUp places the caret); any other press settles it and starts an undo step
    if (!(_tool == KPToolText && [self textBoxContains:[self bitmapPoint:[self convertPoint:[event locationInWindow] fromView:nil]]])) {
        [self beginUndoStep];
        [self endTextEdit];
    }
    _last = [self convertPoint:[event locationInWindow] fromView:nil];
    _lineStart = _last;
    _dragging = YES;
    [self toolSoundBeginAt:_last];
    if (_tool == KPToolDrippy) [self beginDrips];
    if (_gradientBase) { CGImageRelease(_gradientBase); _gradientBase = NULL; }
    if (_tool == KPToolGradient) _gradientBase = CGBitmapContextCreateImage(_paint);
    [self dropDragBase];
    if (KPIsLiveBoxTool(_tool)) [self takeDragBase];
    if (_tool == KPToolCutFree && _cutPolygon) {
        // RCutPoly (the engine's tool 114): the corners of the cut go down one press at a time with a rubber band to the pointer, as the
        // modifier polygons do; a press near the first (9 of the original's pixels) closes the shape and lifts the picture inside it.
        _dragging = NO;
        CGPoint b = [self bitmapPoint:_last];
        if (!_polyPoints) _polyPoints = [[NSMutableArray alloc] init];
        double near = 9.5 * MAX(1, round(_pixelSize.width / MAX(1, self.bounds.size.width)));
        if ([_polyPoints count] >= 3) {
            NSPoint first = [[_polyPoints objectAtIndex:0] pointValue];
            if (fabs(b.x - first.x) < near && fabs(b.y - first.y) < near) {
                [self finishCutFree];
                _polyHoverValid = NO;
                [self setNeedsDisplay:YES];
                return;
            }
        }
        if ([_polyPoints count] < 1000) [_polyPoints addObject:[NSValue valueWithPoint:NSPointFromCGPoint(b)]];
        [self setNeedsDisplay:YES];
        return;
    }
    if (_tool == KPToolPolyOutline || _tool == KPToolPolyFilled) {
        // The modifier polygons (ROPoly / RFilledPoly, FUN_001347b4): each press adds a vertex to the list (FUN_00141cc8); the first press
        // starts it (with the size field as the line width, FUN_00141aa8), and a press within 9 pixels of the first vertex (the test
        // x - x0 + 9 < 19 on both axes) closes the polygon and draws it: outlined for ROPoly, filled for RFilledPoly.
        _dragging = NO;
        [self modifierPolyPressAtBitmapPoint:[self bitmapPoint:_last]];
        return;
    }
    if ((KPIsRealBrushTool(_tool) || _tool == KPToolBristle || _tool == KPToolAirbrush || _tool == KPToolBrush) && _customReady) {
        // The engine reloads the pad at the start of each stroke when the brush dries out.
        for (int i = 0; i < 3; i++)
            if (_customPads[i]) memcpy(_customPads[i], _customOriginal[i], (size_t)_customPadSizes[i][0] * _customPadSizes[i][1]);
        _customDry = 0;
        _brushLoadFilled = NO;                 // the paint brush loads its colour afresh
    }
    [self stopTimedTool];
    if (_tool == KPToolLeakyPen) [self startTimedTool:0.04];
    if (_tool == KPToolDotToDot) [self startTimedTool:0.4];
    [self endSmear];                       // a press starts the smear with a fresh carry
    if (_tool == KPToolLoopingLine || _tool == KPToolLoopingLine2) { _loopAngle = 0; _loopHavePoint = NO; }
    if (_tool == KPToolCutFree && !_cutImage && [self engineCanDrawBrush]) {
        // KP3D_ENGINE=1: the path is recorded by the path tool on the manager; its commit at the release fills or cuts it
        [self endEngineStroke];
        long h = (long)_pixelSize.height;
        CGPoint a = [self bitmapPoint:_last];
        KPEnginePageInit(&_enginePage, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
        KPEnginePageSetPath(&_enginePage, KPEnginePathCommit, self);
        _engineX = (int)a.x; _engineY = (int)(h - 1 - (long)a.y);
        KPEnginePageMouseDown(&_enginePage, _engineX, _engineY);
        _engineStroke = YES;
        return;
    }
    if (KPIsTrailTool(_tool) && [self engineCanDrawBrush]) {
        // KP3D_ENGINE=1: a trail of stamps or letters is the path tool's vertices, each laying one segment through `step`
        [self endEngineStroke];
        long h = (long)_pixelSize.height;
        CGPoint a = [self bitmapPoint:_last];
        KPEnginePageInit(&_enginePage, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
        KPEnginePageSetPath(&_enginePage, NULL, self);
        KPEnginePageSetPathStep(&_enginePage, KPEngineTrailStep);
        _engineX = (int)a.x; _engineY = (int)(h - 1 - (long)a.y);
        KPEnginePageMouseDown(&_enginePage, _engineX, _engineY);
        _engineStroke = YES;
        return;
    }
    if (_tool == KPToolSpiral && [self engineCanDrawBrush]) {
        // KP3D_ENGINE=1: the spiral is a timer tool on the base tool; the page's timer delivers the ticks through the tool manager
        [self endEngineStroke];
        long h = (long)_pixelSize.height;
        CGPoint a = [self bitmapPoint:_last];
        KPEnginePageInit(&_enginePage, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
        KPEnginePageSetTimer(&_enginePage, KPEngineSpiralStart, KPEngineSpiralTick, NULL, self);
        _engineX = (int)a.x; _engineY = (int)(h - 1 - (long)a.y);
        KPEnginePageMouseDown(&_enginePage, _engineX, _engineY);
        _engineStroke = YES;
        [_spiralTimer invalidate];
        _spiralTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 60 target:self selector:@selector(engineIdle) userInfo:nil repeats:YES];
        return;
    }
    if (_tool == KPToolSpiral) {
        [self beginSpiralAt:_last];
        [_spiralTimer invalidate];
        _spiralTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 60 target:self selector:@selector(spiralTick) userInfo:nil repeats:YES];
        return;
    }
    if (_tool == KPToolText && [self engineCanDrawBrush])
        return;   // the text goes down at the release, from the drag-box tool's commit
    if (!KPIsRectTool(_tool))
        [self strokeFrom:_last to:_last];
}

- (void)mouseDragged:(NSEvent *)event
{
    if (_movieToolIndex) return;
    if (_cutHandle) {      // a sticker's corner (a Scale handle): the opposite corner stays, the size follows the pointer
        CGPoint b = [self bitmapPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        int c = _cutHandle - 1;
        CGRect r = _cutHandleStart;
        CGPoint fixed = CGPointMake(c & 1 ? CGRectGetMinX(r) : CGRectGetMaxX(r), c & 2 ? CGRectGetMaxY(r) : CGRectGetMinY(r));
        double fx = fabs(b.x - fixed.x) / r.size.width, fy = fabs(b.y - fixed.y) / r.size.height;
        if (KPModifierFlags() & NSEventModifierFlagShift) fx = fy = MAX(fx, fy);      // Shift keeps its shape; without it each side follows the pointer
        double w = MAX(8, round(r.size.width * fx)), h = MAX(8, round(r.size.height * fy));
        _cutRect = CGRectMake(c & 1 ? fixed.x : fixed.x - w, c & 2 ? fixed.y - h : fixed.y, w, h);
        [self setNeedsDisplay:YES];
        return;
    }
    if (_cutMoving) {      // the floating piece follows the pointer
        CGPoint b = [self bitmapPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        _cutRect.origin = CGPointMake(round(b.x - _cutGrab.x), round(b.y - _cutGrab.y));
        if (_pathRecording) {
            KPPathPoint q = {(float)(_cutRect.origin.x - _pathOrigin.x), (float)(_cutRect.origin.y - _pathOrigin.y), (float)-[_pathStart timeIntervalSinceNow]};
            [_pathDraft appendBytes:&q length:sizeof q];
        }
        [self setNeedsDisplay:YES];
        return;
    }
    if (_toonDragging) {
        if (_toonDragIndex >= 0 && (NSUInteger)_toonDragIndex < [_threeDObjects count]) {
            CGPoint b = [self bitmapPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
            [self setThreeDObjectPointAtIndex:(NSUInteger)_toonDragIndex toPoint:NSMakePoint(b.x + _toonDragOffset.x, _pixelSize.height - b.y + _toonDragOffset.y)];
        }
        return;
    }
    if (!_dragging || _tool == KPToolSpiral)
        return;
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    [self toolSoundMoveTo:p];
    if (_tool == KPToolDrippy) [self dripAt:p];
    if (KPIsRectTool(_tool)) { _dragNow = p; [self setNeedsDisplay:YES]; }
    if (_tool == KPToolGradient && _gradientBase) {
        // the fill's move slot (FUN_0012ea5e, shared by the three fills) redraws at the pointer while the button is down, and the draw
        // (FUN_00131a78) first reloads the page: the gradient follows the pointer over the picture as it was at the press
        [self restoreGradientBase];
        [self strokeFrom:_lineStart to:p];
    }
    if (KPIsLiveBoxTool(_tool) && _dragBase) {
        // the box pens' slot 19 at every moved point: the picture as the press found it, then the shape from the press to the pointer
        [self restoreDragBase];
        [self strokeFrom:_lineStart to:p];
        [self setNeedsDisplay:YES];
    }
    // A drag event that did not move (a tablet's pressure, the first after a press) is not a stroke: strokeFrom: takes a zero length
    // stroke for a press, and the Madonna, Dot to Dot, Tree, Text, ABC, Particle, Logs, Bricks and Mirror would start over there.
    if (NSEqualPoints(p, _last) && !KPIsRectTool(_tool))
        return;
    if (_tool == KPToolStamp) {
        // A drag leaves a trail of stamps, one every few brush widths (the Paint Shapes every shape's width or so).
        CGFloat spacing = [_stampCels count] ? 40 : _stampNatural ? MAX([self stampViewSize].width * 2, 16) : _brushSize * 2;      // a sticker a width apart (the check is on twice the distance)
        if (hypot(p.x - _last.x, p.y - _last.y) * 2 < spacing)
            return;
    }
    if (_engineStroke && (_tool == KPToolPoly || _tool == KPToolCutFree || KPIsTrailTool(_tool))) {
        long h = (long)_pixelSize.height;
        _trailFrom = _last; _trailTo = p; _trailPending = YES;
        CGPoint b = [self bitmapPoint:p];
        _engineX = (int)b.x; _engineY = (int)(h - 1 - (long)b.y);
        KPEnginePageMouseDragged(&_enginePage, _engineX, _engineY);
        _last = p;
        return;
    }
    if (KPIsRectTool(_tool))
        return; // drawn on mouse up
    if (_tool == KPToolFill || [self isClickTool])
        return;
    [self strokeFrom:_last to:p];
    _last = p;
}

- (void)mouseUp:(NSEvent *)event
{
    if (_movieToolIndex) return;
    if (_cutMoving && _pathRecording) {      // the path is drawn: the sticker goes back to where it rests, Play takes it along the path
        _cutMoving = NO; _pathRecording = NO; _pathMode = NO;
        [[self toolSound] stopStartLoop];
        if ([_pathDraft length] >= 2 * sizeof(KPPathPoint)) { [_cutPath release]; _cutPath = [_pathDraft copy]; }
        _cutRect.origin = _pathOrigin;
        [self setNeedsDisplay:YES];
        return;
    }
    if (_cutMoving) { _cutMoving = NO; [[self toolSound] stopStartLoop]; return; }      // the piece stays where it was dragged, still floating
    if (_cutHandle) { _cutHandle = 0; return; }       // the sticker keeps its new size, still floating
    [self postQDEvent:event];
    if (_toonDragging) {
        _toonDragging = NO;
        if (_cursorBeforeGrab) { self.toolCursor = _cursorBeforeGrab; [_cursorBeforeGrab release]; _cursorBeforeGrab = nil; }
        return;
    }
    [_toolSound end];
    [self stopTimedTool];
    if ([_dotPoints count]) { [_dotPoints removeAllObjects]; [self setNeedsDisplay:YES]; }      // the line through the dots goes with the release
    [_spiralTimer invalidate];
    _spiralTimer = nil;
    _particleEmitting = NO;
    if (_lingerLive) {
        long lh = (long)_pixelSize.height;
        CGPoint lb = [self bitmapPoint:[self convertPoint:[event locationInWindow] fromView:nil]];
        KPEnginePageMouseUp(&_lingerPage, (int)lb.x, (int)(lh - 1 - (long)lb.y));
    }
    if (KPIsRectTool(_tool) && _dragging) {
        _dragging = NO;
        [self setNeedsDisplay:YES];                 // the drag preview goes
        if (_gradientBase) { [self restoreGradientBase]; CGImageRelease(_gradientBase); _gradientBase = NULL; }
        if (_dragBase) { [self restoreDragBase]; [self dropDragBase]; }      // the shape is laid once more below, from the press to the release
        NSPoint end = [self convertPoint:[event locationInWindow] fromView:nil];
        if ([self engineCanDrawBrush]) {
            // KP3D_ENGINE=1: the press, the drag and the release go through the tool manager and the drag-box tool, whose commit paints the box
            [self endEngineStroke];
            _engineDragEnd = end;
            long h = (long)_pixelSize.height;
            CGPoint a = [self bitmapPoint:_lineStart], b = [self bitmapPoint:end];
            KPEnginePage page;
            KPEnginePageInit(&page, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
            KPEnginePageSetDrag(&page, KPEngineDragCommit, self);
            KPEnginePageMouseDown(&page, (int)a.x, (int)(h - 1 - (long)a.y));
            KPEnginePageMouseUp(&page, (int)b.x, (int)(h - 1 - (long)b.y));
            KPEnginePageFree(&page);
            return;
        }
        [self strokeFrom:_lineStart to:end];
        return;
    }
    if ((_tool == KPToolFill || _tool == KPToolText) && _dragging && [self engineCanDrawBrush]) {
        // KP3D_ENGINE=1: a fill or a text click is a click on the drag-box tool, whose commit paints at the press point
        _dragging = NO;
        [self endEngineStroke];
        _engineDragEnd = _lineStart;
        long h = (long)_pixelSize.height;
        CGPoint a = [self bitmapPoint:_lineStart];
        KPEnginePage page;
        KPEnginePageInit(&page, CGBitmapContextGetData(_paint), (int)_pixelSize.width, (int)h, CGBitmapContextGetBytesPerRow(_paint));
        KPEnginePageSetDrag(&page, KPEngineDragCommit, self);
        KPEnginePageMouseDown(&page, (int)a.x, (int)(h - 1 - (long)a.y));
        KPEnginePageMouseUp(&page, (int)a.x, (int)(h - 1 - (long)a.y));
        KPEnginePageFree(&page);
        return;
    }
    if (((_wholePicture && KPIsWholePictureEffectTool(_tool)) || KPIsWarpTool(_tool)) && _dragging) { _dragging = NO; return; }      // done at the press (once: a second pass doubled every warp)
    if ((_tool == KPToolFill || [self isClickTool]) && _dragging) {
        _dragging = NO;
        [self strokeFrom:_lineStart to:_lineStart];
        return;
    }
    _dragging = NO;
    [self endEngineStroke];
    if (_tool == KPToolPoly || (_tool == KPToolCutFree && !_cutPolygon)) [self finishPoly];      // a polygon cut closes on a press, not a release
    [self endEffectStroke];
}

@end
