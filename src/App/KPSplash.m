#import "KPPaths.h"
#import "KPSplash.h"
#import "../MHK/MHK.h"
#import "../MHK/MHKPlayer.h"
#import <AVFoundation/AVFoundation.h>
#import "KPSoundPlayer.h"
#import "../MHK/MHKImage.h"

@interface KPSplashView : NSView
@property(assign) CGImageRef picture;
@property(assign) KPSplash *owner;
@property(assign) BOOL letterbox;
@property(assign) BOOL scaleUp;                  // the start-up movie fills the screen; the card stays at its own size
@property(assign) CGImageRef sky;                 // behind the picture, filling the view (the movie's stars)
@end
@implementation KPSplashView
@synthesize picture = _frame, owner, letterbox, scaleUp, sky;
- (BOOL)acceptsFirstResponder { return YES; }
- (BOOL)isFlipped { return NO; }
- (void)drawRect:(NSRect)r
{
    CGContextRef c = [[NSGraphicsContext currentContext] CGContext];
    if (!letterbox) {
        if (_frame) CGContextDrawImage(c, self.bounds, _frame);
        return;
    }
    [[NSColor blackColor] setFill];
    NSRectFill(self.bounds);
    if (sky) {
        CGFloat sw = CGImageGetWidth(sky), sh = CGImageGetHeight(sky), sk = MAX(self.bounds.size.width / sw, self.bounds.size.height / sh);
        CGContextDrawImage(c, CGRectMake((self.bounds.size.width - sw * sk) / 2, (self.bounds.size.height - sh * sk) / 2, sw * sk, sh * sk), sky);
    }
    if (!_frame) return;
    CGFloat iw = CGImageGetWidth(_frame), ih = CGImageGetHeight(_frame);
    CGFloat k = MIN(scaleUp ? 1e9 : 1.0, MIN(self.bounds.size.width / iw, self.bounds.size.height / ih));
    CGContextDrawImage(c, NSMakeRect((self.bounds.size.width - iw * k) / 2, (self.bounds.size.height - ih * k) / 2, iw * k, ih * k), _frame);
}
- (void)mouseDown:(NSEvent *)e { [owner skip]; }
- (void)keyDown:(NSEvent *)e { [owner skip]; }
@end

// A borderless window takes no key presses by default, and a key must skip like a click.
@interface KPSplashWindow : NSWindow
@end
@implementation KPSplashWindow
- (BOOL)canBecomeKeyWindow { return YES; }
@end

@implementation KPSplash {
    MHKArchive *_archive;
    MHKPlayer *_player;
    NSWindow *_window;
    KPSplashView *_view;
    NSTimer *_timer;
    NSUInteger _index;
    KPSoundPlayer *_sound;
    BOOL _closed;
    BOOL _fullScreen;
    MHKArchive *_movieArchive;      // Data/StartupMovie.MHK, played after the card
    NSArray *_stages;               // per stage: an array of {player, animated, start tick}
    MHKPlayer *_master;
    NSUInteger _tick, _movieTicks, _masterStart, _masterEnd;
    BOOL _movieRunning;
    CGContextRef _title;            // Kid Pix Deluxe 3X: its title picture (tBMP 11000), which the master's frames patch in turn
    NSUInteger _titleTick;          // the next master frame to patch into it
    MHKPlayer *_kids;               // 3X: script 11001, the children waving in the bubble at the right, over and over
    NSString *_resources;
    int _phase;                     // 0 the card, 2 the movie
}
@synthesize completion, currentFrame = _index, fullScreen = _fullScreen;

+ (instancetype)splashWithResourcesPath:(NSString *)resources
{
    MHKArchive *a = MHKArchiveOpen([KPResourcePath(resources, @"en.lproj/Data/Splash.MHK") fileSystemRepresentation]);
    if (!a) return nil;
    MHKPlayer *p = MHKPlayerCreate(a, 1001);
    if (!p) { MHKArchiveClose(a); return nil; }
    KPSplash *s = [[[self alloc] init] autorelease];
    s->_resources = [resources copy];
    s->_archive = a;
    s->_player = p;
    CGSize size = MHKPlayerSize(p);
    s->_view = [[KPSplashView alloc] initWithFrame:NSMakeRect(0, 0, size.width, size.height)];
    s->_view.owner = s;
    s->_window = [[KPSplashWindow alloc] initWithContentRect:s->_view.frame styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO];
    s->_window.releasedWhenClosed = NO;
    s->_window.contentView = s->_view;
    s->_window.backgroundColor = [NSColor colorWithCalibratedWhite:0.85 alpha:1];
    s->_window.level = NSFloatingWindowLevel;
    [s->_window center];
    [s drawCurrentFrame];
    return s;
}

