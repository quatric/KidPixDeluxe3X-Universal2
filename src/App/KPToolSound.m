#import "KPPaths.h"
#import "KPToolSound.h"
#import "KPSoundPlayer.h"
#import "../Effects/KPConfig.h"
#import "../MHK/MHK.h"

@implementation KPToolSound {
    NSString *_path;
    KPConfig *_config;
    MHKArchive *_archive;
    KPSoundPlayer *_loopPlayer;
    NSMutableDictionary *_ones;      // a player for each one-shot sound id: the engine's sounds each take a slot of their own (FUN_00159c76), only the same one starts over
    NSTimeInterval (^_play)(uint16_t, BOOL);
    void (^_stopLoop)(void);
    BOOL _active, _continuous;
    int _start, _loop, _stop, _fx, _dir[4];           // north, east, south, west (the cfg order)
    NSTimeInterval _startUntil, _lastMove, _fxUntil;
    BOOL _loopPlaying;
    int _hState, _vState;                         // the direction sounding on each axis (0 none)
    NSTimer *_idleTimer;
    NSTimer *_repeatTimer;                        // the stamp's: while the button is held, its thump again each time the last one is over
}

+ (NSString *)sectionForTransitionName:(NSString *)name
{
    if (![name length]) return nil;
    if ([name isEqualToString:@"Vanish"]) return @"DisolveSnd";
    return [name stringByAppendingString:@"Snd"];
}

+ (NSString *)sectionForTool:(KPTool)tool custom:(int)custom { return [self sectionForTool:tool custom:custom wholePicture:NO]; }

