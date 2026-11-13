// The painting surface of the port: a bitmap that tools draw into, shown over
// an optional background picture.
#import <Cocoa/Cocoa.h>

#import "KPTransition.h"

typedef NS_ENUM(NSInteger, KPTool) {
    KPToolPencil,
    KPToolBrush,
    KPToolEraser,
    KPToolGreyscale,
    KPToolSolarize,
    KPToolPosterize,
    KPToolHueShift,
    KPToolNuclear,
    KPToolEmboss,
    KPToolEdge,
    KPToolStamp,
    KPToolMosaic,
    KPToolSmear,
    KPToolXRay,
    KPToolFill,
    KPToolLine,
    KPToolSpray,
    KPToolBlur,
    KPToolSepia,
    KPToolLighten,
    KPToolDarken,
    KPToolStripColor,
    KPToolPinch,
    KPToolSpherize,
    KPToolRipple,
    KPToolWhirl,
    KPToolShear,
    KPToolPulse,
    KPToolFlip,
    KPToolFlipV,
    KPToolPointilize,
    KPToolColorize,
    KPToolAirbrush,
    KPToolSquare,
    KPToolCircle,
    KPToolKaleidoscope,
    KPToolSplat,
    KPToolBristle,
    KPToolRainbow,
    KPToolGradient,
    KPToolLeakyPen,
    KPToolLoopingLine,
    KPToolLoopingLine2,
    KPToolPattern,
    KPToolWavelet,
    KPToolBurlap,
    KPToolBubbles,
    KPToolSpiral,
    KPToolScratchyPen,
    KPToolGarland,
    KPToolWhispyCircle,
    KPToolTriSpin,
    KPToolExtrusion,
    KPToolMarker,
    KPToolCrayon,
    KPToolChalk,
    KPToolMirror8,
    KPToolColorTile,
    KPToolBricks,
    KPToolLog,
    KPToolDoor,
    KPToolDoorPlain,
    KPToolWindow,
    KPToolRoof,
    KPToolSquareOutline,
    KPToolCircleOutline,
    KPToolPoly,
    KPToolTree,
    KPToolDotToDot,
    KPToolABC,
    KPToolMadonna,
    KPToolParticle,
    KPToolCutSquare,
    KPToolCutCircle,
    KPToolCutFree,
    KPToolCurve,
    KPToolText,
    KPToolDrippy,
    KPToolPolyOutline,
    KPToolColorCycle,
    KPToolPolyFilled,
    // not in the tool strip: reached from the custom brush, voice brush and touchless buttons
    KPToolCustomBrush,
    KPToolTouchless,
};

// Pins the modifier keys the tools see to `flags` (enabled YES) instead of the keyboard's state; NO goes back to the keyboard. For tests.
void KPCanvasSetModifierFlagsOverride(BOOL enabled, NSEventModifierFlags flags);

@class KPToolSound;

// A grey pattern tile in a colour (the Fill bucket's one-colour patterns, Tp.MHK tBMP 20500 on): white takes the colour and black stays
// white, out = 255 + (c - 255) * g / 255 per channel. A new image (the caller releases it); NULL when it cannot be made.
CGImageRef KPTintGreyTile(CGImageRef tile, const uint8_t rgb[3]);