- (NSUInteger)frameCount { return _player ? MHKPlayerFrameCount(_player) : 0; }
- (NSWindow *)window { return _window; }

- (void)drawCurrentFrame
{
    CGSize s = MHKPlayerSize(_player);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(NULL, (size_t)s.width, (size_t)s.height, 8, 0, cs, kCGImageAlphaPremultipliedLast);
    MHKPlayerDrawFrame(_player, (uint32_t)_index, c);
    CGImageRef img = CGBitmapContextCreateImage(c);
    CGContextRelease(c); CGColorSpaceRelease(cs);
    CGImageRelease(_view.picture);
    _view.picture = img;
    [_view setNeedsDisplay:YES];
}

- (void)setFullScreen:(BOOL)on
{
    _fullScreen = on;
    _view.letterbox = on;
    if (on) {
        NSScreen *screen = [NSScreen mainScreen];
        [_window setFrame:screen.frame display:NO];
        [_view setFrame:NSMakeRect(0, 0, screen.frame.size.width, screen.frame.size.height)];
        _window.backgroundColor = [NSColor blackColor];
        _window.level = NSScreenSaverWindowLevel;
    }
    [_view setNeedsDisplay:YES];
}

- (void)show
{
    [_window makeKeyAndOrderFront:nil];
    [_window makeFirstResponder:_view];
    [self playSoundIfCued];
    [self scheduleFrame];
}

// Each frame stays the milliseconds its script's op 4 gives (90 for Splash.MHK's 1001: the 72 frames in 6.5 seconds), the engine's sprite
// timing (MHKPlayerFrameDelay). KP3D_SPLASH_FPS sets another rate.
- (void)scheduleFrame
{
    double seconds = MHKPlayerFrameDelay(_player, (uint32_t)_index) / 1000.0;
    if (getenv("KP3D_SPLASH_FPS") && atof(getenv("KP3D_SPLASH_FPS")) > 0) seconds = 1.0 / atof(getenv("KP3D_SPLASH_FPS"));
    [_timer invalidate]; [_timer release];
    _timer = [[NSTimer scheduledTimerWithTimeInterval:seconds target:self selector:@selector(stepFrame) userInfo:nil repeats:NO] retain];
}

// The script's sound op sits in a frame of its own (frame 26 in Splash.MHK), so the sound starts there, not with the card.
- (void)playSoundIfCued
{
    uint16_t sounds[4];
    uint32_t n = MHKPlayerSoundsAtFrame(_player, (uint32_t)_index, sounds, 4);
    if (getenv("KP3D_NOSOUND") || !n) return;
    if (!_sound) _sound = [[KPSoundPlayer alloc] init];
    [_sound playSound:sounds[0] fromArchive:_archive];
}

- (void)stepFrame
{
    if (_closed) return;
    if (_index + 1 >= self.frameCount) { if (![self beginStartupMovie]) [self close]; return; }
    _index++;
    [self drawCurrentFrame];
    [self playSoundIfCued];
    [self scheduleFrame];
}

// A click or key: the card gives way to the movie, the movie to what follows. (The original speaks a countdown between them, "Sequence
// start. 10 ... 0. Ignition.", which is left out.)
- (void)skip
{
    if (_phase >= 2 || getenv("KP3D_NOSTARTUP") || [[NSUserDefaults standardUserDefaults] boolForKey:@"KPPref104"]) { [self close]; return; }
    if (![self beginStartupMovie]) [self close];
}