// The engine names a tool's sounds by its cfg name and "Snd": the Mega Mixer's colour effects are the whole-picture tools (XRay, Nuclear,
// ... "XRaySnd", one sound at the click), the Mixer Wand's the brushes (XRayBrush, "XRayBrushSnd", the wand's scrubbing); tool 86, the
// shell's Kaleido, is the engine's whole-picture Mosaic.
+ (NSString *)sectionForTool:(KPTool)tool custom:(int)custom wholePicture:(BOOL)whole
{
    if (whole) switch (tool) {
    case KPToolXRay: return @"XRaySnd";
    case KPToolNuclear: return @"NuclearSnd";
    case KPToolEmboss: return @"EmbossSnd";
    case KPToolColorize: return @"ColorizeSnd";
    case KPToolPosterize: return @"PosterizeSnd";
    case KPToolSolarize: return @"SolarizeSnd";
    case KPToolMosaic: return @"MosaicSnd";
    default: break;
    }
    switch (tool) {
    case KPToolBrush: return @"RealBrushSnd";
    case KPToolPencil: return @"CircleSnd";       // the original's pencil is its RCircle tool (beside RChalk, RCrayon and RMarker; RPencilPanel is the Draw tray)
    case KPToolMarker: return @"MarkerSnd";
    case KPToolCrayon: return @"CrayonSnd";
    case KPToolChalk: return @"ChalkSnd";
    case KPToolAirbrush: return @"AirbrushSnd";
    case KPToolBristle: return @"BristleBrushSnd";
    case KPToolExtrusion: return @"ExtrusionBrushSnd";
    case KPToolDrippy: return @"DrippySnd";
    case KPToolBlur: return @"BlurBrushSnd";
    case KPToolGarland: return @"GarlandSnd";
    case KPToolLeakyPen: return @"LeakyPenSnd";
    case KPToolScratchyPen: return @"ScratchyPenSnd";
    case KPToolLoopingLine: return @"LoopingLineSnd";
    case KPToolLoopingLine2: return @"LoopingLine2Snd";
    case KPToolBricks: return @"BricksSnd";
    case KPToolLog: return @"LogSnd";
    case KPToolWindow: return @"WindowSnd";
    case KPToolDoor: return @"DoorSnd";
    case KPToolDoorPlain: return @"DoorPlainSnd";
    case KPToolRoof: return @"RoofSnd";
    case KPToolColorTile: return @"ColorTileSnd";
    case KPToolMirror8: return @"8WayMirrorSnd";
    case KPToolSplat: return @"SplatSnd";
    case KPToolTree: return @"TreeSnd";
    case KPToolPoly: return @"PolySnd";
    case KPToolTriSpin: return @"TriSpinSnd";
    case KPToolWhispyCircle: return @"WhispyCircleSnd";
    case KPToolMadonna: return @"MadonaSnd";
    case KPToolDotToDot: return @"DotToDotSnd";
    case KPToolABC: return @"ABCSnd";
    case KPToolStamp: return @"SimpleBitmapSnd";      // its start sound is the stamp class's own (beginSection:); Paint Shapes takes CyclicBitmapSnd
    case KPToolLine: return @"ModifierLineSnd";
    case KPToolCurve: return @"ModifierCurveSnd";
    case KPToolSquare: return @"ModifierFSquareSnd";
    case KPToolSquareOutline: return @"ModifierOSquareSnd";
    case KPToolCutSquare: return @"ModifierCutSquareSnd";
    case KPToolCutCircle: return @"ModifierCutCircleSnd";
    case KPToolCutFree: return @"ModifierCutFreeSnd";
    case KPToolEraser: return @"EraserSnd";
    case KPToolGreyscale: return @"GreyScaleBrushSnd";
    case KPToolSolarize: return @"SolarizeBrushSnd";
    case KPToolPosterize: return @"PosterizeBrushSnd";
    case KPToolHueShift: return @"HueShiftBrushSnd";
    case KPToolNuclear: return @"NuclearBrushSnd";
    case KPToolEmboss: return @"EmbossBrushSnd";
    case KPToolEdge: return @"EdgeBrushSnd";
    case KPToolMosaic: return @"MosaicBrushSnd";
    case KPToolSmear: return @"SmearBrushSnd";
    case KPToolXRay: return @"XRayBrushSnd";
    case KPToolLighten: return @"LightenSnd";
    case KPToolFlip: case KPToolFlipV: return @"FlipSnd";
    case KPToolColorize: return @"ColorizeBrushSnd";
    case KPToolSpray: return @"SprayGunSnd";
    case KPToolRainbow: return @"RainbowSnd";
    case KPToolFill: return @"FillSolidSnd";
    case KPToolPattern: return @"FillPatternSnd";
    case KPToolGradient: return @"FillGradientSnd";
    case KPToolPinch: return @"PinchSnd";
    case KPToolSpherize: return @"SpherizeSnd";
    case KPToolRipple: return @"RippleSnd";
    case KPToolWhirl: return @"WhirlSnd";
    case KPToolShear: return @"ShearSnd";
    case KPToolPulse: return @"PulseSnd";
    case KPToolPointilize: return @"PointilizeSnd";
    case KPToolSepia: return @"SepiaSnd";
    case KPToolStripColor: return @"StripColorSnd";
    case KPToolBubbles: return @"BubblesSnd";
    case KPToolBurlap: return @"BurlapSnd";
    case KPToolWavelet: return @"WaveletSnd";
    case KPToolKaleidoscope: return @"MosaicSnd";
    case KPToolSpiral: return @"SpiralSnd";
    case KPToolParticle: return @"ParticleSnd";
    case KPToolCircle: return @"ModifierFCircleSnd";
    case KPToolCircleOutline: return @"ModifierOCircleSnd";
    case KPToolPolyOutline: return @"ModifierOPolySnd";
    case KPToolColorCycle: return @"ColorCycleSnd";
    case KPToolPolyFilled: return @"ModifierFPolySnd";
    case KPToolCustomBrush: return custom >= 1 && custom <= 16 ? [NSString stringWithFormat:@"CustomBrush%dSnd", custom] : nil;
    default: return nil;
    }
}

- (id)initWithResourcesPath:(NSString *)path
{
    if ((self = [super init])) {
        _path = [path copy];
        _config = KPConfigCreateWithFile([KPResourcePath(path, @"en.lproj/KPD3.cfg") fileSystemRepresentation]);
        __block KPToolSound *me = self;
        _play = [^NSTimeInterval(uint16_t soundID, BOOL loop) { return [me playDefault:soundID loop:loop]; } copy];
        _stopLoop = [^{ [me->_loopPlayer stop]; } copy];
    }
    return self;
}