@interface KPCanvasView : NSView
@property(nonatomic, retain) NSCursor *toolCursor;        // shown over the picture; nil for the arrow
@property (nonatomic, assign) KPTool tool;
// The Mega Mixer's colour effects (X-ray, Nuclear, Emboss, Lighten, Sepia, Colorize, Strip, Pointilize, Posterize, Solarize): with this set a
// click recolours the whole picture once, as the engine's whole-picture tools (65 to 86, RPixelFX slot 53) do; else they are Mixer Wand brushes.
@property (nonatomic, assign) BOOL wholePicture;
// The voice brushes (CustomVoiceBrushN) follow the microphone: voiceLevel is the spectrum's peak on the engine's scale divided by
// 100 (a 16-bit tone of amplitude A gives A / 1600; negative while there is no microphone, and the brush then paints with the section's
// fixed settings); the section's amplitudeBias (percent) scales it.
// voiceInputHandler is told whether the microphone is wanted (a voice brush is the tool in hand).
@property (nonatomic, assign) double voiceLevel;
// The sounds the tool in hand makes while it paints (see KPToolSound); created from KP3D_RESOURCES on first use, nil without it, and
// silent under KP3D_NOSOUND or KP3D_CLICKTEST. A test replaces its `play` block to hear what would sound.
@property (nonatomic, readonly) KPToolSound *toolSound;
@property (nonatomic, readonly) NSString *activeBrushSection;   // the KPD3.cfg section of the real brush loaded last, nil when none
@property (nonatomic, readonly) int voiceAmplitudeBias;
// The pitch (FUN_0012d79e): voicePitchBin is the peak bin of the voice's spectrum on a 21.53 Hz grid (22050 / 1024; negative while unknown); with
// the section's frequencyBias (percent) it turns the brush colour's hue by bin * 10 * frequencyBias / 100 degrees while the voice is loud enough.
@property (nonatomic, assign) int voicePitchBin;
@property (nonatomic, readonly) int voiceFrequencyBias;
// The brush colour a voice stamp is painted with (the hue turned by the pitch); `rgb` goes in as the brush colour and comes back turned.
- (void)voiceTurnColor:(uint8_t *)rgb;
@property (nonatomic, copy) void (^voiceInputHandler)(BOOL wanted);
@property (nonatomic, copy) void (^textChangeHandler)(void);      // the open text was redrawn or settled (its size at the caret may have changed)
@property (nonatomic, assign) NSView *underlay;     // a view behind the canvas whose buttons reach under its edge (the console's firehose); it takes presses on them
// Undo and redo (the Undo Guy): the painting's state before each press (mouseDown calls beginUndoStep; clear and the picture and document
// opens do too), 20 steps deep. Undo puts the last state back and keeps the one it replaced for redo; a new step forgets the redo states.
- (void)beginUndoStep;
- (BOOL)undo;
- (BOOL)redo;
@property (nonatomic, readonly) BOOL canUndo;
@property (nonatomic, readonly) BOOL canRedo;
@property (nonatomic, readonly) NSUInteger changeCount;      // goes up with every undo step, undo and redo: a save compares it to tell an unsaved page
// Text objects: every text the Text tool settles is also kept as an object (its MacRoman bytes, its tSTL style blob and its box in bitmap
// pixels, top-left origin); the pixels stay in the painting. Clear and the opens drop them; documents save them as tTXT and tSTL
// (plus a private kPOS resource for the box) under ids 1, 2, ... and bring them back.
@property (nonatomic, readonly) NSUInteger textObjectCount;
- (NSString *)textObjectTextAtIndex:(NSUInteger)index;
- (NSData *)textObjectStyleBlobAtIndex:(NSUInteger)index;
- (NSRect)textObjectBoxAtIndex:(NSUInteger)index;
// Sound objects: sounds attached to the page (mono 16 bit samples and a rate), kept in order, played on request, saved in documents as
// tWAV (PCM encoded) under ids 1, 2, ... and brought back. Undo covers them; Clear and a plain picture open drop them.
@property (nonatomic, readonly) NSUInteger soundObjectCount;
- (BOOL)addSoundSamples:(const int16_t *)samples count:(size_t)count rate:(unsigned)rate;
- (BOOL)addSoundFromFile:(NSString *)path;       // any audio file AVFoundation reads; channels averaged to mono, at most 5 minutes
- (NSTimeInterval)soundObjectDurationAtIndex:(NSUInteger)index;
- (NSData *)soundObjectSamplesAtIndex:(NSUInteger)index;   // the native int16 samples
- (unsigned)soundObjectRateAtIndex:(NSUInteger)index;
- (BOOL)removeSoundObjectAtIndex:(NSUInteger)index;        // an undo step; NO past the end
- (NSTimeInterval)playSoundObjectAtIndex:(NSUInteger)index;   // the length in seconds, 0 when it cannot play
// 3D page objects: 3D toons (t3DA resources) placed on the page at a point (bitmap pixels, top-left origin). The data is kept as it is, so
// a toon from the library goes into a document unchanged (t3DA ids 1, 2, ... and a private k3DP resource for the point); undo covers
// them, Clear and a plain picture open drop them. Not drawn into the painting (a live toon is a sprite on top).
@property (nonatomic, readonly) NSUInteger threeDObjectCount;
- (BOOL)addThreeDObject:(NSData *)t3DAData atPoint:(NSPoint)point;   // NO when the data is not a t3DA resource
// The same at a scale (the toon's frame size times `scale`: Animations.plist's defaultSizeOnCanvas is 1.28 times the frame for most toons); the
// scale is kept with the object and saved in its k3DP record (6 bytes: x, y and the scale in thousandths; the 4 byte form reads as scale 1).
- (BOOL)addThreeDObject:(NSData *)t3DAData atPoint:(NSPoint)point scale:(double)scale;
- (double)threeDObjectScaleAtIndex:(NSUInteger)i;
- (NSData *)threeDObjectDataAtIndex:(NSUInteger)index;
- (NSPoint)threeDObjectPointAtIndex:(NSUInteger)index;
- (NSUInteger)threeDObjectFrameCountAtIndex:(NSUInteger)index;
// The placed toons are drawn over the painting (first picture of the current frame, centred on the point), and a timer steps the frame at
// 12 a second while any is on the page; advanceThreeDFrame steps it by hand (tests). Each toon shows frame `threeDFrame % its frame count`.
// Editing the placed toons: -1 or the topmost object whose picture covers a bitmap point (top-left origin); moving and removing are undo
// steps. Command-press on a toon drags it (the press makes the one undo step, the drag moves the point), Option-Command-press removes it.
- (NSInteger)threeDObjectIndexAtPoint:(NSPoint)bitmapPoint;
- (BOOL)moveThreeDObjectAtIndex:(NSUInteger)index toPoint:(NSPoint)point;
- (BOOL)removeThreeDObjectAtIndex:(NSUInteger)index;
// The chosen object (the one just placed, or pressed with Command; -1 for none): the Cut tool tray's order buttons move it in the stack of placed
// objects, `mode` 0 to the front, 1 one step forward, 2 one step back, 3 to the back (an undo step; NO when nothing is chosen or it does not move).
@property (nonatomic, assign) NSInteger selectedThreeDObject;
- (BOOL)reorderSelectedThreeDObject:(int)mode;
// Make Sticker: the piece the cut tools lifted becomes the picture the Stamp tool puts down (NO when nothing is lifted).
- (BOOL)makeStampFromCut;
// The Cut tool tray's Cut and Copy put the lifted piece on the pasteboard (Cut lets it go: it is already out of the picture); Paste holds the
// pasteboard's picture like a lifted piece for the next click of a cut tool to lay down. NO when there is nothing to take.
- (BOOL)copyCutPiece:(BOOL)drop;
@property (nonatomic, retain) NSPasteboard *pasteboard;     // where those and the Text tray's cut, copy and paste go; nil for the general pasteboard
- (BOOL)pasteCutPiece;
// A sticker dropped on the page floats there at its own size, centred on the point, to be dragged into place with any tool; a press off it
// puts it down into the picture (and paints nothing).
- (void)floatSticker:(CGImageRef)image centredAt:(NSPoint)viewPoint;
- (BOOL)hasFloatingCutPiece;
- (void)dropCutPiece;      // the floating piece put down: a sticker as an object over the picture, a cut piece into it
@property (nonatomic, readonly) CGFloat pixelsPerPoint;      // the page's pixels to a view point (2)
// Select next (step 1) and previous (-1) object of that tray: the chosen object moves through the placed ones, wrapping. NO when none.
- (BOOL)selectThreeDObjectStep:(int)step;
// The grab hand: a press drags a placed object (as Command does) and paints nothing. The Big Eraser: a press clears the page. Choosing a tool resets both.
@property (nonatomic, assign) BOOL grabHand;
// While the 3D Animations tray is up: a press on a placed 3D toon drags it, as the grab hand's does; a press beside it paints as usual.
@property (nonatomic, assign) BOOL toonsMovable;
@property (nonatomic, copy) BOOL (^toonsMovableHandler)(void);      // asked at each press when toonsMovable is off (the shell: is that tray up?)
// A view point as a placed toon's point (the page's pixels, origin at the top left), for addThreeDObject:atPoint:.
- (NSPoint)threeDPointForViewPoint:(NSPoint)viewPoint;
@property (nonatomic, assign) BOOL bigEraser;
@property (nonatomic, assign) NSInteger bigEraserEffect;      // the Big Eraser's effect: 0 the page empties at once, else a KPTransition + 1
- (void)clearWithTransition:(KPTransition)kind;
@property (nonatomic, assign) BOOL roundEraser;     // the eraser's shape (the Eraser tray's 18203): a round end and joins, else square ones (the start); kept across tools
// 3D glasses: a toon whose frames carry two pictures (one per eye) is drawn as a red and cyan anaglyph when on (the red channel from the
// first picture, green and blue from the second); off (the default) shows the first picture only.
@property (nonatomic, assign) BOOL threeDGlasses;
@property (nonatomic, readonly) NSUInteger threeDFrame;
- (void)advanceThreeDFrame;
// The sound objects' dictionaries (@"pcm" int16 samples, @"rate") mixed from the start into mono int16 samples at `rate` (linear resampling,
// the sum clipped); as long as the longest sound, nil for none. The movie export uses it.
NSData *KPMixSounds(NSArray<NSDictionary *> *sounds, unsigned rate);
// Pictures: the painting flattened on white and written as PNG, JPEG, TIFF, GIF or BMP by the file's extension (NO when it cannot be
// written); and a picture file read in, replacing the painting, scaled to fit the canvas and centred (any editing text is settled).
- (BOOL)savePictureToPath:(NSString *)path;
// The same with the placed 3D toons laid in at their current frame: `anaglyph` mixes each toon's two pictures (red from the first, green
// and blue from the second) whatever threeDGlasses says, as the original's export option ExportUseAnaglyphKey does (its mix is assumed).
- (BOOL)exportPictureToPath:(NSString *)path anaglyph:(BOOL)anaglyph;
// The painting flattened on white as a new image (the caller releases it), with the placed toons at their current frame when asked.
- (CGImageRef)flattenedPictureWithToons:(BOOL)withToons anaglyph:(BOOL)anaglyph;
// Reduced size (the original's ExportIsReducedSizeKey): the exports (picture and movie) are written at half the width and height,
// rounded down to at least 2 pixels. Save Picture and documents are not affected.
@property (nonatomic, assign) BOOL exportReducedSize;
// The movie tools (Data/Tools/Anims.MHK, 20 animations): while movieToolIndex is 1...20 a press plays a random variant of that animation
// at the pointer, over the picture and gone again at its end (the effects leave no pixels); 0 is off, and choosing a tool turns it off.
// `addMovieEffectAtViewPoint:` is the press, `tickMovieEffects` steps them to now (a 60 a second timer calls it; each frame stays its script's op 4 milliseconds), `tickMovieEffectsAt:` to a given CFAbsoluteTime, `movieEffectCount` those playing.
@property (nonatomic, assign) int movieToolIndex;
// The cut shapes of Data/Tools/CutRgns.MHK (MRGN 13004...13013, `MHKRegion`): with cutShapeIndex 1...10 the Cut square and Cut circle tools
// lift the dragged box through that shape scaled to the box instead of the box or the ellipse; 0 is the plain cut.
@property (nonatomic, assign) int cutShapeIndex;
- (NSUInteger)stickerObjectCount;      // stickers set down on the page: objects over the paint the grab hand takes up again
- (void)bakeStickerObjects;
@property (nonatomic, retain) NSDate *playStart;      // Play started then: stickers with an animation path move along it (nil at rest)
@property (nonatomic, assign) BOOL cutPolygon;      // Cut free as RCutPoly: corners pressed one at a time, a press near the first closes the cut
@property (nonatomic, readonly) NSUInteger movieEffectCount;
// Movies put on the page (KPPageMovieView): each plays where it sits, a drag moves it, a click plays it again, Option-click removes it. A new
// page (clear, a picture opened or set) takes them off.
@property (nonatomic, readonly) NSUInteger movieObjectCount;
@property (nonatomic, readonly) NSUInteger dripCount;      // the Drippy's drips still running down
- (void)stepDrips;                                           // each drip's next frame (a 10 a second timer calls it)
- (NSView *)movieObjectAtIndex:(NSUInteger)i;
- (NSView *)addMovieObjectWithAsset:(id)asset;      // an AVAsset; nil when there is none
- (void)removeMovieObjects;
- (void)drawMovieObjectsInPageRect:(NSRect)page;      // their frames where they sit, the page drawn into `page` of the current context (Play picture)
- (void)restartMovieObjects;                          // from the start, playing
- (CGImageRef)movieObjectFrameAtIndex:(NSUInteger)i;  // the frame it shows, NULL before the first
- (BOOL)addMovieEffectAtViewPoint:(NSPoint)point;
- (void)tickMovieEffects;
- (void)tickMovieEffectsAt:(CFAbsoluteTime)now;
// A QuickTime movie of the page with its placed toons animating: `frames` frames (1...600) at the toons' 12 a second, H.264 in a .mov
// (QDMovieWriter), the picture sized down to even dimensions; NO when there is nothing to animate or the movie cannot be written.
// The toons' frame counter is put back afterwards.
- (BOOL)exportMovieToPath:(NSString *)path frames:(int)frames anaglyph:(BOOL)anaglyph;
- (BOOL)openPictureAtPath:(NSString *)path;
// The same from an image already in memory (an undo step; the placed objects are dropped): a slide going back into the canvas.
- (BOOL)setPaintingFromImage:(CGImageRef)image;
// Documents in the original's container: a resource archive (src/MHK/MHKWriter) with the painting as tBMP 1 (a PNG packed bitmap, with
// its alpha, so the painting comes back as it was) and a 96 pixel wide thumbnail as tTHM 1. Opening replaces the painting; NO when the
// file is not an archive with a page picture.
- (BOOL)saveDocumentToPath:(NSString *)path;
- (BOOL)openDocumentAtPath:(NSString *)path;
// The text being edited by the Text tool (nil when none): the QDTextEdit record's string.
@property (nonatomic, readonly) NSString *editingText;
// The style of the character before the caret in that text (the first when the caret is at the start): Command-B and Command-I toggle
// bold and italic, Command-plus and Command-minus step the size, Command-A selects all; each acts on the selection, or on all the text
// when nothing is selected (runs of QDTextEdit, the shape of the original's tSTL data).
// The text's styles as the original's `tSTL` blob (a count, then 48 byte records; nil with no text open) and the way back: a blob applied
// to the open text sets each run's font, size, face and colour (NO when the blob does not fit or no text is open).
@property (nonatomic, readonly) NSData *editingStyleBlob;
- (BOOL)applyEditingStyleBlob:(NSData *)blob;
// The Command-B, Command-I and Command-plus/minus action: toggles bold (1) or italic (1) and steps the size by sizeStep points, on the selection or all the text.
- (void)changeTextStyleBold:(int)bold italic:(int)italic sizeStep:(double)sizeStep;
- (void)toggleTextUnderline;             // the selection, else all the text
- (void)setTextJustification:(int)just;  // 0 left, 1 centred, 2 right
- (void)changeTextFamily:(int)family;   // 0 Helvetica, 1 Times, 2 Courier, run by run, keeping bold, italic and size
// The Text tray's cut, copy and paste: the selection of the open text to and from the pasteboard. NO when no text is open or nothing is selected.
- (BOOL)copyText:(BOOL)cut;
- (BOOL)pasteText;
// What Read out loud says: the open text, else every text object of the page in order; nil when there is none.
- (NSString *)textToReadAloud;
@property(nonatomic, copy) NSString *textFontName;      // the font button's choice (PostScript name): the selection, or the whole box, and the boxes made after
@property (nonatomic, readonly) BOOL editingBold;
@property (nonatomic, readonly) BOOL editingItalic;
@property (nonatomic, readonly) double editingSize;
// page pixels to the view's points (the page bitmap is twice the original's 720 x 542 page)
- (double)pageScale;
@property (nonatomic, assign) double nextTextSize;      // the size the next text box opens in (the Text tray's size box with no text open); 0: four times the brush size, at least 12
@property (nonatomic, readonly) double textSize;         // what the size box shows: the open text's size at the caret, else the next box's
@property (nonatomic, retain) NSColor *color;
@property (nonatomic, assign) CGFloat brushSize;
// ABC: the string whose letters are laid along the stroke, one per step, cycling (default "ABC"; the environment variable
// KP3D_ABC_TEXT sets it at launch of the app).
@property (nonatomic, copy) NSString *abcText;
// The picture the paint sits on, drawn under the canvas and shown again by the eraser.
@property (nonatomic, retain) NSImage *backgroundImage;
// The picture the stamp tool puts down. White that touches the picture's edge
// becomes transparent; white inside the artwork stays.
- (void)setStampImage:(CGImageRef)image;
- (void)setStampImage:(CGImageRef)image natural:(BOOL)natural;      // natural: a sticker, laid at its own size (its pixels the page's) rather than brushSize * 3 wide
- (CGImageRef)copyStampImage;                    // the stamp as set (transparent edges), the caller releases it; NULL before any
- (NSSize)stampViewSize;                          // the size a stamp covers on the page, in the view's points; zero without one
// The spray can's Paint Shapes (Cyclic.MHK, the engine's CyclicBitmap tool): a set of pictures (CGImageRef) of which the stamp tool lays a
// random one at each stamp, at the picture's own size; nil for the plain stamp (a new stamp picture clears it).
@property (nonatomic, copy) NSArray *stampCels;
- (id)initWithFrame:(NSRect)frame size:(NSSize)pixelSize;
- (void)clear;
- (BOOL)hasPlayableObjects;      // texts, sounds, toons or movies on the page: what the Play triangle plays (paint alone greys it)
// Draws a stroke segment from one point to the next, in view coordinates.
- (void)strokeFrom:(NSPoint)from to:(NSPoint)to;
// Poly: a press puts down the first corner, a move another one when polyVertexInterval seconds (1, the engine's 1000 ms) have gone by since
// the last, and every move draws the shape from the corners to the pointer over the picture as the press found it; finishPoly ends it.
- (void)finishPoly;
@property (nonatomic, assign) NSTimeInterval polyVertexInterval;
// The timed pens (Leaky pen every 40 ms, Dot to dot every 400 ms while the button is down): one stamp at the pointer.
- (void)timedToolTick;
// Texture maps (Data/Tools/TextureMaps.MHK of the original app, tBMP 12300 + index, 720 x 542 bytes): the real brushes (custom,
// voice, touchless, Marker, Crayon, Chalk) mix with the texture's byte at the pixel when one is chosen. Index 0 switches it off;
// returns NO when the file or index is missing.
- (BOOL)selectTexture:(int)index resourcesPath:(NSString *)path;
// Picks gradient `index` (0...47, the swatches of the original's gradient picker) for the Gradient tool from Tp.MHK under the resources; NO when it can't.
// Picks pattern `index` (0...90) for the Pattern tool (a negative index goes back to the shell's stripes): the 48 x 48 tile tBMP 21400 + index (0...48, colour) or 21500 + index - 49 (0...41, grey) of Tp.MHK under the resources; NO when it can't.
- (BOOL)selectPattern:(int)index resourcesPath:(NSString *)path;
- (BOOL)selectGradient:(int)index resourcesPath:(NSString *)path;
// Particle: begin a fountain at a point (view coordinates); every particleStep spawns (while the mouse is down) and moves the
// particles, which leave a pixel of their colour where they land.
- (void)particleStep;
// Touchless: after a click the brush keeps moving on its own for a few seconds; touchlessStep advances it one frame.
- (void)touchlessStep;
// Transitions: begin keeps the picture, progress (0...1) shows it Faded (alpha times 1 - t) or wiped away from the left
// edge, end leaves the last state (a finished transition leaves the canvas empty). runTransition animates all three.
- (void)beginTransition;
- (void)setTransitionProgress:(double)t kind:(KPTransition)kind;
- (void)endTransition;
- (void)runTransition:(KPTransition)kind duration:(NSTimeInterval)seconds;
// Spiral: begin at a point (view coordinates), then every spiralStep draws the next segment of the spiral.
// Custom brushes 1...16 of the original app: the shell reads the brush's section of KPD3.cfg and its pad from
// Brushes.MHK under the app's Resources folder (the path of `Kid Pix 3D.app/Contents/Resources`). Returns NO when
// the data is missing.
- (BOOL)selectCustomBrush:(int)number resourcesPath:(NSString *)path;
// Any tool section of KPD3.cfg that is a real brush (Marker, Crayon, Chalk, CustomBrush5, ...).
- (BOOL)selectRealBrushSection:(NSString *)section resourcesPath:(NSString *)path;
- (void)beginSpiralAt:(NSPoint)point;
- (void)spiralStep;
// The RGBA value of the paint at a view point (alpha 0 where nothing is painted).
- (NSColor *)paintColorAtPoint:(NSPoint)point;
// The Eye Dropper of the user guide's Color Picker: armed, the next press in the picture takes the colour under it (white where nothing is painted)
// as the current colour instead of painting, and the dropper is spent.
@property (nonatomic, assign) BOOL eyeDropper;
@property (nonatomic, retain) NSCursor *stickerCursor;   // shown while a sticker floats to be placed (the original's open hand, tCUR 10008), in place of the tool's; nil keeps the tool's cursor
@property (nonatomic, retain) NSCursor *grabCursor;   // shown while a placed object is dragged (the original's closed hand, tCUR 10009); nil keeps the tool's cursor
@property (copy) void (^eyeDropperHandler)(void);       // called once the dropper has picked, so the shell can put the tool's cursor back
@end