// The start-up movie (Data/StartupMovie.MHK): tSCR 11000 is the 267 frame master of the mixer and the microphone (and the cans that light
// up) and the sprites 11001 to 11012 are chained by the original's page object (FUN_00087134, 11 steps, each sprite's completion starting
// the next): 11002 (the saucer), 11005 (the monitor and props flying together), 11004 (the logo), then 11007 (the logo imploding into the
// stage) with the still props (11006 the monitor, 11010 the tools) and the small sprites (11003 the saucer, 11001 the children), then 11011
// (the firefly, whose cels carry the finished stage behind it, so it comes once the stage is there), then 11008 (the whole scene shrinking
// away, the firefly on the monitor, drawn alone) with 11009 (the saucer leaving), and last 11012 (the fireworks) over the bare sky: the
// recording of the original shows the stage shrink away at 50 s, the saucer cross at 51 s and the fireworks from 52 s to the login. The master starts with the logo,
// once the props have landed (its mixer and microphone are where 11005 leaves them); tempo 100 is 100 ms a frame (the engine's sprite
// clock is in milliseconds), which puts the master's end near the end of the 30.6 second tWAV 11000. A frame with no cels keeps the
// frame before it on screen and each sprite holds its last frame, the first three until the still props take their place and everything
// until the scene shrinks away.
- (BOOL)beginStartupMovie
{
    if (getenv("KP3D_NOSTARTUP") || [[NSUserDefaults standardUserDefaults] boolForKey:@"KPPref104"]) return NO;
    NSString *path = KPResourcePath(_resources, @"en.lproj/Data/StartupMovie.MHK");
    _movieArchive = MHKArchiveOpen([path fileSystemRepresentation]);
    if (!_movieArchive) return NO;
    _master = MHKPlayerCreate(_movieArchive, 11000);
    if (!_master) { MHKArchiveClose(_movieArchive); _movieArchive = NULL; return NO; }
    // Kid Pix Deluxe 3X's movie is its title picture (tBMP 11000: the monitor with the logo, the children, the microphone and the paint
    // cans over the stars) and one 267 frame script whose cels patch pieces of it (the children waving, the microphone, a can lighting
    // up); most of its frames carry none, so the patches stay where they were put. 3D's tBMP 11000 is an empty 28 byte stub.
    size_t titleLength = 0;
    const uint8_t *titleData = MHKArchiveResourceData(_movieArchive, MHK_TYPE('t', 'B', 'M', 'P'), 11000, &titleLength);
    CGImageRef title = titleData && titleLength > 1024 ? MHKImageCreate(titleData, titleLength, NULL) : NULL;
    if (title) {
        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        _title = CGBitmapContextCreate(NULL, 1024, 768, 8, 0, cs, kCGImageAlphaPremultipliedLast);
        CGColorSpaceRelease(cs);
        CGContextDrawImage(_title, CGRectMake(0, 0, 1024, 768), title);
        CGImageRelease(title);
        _kids = MHKPlayerCreate(_movieArchive, 11001);
        _stages = [[NSArray alloc] init];
        _movieTicks = MHKPlayerFrameCount(_master);
        _masterStart = 0;
        _masterEnd = _movieTicks;
        return [self runStartupMovie:NO];
    }
    // ids of each stage, drawn in this order; a negative id is a sprite that does not hold the chain up (still props or a small sprite beside
    // it). The stage comes over the still monitor, whose screen would tint it apart from the firefly's cels, which carry the stage untinted.
    int plan[][8] = { {11002}, {11005}, {11004}, {-11006, -11010, -11003, -11001, 11007}, {11011}, {11008, 11009}, {11012} };
    NSMutableArray *stages = [NSMutableArray array];
    NSUInteger start = 0;
    for (size_t i = 0; i < sizeof(plan) / sizeof(plan[0]); i++) {
        NSMutableArray *stage = [NSMutableArray array];
        NSUInteger longest = 0;
        for (int k = 0; k < 8 && plan[i][k]; k++) {
            BOOL chain = plan[i][k] > 0;
            MHKPlayer *p = MHKPlayerCreate(_movieArchive, (uint16_t)abs(plan[i][k]));
            if (!p) continue;
            if (chain && MHKPlayerFrameCount(p) > longest) longest = MHKPlayerFrameCount(p);
            [stage addObject:[NSMutableDictionary dictionaryWithDictionary:@{@"p": [NSValue valueWithPointer:p], @"start": @(start)}]];
        }
        [stages addObject:stage];
        if (i == 2) _masterStart = start;
        if (i == 3) for (NSUInteger k = 0; k < 3; k++) for (NSMutableDictionary *d in stages[k]) d[@"end"] = @(start);   // the stills take over
        if (i == 5) {      // the shrinking scene is all of it
            for (NSUInteger k = 0; k < i; k++) for (NSMutableDictionary *d in stages[k]) if (!d[@"end"]) d[@"end"] = @(start);
            _masterEnd = start;
        }
        if (i == 6) for (NSMutableDictionary *d in stages[5]) d[@"end"] = @(start);      // gone into the distance: the fireworks go off over the sky alone
        start += longest;
    }
    _stages = [stages retain];
    _movieTicks = start;
    return [self runStartupMovie:YES];
}