- (void)dealloc
{
    [_loopPlayer stop];
    for (KPSoundPlayer *p in [_ones allValues]) [p stop];
    [_loopPlayer release];
    [_ones release];
    if (_archive) MHKArchiveClose(_archive);
    if (_config) KPConfigFree(_config);
    [_path release];
    [_play release];
    [_stopLoop release];
    [super dealloc];
}

- (NSTimeInterval (^)(uint16_t, BOOL))play { return _play; }
- (void)setPlay:(NSTimeInterval (^)(uint16_t, BOOL))block { [_play release]; _play = [block copy]; }
- (void (^)(void))stopLoop { return _stopLoop; }
- (void)setStopLoop:(void (^)(void))block { [_stopLoop release]; _stopLoop = [block copy]; }
- (BOOL)active { return _active; }

- (NSTimeInterval)playDefault:(uint16_t)soundID loop:(BOOL)loop
{
    if (!_archive) {
        NSString *file = KPResourcePath(_path, @"en.lproj/Data/Tools/WackyBrushSounds.MHK");
        _archive = MHKArchiveOpen([file fileSystemRepresentation]);
        if (!_archive) return 0;
    }
    KPSoundPlayer *player;
    if (loop) { if (!_loopPlayer) _loopPlayer = [[KPSoundPlayer alloc] init]; player = _loopPlayer; }
    else {
        if (!_ones) _ones = [[NSMutableDictionary alloc] init];
        player = _ones[@(soundID)];
        if (!player) { player = [[[KPSoundPlayer alloc] init] autorelease]; _ones[@(soundID)] = player; }
    }
    return [player playSound:soundID fromArchive:_archive loop:loop];
}

- (BOOL)beginSection:(NSString *)section
{
    [self end];
    if (!_config || !section || !KPConfigHasSection(_config, [section UTF8String])) return NO;
    const char *s = [section UTF8String];
    _continuous = KPConfigGetBool(_config, s, "continuous", 0);
    _start = KPConfigGetInt(_config, s, "startSoundID", 0);
    _stop = KPConfigGetInt(_config, s, "stopSoundID", 0);
    _fx = KPConfigGetInt(_config, s, "specialFxID", 0);
    _fxUntil = 0;
    _loop = KPConfigGetInt(_config, s, "loopSoundID", 0);
    _dir[0] = KPConfigGetInt(_config, s, "directionNorth", 0);
    _dir[1] = KPConfigGetInt(_config, s, "directionEast", 0);
    _dir[2] = KPConfigGetInt(_config, s, "directionSouth", 0);
    _dir[3] = KPConfigGetInt(_config, s, "directionWest", 0);
    // the stamp (RStampSimpleBitmap) loads its section's settings through the base (FUN_0013b416), then its own slot 25 (FUN_00138b72)
    // drops the start sound and puts tWAV 7320 in its place, the short thump of a stamp; the section's 7200 is never heard from it
    if ([section isEqualToString:@"SimpleBitmapSnd"]) _start = 7320;
    _active = YES;
    _hState = _vState = 0;
    _loopPlaying = NO;
    _startUntil = 0;
    _lastMove = 0;
    if (_start > 0 && _play) {
        NSTimeInterval length = _play((uint16_t)_start, NO);
        if (length > 0) _startUntil = [NSDate timeIntervalSinceReferenceDate] + length;
    }
    if (_continuous && _loop > 0 && _play) { _play((uint16_t)_loop, YES); _loopPlaying = YES; }
    // While the stamp is held, its slot 12 (FUN_00138122) stamps again every 100 ticks of FUN_0023e2ac (ms), and each stamp (slot 19,
    // FUN_0013834a) starts the thump at +0xa4 when it is not sounding (its playing flag, +0xc, clear): held down, the thump repeats.
    if ([section isEqualToString:@"SimpleBitmapSnd"] && _start > 0) {
        _repeatTimer = [NSTimer timerWithTimeInterval:0.1 target:self selector:@selector(repeatStart:) userInfo:nil repeats:YES];
        [[NSRunLoop currentRunLoop] addTimer:_repeatTimer forMode:NSRunLoopCommonModes];
    }
    return YES;
}