// Plays the movie set up by beginStartupMovie: its sound, and its frames at the scripts' tempo, over the stars when sky is set.
- (BOOL)runStartupMovie:(BOOL)sky
{
    _phase = 2;
    if (_sound) [_sound stop];       // the card's sound
    [_timer invalidate]; [_timer release]; _timer = nil;
    NSTimeInterval soundLength = 0;
    if (!getenv("KP3D_NOSOUND")) {
        if (!_sound) _sound = [[KPSoundPlayer alloc] init];
        soundLength = [_sound playSound:11000 fromArchive:_movieArchive];
    }
    _tick = 0;
    _movieRunning = YES;
    double fps = 1000.0 / MHKPlayerFrameDelay(_master, 0);      // every script of the movie asks for 100 ms a frame
    if (getenv("KP3D_STARTUP_FPS") && atof(getenv("KP3D_STARTUP_FPS")) > 0) fps = atof(getenv("KP3D_STARTUP_FPS"));
    // 3X: the title movie lasts as long as its soundtrack (tWAV 11000, 30.7 s), not the 26.7 s of script 11000; the children keep waving
    // and the last patches stay until the music ends.
    if (_title && soundLength > 0) _movieTicks = MAX(_movieTicks, (NSUInteger)ceil(soundLength * fps));
    NSSize stage = NSMakeSize(1024, 768);
    if (!_fullScreen) { NSRect f = [_window frameRectForContentRect:NSMakeRect(0, 0, stage.width, stage.height)]; f.origin = _window.frame.origin; [_window setFrame:f display:YES]; [_view setFrame:NSMakeRect(0, 0, stage.width, stage.height)]; }
    _view.letterbox = YES;
    _view.scaleUp = YES;
    _window.backgroundColor = [NSColor blackColor];
    MHKArchive *stars = !sky ? NULL : MHKArchiveOpen([KPResourcePath(_resources, @"Data/StarySky.MHK") fileSystemRepresentation]);   // the page object draws the movie over StarySky
    size_t skyLength = 0;
    const uint8_t *skyData = stars ? MHKArchiveResourceData(stars, MHK_TYPE('t', 'B', 'M', 'P'), 6000, &skyLength) : NULL;
    if (skyData) _view.sky = MHKImageCreate(skyData, skyLength, NULL);
    if (stars) MHKArchiveClose(stars);
    [self drawMovieTick:0];
    _timer = [[NSTimer scheduledTimerWithTimeInterval:1.0 / fps target:self selector:@selector(stepMovie) userInfo:nil repeats:YES] retain];
    return YES;
}

// The frame on screen at frame index of a script: the last one up to it with cels (an empty frame changes nothing), -1 for none yet.
static int64_t KPShownFrame(const MHKPlayer *p, uint32_t index)
{
    for (int64_t f = MIN(index, MHKPlayerFrameCount(p) - 1); f >= 0; f--) if (!CGRectIsNull(MHKPlayerContentBounds(p, (uint32_t)f))) return f;
    return -1;
}

// The stage at tick: every sprite of a started stage at its frame (the last one held, until its end), then the master's, over the dark blue of the sky.
- (CGImageRef)copyMovieImageAtTick:(NSUInteger)tick
{
    if (_title) {       // 3X: the master's frames up to tick patched into the title picture
        for (; _titleTick <= tick && _titleTick < MHKPlayerFrameCount(_master); _titleTick++)
            if (!CGRectIsNull(MHKPlayerContentBounds(_master, (uint32_t)_titleTick))) MHKPlayerDrawFrameAt(_master, (uint32_t)_titleTick, _title, MHKPlayerOrigin(_master).x, MHKPlayerOrigin(_master).y, 768);
        if (_kids && MHKPlayerFrameCount(_kids)) {
            int64_t f = KPShownFrame(_kids, (uint32_t)(tick % MHKPlayerFrameCount(_kids)));
            if (f >= 0) MHKPlayerDrawFrameAt(_kids, (uint32_t)f, _title, MHKPlayerOrigin(_kids).x, MHKPlayerOrigin(_kids).y, 768);
        }
        return CGBitmapContextCreateImage(_title);
    }
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(NULL, 1024, 768, 8, 0, cs, kCGImageAlphaPremultipliedLast);
    if (!_view.sky) { CGContextSetRGBFillColor(c, 0.04, 0.04, 0.16, 1); CGContextFillRect(c, CGRectMake(0, 0, 1024, 768)); }
    for (NSArray *stage in _stages)
        for (NSDictionary *d in stage) {
            NSUInteger start = [d[@"start"] unsignedIntegerValue];
            if (tick < start || (d[@"end"] && tick >= [d[@"end"] unsignedIntegerValue])) continue;
            MHKPlayer *p = [d[@"p"] pointerValue];
            if (!MHKPlayerFrameCount(p)) continue;
            int64_t f = KPShownFrame(p, (uint32_t)MIN(tick - start, (NSUInteger)UINT32_MAX));
            CGPoint o = MHKPlayerOrigin(p);
            if (f >= 0) MHKPlayerDrawFrameAt(p, (uint32_t)f, c, o.x, o.y, 768);
        }
    // the master is the props layer (mixer, brush, pencil, scissors, the cans that light up): in front of the monitor and the sprites, at its
    // rectangle's origin (0, 20), where its tools line up with the still props of 11010
    CGPoint mo = MHKPlayerOrigin(_master);
    int64_t mf = tick >= _masterStart && tick < _masterEnd && MHKPlayerFrameCount(_master) ? KPShownFrame(_master, (uint32_t)MIN(tick - _masterStart, (NSUInteger)UINT32_MAX)) : -1;
    if (mf >= 0) MHKPlayerDrawFrameAt(_master, (uint32_t)mf, c, mo.x, mo.y, 768);
    CGImageRef img = CGBitmapContextCreateImage(c);
    CGContextRelease(c); CGColorSpaceRelease(cs);
    return img;
}

- (void)drawMovieTick:(NSUInteger)tick
{
    CGImageRelease(_view.picture);
    _view.picture = [self copyMovieImageAtTick:tick];
    [_view setNeedsDisplay:YES];
}

- (NSUInteger)startupMovieTicks { return _movieTicks; }

- (void)stepMovie
{
    if (_closed) return;
    _tick++;
    if (_tick > _movieTicks + 10) { [self close]; return; }     // a second on the last frame
    [self drawMovieTick:_tick];
}

- (void)close
{
    if (_closed) return;
    _closed = YES;
    [_timer invalidate];
    [_timer release]; _timer = nil;
    [_sound stop];      // a click past the movie must not leave its soundtrack playing over the login
    [_window orderOut:nil];
    void (^done)(void) = completion;
    if (done) done();
}

- (void)dealloc
{
    [_timer invalidate]; [_timer release];
    CGImageRelease(_view.picture);
    CGImageRelease(_view.sky);
    [_view release]; [_window release]; [_sound release];
    for (NSArray *stage in _stages) for (NSDictionary *d in stage) MHKPlayerFree([d[@"p"] pointerValue]);
    [_stages release];
    if (_master) MHKPlayerFree(_master);
    CGContextRelease(_title);
    if (_kids) MHKPlayerFree(_kids);
    if (_movieArchive) MHKArchiveClose(_movieArchive);
    [_resources release];
    if (_player) MHKPlayerFree(_player);
    if (_archive) MHKArchiveClose(_archive);
    [completion release];
    [super dealloc];
}
@end