- (void)repeatStart:(NSTimer *)timer
{
    NSTimeInterval now = [NSDate timeIntervalSinceReferenceDate];
    if (!_active || !_play || _start <= 0 || _startUntil > now) return;
    NSTimeInterval length = _play((uint16_t)_start, NO);
    _startUntil = now + (length > 0 ? length : 0.1);
}

// The loop sound of a tool that is not continuous stops once the pointer has been still for 50 ms (the engine's idle test in slot 24).
- (void)idleCheck:(NSTimer *)timer
{
    if (_loopPlaying && !_continuous && [NSDate timeIntervalSinceReferenceDate] - _lastMove > 0.05) {
        if (_stopLoop) _stopLoop();
        _loopPlaying = NO;
    }
}

- (void)moveByX:(double)dx y:(double)dy
{
    if (!_active || (dx == 0 && dy == 0)) return;
    NSTimeInterval now = [NSDate timeIntervalSinceReferenceDate];
    if (_startUntil > now) return;                                   // the start sound is still playing: nothing else sounds
    _lastMove = now;
    if (!_continuous && _loop > 0 && !_loopPlaying && _play) {
        _play((uint16_t)_loop, YES);
        _loopPlaying = YES;
        if (!_idleTimer) {
            _idleTimer = [NSTimer timerWithTimeInterval:0.05 target:self selector:@selector(idleCheck:) userInfo:nil repeats:YES];
            [[NSRunLoop currentRunLoop] addTimer:_idleTimer forMode:NSRunLoopCommonModes];
        }
    }
    int sound = 0;
    if (fabs(dy) < fabs(dx)) {
        if (_dir[1] > 0 && dx > 0 && _hState != 5) { sound = _dir[1]; _hState = 5; }
        else if (_dir[3] > 0 && dx < 0 && _hState != 7) { sound = _dir[3]; _hState = 7; }
    } else {
        if (_dir[0] > 0 && dy > 0 && _vState != 4) { sound = _dir[0]; _vState = 4; }
        else if (_dir[2] > 0 && dy < 0 && _vState != 6) { sound = _dir[2]; _vState = 6; }
    }
    if (sound && _play) _play((uint16_t)sound, NO);
}

- (void)playStartOf:(NSString *)section
{
    if (!_config || !section || !_play || !KPConfigHasSection(_config, [section UTF8String])) return;
    int sound = KPConfigGetInt(_config, [section UTF8String], "startSoundID", 0);
    if (sound > 0) _play((uint16_t)sound, NO);
}

- (void)loopStartOf:(NSString *)section
{
    if (!_config || !section || !_play || !KPConfigHasSection(_config, [section UTF8String])) return;
    int sound = KPConfigGetInt(_config, [section UTF8String], "startSoundID", 0);
    if (sound > 0) _play((uint16_t)sound, YES);
}

- (void)stopStartLoop { if (!_active && _stopLoop) _stopLoop(); }      // (a stroke's own loop, while one is under way, is left to end)

- (void)playSpecialFx:(BOOL)onlyIfIdle
{
    if (!_active || _fx <= 0 || !_play) return;
    NSTimeInterval now = [NSDate timeIntervalSinceReferenceDate];
    if (onlyIfIdle && _fxUntil > now) return;
    NSTimeInterval length = _play((uint16_t)_fx, NO);
    _fxUntil = now + length;
}

- (void)end
{
    if (!_active) return;
    _active = NO;
    [_idleTimer invalidate];
    _idleTimer = nil;
    [_repeatTimer invalidate];
    _repeatTimer = nil;
    if (_stopLoop) _stopLoop();
    _loopPlaying = NO;
    if (_stop > 0 && _play) _play((uint16_t)_stop, NO);
}

@end
