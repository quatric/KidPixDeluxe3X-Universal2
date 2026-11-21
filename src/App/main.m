// Host shell for the Universal 2 Kid Pix 3D port. It loads the ported
// frameworks and the original resources and shows the About artwork; the
// drawing engine itself is not ported yet.
#import "KPPaths.h"
#import <Cocoa/Cocoa.h>
#import "../SMKFoundation/SMKFoundation.h"
#import "../SMKCheckForUpdates/SMKCheckForUpdates.h"
#import "../MHK/MHK.h"
#import "../MHK/MHKImage.h"
#import "../MHK/MHKPlayer.h"
#import <AVKit/AVKit.h>
#import "../MHK/MHKMovie.h"
#import "../MHK/MHK3DA.h"
#import "../MHK/MHKSWF.h"
#include "../MHK/MHKScript.h"
#import "KPToolSound.h"
#import "../Effects/KPVoice.h"
#include "../Effects/KPGradient.h"
#import "KPCanvasView.h"
#import "KPToonView.h"
#import "KPLibraryPanelView.h"
#include "../Engine/RLibraryList.h"
#include "../Engine/RStampSets.h"
#import "../QuickDraw/QDNav.h"

// Test hook for the menu actions: the file chooser answers with this path (empty cancels) instead of opening a panel.
static char gChosenPath[1536];
static int gChooserCalls;
static int KPTestChooser(int put, const QDNavOptions *options, char *path, size_t size)
{
    (void)put; (void)options;
    gChooserCalls++;
    if (!gChosenPath[0]) return 0;
    strncpy(path, gChosenPath, size - 1);
    path[size - 1] = 0;
    return 1;
}
#import "KPSoundPlayer.h"
#import "KPPreferences.h"
#import "KPVideoRecording.h"
#import "KPSlideShowControls.h"
#import "KPImportAccessory.h"
#import "KPFrameCollection.h"
#import "KPPanelAccessories.h"
#import "KPChooseFileDialog.h"
#import "KPEaselView.h"
#import "KPCursors.h"
#import "KPMediaKit.h"
#import "KPSplash.h"
#import <objc/runtime.h>
#import "KPColorPicker.h"
#import "KPAlert.h"
#import <AVFoundation/AVFoundation.h>
#import <CoreText/CoreText.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import "KPStampPaintView.h"
#import "KPSlideShow.h"
#import "KPSlideShowView.h"
#import "KPSlideListView.h"
#import "KPSheet.h"

// The tool strip's segment index is the tool's enum value: the labels must stay in the order of KPTool.
_Static_assert(KPToolDrippy == 77 && KPToolPolyFilled + 1 == KPToolCustomBrush, "tool strip and KPTool are out of step");

// The voice brushes' microphone: an input tap that turns the spectrum's peak, on the engine's scale, into canvas.voiceLevel. It runs only while a voice brush is the tool in hand; without permission or a microphone
// the level stays negative and the brushes paint with their fixed settings.
static AVAudioEngine *KPVoiceEngine;
static KPCanvasView *KPVoiceCanvas;

static void KPVoiceStop(void)
{
    if (KPVoiceEngine) {
        [[KPVoiceEngine inputNode] removeTapOnBus:0];
        [KPVoiceEngine stop];
        [KPVoiceEngine release];
        KPVoiceEngine = nil;
    }
    [KPVoiceCanvas setVoiceLevel:-1];
    [KPVoiceCanvas setVoicePitchBin:-1];
}

static void KPVoiceRun(void)
{
    if (KPVoiceEngine || !KPVoiceCanvas) return;
    AVAudioEngine *engine = [[AVAudioEngine alloc] init];
    AVAudioFormat *format = [[engine inputNode] outputFormatForBus:0];
    if (format.sampleRate <= 0 || format.channelCount == 0) { [engine release]; return; }
    [[engine inputNode] installTapOnBus:0 bufferSize:2048 format:format block:^(AVAudioPCMBuffer *buffer, AVAudioTime *when) {
        (void)when;
        const float *samples = buffer.floatChannelData ? buffer.floatChannelData[0] : NULL;
        if (!samples || !buffer.frameLength) return;
        // The engine's analysis (FUN_001021d6 over the 1024 point FFT of FUN_00100f84 at 22050 Hz, 21.53 Hz a bin): the spectrum's
        // peak is |X(k)| / sqrt(1024) / 256 for 16-bit samples, k the bin. A tone of amplitude A (16-bit units) has |X| = 512 A, so the
        // peak is A / 16. voiceLevel is that peak / 100 (the canvas multiplies by 100 and the section's amplitudeBias / 100); the pitch
        // bin is k on that 21.53 Hz grid, looked for in the bins 1...96 (up to 2 kHz).
        int peak, bin;
        KPVoiceAnalyze(samples, MIN(buffer.frameLength, (AVAudioFrameCount)2048), format.sampleRate, 96, &peak, &bin);
        double shown = peak / 100.0;
        dispatch_async(dispatch_get_main_queue(), ^{ if (KPVoiceEngine) { [KPVoiceCanvas setVoiceLevel:shown]; [KPVoiceCanvas setVoicePitchBin:bin]; } });
    }];
    NSError *error = nil;
    if (![engine startAndReturnError:&error]) {
        [[engine inputNode] removeTapOnBus:0];
        [engine release];
        return;
    }
    KPVoiceEngine = engine;
}

// The desktop point (vertical first) at the middle of a panel's tab control, panel windows sitting at (40, 40) of the desktop.
static QDPoint KPTabPoint(RLibraryPanel *panel, int tab)
{
    QDRect r;
    QDGetControlBounds(panel->tabs[tab], &r);
    QDPoint p = {(int16_t)(40 + (r.top + r.bottom) / 2), (int16_t)(40 + (r.left + r.right) / 2)};
    return p;
}

static BOOL KPVoiceUserActed;    // the microphone prompt waits for a press with a voice brush, not the start-up tool setup

static void KPVoiceWanted(BOOL wanted)
{
    if (getenv("KP3D_NOMIC")) { if (!wanted) KPVoiceStop(); return; }   // tests and people who want no microphone
    if (!wanted) { KPVoiceStop(); return; }
    switch ([AVCaptureDevice authorizationStatusForMediaType:AVMediaTypeAudio]) {
    case AVAuthorizationStatusAuthorized: KPVoiceRun(); break;
    case AVAuthorizationStatusNotDetermined:
        if (!KPVoiceUserActed) break;
        [AVCaptureDevice requestAccessForMediaType:AVMediaTypeAudio completionHandler:^(BOOL granted) {
            dispatch_async(dispatch_get_main_queue(), ^{
                // still wanted: a voice brush is still the tool in hand
                if (granted && [KPVoiceCanvas voiceAmplitudeBias] > 0 && [KPVoiceCanvas tool] == KPToolCustomBrush) KPVoiceRun();
            });
        }];
        break;
    default: break;
    }
}

// The names of the Kid Pix user list (the login dialog's table), kept in the "KidPixUsers" user default.
@interface KPUserListSource : NSObject <NSTableViewDataSource, NSTableViewDelegate, NSTextFieldDelegate>
@property (nonatomic, retain) NSMutableArray *names;
@property (nonatomic, copy) void (^returnHandler)(void);     // Return in the name box
@end
// The login's type: Lucida Grande bold 13 (the original's list is a system control, whose font is Lucida Grande), in the labels' green.
static NSFont *KPLoginFont(void) { return [NSFont fontWithName:@"LucidaGrande-Bold" size:13] ?: [NSFont boldSystemFontOfSize:13]; }
// The original's menus and pop-ups are the system's of its day, Lucida Grande 13; today's system font (San Francisco) is not what 3X showed.
static NSFont *KPMenuFont(void) { return [NSFont fontWithName:@"LucidaGrande" size:13] ?: [NSFont systemFontOfSize:13]; }
static void KPUseMenuFont(NSPopUpButton *popup) { popup.font = KPMenuFont(); popup.menu.font = KPMenuFont(); }
static NSColor *KPLoginGreen(void) { return [NSColor colorWithSRGBRed:51 / 255.0 green:1.0 blue:102 / 255.0 alpha:1]; }

// The login's list: the well is bare and only the chosen name has its mint bar (the art's 25-point rows, the dark gap between), as the original's
// list draws it; the names are the labels' green, dark on the bar.
@interface KPLoginTable : NSTableView
@end
@implementation KPLoginTable
- (void)drawRow:(NSInteger)row clipRect:(NSRect)clip
{
    if (row == self.selectedRow) {
        [[NSColor colorWithSRGBRed:102 / 255.0 green:1.0 blue:204 / 255.0 alpha:1] setFill];
        NSRectFill(NSIntersectionRect([self rectOfRow:row], clip));
    }
    [super drawRow:row clipRect:clip];
}
@end
@implementation KPUserListSource
- (void)tableView:(NSTableView *)t willDisplayCell:(id)cell forTableColumn:(NSTableColumn *)c row:(NSInteger)r
{
    if (![cell isKindOfClass:[NSTextFieldCell class]]) return;
    BOOL on = r == t.selectedRow;
    [(NSTextFieldCell *)cell setTextColor:on ? [NSColor colorWithSRGBRed:0.05 green:0 blue:0.4 alpha:1] : KPLoginGreen()];
    [(NSTextFieldCell *)cell setFont:KPLoginFont()];
}
- (NSInteger)numberOfRowsInTableView:(NSTableView *)t { return (NSInteger)self.names.count; }
- (id)tableView:(NSTableView *)t objectValueForTableColumn:(NSTableColumn *)c row:(NSInteger)r { return self.names[r]; }
- (BOOL)control:(NSControl *)control textView:(NSTextView *)textView doCommandBySelector:(SEL)command
{
    if (command != @selector(insertNewline:) || !self.returnHandler) return NO;
    self.returnHandler();
    return YES;
}
- (void)dealloc { [_names release]; [_returnHandler release]; [super dealloc]; }
@end

// The kinds of the easel's option row (a library tray's items, or a tool tray's options).
enum { KPOptionsNone, KPOptionsLibrary, KPOptionsRealistic, KPOptionsWacky, KPOptionsVoice, KPOptionsTouchless, KPOptionsSingleFill, KPOptionsBlendFill, KPOptionsPatternFill, KPOptionsMegaMixer, KPOptionsMixerWand, KPOptionsStamps, KPOptionsPaintShapes, KPOptionsMovingPaints, KPOptionsCutShapes, KPOptionsEraseEffects };
// The Big Eraser's row: the engine's screen transitions (tools 124 to 137) in the order of their pictures.
static NSArray *KPEraseEffects(void)
{
    return @[@(KPTransitionClockFace), @(KPTransitionIrisHeart), @(KPTransitionIrisStar), @(KPTransitionWindmill), @(KPTransitionPageTear), @(KPTransitionSquareSpiral),
             @(KPTransitionImplode), @(KPTransitionEngulf), @(KPTransitionFade), @(KPTransitionExplode), @(KPTransitionKaleidoscope), @(KPTransitionWaterfall),
             @(KPTransitionWipeRight), @(KPTransitionVanish)];
}
static BOOL KPCutPolyChosen;      // the cut tray's polygon cell was the one chosen (Cut free in its polygon mode)
static int KPOptionsShown, KPOptionsShownSet;      // the row's kind, and for the stamps the library shown

// The app's name as the bundle gives it (Kid Pix Deluxe 3X), for the window and the application menu.
static NSString *KPAppName(void)
{
    return [[NSBundle mainBundle] objectForInfoDictionaryKey:@"CFBundleDisplayName"] ?: [[NSBundle mainBundle] objectForInfoDictionaryKey:@"CFBundleName"] ?: @"Kid Pix Deluxe 3X";
}

// The OK and Cancel pair of the dialogs (EnterName, RABCTextDlg, TimerSettings, TransSound, RPickBgColorDlg, SlideShow): the left button, whose art
// says Cancel, sends 1395, and the right one, OK, sends 1396, in Kid Pix 3D's art as in Deluxe 3X's. Login's 1395 is its Cancel and Pronounce's its Done.
enum { KPDialogCancel = 1395, KPDialogOK = 1396 };

@interface KPAppDelegate : NSObject <NSApplicationDelegate, NSTableViewDataSource, NSTableViewDelegate>
@property (nonatomic, retain) NSWindow *window;
@property (nonatomic, retain) KPCanvasView *canvas;
@property (nonatomic, retain) KPSoundPlayer *sound;
@property (nonatomic, assign) NSUInteger stampIndex;
@property (nonatomic, assign) RStampSets *stampSets;   // one set per Stamps/*.klb, a remembered stamp each (RStampPanel slot 24)
@property (nonatomic, assign) int customBrush;
@property (nonatomic, assign) int sprayMode;            // the spray can's option row (18003): 0 Paint Shapes, 1 Moving Paints
@property (nonatomic, assign) int sprayShape;           // the Paint Shapes set in use (1 to 16, Cyclic.MHK tBMH 24000 + 100 (n - 1)), 0 none
@property (nonatomic, assign) int paintMode;            // the Paint tray's option row: 0 Realistic Paint, 1 Wacky Paint, 2 Sound Art with voice and mouse, 3 voice only
@property (nonatomic, assign) int fillKind;             // the Fill tray's bucket: 0 single colour (solid or a one-colour pattern), 1 blend of colours, 2 multicolour pattern
@property (nonatomic, copy) NSArray *shownTrayTables;           // the tool tray's tables as toolChanged last put them up
@property (nonatomic, assign) int textFamily;           // the Text tray font button: 0 Helvetica, 1 Times, 2 Courier
@property (nonatomic, assign) int voiceBrush;
@property (nonatomic, assign) int touchless;
@property (nonatomic, assign) int gradient;
@property (nonatomic, assign) int pattern;
@property (nonatomic, assign) int texture;
@property (nonatomic, retain) KPSoundPlayer *pagePlayer;    // Play picture's player, and the count of its runs (a stop or a new play ends the last one)
@property (nonatomic, assign) NSInteger pagePlayRun;
@property (nonatomic, retain) NSView *pagePlayView;          // Play picture's screen of the stage while it plays
@property (nonatomic, retain) KPInputDeviceFile *soundTake;    // the Sounds tray's recording (Record, Stop, Play, Delete, Save) and its player
@property (nonatomic, retain) NSSound *soundTakePlayer;
@property (nonatomic, assign) int transition;
@property (nonatomic, assign) NSUInteger movieIndex;
@property (nonatomic, assign) NSUInteger toonIndex;
@property (nonatomic, assign) NSUInteger stickerIndex;
@property (nonatomic, assign) NSUInteger playIndex;
@property (nonatomic, assign) NSUInteger templateIndex;
@property (nonatomic, retain) NSWindow *pickerWindow;     // the toon list (RToonsPanel's two tabs and list, RLibraryList)
@property (nonatomic, retain) NSTableView *pickerTable;
@property (nonatomic, retain) NSSegmentedControl *pickerTabs;
@property (nonatomic, retain) NSMutableDictionary *pickerEntries;   // item name -> the toon entry
@property (nonatomic, assign) RLibraryList *pickerList;
@property (nonatomic, retain) NSWindow *panelWindow;      // the toon panel on the QuickDraw shim (RLibraryPanel)
@property (nonatomic, retain) KPLibraryPanelView *panelView;
@property (nonatomic) BOOL trayLibraryShown;                  // a library tray's row of items is up (Backgrounds, Stickers, Animations, Sounds & Movies)
@property (nonatomic, retain) NSArray *trayCategories;         // its list of categories (one library each), the one shown, and that one's items: {library path, id} or {template path}
@property (nonatomic) NSInteger trayCategory;
@property (nonatomic, retain) NSArray *trayEntries;
@property (nonatomic) int trayBrowserKind;                     // 0 backgrounds, 1 projects, 2 stickers, 3 flags, 4 stamps, 5 sounds, 6 movies, 7 3D toons, 8 regular toons, 9 maps
@property (nonatomic, assign) RLibraryList *panelList;
@property (nonatomic, assign) int panelKind;
@property (nonatomic, retain) NSMutableDictionary *panelEntries;
@property (nonatomic, assign) BOOL pickerStamps;     // the picker lists the stamp pictures (one list, no tabs)
@property (nonatomic, assign) BOOL pickerStickers;   // the picker lists stickers (tab 1: the flags) instead of toons
@property (nonatomic, retain) NSWindow *toonWindow;
@property (nonatomic, retain) KPToonView *toonView;
@property (nonatomic, retain) NSData *toonDataKeeper;
@property (nonatomic, assign) NSInteger slideTransition;     // the KPTransition the player uses between slides (default Fade)
@property (nonatomic, retain) NSWindow *preferencesWindow;
@property (nonatomic, assign) NSInteger slideTransitionSound;   // TransitionSounds.MHK's sound (0...29), -1 the transition's own, -2 none, -3 random
@property (nonatomic, assign) NSSegmentedControl *toolControl;    // the tool picker, which the console's tool wells drive
@property (nonatomic, retain) NSWindow *timerDialog;             // the slide timer dialog, while open
@property (nonatomic, retain) NSWindow *slideOptionsDialog;   // the slide show options dialog, while open
@property (nonatomic, retain) NSWindow *loginDialog;          // the login dialog, while open
@property (nonatomic, retain) NSWindow *pronounceDialog;      // the pronunciation dialog, while open
@property (nonatomic, retain) NSWindow *stampDialog;           // the stamp editor, while open
@property (nonatomic, retain) NSWindow *flattenDialog;         // the flatten dialog, while open
@property (nonatomic, retain) NSWindow *backgroundDialog;      // the slide background colour dialog, while open
@property (nonatomic, retain) NSWindow *nameDialog;            // the page name dialog, while open
@property (nonatomic, copy) NSString *pendingSaveName;      // the name the page name dialog gave, for the next save panel
@property (nonatomic, copy) NSString *pictureName;          // the page's name (its file's, once saved or opened; a slide's, opened from the Slide Show), nil for a new page: a slide made from it takes it
@property (nonatomic, assign) NSUInteger savedChangeCount;  // the canvas's change count at the last save or open: anything else is unsaved
@property (nonatomic, retain) NSWindow *transitionDialog;      // the transitions and sounds dialog, while open
@property (nonatomic, retain) NSWindow *abcDialog;                // the Alphabet Text dialog, while open
@property (nonatomic, retain) NSWindow *colorPickerWindow;       // the swatch picker of BigPicker.MHK, once opened (the debug layout's panel)
@property (nonatomic, retain) NSView *colorPickerView;           // and the picker itself, inside the window on the stage
@property (nonatomic, copy) NSString *slideSoundtrackPath;           // the song of the slide show's Import soundtrack button, played while the show plays
@property (nonatomic, copy) NSString *slideShowTitle;                // the show's name (its file's), on the console's title plate
@property (nonatomic, copy) NSString *slideShowPath;                 // the file the show was saved to or opened from, nil for a new or imported one
@property (nonatomic, retain) KPSavedShowsTube *savedShowsTube;      // the slide show console's Saved Slide Shows tube
@property (nonatomic, retain) AVAudioPlayer *soundtrackPlayer;
@property (nonatomic, assign) BOOL slideManualAdvance;      // Slide Show Timer… "Click to Advance": slides change on a click or key, not by their times
@property (nonatomic, retain) NSWindow *slideConsole;              // the slide show's console window (Picker.MHK) in the debug layout, once opened
@property (nonatomic, retain) KPEaselView *slideConsoleView;       // the same console, made once: on the stage in place of the Paint Zone
@property (nonatomic, retain) KPEaselView *easel;                 // the original's console art (Easel.MHK), when the resources are there
@property (nonatomic, retain) KPSlideShowControls *slideControls;   // the floating Previous / Stop / Next panel over the player
@property (nonatomic, retain) NSWindow *slideWindow;      // the Slide Show player
@property (nonatomic, retain) KPSlideShowView *slideView;
@property (nonatomic, assign) NSSegmentedControl *sizeControl;     // Small, Medium, Large
@property (nonatomic, retain) NSWindow *slideListWindow;   // the Slide Show's thumbnail list
@property (nonatomic, retain) KPSlideListView *slideListView;    // the list window's, else the console's slides area
@property (nonatomic, retain) KPLightboardView *lightboard;        // the slide show console's slides area: the slide holders on its big screen
@property (nonatomic, retain) KPSlideShow *slideShow;   // the Slide Show being built (pages added from the canvas)
@property (nonatomic, assign) NSUInteger editedSlide;    // 1 + the slide the page was opened from (the Flipbook counter's first number), 0 for none
@property (nonatomic, retain) NSArray *lastToonEntry;   // the toon last played: Place toon puts it on the page
@property (nonatomic, retain) NSWindow *movieWindow;
@property (nonatomic, retain) AVURLAsset *movieAsset;
- (void)showTimerSettingsForSlide:(NSInteger)slide;     // -1 for the slide interval of new slides
- (void)showTransitionSettingsForSlide:(NSInteger)slide;     // -1 for the show's transition
- (void)showSlideShowOptionsForSlide:(NSInteger)slide;       // -1 for the show's audio options
- (void)openSlideShowAtPath:(NSString *)path;
- (void)showEditTransitionsSwitch;
- (void)rememberSavedSlideShow:(NSString *)path;
@end

// The first large bitmap of the first background library under KP3D_LIBRARIES
// (the folder holding Backgrounds, Frames and so on), or nil.
// Scene sceneID of a 3D scene library: its picture with the foreground layers
// of its script drawn over it.
static NSImage *KPComposedScene(MHKArchive *archive, uint16_t sceneID)
{
    size_t length;
    const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), sceneID, &length);
    CGImageRef picture = data ? MHKImageCreate(data, length, NULL) : NULL;
    MHKPlayer *player = MHKPlayerCreate(archive, sceneID);
    if (!picture)
        return nil;
    size_t width = CGImageGetWidth(picture), height = CGImageGetHeight(picture);
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef context = CGBitmapContextCreate(NULL, width, height, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    CGContextDrawImage(context, CGRectMake(0, 0, width, height), picture);
    if (player) {
        // The player's canvas is taller than the picture; its top left is the picture's top left.
        CGContextTranslateCTM(context, 0, (CGFloat)height - MHKPlayerSize(player).height);
        MHKPlayerDrawFrame(player, 0, context);
        MHKPlayerFree(player);
    }
    CGImageRef composed = CGBitmapContextCreateImage(context);
    CGContextRelease(context);
    CGImageRelease(picture);
    NSImage *result = [[[NSImage alloc] initWithCGImage:composed size:NSZeroSize] autorelease];
    CGImageRelease(composed);
    return result;
}

// The original keeps each kind of library in two folders, Contents/Libraries/<kind> and the localized Resources/en.lproj/Libraries/<kind>
// (Ad Lib, City, Cutouts and seven more stamp sets, 94 backgrounds, Words and Alphabet), and lists them together: the .klb names of both,
// sorted, with the folder that holds each found by KPLibraryPath. The folder names come from KPD3.cfg (KPPaths): the Spanish Edition's
// are Resources/Bibliotecas/<Fondos, Sonidos, Estampillas, Calcomanías, Caricaturas, Películas, Marcos>, with the same .klb names.
static NSArray *KPLibraryFolders(NSString *kind)
{
    NSMutableArray *folders = [NSMutableArray array];
    const char *root = getenv("KP3D_LIBRARIES"), *resources = getenv("KP3D_RESOURCES");
    NSString *res = resources ? [NSString stringWithUTF8String:resources] : nil;
    if (root) [folders addObject:[[NSString stringWithUTF8String:root] stringByAppendingPathComponent:res ? KPLibraryKindDirname(res, kind, YES) : kind]];
    if (res) {
        NSString *own = KPResourcePath(res, [@"en.lproj/Libraries" stringByAppendingPathComponent:kind]);
        if (![folders containsObject:own]) [folders addObject:own];
    }
    return folders;
}

static NSArray *KPLibraryNames(NSString *kind)
{
    NSMutableSet *names = [NSMutableSet set];
    for (NSString *folder in KPLibraryFolders(kind))
        for (NSString *name in [[NSFileManager defaultManager] contentsOfDirectoryAtPath:folder error:NULL])
            if ([[name pathExtension] isEqualToString:@"klb"]) [names addObject:name];
    return [[names allObjects] sortedArrayUsingSelector:@selector(compare:)];
}

static NSString *KPLibraryPath(NSString *kind, NSString *name)
{
    NSArray *folders = KPLibraryFolders(kind);
    for (NSString *folder in folders) {
        NSString *path = [folder stringByAppendingPathComponent:name];
        if ([[NSFileManager defaultManager] fileExistsAtPath:path]) return path;
    }
    return [folders count] ? [folders[0] stringByAppendingPathComponent:name] : name;
}

static NSImage *KPFirstLibraryImage(void)
{
    const char *root = getenv("KP3D_LIBRARIES");
    if (!root)
        return nil;
    NSString *scenes = KPLibraryPath(@"Backgrounds", @"3D Scene.klb");
    MHKArchive *sceneArchive = MHKArchiveOpen([scenes fileSystemRepresentation]);
    if (sceneArchive) {
        NSImage *scene = KPComposedScene(sceneArchive, 4);
        MHKArchiveClose(sceneArchive);
        if (scene)
            return scene;
    }
    NSArray *names = KPLibraryNames(@"Backgrounds");
    for (NSString *name in names) {
        if (![[name pathExtension] isEqualToString:@"klb"])
            continue;
        MHKArchive *archive = MHKArchiveOpen([KPLibraryPath(@"Backgrounds", name) fileSystemRepresentation]);
        if (!archive)
            continue;
        uint16_t ids[4096];
        uint32_t tag = MHK_TYPE('t', 'B', 'M', 'P');
        uint32_t count = MHKArchiveResourceIDs(archive, tag, ids, 4096);
        NSImage *result = nil;
        for (uint32_t i = 0; i < count && i < 4096 && !result; i++) {
            size_t length;
            const uint8_t *data = MHKArchiveResourceData(archive, tag, ids[i], &length);
            CGImageRef image = data ? MHKImageCreate(data, length, NULL) : NULL;
            if (image && CGImageGetWidth(image) >= 300)
                result = [[[NSImage alloc] initWithCGImage:image size:NSZeroSize] autorelease];
            CGImageRelease(image);
        }
        MHKArchiveClose(archive);
        if (result)
            return result;
    }
    return nil;
}

// The Slide Show's transition picker: the first 30 entries are STRL 7500 of Data/Soundfx/TransitionSounds.MHK (and GFXTransitions.MHK) in order,
// and the transition sound picker's STRL 8500 and tWAV 12000 + n run parallel to them; then No Transition (-1), Random (-2) and the shell's extras.
static const struct { const char *title; NSInteger kind; } picker[] = {
    {"Barn Door", KPTransitionBarnDoor}, {"Clock Face", KPTransitionClockFace}, {"Engulf", KPTransitionEngulf}, {"Explode", KPTransitionExplode},
    {"Fade", KPTransitionFade}, {"Implode", KPTransitionImplode}, {"Iris Circle", KPTransitionIrisCircle}, {"Iris Heart", KPTransitionIrisHeart},
    {"Iris Rectangle", KPTransitionIrisBox}, {"Iris Star", KPTransitionIrisStar}, {"Jaws", KPTransitionJaws}, {"Kaleidoscope", KPTransitionKaleidoscope},
    {"Lawnmower", KPTransitionLawnMower}, {"Open Sesame", KPTransitionOpenSesame}, {"Page Tear", KPTransitionPageTear}, {"Push", KPTransitionPush},
    {"Slide Down", KPTransitionSlideDown}, {"Slide Left", KPTransitionSlideLeft}, {"Slide Right", KPTransitionSlideRight}, {"Slide Up", KPTransitionSlideUp},
    {"Spiral", KPTransitionSquareSpiral}, {"Spotlight", KPTransitionSpotLight}, {"Waterfall", KPTransitionWaterfall}, {"Windmill", KPTransitionWindmill},
    {"Wipe Diagonal", KPTransitionWiper}, {"Wipe Down", KPTransitionWipeDown}, {"Wipe", KPTransitionWipeAcross}, {"Wipe Right", KPTransitionWipeRight},
    {"Wipe Up", KPTransitionWipeUp}, {"Zoom", KPTransitionZoom}, {"No Transition", -1}, {"Random", -2},
    {"Vanish", KPTransitionVanish}, {"Marching Ants", KPTransitionMarchingAnts}, {"Firecracker", KPTransitionFirecracker}};

// A transition's picture in the original's picker (GFXTransitions.MHK tBMP 7500 + its place in `picker`, No Transition and Random included),
// kept once read; NULL for the shell's own transitions and without the original's Resources.
static CGImageRef KPTransitionIcon(NSInteger kind)
{
    static NSMutableDictionary *icons;
    if (!icons) icons = [[NSMutableDictionary alloc] init];
    id known = icons[@(kind)];
    if (known) return known == [NSNull null] ? NULL : (CGImageRef)known;
    CGImageRef image = NULL;
    const char *res = getenv("KP3D_RESOURCES");
    MHKArchive *a = res ? MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:res], @"Data/GFXTransitions.MHK") fileSystemRepresentation]) : NULL;
    for (NSUInteger k = 0; a && k < 32; k++) if (picker[k].kind == kind) {
        size_t length = 0;
        const uint8_t *data = MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(7500 + k), &length);
        image = data ? MHKImageCreate(data, length, NULL) : NULL;
        break;
    }
    if (a) MHKArchiveClose(a);
    icons[@(kind)] = image ? (id)image : [NSNull null];
    CGImageRelease(image);
    return image;
}

// The window's controls (button rows, the 81 tool strip, colour well, status label) are the port's test harness. The shipped look is the
// original's console alone; KP3D_DEBUGUI=1 brings the controls back, and the self test, demo and click test modes need them.
static BOOL KPDebugUI(void)
{
    return getenv("KP3D_DEBUGUI") || getenv("KP3D_SELFTEST") || getenv("KP3D_DEMO") || getenv("KP3D_CLICKTEST");
}

// A black stage that keeps the 1024 x 768 console centred whatever the window (or full screen) size.
// The original's own fonts (Resources/Fonts, 26 .dfont files), registered for this process the first time they are asked for: their PostScript
// names sorted by display name, after the three system families the text tool always had.
static NSArray *KPTextFonts(void)
{
    static NSArray *fonts;
    if (fonts) return fonts;
    NSMutableArray *list = [NSMutableArray arrayWithArray:@[@"Helvetica", @"Times-Roman", @"Courier"]];
    const char *res = getenv("KP3D_RESOURCES");
    NSString *dir = res ? [[NSString stringWithUTF8String:res] stringByAppendingPathComponent:@"Fonts"] : nil;
    NSMutableArray *own = [NSMutableArray array];
    for (NSString *file in [[NSFileManager defaultManager] contentsOfDirectoryAtPath:dir error:NULL]) {
        if (![[[file pathExtension] lowercaseString] isEqualToString:@"dfont"]) continue;
        NSURL *url = [NSURL fileURLWithPath:[dir stringByAppendingPathComponent:file]];
        CTFontManagerRegisterFontsForURL((CFURLRef)url, kCTFontManagerScopeProcess, NULL);      // an error is a font already registered
        CFArrayRef descriptors = CTFontManagerCreateFontDescriptorsFromURL((CFURLRef)url);
        for (CFIndex i = 0; descriptors && i < CFArrayGetCount(descriptors); i++) {
            CFStringRef ps = CTFontDescriptorCopyAttribute((CTFontDescriptorRef)CFArrayGetValueAtIndex(descriptors, i), kCTFontNameAttribute);
            if (ps) { [own addObject:(NSString *)ps]; CFRelease(ps); }
        }
        if (descriptors) CFRelease(descriptors);
    }
    [own sortUsingComparator:^NSComparisonResult(NSString *a, NSString *b) { return [[NSFont fontWithName:a size:12].displayName ?: a localizedCaseInsensitiveCompare:[NSFont fontWithName:b size:12].displayName ?: b]; }];
    [list addObjectsFromArray:own];
    fonts = [list copy];
    return fonts;
}

// A dialog on the stage: the layer over the whole window that holds it, dimming what is under it and taking its clicks. A press outside the
// dialog calls `outside` (the colour splat goes away); without one it is only swallowed, as a modal dialog's would be.
// Marks a view and every view in it as needing all of its drawing.
static void KPRedrawTree(NSView *view)
{
    if (!view) return;
    [view setNeedsDisplay:YES];
    for (NSView *v in view.subviews) KPRedrawTree(v);
}

@interface KPDialogShade : NSView
@property(nonatomic, retain) NSView *dialog;
@property(nonatomic) NSSize native;                 // the dialog's own size, drawn at the console's scale
@property(nonatomic) NSPoint anchor, at;            // the dialog's point `anchor` (its own coordinates) sits on the console's point `at`; at (-1, -1) centres it
@property(nonatomic, copy) void (^outside)(void);
@property(nonatomic) BOOL overhang;                 // an anchored dialog that may hang past the window's edges (the colour splat, whose sprite rectangle runs below the console)
@end
@implementation KPDialogShade
@synthesize dialog, native, anchor, at, outside, overhang;
- (void)dealloc { [dialog release]; [outside release]; [super dealloc]; }
- (NSView *)hitTest:(NSPoint)p { NSView *v = [super hitTest:p]; return v ?: (NSPointInRect([self convertPoint:p fromView:self.superview], self.bounds) ? self : nil); }
- (void)mouseDown:(NSEvent *)e { if (outside) outside(); }
- (void)rightMouseDown:(NSEvent *)e {}
- (void)scrollWheel:(NSEvent *)e {}
- (BOOL)acceptsFirstMouse:(NSEvent *)e { return YES; }
@end

@interface KPStageView : NSView
@property(assign) NSView *console;
- (void)showOverlay:(NSView *)view;      // a screen of its own (the login) over the stars in place of the console, at the console's scale
- (void)dismissOverlay;
// A dialog inside the window over the console (which stays in sight, undimmed as in the original), at the console's scale: centred, or with its point `anchor` on the
// console's point `at`. Shown again it comes to the front. Several stack, the last on top.
- (void)showDialog:(NSView *)view;
- (void)showDialog:(NSView *)view anchor:(NSPoint)anchor at:(NSPoint)at outside:(void (^)(void))outside;
- (void)dismissDialog:(NSView *)view;
- (BOOL)showsDialog:(NSView *)view;
- (void)letDialogOverhang:(NSView *)view;      // an anchored dialog keeps its place even where it runs past the window's edges
@end
@implementation KPStageView {
    CGImageRef _sky;
    NSView *_overlay;
    NSSize _overlayNative;
    NSMutableArray *_shades;
}
@synthesize console;
// The stars of Data/StarySky.MHK (tBMP 6000) fill the screen behind the console, as in the original; black when the archive is missing.
- (void)viewDidMoveToWindow
{
    if (_sky || !getenv("KP3D_RESOURCES")) return;
    MHKArchive *archive = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:getenv("KP3D_RESOURCES")], @"Data/StarySky.MHK") fileSystemRepresentation]);
    size_t length = 0;
    const uint8_t *data = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), 6000, &length) : NULL;
    if (data) _sky = MHKImageCreate(data, length, NULL);
    if (archive) MHKArchiveClose(archive);
}
- (void)dealloc { CGImageRelease(_sky); [_shades release]; [super dealloc]; }
- (BOOL)isFlipped { return NO; }
- (KPDialogShade *)shadeOf:(NSView *)view
{
    for (KPDialogShade *s in _shades) if (s.dialog == view) return s;
    return nil;
}
- (BOOL)showsDialog:(NSView *)view { return view && [self shadeOf:view] != nil; }
- (void)letDialogOverhang:(NSView *)view { [self shadeOf:view].overhang = YES; [self layoutDialogs]; }
- (void)showDialog:(NSView *)view { [self showDialog:view anchor:NSZeroPoint at:NSMakePoint(-1, -1) outside:nil]; }
- (void)showDialog:(NSView *)view anchor:(NSPoint)anchor at:(NSPoint)at outside:(void (^)(void))outside
{
    if (!view) return;
    KPDialogShade *shade = [self shadeOf:view];
    if (shade) {      // up already: to the front
        [[shade retain] autorelease];
        [_shades removeObject:shade];
        [shade removeFromSuperview];
    } else {
        shade = [[[KPDialogShade alloc] initWithFrame:self.bounds] autorelease];
        shade.dialog = view;
        shade.native = view.frame.size;
        [view removeFromSuperview];
        [shade addSubview:view];
    }
    shade.anchor = anchor;
    shade.at = at;
    shade.outside = outside;
    if (!_shades) _shades = [[NSMutableArray alloc] init];
    [_shades addObject:shade];
    [self addSubview:shade];
    [self layoutDialogs];
}
- (void)dismissDialog:(NSView *)view
{
    KPDialogShade *shade = [self shadeOf:view];
    if (!shade) return;
    [[shade retain] autorelease];      // dismissed from its own button's mouse up: it must outlive that event
    [[view retain] autorelease];
    [view removeFromSuperview];
    [view setFrameSize:shade.native];      // its own size again, should it be shown once more
    [view setBoundsSize:shade.native];
    [shade removeFromSuperview];
    [_shades removeObject:shade];
}
- (void)layoutDialogs
{
    CGFloat k = MIN(self.bounds.size.width / 1024.0, self.bounds.size.height / 768.0);
    for (KPDialogShade *s in _shades) {
        s.frame = self.bounds;
        NSSize n = s.native;
        CGFloat w = floor(n.width * k), h = floor(n.height * k);
        NSPoint o = NSMakePoint(floor((self.bounds.size.width - w) / 2), floor((self.bounds.size.height - h) / 2));
        if (!(s.at.x == -1 && s.at.y == -1) && console) {      // anchored to a point of the console (which may be left of it), kept inside the window
            NSPoint p = [console convertPoint:s.at toView:self];
            o = NSMakePoint(floor(p.x - s.anchor.x * k), floor(p.y - s.anchor.y * k));
            if (!s.overhang) {
                o.x = MAX(0, MIN(o.x, self.bounds.size.width - w));
                o.y = MAX(0, MIN(o.y, self.bounds.size.height - h));
            }
        }
        [s.dialog setFrame:NSMakeRect(o.x, o.y, w, h)];
        [s.dialog setBounds:NSMakeRect(0, 0, n.width, n.height)];
    }
}
// The console is drawn at 1024 x 768 and scaled (through its bounds) to the largest centred size that fits, so full screen fills the screen.
- (void)resizeSubviewsWithOldSize:(NSSize)old
{
    for (NSView *v in self.subviews) if (v != console && v != _overlay && v.autoresizingMask == (NSViewWidthSizable | NSViewHeightSizable)) v.frame = self.bounds;      // a player filling the window
    [self layoutOverlay];
    if (console) {
        CGFloat k = MIN(self.bounds.size.width / 1024.0, self.bounds.size.height / 768.0);
        CGFloat w = floor(1024 * k), h = floor(768 * k);
        [console setFrame:NSMakeRect(floor((self.bounds.size.width - w) / 2), floor((self.bounds.size.height - h) / 2), w, h)];
        [console setBounds:NSMakeRect(0, 0, 1024, 768)];
    }
    [self layoutDialogs];      // after the console: an anchored one follows it
}
- (void)showOverlay:(NSView *)view
{
    KPRedrawTree(view);      // shown again (the slide show console after the Paint Zone): all of it, not only what it animates
    [self dismissOverlay];
    _overlay = view;
    _overlayNative = view.bounds.size;      // its own size: shown before, its frame is the scaled one (the slide show came back larger and up to the left)
    [self addSubview:view];
    console.hidden = YES;
    [self layoutOverlay];
}
- (void)layoutOverlay
{
    if (!_overlay) return;
    CGFloat k = MIN(self.bounds.size.width / 1024.0, self.bounds.size.height / 768.0);
    CGFloat w = floor(_overlayNative.width * k), h = floor(_overlayNative.height * k);
    [_overlay setFrame:NSMakeRect(floor((self.bounds.size.width - w) / 2), floor((self.bounds.size.height - h) / 2), w, h)];
    [_overlay setBounds:NSMakeRect(0, 0, _overlayNative.width, _overlayNative.height)];
}
- (void)dismissOverlay
{
    if (!_overlay) return;
    [[_overlay retain] autorelease];     // dismissed from its own button's mouse up: it must outlive that event
    [_overlay removeFromSuperview];
    _overlay = nil;
    console.hidden = NO;
    KPRedrawTree(self);
}
- (void)drawRect:(NSRect)r
{
    [[NSColor blackColor] setFill];
    NSRectFill(r);
    if (!_sky) return;
    CGFloat iw = CGImageGetWidth(_sky), ih = CGImageGetHeight(_sky), k = MAX(self.bounds.size.width / iw, self.bounds.size.height / ih);   // fill, cropping the overflow
    CGContextDrawImage([[NSGraphicsContext currentContext] CGContext], CGRectMake((self.bounds.size.width - iw * k) / 2, (self.bounds.size.height - ih * k) / 2, iw * k, ih * k), _sky);
}
@end

// Play picture in the shipped window: the console out of the way and the page alone, as large as fits on black, its placed toons animating
// (the canvas steps their frame) and its movies playing; a press or a key stops it.
@interface KPPagePlayView : NSView
@property(assign) KPCanvasView *canvas;
@property(copy) void (^stopHandler)(void);
@end

@implementation KPPagePlayView {
    NSTimer *_timer;
    CGImageRef _page;      // the page with its toons, made again every third tick (the toons step at 12 a second; the movies draw at 36)
    unsigned _ticks;
}
@synthesize canvas, stopHandler;
- (void)viewDidMoveToWindow
{
    [_timer invalidate];
    _timer = nil;
    if (self.window) {
        _timer = [NSTimer timerWithTimeInterval:1.0 / 36 target:self selector:@selector(tick:) userInfo:nil repeats:YES];
        [[NSRunLoop currentRunLoop] addTimer:_timer forMode:NSRunLoopCommonModes];
        [self.window makeFirstResponder:self];
    }
}
- (void)tick:(NSTimer *)t
{
    if (_ticks++ % 3 == 0) { CGImageRelease(_page); _page = NULL; }
    if (_page && !canvas.movieObjectCount) return;
    [self setNeedsDisplay:YES];
}
- (void)dealloc { [_timer invalidate]; CGImageRelease(_page); [stopHandler release]; [super dealloc]; }
- (BOOL)isOpaque { return YES; }
- (BOOL)acceptsFirstResponder { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent *)e { return YES; }
- (void)stop { void (^h)(void) = [[stopHandler retain] autorelease]; if (h) h(); }
- (void)mouseDown:(NSEvent *)e { [self stop]; }
- (void)rightMouseDown:(NSEvent *)e { [self stop]; }
- (void)keyDown:(NSEvent *)e { [self stop]; }
- (void)drawRect:(NSRect)r
{
    [[NSColor blackColor] setFill];
    NSRectFill(r);
    if (!_page) _page = [canvas flattenedPictureWithToons:YES anaglyph:canvas.threeDGlasses];
    if (!_page) return;
    CGFloat iw = CGImageGetWidth(_page), ih = CGImageGetHeight(_page), k = MIN(self.bounds.size.width / iw, self.bounds.size.height / ih);
    CGContextRef c = [[NSGraphicsContext currentContext] CGContext];
    CGContextSetInterpolationQuality(c, kCGInterpolationHigh);
    NSRect at = NSMakeRect(floor((self.bounds.size.width - iw * k) / 2), floor((self.bounds.size.height - ih * k) / 2), floor(iw * k), floor(ih * k));
    CGContextDrawImage(c, NSRectToCGRect(at), _page);
    [canvas drawMovieObjectsInPageRect:at];      // the page's movies playing where they sit (the picture above has none)
}
@end

// While the console is in its own full screen Space, any other window the app opens (toons, movies, preferences, the slide show console, dialogs)
// would be put on another desktop. Marking them full screen auxiliary before they are ordered front keeps them over the console.
static NSWindow *KPMainWindow;
static void (*KPOrigOrderFront)(id, SEL, id);
static void (*KPOrigMakeKeyAndOrderFront)(id, SEL, id);
static void KPMakeAuxiliary(NSWindow *w)
{
    if (w != KPMainWindow && w.level < NSScreenSaverWindowLevel && !(w.collectionBehavior & NSWindowCollectionBehaviorFullScreenPrimary))
        w.collectionBehavior |= NSWindowCollectionBehaviorFullScreenAuxiliary;
}
static void KPOrderFront(id self, SEL _cmd, id sender) { KPMakeAuxiliary(self); KPOrigOrderFront(self, _cmd, sender); }
static void KPMakeKeyAndOrderFront(id self, SEL _cmd, id sender) { KPMakeAuxiliary(self); KPOrigMakeKeyAndOrderFront(self, _cmd, sender); }
static void KPInstallAuxiliaryWindows(NSWindow *main)
{
    KPMainWindow = main;
    static BOOL done;
    if (done) return;
    done = YES;
    Method a = class_getInstanceMethod([NSWindow class], @selector(orderFront:));
    KPOrigOrderFront = (void (*)(id, SEL, id))method_getImplementation(a);
    method_setImplementation(a, (IMP)KPOrderFront);
    Method b = class_getInstanceMethod([NSWindow class], @selector(makeKeyAndOrderFront:));
    KPOrigMakeKeyAndOrderFront = (void (*)(id, SEL, id))method_getImplementation(b);
    method_setImplementation(b, (IMP)KPMakeKeyAndOrderFront);
}

static KPStageView *KPDialogStage(void) { return [KPMainWindow.contentView isKindOfClass:[KPStageView class]] ? (KPStageView *)KPMainWindow.contentView : nil; }

// The original's dialogs (their art drawn by a KPEaselView) are built as panels; on the stage this one puts its content inside the main window
// instead (`KPStageView showDialog:`), and close takes it down again, so the code that opens and closes them is the same either way. The debug
// layout, which has no stage, gets the panel.
@interface KPDialogPanel : NSPanel
@property(readonly) NSView *dialogView;      // the content, wherever it is shown
@property(nonatomic) BOOL closesOnOutsidePress;      // a viewer (a movie, a toon) with no button of its own to close it: a press beside it does
@property(nonatomic, copy) void (^closeHandler)(void);      // called when it is closed either way (a movie stops)
@property(nonatomic) BOOL fillsWindow;      // a player (the slide show) that takes the whole window, over the console and its dialogs, at the window's size
@end
@implementation KPDialogPanel {
    NSView *_hosted;
}
@synthesize closesOnOutsidePress, closeHandler, fillsWindow;
- (void)dealloc { [_hosted release]; [closeHandler release]; [super dealloc]; }
- (NSView *)dialogView { return _hosted ?: self.contentView; }
- (void)host
{
    KPStageView *stage = KPDialogStage();
    if (!_hosted) {
        _hosted = [self.contentView retain];
        self.contentView = [[[NSView alloc] initWithFrame:_hosted.frame] autorelease];     // the panel keeps an empty stand-in
        _hosted.translatesAutoresizingMaskIntoConstraints = YES;      // laid out by its frame in the stage, not by constraints that could grow the window
    }
    __block KPDialogPanel *me = self;
    if (fillsWindow) {
        _hosted.frame = stage.bounds;
        _hosted.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
        [stage addSubview:_hosted positioned:NSWindowAbove relativeTo:nil];
    }
    else if (closesOnOutsidePress) [stage showDialog:_hosted anchor:NSZeroPoint at:NSMakePoint(-1, -1) outside:^{ [me close]; }];
    else [stage showDialog:_hosted];
    [KPMainWindow makeKeyAndOrderFront:nil];
}
- (void)makeKeyAndOrderFront:(id)sender { if (KPDialogStage()) [self host]; else [super makeKeyAndOrderFront:sender]; }
- (void)orderFront:(id)sender { if (KPDialogStage()) [self host]; else [super orderFront:sender]; }
- (void)center { if (!KPDialogStage()) [super center]; }
- (BOOL)isVisible { return _hosted ? (fillsWindow ? _hosted.superview != nil : [KPDialogStage() showsDialog:_hosted]) : [super isVisible]; }
- (BOOL)makeFirstResponder:(NSResponder *)r { return _hosted ? [KPMainWindow makeFirstResponder:r] : [super makeFirstResponder:r]; }
- (void)takeDown
{
    KPStageView *stage = KPDialogStage();
    if (fillsWindow) {
        if (!_hosted.superview) return;
        [[_hosted retain] autorelease];      // closed from its own button's mouse up: it must outlive that event
        [_hosted removeFromSuperview];
    } else {
        if (![stage showsDialog:_hosted]) return;
        [stage dismissDialog:_hosted];
    }
    id d = [NSApp delegate];
    if ([d respondsToSelector:@selector(canvas)]) [KPMainWindow makeFirstResponder:[d performSelector:@selector(canvas)]];      // typing goes to the page again
}
- (void)close
{
    if (closeHandler) closeHandler();
    if (!_hosted) { [super close]; return; }
    if ([self isVisible]) [[NSNotificationCenter defaultCenter] postNotificationName:NSWindowWillCloseNotification object:self];      // as a window's close tells (the soundtrack stops)
    [self takeDown];
}
- (void)orderOut:(id)sender { if (_hosted) [self close]; else [super orderOut:sender]; }
@end

@interface KPSplatPanel : NSPanel
@end
@implementation KPSplatPanel
- (BOOL)canBecomeKeyWindow { return YES; }
- (void)resignKeyWindow { [super resignKeyWindow]; [self orderOut:nil]; }       // clicking away puts the splat away
- (void)cancelOperation:(id)sender { [self orderOut:nil]; }
@end

// What the trays' buttons that stand for a family of tools offer, by the tool strip's names: the Paint Brush (the plain brushes, then the
// wacky ones), the Mega Mixer (the effects that transform the whole picture around the click) and the Mixer Wand (the ones that mix where it is dragged).
static NSArray *KPPaintBrushTools(void)
{
    return @[@"Brush", @"Drippy", @"Bristle", @"Rainbow", @"Leaky", @"Loops", @"Loops 2", @"Spiral", @"Scratchy", @"Garland", @"Whispy", @"TriSpin", @"Extrusion", @"8-Way",
             @"ColorTile", @"Bricks", @"Log", @"Door", @"Door 2", @"Window", @"Roof", @"Tree", @"Dot2Dot", @"ABC", @"Madona", @"Particle", @"Splat", @"Poly"];
}
static NSArray *KPMegaMixerTools(void)
{
    // the engine's whole-picture tools 65 to 86 in its order (XRay ... Flip, then 86, which the shell's Kaleido draws), their pictures tBMP 3900 on;
    // the colour effects among them recolour the whole picture with a click (the canvas's wholePicture), as the warps do
    return @[@"X-ray", @"Nuclear", @"Emboss", @"Lighten", @"Sepia", @"Colorize", @"ColorCycle", @"Strip", @"Pointilize", @"Poster", @"Solarize",
             @"Pinch", @"Spherize", @"Ripple", @"Bubbles", @"Burlap", @"Whirl", @"Pulse", @"Wavelet", @"Shear", @"Flip", @"Kaleido"];
}
static NSArray *KPMixerWandTools(void)
{
    // the engine's brush tools 87 to 98 in its order (SmearBrush ... MosaicBrush), their pictures tBMP 3800 on
    return @[@"Smear", @"Blur", @"Grey", @"Colorize", @"X-ray", @"Emboss", @"Edge", @"Nuclear", @"Solarize", @"Hue", @"Poster", @"Mosaic"];
}

// The Paint tray's option rows, in the order of the engine's tool table, each tool's picture tBMP 3500 + its index in Icons.MHK: Realistic Paint the
// brushes 0 to 3 (RealBrush, Airbrush, BristleBrush, ExtrusionBrush, the Airbrush second as the original's row has it) then the
// 16 custom brushes (4 to 19), Wacky Paint the pen tools 20 to 44 (but the Poly pen, which is the Draw tray's polygon here), Sound Art the voice
// brushes 45 to 54 (tBMP 3547 on) and the touchless ones 55 to 64.
static NSArray *KPRealisticPaintTools(void) { return @[@"Brush", @"Airbrush", @"Bristle", @"Extrusion"]; }      // tools 0 to 3; then the custom brushes
static NSArray *KPWackyPaintTools(void)
{
    return @[@"Madona", @"Drippy", @"Spiral", @"Poly", @"TriSpin", @"Whispy", @"Particle", @"Garland", @"Leaky", @"Scratchy", @"Loops", @"Loops 2", @"Bricks", @"Log",
             @"Window", @"Door", @"Door 2", @"Roof", @"Dot2Dot", @"ABC", @"Rainbow", @"ColorTile", @"8-Way", @"Splat", @"Tree"];
}
static int KPWackyPaintIcon(NSUInteger i) { return 20 + (int)i; }      // the engine's index of the wacky row's tool i (20 Madona to 44 Tree; the original's row has 23 Poly, its fourth)

// The cels of the spray can's set k: Paint Shapes' Cyclic.MHK (16 sets here, 15 in 2.2.4) or Moving Paints' Anims.MHK (20; only its largest cel), tBMH 24000 + 100 k,
// the empty ones left out; kept once read, nil without the resources.
static NSArray *KPSprayCels(BOOL moving, int k)
{
    static NSMutableDictionary *sets;
    if (!sets) sets = [[NSMutableDictionary alloc] init];
    NSNumber *key = @(moving * 100 + k);
    if (sets[key]) return sets[key];
    const char *res = getenv("KP3D_RESOURCES");
    if (!res || k < 0) return nil;
    NSString *file = moving ? @"Data/Tools/Anims.MHK" : @"en.lproj/Data/Tools/Cyclic.MHK";
    MHKArchive *a = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:res], file) fileSystemRepresentation]);
    size_t n = 0;
    const uint8_t *d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'H'), (uint16_t)(24000 + 100 * k), &n) : NULL;
    NSMutableArray *cels = [NSMutableArray array];
    if (d) {
        size_t cap = 1024;
        CGImageRef *out = calloc(cap, sizeof(CGImageRef));
        size_t count = MIN(MHKImageCreateCels(d, n, NULL, out, cap), cap);
        CGImageRef best = NULL;      // Moving Paints keeps only its largest cel, the row's picture (the canvas plays the animation from the archive)
        for (size_t i = 0; i < count; i++) {
            if (out[i] && CGImageGetWidth(out[i]) > 1 && CGImageGetHeight(out[i]) > 1) {
                if (!moving) [cels addObject:(id)out[i]];
                else if (!best || CGImageGetWidth(out[i]) * CGImageGetHeight(out[i]) > CGImageGetWidth(best) * CGImageGetHeight(best)) best = out[i];
            }
        }
        if (best) [cels addObject:(id)best];
        for (size_t i = 0; i < count; i++) CGImageRelease(out[i]);
        free(out);
    }
    if (a) MHKArchiveClose(a);
    sets[key] = cels;
    return cels;
}

static NSMutableSet *KPCoverageIcons;      // the tools whose picture is a pad's coverage in greys, not a picture in colour

// A tool's picture of en.lproj/Data/Tools/Icons.MHK (tBMP 3500 + the engine's tool index), kept once read; NULL when the archive has none.
static CGImageRef KPToolIcon(int tool)
{
    static NSMutableDictionary *icons;
    if (!icons) icons = [[NSMutableDictionary alloc] init];
    id known = icons[@(tool)];
    if (known) return known == [NSNull null] ? NULL : (CGImageRef)known;
    const char *res = getenv("KP3D_RESOURCES");
    MHKArchive *a = res ? MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:res], @"en.lproj/Data/Tools/Icons.MHK") fileSystemRepresentation]) : NULL;
    size_t n = 0;
    const uint8_t *d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(3500 + tool), &n) : NULL;
    CGImageRef img = d ? MHKImageCreate(d, n, NULL) : NULL;
    if (img && n > 8 && ((d[6] << 8) | d[7]) == 0x0002) {
        // the Realistic Paint brushes' pictures (3500 to 3519) are 8-bit greys, their pads' coverage (white paint on black): kept as they are,
        // and painted in the current colour on the paper by KPToolIconPainted
        if (!KPCoverageIcons) KPCoverageIcons = [[NSMutableSet alloc] init];
        [KPCoverageIcons addObject:@(tool)];
    }
    if (a) MHKArchiveClose(a);
    icons[@(tool)] = img ? (id)img : [NSNull null];
    CGImageRelease(img);
    return img;
}

// A tool's picture as the row shows it: a Realistic Paint brush's coverage (white on black) is the paint it lays, the colour of the picker
// over the white paper (it had been shown in black whatever the colour); a colour picture as it is. Returned retained.
static CGImageRef KPToolIconPainted(int tool, NSColor *color)
{
    CGImageRef img = KPToolIcon(tool);
    if (!img) return NULL;
    if (![KPCoverageIcons containsObject:@(tool)]) return CGImageRetain(img);
    NSColor *rgb = [(color ?: [NSColor blackColor]) colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]] ?: [NSColor blackColor];
    double paint[3] = {[rgb redComponent], [rgb greenComponent], [rgb blueComponent]};
    size_t w = CGImageGetWidth(img), h = CGImageGetHeight(img);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef c = CGBitmapContextCreate(NULL, w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(cs);
    if (!c) return CGImageRetain(img);
    CGContextDrawImage(c, CGRectMake(0, 0, w, h), img);
    uint8_t *px = CGBitmapContextGetData(c);
    for (size_t i = 0; i < w * h; i++) {
        uint8_t *q = px + i * 4;
        double cover = q[3] ? (q[0] + q[1] + q[2]) / (3.0 * q[3]) : 0, alpha = q[3] / 255.0;
        for (int k = 0; k < 3; k++) q[k] = (uint8_t)lround(255 * alpha * (1 - cover + cover * paint[k]));
    }
    CGImageRef out = CGBitmapContextCreateImage(c);
    CGContextRelease(c);
    return out;
}

// The tables of the options tray each tool of the console brings up (Tp.MHK; the left panel's, then the right panel's), by the pictures on them: 18400 is
// the Draw tool's brushes with the line and shape grid, 18000 and the round sizes of 18200 the Paint tool's, 18600 Mix's mixer, 18500 and the square
// sizes of 18201 the eraser's, 18300 Fill's buckets. nil for the tools without one.
// A tool tray's moulded backdrop in Tp.MHK (one-frame scripts 18039 to 18052 over the whole tray): the wells its tools lie in, shaped to them
// (found by laying each tray's tools on each backdrop), and its right panel. The Stamp tray's (a field, no tools) has none of its own.
static int KPTrayBackdrop(int table)
{
    switch (table) {
    case 18400: return 18044;      // Draw: the four pods behind the brushes
    case 18000: return 18045;      // Paint: the brush, the microphone, the spray can
    case 18300: return 18046;      // Fill: the three buckets
    case 18600: return 18047;      // Mix: the hand mixer and the stick blender
    case 18500: return 18051;      // Eraser: the pencil end and the block
    default: return 0;
    }
}

static NSArray *KPToolTrayTables(NSString *name)
{
    static NSDictionary *tables;
    if (!tables) {
        NSMutableDictionary *d = [NSMutableDictionary dictionary];
        for (NSString *n in @[@"Pencil", @"Crayon", @"Marker", @"Chalk", @"Line", @"Curve", @"Box", @"Oval", @"Poly line", @"Poly fill", @"Square", @"Circle"]) d[n] = @[@18400, @18200];      // (Poly is the wacky brush, with the Paint tray)      // and the line thickness
        for (NSString *n in KPPaintBrushTools()) d[n] = @[@18000, @18001, @18200];      // the brush's Realistic and Wacky Paint options beside it
        d[@"Airbrush"] = @[@18000, @18003, @18200];      // the spray can: its Paint Shapes and Moving Paints buttons, then the sizes
        for (NSString *n in [KPMegaMixerTools() arrayByAddingObjectsFromArray:KPMixerWandTools()]) d[n] = @[@18600, @18200];      // and the mixer effect size
        d[@"Eraser"] = @[@18500, @18201, @18203];      // Big and Mini Eraser, the square sizes (18202 the round ones), the eraser shape
        for (NSString *n in @[@"Fill", @"Gradient", @"Pattern"]) d[n] = @[@18300];
        d[@"Stamp"] = @[@18700, @18202];      // the stamp libraries' list, its arrows and the Stamp Editor, then the three stamp sizes
        tables = [d copy];
    }
    return tables[name];
}

static NSArray *KPFrameCategoryNames(void);

@implementation KPAppDelegate

// The Slides list window's view while it is open; otherwise the console's slides area, so Trash, Delete and the undo pair act on its holders.
- (KPSlideListView *)slideListView { return _slideListView && [self.slideListWindow isVisible] ? _slideListView : (self.lightboard ?: _slideListView); }

// A new page's name (PaintMode.DefaultPageName "KidPix" with the first number no picture of the pictures folder has, as the
// original's FUN_001442d2 makes it, and none this run gave out already): KidPix1, KidPix2, ...
- (NSString *)nextDefaultPageName
{
    static NSMutableSet *given;
    if (!given) given = [[NSMutableSet alloc] init];
    NSString *base = [[NSBundle mainBundle] localizedStringForKey:@"PaintMode.DefaultPageName" value:@"KidPix" table:nil];
    NSString *folder = [NSSearchPathForDirectoriesInDomains(NSPicturesDirectory, NSUserDomainMask, YES) firstObject];
    NSFileManager *fm = [NSFileManager defaultManager];
    for (int n = 1; ; n++) {
        NSString *name = [NSString stringWithFormat:@"%@%d", base, n];
        if ([given containsObject:name] || (folder && [fm fileExistsAtPath:[folder stringByAppendingPathComponent:[name stringByAppendingPathExtension:@"kpx"]]])) continue;
        [given addObject:name];
        return name;
    }
}

// The page's name also goes on the plate at the top of the console; a new page (nil) takes the next default name, as the original's do.
- (void)setPictureName:(NSString *)name
{
    if (!name) name = [self nextDefaultPageName];
    if (name != _pictureName) { [_pictureName release]; _pictureName = [name copy]; }
    self.easel.pageName = name;
}

// A new or opened show also goes on the console's holders.
- (void)setSlideShow:(KPSlideShow *)show
{
    if (show != _slideShow) { [_slideShow release]; _slideShow = [show retain]; self.editedSlide = 0; }
    self.lightboard.slideShow = show;
    [self updateFlipbookCounter];
}

// The Flipbook button's numbers, "current of slides" as the original writes them: the slide being edited (0 when the page is not one) of the show's.
- (void)updateFlipbookCounter
{
    NSUInteger n = self.slideShow.count;
    if (self.editedSlide > n) self.editedSlide = 0;
    self.easel.flipbookCounter = [NSString stringWithFormat:@"%lu of %lu", (unsigned long)self.editedSlide, (unsigned long)n];
}

static NSTimeInterval KPFullScreenPending;      // when the window said it will enter full screen, 0 once it has (a transition that never ends counts as failed after 3 seconds)
static BOOL KPFullScreenReached;                // once full screen, leaving it is the user's choice and nothing puts it back
- (void)ensureFullScreen
{
    BOOL moving = KPFullScreenPending && [NSDate timeIntervalSinceReferenceDate] - KPFullScreenPending < 3;
    if (KPFullScreenReached || moving || (self.window.styleMask & NSWindowStyleMaskFullScreen) || ![NSApp isActive]) return;     // an inactive app's request is dropped: it is made again when the app becomes active
    [self.window toggleFullScreen:nil];
}

- (void)applicationDidFinishLaunching:(NSNotification *)aNotification
{
    if (getenv("KP3D_TRAY")) {      // KP3D_TRAY=message[,message...]: those console buttons pressed a second apart from KP3D_TRAY_AT seconds (6) on, for comparing trays; -n is option n of the row, tT.I button I of tray table T, oN a click on option N's cell, p a press on the page
        NSArray *messages = [[NSString stringWithUTF8String:getenv("KP3D_TRAY")] componentsSeparatedByString:@","];
        double at = getenv("KP3D_TRAY_AT") ? atof(getenv("KP3D_TRAY_AT")) : 6;
        KPAppDelegate *me = self;
        for (NSUInteger k = 0; k < [messages count]; k++)
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)((at + k) * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
                if ([messages[k] hasPrefix:@"o"]) {      // a click on option n's cell, through the console's own mouse handling
                    NSRect r = [me.easel rectForOption:[[messages[k] substringFromIndex:1] intValue]];
                    NSPoint at = [me.easel convertPoint:NSMakePoint(NSMidX(r), NSMidY(r)) toView:nil];
                    for (int up = 0; up < 2; up++) {
                        NSEvent *e = [NSEvent mouseEventWithType:up ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:0 windowNumber:me.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        if (up) [me.easel mouseUp:e]; else [me.easel mouseDown:e];
                    }
                    if (getenv("KP3D_SOUNDLOG")) NSLog(@"option click at %@: tool %d, %lu cels", NSStringFromRect(r), (int)me.canvas.tool, (unsigned long)[me.canvas.stampCels count]);
                    return;
                }
                if ([messages[k] isEqualToString:@"p"]) {      // a press and release at the middle of the page
                    NSRect b = me.canvas.bounds;
                    NSPoint at = [me.canvas convertPoint:NSMakePoint(NSMidX(b), NSMidY(b)) toView:nil];
                    for (int up = 0; up < 2; up++) {
                        NSEvent *e = [NSEvent mouseEventWithType:up ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:0 windowNumber:me.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        if (up) [me.canvas mouseUp:e]; else [me.canvas mouseDown:e];
                    }
                    if (getenv("KP3D_SOUNDLOG")) NSLog(@"press: tool %d, %lu cels, movie %d", (int)me.canvas.tool, (unsigned long)[me.canvas.stampCels count], me.canvas.movieToolIndex);
                    return;
                }
                if ([messages[k] hasPrefix:@"t"]) { NSArray *ti = [[messages[k] substringFromIndex:1] componentsSeparatedByString:@"."]; [me.easel pressTrayTable:[ti[0] intValue] index:[[ti lastObject] intValue]]; return; }
                int m = [messages[k] intValue];
                if (m < 0 && me.easel.optionHandler) me.easel.optionHandler(-m - 1);
                else if (m > 0 && me.easel.messageHandler) me.easel.messageHandler(m);
            });
    }
    if (getenv("KP3D_FRAMES")) {      // KP3D_FRAMES=dir (KP3D_FRAMES_SECS, 60; KP3D_FRAMES_EVERY, 0.5): the app's visible windows as PNGs every half second (dir/0012_w1.png), then quit; for comparing animations with a recording
        NSString *dir = [NSString stringWithUTF8String:getenv("KP3D_FRAMES")];
        double secs = getenv("KP3D_FRAMES_SECS") ? atof(getenv("KP3D_FRAMES_SECS")) : 60;
        __block int tick = 0;
        [[NSFileManager defaultManager] createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:NULL];
        double every = getenv("KP3D_FRAMES_EVERY") ? MAX(0.02, atof(getenv("KP3D_FRAMES_EVERY"))) : 0.5;
        NSTimer *t = [NSTimer timerWithTimeInterval:every repeats:YES block:^(NSTimer *timer) {
            int w = 0;
            for (NSWindow *win in [NSApp orderedWindows]) {
                if (!win.isVisible || !win.contentView) continue;
                NSView *cv = win.contentView;
                NSBitmapImageRep *rep = [cv bitmapImageRepForCachingDisplayInRect:cv.bounds];
                if (!rep) continue;
                [cv cacheDisplayInRect:cv.bounds toBitmapImageRep:rep];
                [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[dir stringByAppendingPathComponent:[NSString stringWithFormat:@"%04d_w%d.png", tick, w++]] atomically:NO];
            }
            if (++tick > secs / every) [NSApp terminate:nil];
        }];
        [[NSRunLoop currentRunLoop] addTimer:t forMode:NSRunLoopCommonModes];
    }
    NSBundle *bundle = [NSBundle mainBundle];
    NSString *version = [[bundle infoDictionary] objectForKey:@"CFBundleShortVersionString"];
    NSImage *logo = KPFirstLibraryImage();
    if (!logo)
        logo = [[[NSImage alloc] initWithContentsOfFile:[bundle pathForResource:@"About_logo" ofType:@"tiff"]] autorelease];
    NSSize size = logo ? [logo size] : NSMakeSize(400, 200);
    NSRect frame = NSMakeRect(0, 0, MAX(size.width, 1070), size.height + 100);
    NSWindowStyleMask style = NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable;
    if (!KPDebugUI()) style |= NSWindowStyleMaskResizable;      // the full screen button needs a resizable window
    self.window = [[[NSWindow alloc] initWithContentRect:frame styleMask:style backing:NSBackingStoreBuffered defer:NO] autorelease];
    [self.window setTitle:KPAppName()];
    if (!KPDebugUI()) {
        [self.window setCollectionBehavior:NSWindowCollectionBehaviorFullScreenPrimary];
        [self.window setBackgroundColor:[NSColor blackColor]];
    }
    NSView *content = [self.window contentView];
    self.canvas = [[[KPCanvasView alloc] initWithFrame:NSMakeRect((frame.size.width - size.width) / 2, 100, size.width, size.height) size:NSMakeSize(size.width * 2, size.height * 2)] autorelease];
    self.canvas.brushSize = 18;
    if ([NSFont fontWithName:@"Chalkboard" size:12]) self.canvas.textFontName = @"Chalkboard";      // the text tool opens in Chalkboard 48
    self.canvas.nextTextSize = 48 * [self.canvas pageScale];      // the original starts on the middle of the three sizes
    KPVoiceCanvas = self.canvas;
    [self.canvas setVoiceInputHandler:^(BOOL wanted) { KPVoiceWanted(wanted); }];
    [[NSNotificationCenter defaultCenter] addObserverForName:@"KPVoiceBrushPressed" object:self.canvas queue:nil usingBlock:^(NSNotification *n) { KPVoiceUserActed = YES; KPVoiceWanted(YES); }];
    if (getenv("KP3D_ABC_TEXT")) self.canvas.abcText = [NSString stringWithUTF8String:getenv("KP3D_ABC_TEXT")];
    self.canvas.backgroundImage = logo;
    [content addSubview:self.canvas];
    NSSegmentedControl *tools = [NSSegmentedControl segmentedControlWithLabels:@[@"Pencil", @"Brush", @"Eraser", @"Grey", @"Solarize", @"Poster", @"Hue", @"Nuclear", @"Emboss", @"Edge", @"Stamp", @"Mosaic", @"Smear", @"X-ray", @"Fill", @"Line", @"Spray", @"Blur", @"Sepia", @"Lighten", @"Darken", @"Strip", @"Pinch", @"Spherize", @"Ripple", @"Whirl", @"Shear", @"Pulse", @"Flip", @"Flip V", @"Pointilize", @"Colorize", @"Airbrush", @"Square", @"Circle", @"Kaleido", @"Splat", @"Bristle", @"Rainbow", @"Gradient", @"Leaky", @"Loops", @"Loops 2", @"Pattern", @"Wavelet", @"Burlap", @"Bubbles", @"Spiral", @"Scratchy", @"Garland", @"Whispy", @"TriSpin", @"Extrusion", @"Marker", @"Crayon", @"Chalk", @"8-Way", @"ColorTile", @"Bricks", @"Log", @"Door", @"Door 2", @"Window", @"Roof", @"Box", @"Oval", @"Poly", @"Tree", @"Dot2Dot", @"ABC", @"Madona", @"Particle", @"Cut box", @"Cut oval", @"Cut free", @"Curve", @"Text", @"Drippy", @"Poly line", @"ColorCycle", @"Poly fill"] trackingMode:NSSegmentSwitchTrackingSelectOne target:self action:@selector(toolChanged:)];
    self.toolControl = tools;
    [tools setSelectedSegment:1];
    [tools setFrame:NSMakeRect(10, 68, frame.size.width - 20, 24)];
    [content addSubview:tools];
    NSColorWell *well = [[[NSColorWell alloc] initWithFrame:NSMakeRect(520, 38, 44, 24)] autorelease];
    [well setColor:self.canvas.color];
    [well setTarget:self];
    [well setAction:@selector(colorChanged:)];
    [content addSubview:well];
    NSButton *transitionButton = [NSButton buttonWithTitle:@"Transition" target:self action:@selector(runTransition:)];
    [transitionButton setFrame:NSMakeRect(984, 8, 100, 24)];
    [content addSubview:transitionButton];
    NSButton *clear = [NSButton buttonWithTitle:@"Clear" target:self.canvas action:@selector(clear)];
    [clear setFrame:NSMakeRect(574, 38, 60, 24)];
    [content addSubview:clear];
    NSButton *play = [NSButton buttonWithTitle:@"Play sound" target:self action:@selector(playSound:)];
    [play setFrame:NSMakeRect(644, 38, 100, 24)];
    [content addSubview:play];
    NSButton *next = [NSButton buttonWithTitle:@"Next stamp" target:self action:@selector(nextStamp:)];
    [next setFrame:NSMakeRect(754, 38, 100, 24)];
    [content addSubview:next];
    NSButton *templateButton = [NSButton buttonWithTitle:@"Template" target:self action:@selector(nextTemplate:)];
    [templateButton setFrame:NSMakeRect(970, 38, 90, 24)];
    [content addSubview:templateButton];
    NSButton *playToonButton = [NSButton buttonWithTitle:@"Play toon" target:self action:@selector(playToon:)];
    [playToonButton setFrame:NSMakeRect(864, 38, 96, 24)];
    [content addSubview:playToonButton];
    NSButton *placeToonButton = [NSButton buttonWithTitle:@"Place toon" target:self action:@selector(placeToon:)];
    [placeToonButton setFrame:NSMakeRect(964, 38, 96, 24)];
    [content addSubview:placeToonButton];
    NSButton *customButton = [NSButton buttonWithTitle:@"Custom brush" target:self action:@selector(nextCustomBrush:)];
    [customButton setFrame:NSMakeRect(864, 8, 110, 24)];
    [content addSubview:customButton];
    NSButton *voiceButton = [NSButton buttonWithTitle:@"Voice brush" target:self action:@selector(nextVoiceBrush:)];
    [voiceButton setFrame:NSMakeRect(984, 68, 100, 24)];
    [content addSubview:voiceButton];
    NSButton *touchlessButton = [NSButton buttonWithTitle:@"Touchless" target:self action:@selector(nextTouchless:)];
    [touchlessButton setFrame:NSMakeRect(984, 98, 100, 24)];
    [content addSubview:touchlessButton];
    NSButton *textureButton = [NSButton buttonWithTitle:@"Texture" target:self action:@selector(nextTexture:)];
    [textureButton setFrame:NSMakeRect(984, 128, 100, 24)];
    [content addSubview:textureButton];
    NSButton *gradientButton = [NSButton buttonWithTitle:@"Gradient" target:self action:@selector(nextGradient:)];
    [gradientButton setFrame:NSMakeRect(984, 158, 100, 24)];
    [content addSubview:gradientButton];
    NSButton *patternButton = [NSButton buttonWithTitle:@"Pattern" target:self action:@selector(nextPattern:)];
    [patternButton setFrame:NSMakeRect(984, 188, 100, 24)];
    [content addSubview:patternButton];
    // The original's tools have three sizes (a table of 5, 10 and 20; the middle one by default): Small, Medium and Large here take the
    // brush size 6, 12 and 24 of the canvas's 2x pixels.
    NSSegmentedControl *sizes = [NSSegmentedControl segmentedControlWithLabels:@[@"S", @"M", @"L"] trackingMode:NSSegmentSwitchTrackingSelectOne target:self action:@selector(chooseToolSize:)];
    [sizes setFrame:NSMakeRect(984, 218, 100, 24)];
    [sizes setSelectedSegment:1];
    [content addSubview:sizes];
    self.sizeControl = sizes;
    NSButton *sticker = [NSButton buttonWithTitle:@"Sticker" target:self action:@selector(nextSticker:)];
    [sticker setFrame:NSMakeRect(574, 8, 80, 24)];
    [content addSubview:sticker];
    NSButton *toon = [NSButton buttonWithTitle:@"3D toon" target:self action:@selector(nextToon:)];
    [toon setFrame:NSMakeRect(664, 8, 90, 24)];
    [content addSubview:toon];
    NSButton *toonList = [NSButton buttonWithTitle:@"Toon list" target:self action:@selector(showToonPicker:)];
    [toonList setFrame:NSMakeRect(864, 8, 90, 24)];
    [content addSubview:toonList];
    NSButton *stickerList = [NSButton buttonWithTitle:@"Sticker list" target:self action:@selector(showStickerPicker:)];
    [stickerList setFrame:NSMakeRect(964, 8, 100, 24)];
    [content addSubview:stickerList];
    NSButton *stampList = [NSButton buttonWithTitle:@"Stamp list" target:self action:@selector(showStampPicker:)];
    [stampList setFrame:NSMakeRect(1074, 8, 90, 24)];
    [content addSubview:stampList];
    NSButton *toonPanel = [NSButton buttonWithTitle:@"Toon panel" target:self action:@selector(showToonPanel:)];
    [toonPanel setFrame:NSMakeRect(1174, 8, 90, 24)];
    [content addSubview:toonPanel];
    NSButton *framePanel = [NSButton buttonWithTitle:@"Frame panel" target:self action:@selector(showFramePanel:)];   // the 36 costume frames of Frames.klb
    [framePanel setFrame:NSMakeRect(1380, 8, 90, 24)];
    [content addSubview:framePanel];
    NSButton *stickerPanel = [NSButton buttonWithTitle:@"Sticker panel" target:self action:@selector(showStickerPanel:)];
    [stickerPanel setFrame:NSMakeRect(1274, 8, 100, 24)];
    [content addSubview:stickerPanel];
    NSButton *stampPanel = [NSButton buttonWithTitle:@"Stamp panel" target:self action:@selector(showStampPanel:)];
    [stampPanel setFrame:NSMakeRect(1384, 8, 100, 24)];
    [content addSubview:stampPanel];
    NSButton *stampSet = [NSButton buttonWithTitle:@"Stamp set" target:self action:@selector(nextStampSet:)];
    [stampSet setFrame:NSMakeRect(1494, 8, 90, 24)];
    [content addSubview:stampSet];
    NSButton *movie = [NSButton buttonWithTitle:@"Movie" target:self action:@selector(playMovie:)];
    [movie setFrame:NSMakeRect(764, 8, 90, 24)];
    [content addSubview:movie];
    NSButton *movieTool = [NSButton buttonWithTitle:@"Movie tool" target:self action:@selector(nextMovieTool:)];   // the 20 animations of Anims.MHK, one per press of the button
    [movieTool setFrame:NSMakeRect(858, 8, 90, 24)];
    [content addSubview:movieTool];
    NSButton *cutShape = [NSButton buttonWithTitle:@"Cut shape" target:self action:@selector(nextCutShape:)];   // the ten shapes of CutRgns.MHK for the cut tools
    [cutShape setFrame:NSMakeRect(952, 8, 90, 24)];
    [content addSubview:cutShape];
    NSButton *starrySky = [NSButton buttonWithTitle:@"Starry sky" target:self action:@selector(useStarrySky:)];   // the backdrop of Data/StarySky.MHK
    [starrySky setFrame:NSMakeRect(1046, 8, 90, 24)];
    [content addSubview:starrySky];
    NSTextField *label = [NSTextField labelWithString:[NSString stringWithFormat:@"Kid Pix 3D %@ - Universal 2 port in progress, engine not ported yet", version ?: @"?"]];
    [label setFrame:NSMakeRect(10, 8, frame.size.width - 320, 20)];
    [content addSubview:label];
    if (getenv("KP3D_RESOURCES") && !getenv("KP3D_NOEASEL")) {
        self.easel = [KPEaselView easelViewWithResourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]];
        if (!self.pictureName) self.pictureName = nil;      // the first page's default name on the plate (KidPix1, ...)
        [self updateFlipbookCounter];
        {      // the Play triangle greyed while the page has nothing to play (paint alone), as the original's console shows it
            __block KPAppDelegate *watcher = self;
            [self.easel setMessage:243 disabled:![self.canvas hasPlayableObjects]];
            [NSTimer scheduledTimerWithTimeInterval:0.25 repeats:YES block:^(NSTimer *t) { [watcher.easel setMessage:243 disabled:![watcher.canvas hasPlayableObjects]]; }];
        }
        __block KPAppDelegate *me = self;
        self.easel.wheelHoverHandler = ^{      // the splat comes out when the pointer is over the wheel, as a press brings it too
            KPStageView *stage = KPDialogStage();
            if (stage ? ![stage showsDialog:me.colorPickerView] : ![me.colorPickerWindow isVisible]) [me showColorPicker:nil];
        };
        self.easel.pictureHandler = ^(NSPoint p) {            // the colour wheel at the bottom left of the console has no button record
            if (NSPointInRect(p, NSMakeRect(36, 640, 114, 122))) [me showColorPicker:nil];
        };
        self.easel.trayHandler = ^(int message) {              // the Text tray (MBTN 9383)
            int index = me.easel.lastTrayIndex;
            NSArray *options = nil;                            // the buttons of the tool trays in order, named by their pictures
            switch (me.easel.lastTrayTable) {
                case 18400: options = @[@"Pencil", @"Chalk", @"Crayon", @"Marker", @"Line", @"Curve", @"Box", @"Square", @"Oval", @"Circle", @"Poly line", @"Poly fill", @"Pencil"]; break;      // the grid is two rows in columns: line over curve, box over filled box, oval over filled oval, polygon over filled polygon, and the squiggle (a pencil line) tall at its left
                case 18000:                                    // Paint Brush, Sound Art tool, Spray Can
                    if (index == 0) { if (me.paintMode > 1) me.paintMode = 0; [me selectToolNamed:@"Brush"]; }
                    else if (index == 1) { me.paintMode = 2; [me chooseSoundArt:nil]; [me showToolTrayTables:@[@18000, @18002, @18200]]; [me showToolOptions]; }      // the voice brushes take the tool without a segment of their own
                    else if (index == 2) [me selectToolNamed:@"Airbrush"];
                    return;
                case 18001: me.paintMode = index == 0 ? 0 : 1; [me showToolOptions]; return;     // Show Realistic Paint options, Show Wacky Paint options: the option row
                case 18002: me.paintMode = index == 0 ? 2 : 3; [me showToolOptions]; return;     // Paint with voice and mouse, Paint only with voice (without mouse)
                case 18003: me.sprayMode = index == 0 ? 0 : 1; [me showToolOptions]; return;     // the spray can's Paint Shapes and Moving Paints: their option rows
                case 18200: case 18201: case 18202: if (index < 3) me.canvas.brushSize = (double[]){8, 18, 32}[index]; [me showToolOptions]; return;      // the three sizes, small to large (a stamp is three brush sizes wide)
                case 18600: [me chooseMixer:index == 1]; return;     // Mega Mixer, Mixer Wand: that mixer's last effect and its row of previews
                case 18500: options = @[@"Eraser", @"Eraser"]; break;
                case 18203:                                    // Eraser shape, by the pictures: the circle (round, with 18202's round sizes), the square (with 18201's)
                    me.canvas.roundEraser = index == 0;
                    if (me.canvas.tool != KPToolEraser) [me selectToolNamed:@"Eraser"];
                    else [me showToolTrayTables:@[@18500, index == 0 ? @18202 : @18201, @18203]];
                    [me showToolOptions];
                    return;
                case 18300: if (index < 3) [me chooseFillKind:index]; return;       // the single colour, blend of colours and multicolour pattern buckets
            }
            if (options) {
                if (index >= (int)[options count]) return;
                [me selectToolNamed:options[index]];
                if (me.easel.lastTrayTable == 18500) { me.canvas.bigEraser = index == 0; [me showToolOptions]; }      // the Big Eraser erases everything with one click (its row of effects comes up), the Mini Eraser where it is dragged
                return;
            }
            if (me.easel.trayTable == 926) {                   // the Grab tray, by its help names: the scissors, the grab hand, Cut, Copy, Paste, Select next and previous, the four order buttons, Make Sticker
                int mode = message == 22356 ? 0 : message == 22358 ? 1 : message == 22359 ? 2 : message == 22357 ? 3 : -1;
                BOOL ok = YES;
                if (message == 22300) { [me selectToolNamed:@"Cut box"]; [me showGrabTrayButtons]; [me showToolOptions]; }
                else if (message == 22301) {
                    me.canvas.grabHand = YES;
                    const char *res = getenv("KP3D_RESOURCES");
                    if (res) me.canvas.toolCursor = [KPCursors cursorForToolNamed:@"Hand" resourcesPath:[NSString stringWithUTF8String:res]];
                    [me showGrabTrayButtons];
                    [me showToolOptions];
                }
                else if (message == 22352 || message == 22350) ok = [me.canvas copyCutPiece:message == 22352];
                else if (message == 22351) ok = [me.canvas pasteCutPiece];
                else if (message == 22355 || message == 22360) ok = [me.canvas selectThreeDObjectStep:message == 22355 ? 1 : -1];
                else if (message == 22361) ok = [me.canvas makeStampFromCut];
                else if (mode >= 0) ok = [me.canvas reorderSelectedThreeDObject:mode];
                if (!ok) NSBeep();
                return;
            }
            if (message >= 18801 && message <= 18803 && me.easel.trayTable != 18700) {      // a library tray's list of categories: the field, and its arrows
                if (message == 18801) [me showTrayLibraryMenu]; else [me stepTrayLibrary:message == 18802 ? -1 : 1];
                return;
            }
            if (me.easel.trayTable == 9384) {                  // the Backgrounds tray (the user guide's picture): tabs BACK, PROJ, MAPS = the three categories of Backgrounds.plist (messages 200 to 202)
                if (message == 200) [me showTrayBrowserKind:0];   // BACKGROUNDS: the Backgrounds libraries
                else if (message == 201) [me showTrayBrowserKind:1];   // PROJECTS: the black and white outline libraries
                else if (message == 202) [me showTrayBrowserKind:9];   // MAPS: the countries' libraries
                else if (message == 216) me.canvas.backgroundImage = nil;   // the red no-sign: Remove Background
                else if (message == 218) [me importBackground:nil];         // the camera: Import from Photos, here the Import > Background panel
                else NSBeep();                                 // the Trash Can (217: it only deletes from My Backgrounds, which the shell has no collection of)
                return;
            }
            if (me.easel.trayTable == 18700) {                 // the Rubber Stamp tray: the arrows beside the list of stamp libraries, and the Stamp Editor
                if (message == 18703 || message == 18704) [me stepStampLibrary:message == 18703 ? -1 : 1];
                else if (message == 18702) [me showStampLibraryMenu];
                else if (message == 18701) [me showStampEditor:nil];
                return;
            }
            if (me.easel.trayTable == 18902) {                 // the Animations tray: its 3D and Regular tabs, and the arrows beside the list of libraries
                if (message == 302 || message == 303) [me showAnimationsTab:message == 302];
                return;
            }
            if (me.easel.trayTable == 9385) {                  // the Stickers tray's tabs: STICKERS and FLAGS
                if (message == 205 || message == 206) [me showTrayBrowserKind:message == 205 ? 2 : 3];
                return;
            }
            if (me.easel.trayTable == 678) {                   // the Sounds & Movies tray, by its help names
                if (message == 304 || message == 305) {        // the SOUNDS and MOVIES tabs: that panel's buttons and libraries
                    me.easel.trayGroup = message == 304 ? 1 : 3;
                    [me showTrayBrowserKind:message == 304 ? 5 : 6];
                }
                else if (message == 200) {                     // Open and Close Sound Recording tray: the recorder covers the libraries' grid while it is out
                    BOOL open = me.easel.trayGroup != 2;
                    me.easel.trayGroup = open ? 2 : 1;
                    if (open) [me dropTrayBrowser]; else [me showTrayBrowserKind:5];
                }
                else if (message == 308) [me importMovieFile];  // Import movie file
                else if (message == 307) NSBeep();             // Make video background: the shell has no movie objects or video backgrounds
                else if (message == 309) [me recordVideo:nil];      // REC (video recording)
                else if (message == 310) [me chooseFrame:nil]; // FRAME
                else if (message >= 201 && message <= 208) [me soundTakeMessage:message];
                else if (message == 211) [me removeLastSound:nil];     // Remove sound from page
                else if (message == 213) [me addSound:nil];            // Import from iTunes: a sound file
                return;
            }
            if (me.easel.trayTable != 9383) return;
            if (message == 210) {                                                    // the font button: the original's fonts, each name in its own face
                NSMenu *menu = [[[NSMenu alloc] initWithTitle:@"Fonts"] autorelease];
                for (NSString *ps in KPTextFonts()) {
                    NSFont *f = [NSFont fontWithName:ps size:18];
                    NSMenuItem *item = [[[NSMenuItem alloc] initWithTitle:f.displayName ?: ps action:@selector(chooseTextFont:) keyEquivalent:@""] autorelease];
                    item.target = me;
                    item.representedObject = ps;
                    if (f) item.attributedTitle = [[[NSAttributedString alloc] initWithString:f.displayName ?: ps attributes:@{NSFontAttributeName: f}] autorelease];
                    item.state = [ps isEqualToString:me.canvas.textFontName] ? NSControlStateValueOn : NSControlStateValueOff;
                    [menu addItem:item];
                }
                menu.font = KPMenuFont();      // a font without its own face still shows in the menus' font
                NSEvent *e = [NSApp currentEvent];
                [menu popUpMenuPositioningItem:nil atLocation:e ? [me.easel convertPoint:e.locationInWindow fromView:nil] : NSZeroPoint inView:me.easel];
            }
            else if (message == 209) [me.canvas toggleTextUnderline];                // the third of the three small buttons: underline
            else if (message == 204) [me.canvas setTextJustification:0];             // the three side by side below the arrows: left, centre, right
            else if (message == 205) [me.canvas setTextJustification:1];
            else if (message == 206) [me.canvas setTextJustification:2];
            else if (message == 207) [me.canvas changeTextStyleBold:1 italic:0 sizeStep:0];
            else if (message == 208) [me.canvas changeTextStyleBold:0 italic:1 sizeStep:0];
            else if (message == 200 || message == 201) [me stepTextFont:message == 200 ? -1 : 1];   // the arrows beside the font name (up, down)
            else if (message == 202 || message == 203) [me stepTextSize:message == 202 ? 2 : -2];      // and beside the size
            else if (message == 211) [me showTextSizeMenu];
            else if (message == 240 || message == 241) { if (![me.canvas copyText:message == 240]) NSBeep(); }     // Cut and Copy selected text
            else if (message == 242) { if (![me.canvas pasteText]) NSBeep(); }
            else if (message == 232) [me readTextAloud];                                             // Read out loud
            else if (message == 231) [me showReadVoiceMenu];                                         // the list of voices and its arrows
            else if (message == 236 || message == 237) [me stepReadVoice:message == 236 ? -1 : 1];
            [me showTextTrayLabels];
        };
        self.canvas.textChangeHandler = ^{ [me showTextTrayLabels]; };      // the size field follows the caret
        self.easel.optionHandler = ^(NSInteger index) { if (KPOptionsShown == KPOptionsLibrary) [me chooseTrayEntry:index]; else [me chooseToolOption:index]; };
        self.easel.optionDragHandler = ^(NSInteger index, NSPoint at, BOOL dropped) { [me dragTrayItem:index to:at dropped:dropped]; };
        // while the 3D Animations tray is up, a press on a placed 3D toon drags it (a press beside it paints with the tool as usual)
        self.canvas.toonsMovableHandler = ^BOOL(void) { return KPOptionsShown == KPOptionsLibrary && me.trayLibraryShown && (me.trayBrowserKind == 7 || me.trayBrowserKind == 8); };
        self.easel.messageHandler = ^(int message) {          // the buttons whose job the art makes clear; the others only show their art and play their sound
            switch (message) {
                case 222: [me.easel showTrayTable:9385 backdrop:0]; [me showTrayBrowserKind:2]; break;   // Stickers: its tray with the libraries (STICKERS and FLAGS tabs)
                case 223: [me showAnimationsTab:YES]; break;  // Animations: its tray on the 3D tab with the 3D toon libraries
                case 224: [me.easel showTrayTable:9384 backdrop:0]; [me showTrayBrowserKind:0]; break;  // Backgrounds: its tray with the libraries (BACKGROUNDS, PROJECTS, MAPS tabs)
                case 225: [me dropTrayBrowser]; [me.easel showTrayTable:678 backdrop:0]; [me showTrayBrowserKind:5]; break;  // Sounds & Movies: its tray on the SOUNDS tab with the sound libraries
                case 267: [NSApp terminate:nil]; break;       // the door: Quit
                // the right side, named by the user guide's picture of the Paint Zone and located by where each button's art is
                case 281: [me askPageName:^(NSString *name) { if (!name) return; me.pendingSaveName = name; [me savePicture:nil]; }]; break;        // Save (the orange disk)
                case 285: [me createNewPicture:nil]; break;   // Create New Picture
                case 242: [me.canvas print:nil]; break;       // Print
                case 238: {                                   // the Paper Texture Canister: its strip of the 21 paper textures (0 none) that Chalk, Crayon and Marker draw through
                    const char *root = getenv("KP3D_RESOURCES");
                    [me.easel toggleTexturePicker:me.texture chosen:^(int index) {
                        me.texture = index;
                        if (root) [me.canvas selectTexture:index resourcesPath:[NSString stringWithUTF8String:root]];
                    }];
                    break;
                }
                case 243: [me playPage]; break;               // Play picture (the blue triangle): the page alone with its toons and its sounds
                case 244: [me stopPlayingPage]; break;        // and its stop square
                case 266: [me.easel playFirehoseOver:me.canvas wash:^{ [me.canvas clear]; if ([me.toonWindow isVisible]) [me.toonWindow close]; }]; break;     // the firehose: its water sweeps the page clean, the playing 2D toon with it
                case 270: [me showSlideShowConsole:nil]; break;   // Go to Slide Show: the console of Picker.MHK
                case 232: [me selectToolNamed:@"Pencil"]; break;       // the tool wells, by the pictures on them: Draw, Paint, Fill, Mix, Stamp, Text, Grab, Eraser
                case 233: [me selectToolNamed:@"Brush"]; break;
                case 234: [me selectToolNamed:@"Fill"]; break;         // the purple bucket pouring
                case 237: [me chooseMixer:NO]; break;                 // the mixer's two whisks: the Mega Mixer and its last effect (X-ray at the start), as the recording's Mix tray opens
                case 236: [me dropTrayBrowser]; [me selectToolNamed:@"Stamp"]; break;     // a sticker's tray gives way to the stamps'
                case 229: [me selectToolNamed:@"Text"]; break;
                case 227: [me selectToolNamed:@"Cut box"]; break;
                case 228: [me selectToolNamed:@"Eraser"]; break;       // the pink eraser
                case 302: [me undoPainting:nil]; break;       // the undo arrow of the blue pair at the left
                case 303: [me redoPainting:nil]; break;       // and its redo arrow
                case 300: {                                   // Export to 3D (the red-blue glasses): the picture with its 3D effects, as a red and cyan anaglyph (File > Export As Anaglyph)
                    NSMenuItem *item = [[[NSMenuItem alloc] initWithTitle:@"Export As Anaglyph" action:NULL keyEquivalent:@""] autorelease];
                    item.tag = 1;
                    [me exportPicture:item];
                    break;
                }
                case 301: [me addSlide:nil]; break;           // Flipbook: a picture into the slide show
                case 239:                                     // Help ("Click this button to turn Help off and on"): resting on a button then speaks what it does
                    me.easel.helpMode = !me.easel.helpMode;
                    if (me.easel.helpMode) [me.easel speakHelpForMessage:239];
                    break;
            }
        };
    }
    [self layoutWindowControls:content canvas:self.canvas tools:tools label:label width:frame.size.width pictureHeight:size.height];
    [self installMenus];
    [self.window center];
    [self.window makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];
    BOOL shipped = !KPDebugUI() && self.easel;
    if (shipped) self.canvas.color = [NSColor colorWithDeviceRed:0.1 green:0.78 blue:0.15 alpha:1];     // the original starts drawing in green
    if (self.easel) [self.canvas addObserver:self forKeyPath:@"color" options:NSKeyValueObservingOptionNew | NSKeyValueObservingOptionInitial context:NULL];   // the colour well's splat follows the colour
    if (shipped) { self.canvas.backgroundImage = nil; [self selectToolNamed:@"Pencil"]; }     // the page starts blank (the stars are the stage behind the console) and the Draw tool's tray is up
    self.savedChangeCount = self.canvas.changeCount;      // nothing drawn yet: quitting now needs no save
    KPTextFonts();      // the original's fonts, so pictures saved in them draw right
    if (shipped) {      // the original runs full screen; a request made before the app is active can be dropped, so it is made again once it runs
        KPInstallAuxiliaryWindows(self.window);
        NSNotificationCenter *nc = [NSNotificationCenter defaultCenter];
        [nc addObserverForName:NSWindowWillEnterFullScreenNotification object:self.window queue:nil usingBlock:^(NSNotification *n) { KPFullScreenPending = [NSDate timeIntervalSinceReferenceDate]; }];
        [nc addObserverForName:NSWindowDidEnterFullScreenNotification object:self.window queue:nil usingBlock:^(NSNotification *n) { KPFullScreenPending = 0; KPFullScreenReached = YES; }];
        __block KPAppDelegate *me = self;
        [nc addObserverForName:NSApplicationDidBecomeActiveNotification object:nil queue:nil usingBlock:^(NSNotification *n) { [me ensureFullScreen]; }];
        // The whole window drawn again whenever it comes back on screen: from another Space or app, after a change of display or scale (a
        // remote session's), or out of full screen. A view only asks for the parts it animates, so a window whose layers came back empty
        // had shown just those (the slide show console black, its dog, children and help button alone on it).
        void (^repaint)(NSNotification *) = ^(NSNotification *n) { KPRedrawTree(me.window.contentView); };
        for (NSString *name in @[NSWindowDidChangeOcclusionStateNotification, NSWindowDidChangeScreenNotification, NSWindowDidChangeBackingPropertiesNotification,
                                 NSWindowDidEnterFullScreenNotification, NSWindowDidExitFullScreenNotification, NSWindowDidDeminiaturizeNotification])
            [nc addObserverForName:name object:self.window queue:nil usingBlock:repaint];
        [nc addObserverForName:NSApplicationDidBecomeActiveNotification object:nil queue:nil usingBlock:repaint];
        [nc addObserverForName:NSApplicationDidChangeScreenParametersNotification object:nil queue:nil usingBlock:repaint];
        [[[NSWorkspace sharedWorkspace] notificationCenter] addObserverForName:NSWorkspaceActiveSpaceDidChangeNotification object:nil queue:nil usingBlock:repaint];
        [self ensureFullScreen];
        [self performSelector:@selector(ensureFullScreen) withObject:nil afterDelay:0.3];
        [self performSelector:@selector(ensureFullScreen) withObject:nil afterDelay:2.0];
    }
    if (getenv("KP3D_RESOURCES") && !getenv("KP3D_SELFTEST") && !getenv("KP3D_DEMO") && !getenv("KP3D_CLICKTEST") && !getenv("KP3D_NOSPLASH")) {
        static KPSplash *splash;      // the start-up card of Splash.MHK over the window, until it ends or is clicked
        splash = [[KPSplash splashWithResourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]] retain];
        __block KPAppDelegate *me = self;
        if (shipped) splash.fullScreen = YES;                   // the card covers the screen while the window goes full screen behind it
        splash.completion = ^{ [NSApp activateIgnoringOtherApps:YES]; [me.window makeKeyAndOrderFront:nil]; [me.window makeFirstResponder:me.canvas]; if (shipped && ![KPPreferences boolForTag:KPPrefLoginless]) [me showLoginDialog:nil]; else [me.easel replayTrayTurn];
            if (getenv("KP3D_FLOWSHOT")) dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1.5 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{    // KP3D_FLOWSHOT=file.png: the window when the opening has run, then quit
                NSView *cv = [me.window contentView];
                NSLog(@"flowshot: full screen %d, window %@, style %lx, behaviour %lx, active %d, key %d", (me.window.styleMask & NSWindowStyleMaskFullScreen) != 0, NSStringFromRect(me.window.frame), (unsigned long)me.window.styleMask, (unsigned long)me.window.collectionBehavior, [NSApp isActive], [me.window isKeyWindow]);
                NSBitmapImageRep *rep = [cv bitmapImageRepForCachingDisplayInRect:cv.bounds];
                [cv cacheDisplayInRect:cv.bounds toBitmapImageRep:rep];
                [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithUTF8String:getenv("KP3D_FLOWSHOT")] atomically:YES];
                [NSApp terminate:nil];
            });
        };    // then the login box, unless the Loginless preference is on
        [splash show];
    } else [self.easel replayTrayTurn];      // no opening: the console is up now
    if (getenv("KP3D_ALERTSHOT")) dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(2 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{ [self askToSave:KPLocalized(@"FileStrings.SaveChangesPrompt", @"Do you want to save\nyour picture\nbefore closing it?")]; [NSApp terminate:nil]; });      // debug: the save-before-closing alert, saved as a PNG
    if (getenv("KP3D_LOGINSHOT")) {      // KP3D_LOGINSHOT=file.png: opens the login screen, saves the window as a PNG a moment later and quits
        [self showLoginDialog:nil];
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1.5 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
            NSView *cv = [self.window contentView];
            NSBitmapImageRep *rep = [cv bitmapImageRepForCachingDisplayInRect:cv.bounds];
            [cv cacheDisplayInRect:cv.bounds toBitmapImageRep:rep];
            [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithUTF8String:getenv("KP3D_LOGINSHOT")] atomically:YES];
            [NSApp terminate:nil];
        });
    }
    if (getenv("KP3D_CONSOLESHOT") && self.easel) {      // KP3D_CONSOLESHOT=file.png (KP3D_CONSOLEPRESS=m,m,...; tm a tray button, g the undo guy's move, dn the pointer over dome figure n, S the stamp tool with the first stamp, k a click in the middle of the page, M the Madonna dragged through a still event, Kn a drag across the page n percent of the way up, Gn the option row's picture n dragged onto the page, Ln a one-second drag across the page n percent up, Crrggbb the drawing colour, on the option row's picture n, c the colour splat, s plays the slide show, ln chooses slide holder n, xm presses slide show console button m, wk gives the chosen slide transition k, p paints a few coloured bands on the page, O the page name dialog's OK, H hides the app and shows it again): presses those console buttons, saves the console as a PNG a moment later and quits
        void (^run)(void) = ^{      // KP3D_CONSOLEDELAY=seconds first lets the window settle (full screen); KP3D_SHOTWAIT=seconds after the presses before the shot (1.5)
            // the presses run one after another; a timed one (L, Q) and a tray or tool change (t, N, o) let the run go on only once they are done
            NSArray *presses = [[[NSString stringWithUTF8String:getenv("KP3D_CONSOLEPRESS") ?: ""] componentsSeparatedByString:@","] retain];      // kept for the run
            __block void (^next)(NSUInteger) = nil;
            __block void (^shoot)(void) = nil;
            next = [^(NSUInteger at) {
                if (at >= [presses count]) { shoot(); return; }
                NSString *m = presses[at];
                double wait = [m isEqualToString:@"H"] ? 3 : [m hasPrefix:@"L"] || [m hasPrefix:@"Q"] || [m hasPrefix:@"D"] || [m hasPrefix:@"W"] ? 1.3 : [m hasPrefix:@"t"] || [m hasPrefix:@"N"] || [m hasPrefix:@"o"] || [m hasPrefix:@"x"] ? 0.3 : 0.05;
                if ([m isEqualToString:@"p"]) {
                    KPTool was = self.canvas.tool;
                    NSColor *ink = [[self.canvas.color retain] autorelease];      // kept: the strokes below replace it
                    self.canvas.tool = KPToolPencil;
                    self.canvas.brushSize = 32;
                    NSArray *colors = @[[NSColor redColor], [NSColor orangeColor], [NSColor yellowColor], [NSColor greenColor], [NSColor blueColor], [NSColor purpleColor]];
                    NSSize size = self.canvas.bounds.size;
                    for (NSUInteger k = 0; k < [colors count]; k++) {
                        self.canvas.color = colors[k];
                        CGFloat y = size.height * (k + 1) / ([colors count] + 1);
                        [self.canvas strokeFrom:NSMakePoint(size.width * 0.15, y) to:NSMakePoint(size.width * 0.85, y + size.height * 0.1)];
                    }
                    self.canvas.color = ink;
                    self.canvas.tool = was;
                }
                else if ([m isEqualToString:@"O"]) {      // O: the page name dialog's OK; tells which panel comes up after it, and cancels it
                    KPEaselView *dv = [self.nameDialog isKindOfClass:[KPDialogPanel class]] ? (KPEaselView *)[(KPDialogPanel *)self.nameDialog dialogView] : nil;
                    NSTimer *probe = [NSTimer timerWithTimeInterval:1.0 repeats:NO block:^(NSTimer *t) {
                        NSWindow *modal = [NSApp modalWindow];
                        fprintf(stderr, "after OK: modal %s \"%s\" visible %d sheet of %s, main window sheet %s\n", modal ? object_getClassName(modal) : "none", [[modal title] UTF8String] ?: "",
                                modal.isVisible, modal.sheetParent ? object_getClassName(modal.sheetParent) : "none", self.window.attachedSheet ? object_getClassName(self.window.attachedSheet) : "none");
                        if ([modal isKindOfClass:[NSSavePanel class]]) [(NSSavePanel *)modal cancel:nil];
                    }];
                    [[NSRunLoop currentRunLoop] addTimer:probe forMode:NSRunLoopCommonModes];
                    fprintf(stderr, "name dialog %s\n", dv ? "open" : "not open");
                    if (dv.messageHandler) dv.messageHandler(KPDialogOK);
                }
                else if ([m hasPrefix:@"C"] && [m length] == 7) {      // Crrggbb: the drawing colour, as the picker sets it
                    unsigned rgb = 0;
                    [[NSScanner scannerWithString:[m substringFromIndex:1]] scanHexInt:&rgb];
                    self.canvas.color = [NSColor colorWithDeviceRed:(rgb >> 16 & 255) / 255.0 green:(rgb >> 8 & 255) / 255.0 blue:(rgb & 255) / 255.0 alpha:1];
                }
                else if ([m hasPrefix:@"t"] && [m rangeOfString:@":"].location != NSNotFound) { NSArray *v = [[m substringFromIndex:1] componentsSeparatedByString:@":"]; [self.easel pressTrayMessage:[v[0] intValue] position:[v[1] intValue]]; }      // tm:n: the n-th button with message m
                else if ([m hasPrefix:@"t"]) [self.easel pressTrayMessage:[[m substringFromIndex:1] intValue]];
                else if ([m hasPrefix:@"N"] && [m length] > 1) [self selectToolNamed:[m substringFromIndex:1]];      // Nname: the tool of that name, as its button chooses it
                else if ([m hasPrefix:@"z"] && [m length] == 2) { self.canvas.brushSize = (double[]){8, 18, 32}[MIN(2, MAX(0, [[m substringFromIndex:1] intValue]))]; [self showToolOptions]; }      // zN: size N (0 to 2)
                else if (([m hasPrefix:@"D"] || [m hasPrefix:@"W"]) && [[m componentsSeparatedByString:@":"] count] == 4) {      // Dx1:y1:x2:y2: a second's straight drag between two points, in percent of the page (y from the top); W the same through the window, to the view under the pointer (a movie on the page)
                    NSArray *v = [[m substringFromIndex:1] componentsSeparatedByString:@":"];
                    NSRect b = self.canvas.bounds;
                    NSPoint p0 = NSMakePoint(NSMinX(b) + b.size.width * [v[0] doubleValue] / 100, NSMaxY(b) - b.size.height * [v[1] doubleValue] / 100);
                    NSPoint p1 = NSMakePoint(NSMinX(b) + b.size.width * [v[2] doubleValue] / 100, NSMaxY(b) - b.size.height * [v[3] doubleValue] / 100);
                    for (int k = 0; k <= 21; k++) {
                        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(k * 0.05 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
                            NSEventType t = k == 0 ? NSEventTypeLeftMouseDown : k == 21 ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDragged;
                            CGFloat f = MIN(k, 20) / 20.0;
                            NSPoint at = [self.canvas convertPoint:NSMakePoint(p0.x + (p1.x - p0.x) * f, p0.y + (p1.y - p0.y) * f) toView:nil];
                            NSEvent *e = [NSEvent mouseEventWithType:t location:at modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                            if ([m hasPrefix:@"W"]) [self.window sendEvent:e];
                            else if (k == 0) [self.canvas mouseDown:e]; else if (k == 21) [self.canvas mouseUp:e]; else [self.canvas mouseDragged:e];
                        });
                    }
                }
                else if (([m hasPrefix:@"P"] || [m hasPrefix:@"Q"]) && [m rangeOfString:@":"].location != NSNotFound) {      // Px:y a click, Qx:y a second's scribble round it, at x and y percent of the page (y from the top)
                    NSArray *xy = [[m substringFromIndex:1] componentsSeparatedByString:@":"];
                    NSRect b = self.canvas.bounds;
                    NSPoint c = NSMakePoint(NSMinX(b) + b.size.width * [xy[0] doubleValue] / 100.0, NSMaxY(b) - b.size.height * [xy[1] doubleValue] / 100.0);
                    int n = [m hasPrefix:@"P"] ? 1 : 21;
                    for (int k = 0; k <= n; k++) {
                        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(k * 0.05 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
                            NSEventType t = k == 0 ? NSEventTypeLeftMouseDown : k == n ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDragged;
                            CGFloat r = n == 1 ? 0 : b.size.width * 0.06;
                            NSPoint at = [self.canvas convertPoint:NSMakePoint(c.x + r * cos(k / 2.0) + (n == 1 ? 0 : (k - 10) * 4), c.y + r * sin(k / 2.0)) toView:nil];
                            NSEvent *e = [NSEvent mouseEventWithType:t location:at modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                            if (k == 0) [self.canvas mouseDown:e]; else if (k == n) [self.canvas mouseUp:e]; else [self.canvas mouseDragged:e];
                        });
                    }
                }
                else if ([m hasPrefix:@"o"]) [self.easel pressOption:[[m substringFromIndex:1] intValue]];     // a picture of the option row
                else if ([m isEqualToString:@"c"]) [self showColorPicker:nil];      // the colour wheel's splat
                else if ([m isEqualToString:@"s"]) [self playSlideShow:nil];      // play the slide show
                else if ([m hasPrefix:@"d"]) { NSRect r = [self.slideConsoleView domeFigureRect:[[m substringFromIndex:1] intValue]]; [self.slideConsoleView pointDomeAt:NSMakePoint(NSMidX(r), NSMidY(r))]; }      // dN: the pointer over the dome's girl (0), boy (1) or dog (2)
                else if ([m isEqualToString:@"S"] && [[self stampEntries] count] && [self useStampEntry:[self stampEntries][0]]) { self.canvas.tool = KPToolStamp; self.canvas.stampCels = nil; }      // the stamp tool with the first stamp
                else if ([m isEqualToString:@"k"]) {      // a click in the middle of the page, as the mouse makes it (its tool's press and release, with their sounds)
                    NSPoint at = [self.canvas convertPoint:NSMakePoint(NSMidX(self.canvas.bounds), NSMidY(self.canvas.bounds)) toView:nil];
                    for (int up = 0; up < 2; up++) {
                        NSEvent *e = [NSEvent mouseEventWithType:up ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        if (up) [self.canvas mouseUp:e]; else [self.canvas mouseDown:e];
                    }
                }
                else if ([m hasPrefix:@"K"] && [m length] > 1) {      // Kn: a drag across the page n percent of the way up, as the mouse makes it
                    NSRect b = self.canvas.bounds;
                    CGFloat y = NSMinY(b) + b.size.height * [[m substringFromIndex:1] intValue] / 100.0;
                    for (int k = 0; k <= 9; k++) {
                        NSEventType t = k == 0 ? NSEventTypeLeftMouseDown : k == 9 ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDragged;
                        NSPoint at = [self.canvas convertPoint:NSMakePoint(NSMinX(b) + b.size.width * (0.1 + 0.8 * MIN(k, 8) / 8.0), y) toView:nil];
                        NSEvent *e = [NSEvent mouseEventWithType:t location:at modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        if (k == 0) [self.canvas mouseDown:e]; else if (k == 9) [self.canvas mouseUp:e]; else [self.canvas mouseDragged:e];
                    }
                }
                else if ([m hasPrefix:@"L"] && [m length] > 1) {      // Ln: a drag across the page n percent of the way up over a second, as a hand makes it (timed tools get their ticks)
                    NSRect b = self.canvas.bounds;
                    CGFloat y = NSMinY(b) + b.size.height * [[m substringFromIndex:1] intValue] / 100.0;
                    for (int k = 0; k <= 21; k++) {
                        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(k * 0.05 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
                            NSEventType t = k == 0 ? NSEventTypeLeftMouseDown : k == 21 ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDragged;
                            NSPoint at = [self.canvas convertPoint:NSMakePoint(NSMinX(b) + b.size.width * (0.1 + 0.8 * MIN(k, 20) / 20.0), y + 40 * sin(k / 3.0)) toView:nil];
                            NSEvent *e = [NSEvent mouseEventWithType:t location:at modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                            if (k == 0) [self.canvas mouseDown:e]; else if (k == 21) [self.canvas mouseUp:e]; else [self.canvas mouseDragged:e];
                        });
                    }
                }
                else if ([m hasPrefix:@"G"] && [m length] > 1) {      // Gn: the option row's picture n dragged onto the middle of the page and let go, as the mouse does it
                    NSRect cell = [self.easel rectForOption:[[m substringFromIndex:1] intValue]];
                    NSPoint from = [self.easel convertPoint:NSMakePoint(NSMidX(cell), NSMidY(cell)) toView:nil];
                    NSPoint to = [self.canvas convertPoint:NSMakePoint(NSMidX(self.canvas.bounds), NSMidY(self.canvas.bounds)) toView:nil];
                    for (int k = 0; k <= 5; k++) {
                        NSEventType t = k == 0 ? NSEventTypeLeftMouseDown : k == 5 ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDragged;
                        CGFloat f = MIN(k, 4) / 4.0;
                        NSEvent *e = [NSEvent mouseEventWithType:t location:NSMakePoint(from.x + (to.x - from.x) * f, from.y + (to.y - from.y) * f) modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        if (k == 0) [self.easel mouseDown:e]; else if (k == 5) [self.easel mouseUp:e]; else [self.easel mouseDragged:e];
                    }
                }
                else if ([m isEqualToString:@"M"]) {      // the Madonna dragged from the middle of the page up, held still for an event, then to the left, and let go
                    self.canvas.tool = KPToolMadonna;
                    self.canvas.brushSize = 30;
                    NSPoint c = NSMakePoint(NSMidX(self.canvas.bounds), NSMidY(self.canvas.bounds));
                    NSPoint path[5] = {c, NSMakePoint(c.x, c.y + 120), NSMakePoint(c.x, c.y + 120), NSMakePoint(c.x - 160, c.y), NSMakePoint(c.x - 160, c.y)};
                    for (int k = 0; k < 5; k++) {
                        NSEventType t = k == 0 ? NSEventTypeLeftMouseDown : k == 4 ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDragged;
                        NSEvent *e = [NSEvent mouseEventWithType:t location:[self.canvas convertPoint:path[k] toView:nil] modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        if (k == 0) [self.canvas mouseDown:e]; else if (k == 4) [self.canvas mouseUp:e]; else [self.canvas mouseDragged:e];
                    }
                }
                else if ([m isEqualToString:@"g"]) [(self.slideConsoleView.window ? self.slideConsoleView : self.easel) playUndoGuy];      // the console's undo guy makes a move
                else if ([m isEqualToString:@"H"]) { [NSApp hide:nil]; dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1.5 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{ [NSApp unhide:nil]; }); }      // the app hidden and shown again a moment later
                else if ([m hasPrefix:@"l"]) [self.lightboard chooseHolder:[[m substringFromIndex:1] intValue]];      // a slide holder of the slide show console
                else if ([m hasPrefix:@"x"]) [self.slideConsoleView pressMessage:[[m substringFromIndex:1] intValue]];      // a button of the slide show console
                else if ([m hasPrefix:@"w"] && self.lightboard.selectedIndex >= 0) { [self.slideShow setTransition:[[m substringFromIndex:1] integerValue] atIndex:(NSUInteger)self.lightboard.selectedIndex]; [self.lightboard setNeedsDisplay:YES]; }      // the chosen slide's own transition
                else if ([m intValue]) [self.easel pressMessage:[m intValue]];
                dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(wait * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{ next(at + 1); });
            } copy];
            shoot = [^{ dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)((getenv("KP3D_SHOTWAIT") ? atof(getenv("KP3D_SHOTWAIT")) : 1.5) * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
                NSView *whole = [self.window contentView];      // the console and the page over it
                NSBitmapImageRep *rep = [whole bitmapImageRepForCachingDisplayInRect:whole.bounds];
                [whole cacheDisplayInRect:whole.bounds toBitmapImageRep:rep];
                [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithUTF8String:getenv("KP3D_CONSOLESHOT")] atomically:YES];
                for (NSUInteger k = 0; k < self.canvas.movieObjectCount; k++) {      // the movies on the page, and the frame each shows
                    NSView *mv = [self.canvas movieObjectAtIndex:k];
                    AVPlayer *pl = [mv respondsToSelector:@selector(player)] ? [mv performSelector:@selector(player)] : nil;
                    CGImageRef fr = [self.canvas movieObjectFrameAtIndex:k];
                    fprintf(stderr, "page movie %lu: %s, playing %d at %.2f s, frame %zux%zu\n", (unsigned long)k, [NSStringFromRect(mv.frame) UTF8String], pl.rate > 0, CMTimeGetSeconds(pl.currentTime), fr ? CGImageGetWidth(fr) : 0, fr ? CGImageGetHeight(fr) : 0);
                }
                [NSApp terminate:nil];
            }); } copy];      // copied: it runs after this block has returned
            next(0);
        };
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(atof(getenv("KP3D_CONSOLEDELAY") ?: "0") * NSEC_PER_SEC)), dispatch_get_main_queue(), run);
    }
    if (getenv("KP3D_SELFTEST")) {
        [self.canvas strokeFrom:NSMakePoint(20, 20) to:NSMakePoint(100, 20)];
        BOOL painted = [[self.canvas paintColorAtPoint:NSMakePoint(60, 20)] alphaComponent] > 0.5;
        NSLog(@"selftest canvas paint %@", painted ? @"ok" : @"FAILED");
        NSLog(@"selftest ok: bundle id %@, FourCC %@", [EXBundleID identifier], [NSString stringWithFourCharCode:'KPXD']);
        [NSApp terminate:nil];
    }
    if (getenv("KP3D_DEMO")) {      // KP3D_DEMO=file.png: draws with a handful of tools, saves the page as a PNG and quits (a look at real painting)
        NSMutableArray *every = [NSMutableArray arrayWithObject:content];
        for (NSUInteger i = 0; i < [every count]; i++) [every addObjectsFromArray:[every[i] subviews]];
        NSSegmentedControl *picker = nil;
        for (NSView *v in every) if ([v isKindOfClass:[NSSegmentedControl class]] && v != self.sizeControl && [(NSSegmentedControl *)v segmentCount] > 40) picker = (NSSegmentedControl *)v;
        CGFloat w = self.canvas.bounds.size.width, h = self.canvas.bounds.size.height;
        NSArray *plan = @[@[@"Brush", @(0.1), @(0.2), @(0.9), @(0.25)], @[@"Rainbow", @(0.1), @(0.4), @(0.9), @(0.45)], @[@"Bristle", @(0.1), @(0.6), @(0.9), @(0.7)],
                          @[@"Spray", @(0.2), @(0.8), @(0.8), @(0.85)], @[@"Whirl", @(0.5), @(0.225), @(0.5), @(0.225)], @[@"Circle", @(0.6), @(0.3), @(0.85), @(0.6)]];
        if (getenv("KP3D_DEMO_PLAN")) {      // KP3D_DEMO_PLAN="Tool x0 y0 x1 y1;...": those strokes instead, each dragged in 2 pixel steps
            NSMutableArray *mine = [NSMutableArray array];
            for (NSString *part in [[NSString stringWithUTF8String:getenv("KP3D_DEMO_PLAN")] componentsSeparatedByString:@";"]) {
                NSArray *f = [part componentsSeparatedByString:@" "];
                if ([f count] == 5) [mine addObject:@[f[0], @([f[1] doubleValue]), @([f[2] doubleValue]), @([f[3] doubleValue]), @([f[4] doubleValue])]];
            }
            plan = mine;
        }
        for (NSArray *step in plan) {
            if (getenv("KP3D_DEMO_PLAN")) {
                for (NSInteger i = 0; i < [picker segmentCount]; i++) if ([[picker labelForSegment:i] isEqualToString:step[0]]) { [picker setSelectedSegment:i]; [self toolChanged:picker]; }
                NSPoint p0 = NSMakePoint(w * [step[1] doubleValue], h * (1 - [step[2] doubleValue])), p1 = NSMakePoint(w * [step[3] doubleValue], h * (1 - [step[4] doubleValue]));
                int n = MAX(1, (int)(hypot(p1.x - p0.x, p1.y - p0.y) / 2));
                for (int i = 0; i < n; i++)
                    [self.canvas strokeFrom:NSMakePoint(p0.x + (p1.x - p0.x) * i / n, p0.y + (p1.y - p0.y) * i / n) to:NSMakePoint(p0.x + (p1.x - p0.x) * (i + 1) / n, p0.y + (p1.y - p0.y) * (i + 1) / n)];
                continue;
            }
            if (getenv("KP3D_DEMO_SKIP") && [step[0] isEqualToString:[NSString stringWithUTF8String:getenv("KP3D_DEMO_SKIP")]]) continue;
            for (NSInteger i = 0; i < [picker segmentCount]; i++) if ([[picker labelForSegment:i] isEqualToString:step[0]]) { [picker setSelectedSegment:i]; [self toolChanged:picker]; }
            [self.canvas strokeFrom:NSMakePoint(w * [step[1] doubleValue], h * (1 - [step[2] doubleValue])) to:NSMakePoint(w * [step[3] doubleValue], h * (1 - [step[4] doubleValue]))];
        }
        CGImageRef image = [self.canvas flattenedPictureWithToons:YES anaglyph:NO];
        NSBitmapImageRep *rep = [[[NSBitmapImageRep alloc] initWithCGImage:image] autorelease];
        [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithUTF8String:getenv("KP3D_DEMO")] atomically:YES];
        if (getenv("KP3D_DEMO_TRAY") && self.easel) {     // KP3D_DEMO_TRAY=<MBTN>:<backdrop script>: the console with that tool tray up
            int table = 0, back = 0;
            sscanf(getenv("KP3D_DEMO_TRAY"), "%d:%d", &table, &back);
            NSLog(@"tray %d: %lu buttons", table, (unsigned long)[self.easel showTrayTable:table backdrop:back]);
        }
        NSView *whole = [self.window contentView];       // and the whole window, console art included
        NSBitmapImageRep *shot = [whole bitmapImageRepForCachingDisplayInRect:whole.bounds];
        [whole cacheDisplayInRect:whole.bounds toBitmapImageRep:shot];
        [[shot representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[[NSString stringWithUTF8String:getenv("KP3D_DEMO")] stringByAppendingString:@".window.png"] atomically:YES];
        [NSApp terminate:nil];
    }
    if (getenv("KP3D_UITEST")) [self performSelector:@selector(uiHitTest) withObject:nil afterDelay:6.0];
    if (getenv("KP3D_PLAYTEST")) [self performSelector:@selector(playTest) withObject:nil afterDelay:4.0];
    if (getenv("KP3D_CLICKTEST")) {
        KPCanvasSetModifierFlagsOverride(YES, 0);   // a key held on this machine must not change what the tools paint
        [self performSelector:@selector(clickTest) withObject:nil afterDelay:0.5];
    }
}

// The controls were placed at fixed spots that overlapped and ran off the window. This flows every button, the colour well and the size
// control into rows along the bottom (wrapping at the window width), puts the 81 tools in a scrolling strip above them, and sizes the
// window to the picture plus those rows.
- (void)layoutWindowControls:(NSView *)content canvas:(NSView *)canvas tools:(NSSegmentedControl *)tools label:(NSView *)label width:(CGFloat)W pictureHeight:(CGFloat)pictureHeight
{
    NSMutableArray *flow = [NSMutableArray array];
    for (NSView *v in [[[content subviews] copy] autorelease]) if (v != canvas && v != tools && v != label) [flow addObject:v];
    CGFloat x = 10, y = 30, rowHeight = 30;
    for (NSView *v in flow) {
        CGFloat w = [v isKindOfClass:[NSButton class]] ? MAX(70, ceil([v fittingSize].width) + 8) : v.frame.size.width;
        if (x + w > W - 10) { x = 10; y += rowHeight; }
        [v setFrame:NSMakeRect(x, y, w, 24)];
        x += w + 8;
    }
    CGFloat toolsY = y + rowHeight;
    NSSize fit = [tools fittingSize];
    [tools setFrame:NSMakeRect(0, 0, MAX(fit.width, W), 24)];
    NSScrollView *strip = [[[NSScrollView alloc] initWithFrame:NSMakeRect(10, toolsY, W - 20, 38)] autorelease];
    strip.hasHorizontalScroller = YES;
    strip.hasVerticalScroller = NO;
    strip.drawsBackground = NO;
    strip.documentView = tools;
    [content addSubview:strip];
    CGFloat bottom = toolsY + 42;
    [label setFrame:NSMakeRect(10, 6, W - 20, 20)];
    KPEaselView *easel = self.easel;
    if (easel && !KPDebugUI()) {
        for (NSView *v in flow) [v setHidden:YES];
        [strip setHidden:YES];
        [label setHidden:YES];
        bottom = 0;
        W = 1024;
    }
    if (easel) {
        // the original's console: the picture area of Easel.MHK is where the canvas sits, the rest of the art is its frame and buttons
        [easel setFrame:NSMakeRect((W - 1024) / 2, bottom, 1024, 768)];
        [content addSubview:easel positioned:NSWindowBelow relativeTo:canvas];
        self.canvas.underlay = easel;
        NSRect dr = easel.drawingRect;
        NSSize cs = canvas.frame.size;
        [canvas setFrameOrigin:NSMakePoint(easel.frame.origin.x + dr.origin.x + (dr.size.width - cs.width) / 2, bottom + 768 - dr.origin.y - dr.size.height + (dr.size.height - cs.height) / 2)];
        [self.window setContentSize:NSMakeSize(W, bottom + 768)];
        if (!KPDebugUI()) {
            // the console goes on a black stage that keeps it centred in a larger window or in full screen
            NSView *inner = [[[self.window contentView] retain] autorelease];
            KPStageView *stage = [[[KPStageView alloc] initWithFrame:inner.frame] autorelease];
            [self.window setContentView:stage];
            [inner setFrameOrigin:NSZeroPoint];
            [stage addSubview:inner];
            stage.console = inner;
            [self.window setContentAspectRatio:NSMakeSize(1024, 768)];
        }
        return;
    }
    [canvas setFrameOrigin:NSMakePoint(canvas.frame.origin.x, bottom)];
    [self.window setContentSize:NSMakeSize(W, bottom + pictureHeight)];
}

// KP3D_PLAYTEST=1: with the shipped layout up, puts the first 3D toon on the page and presses Play: the console must go and the page
// must animate (two frames of the play screen 0.5 s apart differ); a press stops it and brings the console back. Prints the result, quits.
- (void)playTest
{
    int bad = 0;
    NSArray *toon = nil;
    for (NSArray *e in [self toonEntries]) if ([e[2] boolValue]) { toon = e; break; }
    if (![self placeToonEntry:toon]) { printf("playtest: no 3D toon placed\n"); bad++; }
    self.easel.messageHandler(243);
    KPStageView *stage = [self.window.contentView isKindOfClass:[KPStageView class]] ? (KPStageView *)self.window.contentView : nil;
    NSView *v = self.pagePlayView;
    if (!stage || !v || !stage.console.hidden || v.superview != stage) { printf("playtest: the play screen is not up over a hidden console\n"); bad++; }
    NSData *(^shot)(void) = ^NSData *{
        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.5]];
        NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
        [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
        return [rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
    };
    NSData *one = v ? shot() : nil, *two = v ? shot() : nil;
    if (getenv("KP3D_PLAYSHOT")) [one writeToFile:[NSString stringWithUTF8String:getenv("KP3D_PLAYSHOT")] atomically:YES];
    if (!one || [one isEqualToData:two]) { printf("playtest: the page does not animate\n"); bad++; }
    [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:NSMakePoint(10, 10) modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1]];
    if (self.pagePlayView || v.superview || stage.console.hidden) { printf("playtest: a press does not bring the console back\n"); bad++; }
    printf("playtest: %d problems\n", bad);
    [NSApp terminate:nil];
}

// KP3D_UITEST=1: with the shipped layout up, sends a real mouse press and release (straight to the window, not the screen) at the centre of
// every console button and prints which view took the press and whether the button's handler ran. Quits afterwards.
- (void)uiHitTest
{
    __block int fired = -1;
    self.easel.messageHandler = ^(int m) { fired = m; };       // only recorded: Save, Print and the rest would open panels
    self.easel.trayHandler = ^(int m) { fired = m; };          // and the tray's buttons
    NSLog(@"uitest: window %@ fullscreen=%d content=%@ easel frame=%@ bounds=%@", NSStringFromRect(self.window.frame), (self.window.styleMask & NSWindowStyleMaskFullScreen) != 0,
          NSStringFromRect([[self.window contentView] frame]), NSStringFromRect(self.easel.frame), NSStringFromRect(self.easel.superview.bounds));
    NSLog(@"uitest: before: key=%d appActive=%d visible=%d firstResponder=%@", [self.window isKeyWindow], [NSApp isActive], [self.window isVisible], NSStringFromClass([[self.window firstResponder] class]));
    if (getenv("KP3D_UITEST_KEY")) { [NSApp activateIgnoringOtherApps:YES]; [self.window makeKeyAndOrderFront:nil]; [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:1]];
        NSLog(@"uitest: after: key=%d appActive=%d", [self.window isKeyWindow], [NSApp isActive]); }
    int bad = 0;
    for (NSNumber *n in [self.easel buttonMessages]) {
        int m = [n intValue];
        NSRect r = [self.easel rectForMessage:m];
        NSPoint spot = NSMakePoint(NSMidX(r), NSMidY(r));       // the spot nearest the centre where this button's art is on top (the centre can be see-through or under another)
        CGFloat best = 1e9;
        int mine = 0, total = 0;
        for (CGFloat y = r.origin.y; y < NSMaxY(r); y += 3)
            for (CGFloat x = r.origin.x; x < NSMaxX(r); x += 3) {
                int there = [self.easel messageAtPoint:NSMakePoint(x, y)];
                total++;
                if (there != m) continue;
                mine++;
                CGFloat d = hypot(x - NSMidX(r), y - NSMidY(r));
                if (d < best) { best = d; spot = NSMakePoint(x, y); }
            }
        if (!mine) {      // the stop square hides under the play triangle until a show runs, and a button with no opaque art (1463, the Slide Show Title plate) has nothing to press
            BOOL covered = NO;
            for (CGFloat y = r.origin.y; y < NSMaxY(r) && !covered; y += 3)
                for (CGFloat x = r.origin.x; x < NSMaxX(r) && !covered; x += 3) covered = [self.easel messageAtPoint:NSMakePoint(x, y)] >= 0;
            if (covered && m != 244) bad++;
            NSLog(@"uitest: message %d (%@) %@", m, NSStringFromRect(r), covered ? @"is covered everywhere by other buttons" : @"has no opaque art");
            continue;
        }
        if (mine * 4 < total) NSLog(@"uitest: message %d (%@) is on top in only %d of %d spots of its rectangle", m, NSStringFromRect(r), mine, total);
        NSPoint centre = [self.easel convertPoint:spot toView:nil];
        NSView *hit = [[self.window contentView] hitTest:[[[self.window contentView] superview] ?: [self.window contentView] convertPoint:centre fromView:nil]];
        fired = -1;
        for (NSEventType t = NSEventTypeLeftMouseDown; ; t = NSEventTypeLeftMouseUp) {
            NSEvent *e = [NSEvent mouseEventWithType:t location:centre modifierFlags:0 timestamp:[NSProcessInfo processInfo].systemUptime windowNumber:[self.window windowNumber] context:nil eventNumber:0 clickCount:1 pressure:1];
            if (getenv("KP3D_UITEST_DIRECT")) { if (t == NSEventTypeLeftMouseDown) [hit mouseDown:e]; else [hit mouseUp:e]; }
            else [NSApp sendEvent:e];
            if (t == NSEventTypeLeftMouseUp) break;
        }
        BOOL ok = fired >= 0 && [[self.easel buttonMessages] containsObject:@(fired)];
        if (ok && fired != m) NSLog(@"uitest: message %d: its art is under button %d there", m, fired);
        if (!ok) { bad++; NSLog(@"uitest: message %d at %@ not delivered (hit view %@, fired %d)", m, NSStringFromPoint(centre), NSStringFromClass([hit class]), fired); }
    }
    for (int k = 1; k <= 3; k++) {      // presses on the page must reach the canvas, not the console behind it
        NSPoint p = [self.canvas convertPoint:NSMakePoint(NSMidX(self.canvas.bounds) * k / 2, NSMidY(self.canvas.bounds)) toView:nil];
        NSView *hit = [[self.window contentView] hitTest:[[[self.window contentView] superview] ?: [self.window contentView] convertPoint:p fromView:nil]];
        if (hit != self.canvas) { bad++; NSLog(@"uitest: a press on the page at %@ goes to %@, not the canvas", NSStringFromPoint(p), NSStringFromClass([hit class])); }
    }
    [self showColorPicker:nil];
    [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:1.5]];
    if (getenv("KP3D_UITEST_PNGS")) { NSString *dir = [NSString stringWithUTF8String:getenv("KP3D_UITEST_PNGS")];
      NSView *pv = self.colorPickerView ?: [self.colorPickerWindow contentView]; NSBitmapImageRep *rep = [pv bitmapImageRepForCachingDisplayInRect:pv.bounds]; [pv cacheDisplayInRect:pv.bounds toBitmapImageRep:rep];
      [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[dir stringByAppendingPathComponent:@"picker.png"] atomically:YES];
      NSView *cv = [self.window contentView]; NSBitmapImageRep *r2 = [cv bitmapImageRepForCachingDisplayInRect:cv.bounds]; [cv cacheDisplayInRect:cv.bounds toBitmapImageRep:r2];
      [[r2 representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[dir stringByAppendingPathComponent:@"main.png"] atomically:YES]; }
    BOOL inside = [KPDialogStage() showsDialog:self.colorPickerView];      // the splat is in the main window, not a window of its own
    if (!inside && ![self.colorPickerWindow isVisible]) { bad++; NSLog(@"uitest: the colour picker did not come up"); }
    NSLog(@"uitest: colour picker inside the window=%d, own window visible=%d", inside, [self.colorPickerWindow isVisible]);
    NSLog(@"uitest: %lu buttons, %d not delivered", (unsigned long)[[self.easel buttonMessages] count], bad);
    [NSApp terminate:nil];
}

// KP3D_CLICKTEST=1: presses every button and every tool of the window, draws with each tool and
// prints what happened, then quits. The exit status is the number of problems.
- (void)clickTest
{
    int problems = 0;
    setenv("KP3D_NOMIC", "1", 1);   // the voice brushes would ask for the microphone
#define EXPECT(c) do { BOOL ok_ = (c); printf("%s %s\n", ok_ ? "ok  " : "FAIL", #c); problems += !ok_; } while (0)
    NSView *content = [self.window contentView];
    NSSegmentedControl *tools = nil;
    NSMutableDictionary *buttons = [NSMutableDictionary dictionary];
    NSMutableArray *everyView = [NSMutableArray arrayWithObject:content];
    for (NSUInteger i = 0; i < [everyView count]; i++) [everyView addObjectsFromArray:[everyView[i] subviews]];
    for (NSView *v in everyView) {
        if ([v isKindOfClass:[NSSegmentedControl class]] && v != self.sizeControl) tools = (NSSegmentedControl *)v;
        if ([v isKindOfClass:[NSButton class]]) [buttons setObject:v forKey:[(NSButton *)v title]];
    }
    EXPECT(tools != nil && [tools segmentCount] == 81);
    for (NSInteger i = 0; i < (NSInteger)[tools segmentCount]; i++) {
        [self.canvas clear];
        [tools setSelectedSegment:i];
        [self toolChanged:tools];
        if (self.canvas.tool == KPToolStamp)
            [(NSButton *)buttons[@"Sticker"] performClick:nil];
        [self.canvas setTool:KPToolBrush];
        [self.canvas setBrushSize:12];
        [self.canvas strokeFrom:NSMakePoint(40, 60) to:NSMakePoint(160, 60)];
        [self.canvas setTool:(KPTool)i];
        [self.canvas strokeFrom:NSMakePoint(100, 60) to:NSMakePoint(130, 60)];
        [self.canvas strokeFrom:NSMakePoint(100, 60) to:NSMakePoint(100, 60)];
        NSColor *c = [self.canvas paintColorAtPoint:NSMakePoint(100, 60)];
        printf("tool %ld %s: colour at stroke %.2f %.2f %.2f a=%.2f\n", (long)i, [[tools labelForSegment:i] UTF8String], c.redComponent, c.greenComponent, c.blueComponent, c.alphaComponent);
        // The eraser takes the stroke away again; every other tool leaves paint.
        // The eraser takes the stroke away; the flips move it to the other side of the canvas; every other
        // tool leaves paint where it was.
        if (i == KPToolEraser)
            EXPECT(c.alphaComponent == 0);
        else if (i == KPToolFlip || i == KPToolFlipV) {
            NSColor *mirrored = [self.canvas paintColorAtPoint:i == KPToolFlip ? NSMakePoint(self.canvas.bounds.size.width - 100, 60) : NSMakePoint(100, self.canvas.bounds.size.height - 60)];
            EXPECT(c.alphaComponent == 0 || mirrored.alphaComponent > 0);
            EXPECT(mirrored.alphaComponent > 0);
        } else
            EXPECT(c.alphaComponent > 0);
    }
    for (NSString *title in @[@"Template", @"Next stamp", @"Custom brush", @"Voice brush", @"Touchless", @"Texture", @"Gradient", @"Pattern", @"Sticker", @"3D toon", @"Play toon", @"Play toon", @"Toon list", @"Sticker list", @"Stamp list", @"Toon panel", @"Sticker panel", @"Stamp panel", @"Stamp set", @"Movie", @"Play sound", @"Clear"]) {
        NSButton *b = buttons[title];
        EXPECT(b != nil);
        [b performClick:nil];
        if ([title isEqualToString:@"Sticker"] || [title isEqualToString:@"3D toon"])
            EXPECT(self.canvas.tool == KPToolStamp);
        if ([title isEqualToString:@"Play toon"]) {
            EXPECT([self.toonWindow isVisible] && [self.toonView frameCount] > 1);
            size_t before = [self.toonView currentFrame];
            [self.toonView advance];
            EXPECT([self.toonView currentFrame] != before);
            printf("toon window: %s, %zu frames\n", [[self.toonWindow title] UTF8String], [self.toonView frameCount]);
            if (self.easel.messageHandler && ![[self.toonWindow title] containsString:@"(3D)"]) {      // the firehose washes the playing 2D toon off with the page
                self.easel.messageHandler(266);
                for (int k = 0; k < 40 && [self.toonWindow isVisible]; k++) [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.1]];
                EXPECT(![self.toonWindow isVisible]);
                printf("firehose: toon window %s\n", [self.toonWindow isVisible] ? "still up" : "closed");
                [self playToonEntry:self.lastToonEntry];
            }
        }
        if ([title isEqualToString:@"Toon list"]) {
            // the toon list: the 2D tab lists regular toons, the 3D tab the 3D ones, each remembers its own selection, a double click plays
            EXPECT([self.pickerWindow isVisible] && [self.pickerTable numberOfRows] > 0);
            NSInteger regular = [self.pickerTable numberOfRows];
            [self.pickerTable selectRowIndexes:[NSIndexSet indexSetWithIndex:(NSUInteger)MIN(regular - 1, (NSInteger)1)] byExtendingSelection:NO];
            NSInteger remembered = [self.pickerTable selectedRow];
            EXPECT([self.pickerTabs isHidden] == ![self hasThreeDToons]);      // 3X: one list, no 3D tab
            if ([self hasThreeDToons]) {
                [self.pickerTabs setSelectedSegment:1];
                [self pickerTabChanged:nil];
                EXPECT([self.pickerTable numberOfRows] > 0 && [self.pickerTable selectedRow] == 0);
                [self.pickerTabs setSelectedSegment:0];
                [self pickerTabChanged:nil];
            }
            EXPECT([self.pickerTable selectedRow] == remembered && [self.pickerTable numberOfRows] == regular);
            [self pickerPlay:nil];
            EXPECT([self.toonWindow isVisible] && [self.toonView frameCount] > 1);
            printf("toon list: %ld toons, played %s\n", (long)regular, [[self.toonWindow title] UTF8String]);
            [self.pickerWindow orderOut:nil];
        }
        if ([title isEqualToString:@"Sticker list"]) {
            // the sticker list: stickers on the first tab, the flag libraries on the second, a double click makes the sticker the stamp
            EXPECT([self.pickerWindow isVisible] && self.pickerStickers && [self.pickerTable numberOfRows] > 0);
            NSInteger plain = [self.pickerTable numberOfRows];
            [self.pickerTabs setSelectedSegment:1];
            [self pickerTabChanged:nil];
            NSInteger flags = [self.pickerTable numberOfRows];
            EXPECT(flags > 0 && [[self tableView:self.pickerTable objectValueForTableColumn:nil row:0] hasPrefix:@"Flags"]);
            [self.pickerTabs setSelectedSegment:0];
            [self pickerTabChanged:nil];
            self.canvas.tool = KPToolPencil;
            [self pickerPlay:nil];
            EXPECT(self.canvas.tool == KPToolStamp);
            printf("sticker list: %ld stickers, %ld flags\n", (long)plain, (long)flags);
            [self.pickerWindow orderOut:nil];
        }
        if ([title isEqualToString:@"Stamp list"]) {
            // the stamp list: one list of the stamp pictures, no tabs; a double click makes the picture the stamp
            EXPECT([self.pickerWindow isVisible] && self.pickerStamps && [self.pickerTabs isHidden] && [self.pickerTable numberOfRows] > 0);
            self.canvas.tool = KPToolPencil;
            [self.pickerTable selectRowIndexes:[NSIndexSet indexSetWithIndex:1] byExtendingSelection:NO];
            [self pickerPlay:nil];
            EXPECT([self useStampEntry:[[self stampEntries] firstObject]]);   // the first picture decodes into a stamp
            printf("stamp list: %ld stamps\n", (long)[self.pickerTable numberOfRows]);
            self.pickerStamps = NO;
            [self.pickerWindow orderOut:nil];
        }
        if ([title isEqualToString:@"Toon panel"]) {
            // the toon panel on the shell's QDEvent queue: a press on a row selects it, a second press chooses it and plays the toon,
            // a press on the second tab shows the 3D toons, and the panel's pixels are drawn
            EXPECT([self.panelWindow isVisible] && self.panelView.panel->list->tab == 0);
            QDEventRecord ev;
            QDFlushEvents(QDEveryEvent, 0);
            QDPoint row0 = {(int16_t)(40 + self.panelView.panel->topOffset + 4), (int16_t)(40 + 20)};
            QDPostEvent(QDMouseDown, 0, row0, 0, 100);
            QDPostEvent(QDMouseDown, 0, row0, 0, 110);
            EXPECT([self.panelView drainEvents] == 2);
            EXPECT(![[self.toonWindow title] length] || [self.toonWindow isVisible]);
            EXPECT([self.toonView frameCount] > 1);
            BOOL threeD = [self hasThreeDToons];
            EXPECT(self.panelView.hasHandles == (threeD && self.panelView.hasChrome));      // 3X: the toons' one list, without the two tabs' handles
            NSUInteger placed = self.canvas.threeDObjectCount;
            if (threeD) {
            QDPoint tab1 = KPTabPoint(self.panelView.panel, 1);
            QDPostEvent(QDMouseDown, 0, tab1, 0, 300);
            EXPECT([self.panelView drainEvents] == 1 && self.panelView.panel->list->tab == 1);
            if (self.panelView.hasHandles)   // the handles are RButtons: the chosen tab is locked, the other let go
                EXPECT([self.panelView handleState:1] == 3 && [self.panelView handleState:0] == 0);
            QDPoint nowhere = {0, 0};
            QDPostEvent(QDKeyDown, 31, nowhere, 0, 400);
            EXPECT([self.panelView drainEvents] == 1);
            QDPostEvent(QDKeyDown, 13, nowhere, 0, 500);
            EXPECT([self.panelView drainEvents] == 1 && [[self.toonWindow title] containsString:@"(3D)"]);
            // Place toon puts the 3D toon just played on the page as an object, with all its frames, at the centre of the picture
            [self placeToon:nil];
            EXPECT(self.canvas.threeDObjectCount == placed + 1 && [self.canvas threeDObjectFrameCountAtIndex:placed] > 1);
            EXPECT([self.canvas threeDObjectPointAtIndex:placed].x > 100);
            // the 3D Animations tray: a press picks a toon without placing it; dragged and let go over the page it is placed there, and a press
            // on it (no grab hand, no Command) drags it while that tray is up
            if (self.easel) {
                [self showAnimationsTab:YES];
                if ([self.trayEntries count]) {
                    NSUInteger had = self.canvas.threeDObjectCount;
                    [self chooseTrayEntry:0];
                    EXPECT(self.canvas.threeDObjectCount == had);
                    NSPoint view = NSMakePoint(NSMidX(self.canvas.bounds) - 100, NSMidY(self.canvas.bounds) + 60);
                    NSPoint win = [self.canvas convertPoint:view toView:nil];
                    [self dragTrayItem:0 to:win dropped:NO];
                    [self dragTrayItem:0 to:win dropped:YES];
                    EXPECT(self.canvas.threeDObjectCount == had + 1);
                    NSPoint want = [self.canvas threeDPointForViewPoint:view], got = [self.canvas threeDObjectPointAtIndex:had];
                    EXPECT(fabs(got.x - want.x) < 1 && fabs(got.y - want.y) < 1);
                    NSInteger hit = [self.canvas threeDObjectIndexAtPoint:got];
                    if (hit == (NSInteger)had) {
                        NSPoint to = [self.canvas convertPoint:NSMakePoint(view.x + 50, view.y - 30) toView:nil];
                        NSEvent *down = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:win modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        NSEvent *drag = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDragged location:to modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        NSEvent *up = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:to modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
                        [self.canvas mouseDown:down]; [self.canvas mouseDragged:drag]; [self.canvas mouseUp:up];
                        NSPoint moved = [self.canvas threeDObjectPointAtIndex:had], wantMoved = [self.canvas threeDPointForViewPoint:NSMakePoint(view.x + 50, view.y - 30)];
                        EXPECT(fabs(moved.x - wantMoved.x) < 1 && fabs(moved.y - wantMoved.y) < 1 && self.canvas.threeDObjectCount == had + 1);
                    } else printf("toon drag: the toon's middle pixel is clear, move not checked\n");
                    [self.canvas undo]; [self.canvas undo];      // the move and the placing
                }
                [self dropTrayBrowser];
            }
            }
            else if (self.easel) {      // 3X: the Animations tray is the regular toons' list alone
                [self showAnimationsTab:YES];
                EXPECT(self.trayBrowserKind == 8 && [self.trayEntries count] > 0 && NSIsEmptyRect([self.easel rectForMessage:302]));
                {   // a 2D toon dragged off the tray and let go over the page is placed there (transparent, a page object that can be dragged), not played in a window
                    NSUInteger had = self.canvas.threeDObjectCount;
                    NSPoint view = NSMakePoint(NSMidX(self.canvas.bounds) - 100, NSMidY(self.canvas.bounds) + 60);
                    NSPoint win = [self.canvas convertPoint:view toView:nil];
                    [self dragTrayItem:0 to:win dropped:NO];
                    [self dragTrayItem:0 to:win dropped:YES];
                    EXPECT(self.canvas.threeDObjectCount == had + 1 && [self.canvas threeDObjectFrameCountAtIndex:had] > 1);
                    EXPECT(self.canvas.toonsMovableHandler && self.canvas.toonsMovableHandler());
                    [self.canvas undo];
                }
                {   // a background dragged off its tray and let go over the page becomes the page's background; a drag off the page changes nothing
                    [self showTrayBrowserKind:0];
                    EXPECT(self.trayBrowserKind == 0 && [self.trayEntries count] > 0 && self.easel.optionActsOnRelease);
                    self.canvas.backgroundImage = nil;
                    NSPoint away = NSMakePoint(5, 5);
                    [self dragTrayItem:0 to:away dropped:NO];
                    [self dragTrayItem:0 to:away dropped:YES];
                    EXPECT(self.canvas.backgroundImage == nil);
                    NSPoint win = [self.canvas convertPoint:NSMakePoint(NSMidX(self.canvas.bounds), NSMidY(self.canvas.bounds)) toView:nil];
                    [self dragTrayItem:0 to:win dropped:NO];
                    [self dragTrayItem:0 to:win dropped:YES];
                    EXPECT(self.canvas.backgroundImage != nil);
                    self.canvas.backgroundImage = nil;
                }
                [self dropTrayBrowser];
            }
            // Add Page to Slide Show takes the page as it is, with the placed toon; two pages make a two slide show
            [self addSlide:nil];
            int16_t blip[400];
            for (int i = 0; i < 400; i++) blip[i] = (int16_t)(6000 * sin(i * 0.2));
            [self.canvas addSoundSamples:blip count:400 rate:8000];                        // a sound on the page goes with the slide added next
            [self addSlide:nil];
            EXPECT(self.slideShow.count == 2 && [self.slideShow secondsAtIndex:1] == 3 && [self.slideShow pageAtIndex:0] != NULL);
            EXPECT(![self.slideShow hasSoundAtIndex:0] && [self.slideShow hasSoundAtIndex:1] && [self.slideShow soundRateAtIndex:1] == 44100);
            self.slideView = nil;
            {   // Remove Last Sound takes the page's newest sound off (undo brings it back)
                NSUInteger sounds = self.canvas.soundObjectCount;
                [self removeLastSound:nil];
                EXPECT(sounds >= 1 && self.canvas.soundObjectCount == sounds - 1 && [self.canvas undo] && self.canvas.soundObjectCount == sounds);
            }
            [self.sizeControl setSelectedSegment:2];                                      // Large: brush size 24; Medium puts it back
            [self chooseToolSize:self.sizeControl];
            EXPECT(self.canvas.brushSize == 24);
            [self.sizeControl setSelectedSegment:1];
            [self chooseToolSize:self.sizeControl];
            EXPECT(self.canvas.brushSize == 12);
            // The slide list shows the two slides; selecting and opening one puts its page back as the canvas painting (and can be undone)
            [self showSlideList:nil];
            EXPECT([self.slideListWindow isVisible] && [self.slideListView slideAtPoint:NSMakePoint(15, 15)] == 0);
            EXPECT([self.slideListView slideAtPoint:NSMakePoint(15 + 106, 15)] == 1 && [self.slideListView slideAtPoint:NSMakePoint(5, 5)] == -1);
            EXPECT([self.slideListView dropIndexForPoint:NSMakePoint(2000, 15)] == 2);
            [self.slideListView setSelectedIndex:1];
            self.slideListView.openHandler(1);
            EXPECT(self.canvas.threeDObjectCount == 0 && [self.canvas canUndo]);
            [self.canvas undo];
            EXPECT(self.canvas.threeDObjectCount == placed + (threeD ? 1 : 0));
            [self addSlide:nil];                                    // an open list takes the new slide in
            EXPECT(self.slideShow.count == 3 && [self.slideListView contentSize].width > 3 * 106);
            [self.slideListView setSelectedIndex:1];                // Replace Selected Slide keeps the time and takes the page's sound
            [self.slideShow setSeconds:7 atIndex:1];
            CGImageRef before = [self.slideShow pageAtIndex:1];
            [self replaceSlide:nil];
            EXPECT(self.slideShow.count == 3 && [self.slideShow secondsAtIndex:1] == 7 && [self.slideShow pageAtIndex:1] != before && [self.slideShow hasSoundAtIndex:1]);
            [self.slideListView setSelectedIndex:1];
            [self.slideListView keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"+" charactersIgnoringModifiers:@"+" isARepeat:NO keyCode:24]];
            EXPECT([self.slideShow secondsAtIndex:1] == 7.5);
            [self.slideListView keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"-" charactersIgnoringModifiers:@"-" isARepeat:NO keyCode:27]];
            EXPECT([self.slideShow secondsAtIndex:1] == 7);
            [self.slideListView keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"d" charactersIgnoringModifiers:@"d" isARepeat:NO keyCode:2]];
            EXPECT(self.slideShow.count == 4 && self.slideListView.selectedIndex == 2 && [self.slideShow secondsAtIndex:2] == 7 && [self.slideShow hasSoundAtIndex:2]);
            [self.slideListView keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"\x7f" charactersIgnoringModifiers:@"\x7f" isARepeat:NO keyCode:51]];
            EXPECT(self.slideShow.count == 3);
            [self.slideListView setSelectedIndex:2];
            [self.slideListView keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"\x7f" charactersIgnoringModifiers:@"\x7f" isARepeat:NO keyCode:51]];
            EXPECT(self.slideShow.count == 2 && self.slideListView.selectedIndex == 1);
            [self.slideListWindow close];
            // a slide holder's Load Picture icon: a picture file joins the end of the show, or takes a slide's place keeping its time
            NSString *loadPath = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d-load-test.png"];
            NSBitmapImageRep *loadRep = [[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:NULL pixelsWide:64 pixelsHigh:48 bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:0 bitsPerPixel:0] autorelease];
            [[loadRep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:loadPath atomically:YES];
            EXPECT([self loadPictureAtPath:loadPath intoSlide:2] && self.slideShow.count == 3);
            CGImageRef replaced = [self.slideShow pageAtIndex:1];
            EXPECT([self loadPictureAtPath:loadPath intoSlide:1] && self.slideShow.count == 3 && [self.slideShow secondsAtIndex:1] == 7 && [self.slideShow pageAtIndex:1] != replaced);
            EXPECT(![self loadPictureAtPath:@"/nonexistent.png" intoSlide:0]);
            // an empty holder past the next: the holders between are blank slides, empty on the console and skipped in play
            EXPECT([self loadPictureAtPath:loadPath intoSlide:6] && self.slideShow.count == 7 && [self.slideShow isBlankAtIndex:3] && [self.slideShow isBlankAtIndex:5] && ![self.slideShow isBlankAtIndex:6]);
            EXPECT(!self.lightboard || ([self.lightboard slideAtPoint:NSMakePoint(NSMidX([self.lightboard rectForSlide:4]), NSMidY([self.lightboard rectForSlide:4]))] == -1 && self.lightboard.selectedIndex == 6));
            EXPECT([[self.slideShow slideShowWithoutBlanks] count] == 4);
            EXPECT([self loadPictureAtPath:loadPath intoSlide:4] && ![self.slideShow isBlankAtIndex:4] && [self.slideShow isBlankAtIndex:3] && self.slideShow.count == 7);
            [self.slideShow removePageAtIndex:6];
            EXPECT(self.slideShow.count == 5);
            [self.slideShow removePageAtIndex:4];
            EXPECT(self.slideShow.count == 3);      // the blank before it went with it
            [self.slideShow removePageAtIndex:2];
            [[NSFileManager defaultManager] removeItemAtPath:loadPath error:NULL];
            // a tool well picks its tool
            [self selectToolNamed:@"Eraser"];
            EXPECT(self.canvas.tool == KPToolEraser);
            // Play Slide Show opens the player on the show; time passing moves it on, and running past the end closes the window
            [self playSlideShow:nil];
            EXPECT([self.slideWindow isVisible] && self.slideView.currentIndex == 0 && self.slideView.transition == KPTransitionFade);
            NSMenuItem *wipe = [[[NSMenuItem alloc] init] autorelease];                  // choosing a transition from the menu sets what the next play uses
            [wipe setTag:KPTransitionWipeRight];
            [self chooseSlideTransition:wipe];
            [self playSlideShow:nil];
            EXPECT(self.slideView.transition == KPTransitionWipeRight && self.slideView.transitionSeconds == 1.0);
            self.slideTransition = [KPPreferences integerForTag:KPPrefTransition];
            [self playSlideShow:nil];
            [self.slideView stop];
            [self.slideView tickBy:3.5];
            EXPECT(self.slideView.currentIndex == 1);
            [self.slideView tickBy:10];
            EXPECT(self.slideView.finished && ![self.slideWindow isVisible]);
            {   // the canvas's mouse handlers driven with real NSEvents (window sendEvent: does not dispatch for a window that is not frontmost)
                [self.canvas clear];
                self.canvas.movieToolIndex = 0;       // the click test left a movie tool chosen; its press only plays an animation
                [self.canvas setTool:KPToolBrush];
                [self.canvas setBrushSize:6];
                [self.canvas setColor:[NSColor redColor]];
                NSRect cb = [self.canvas convertRect:[self.canvas bounds] toView:nil];
                NSPoint a = NSMakePoint(NSMinX(cb) + 60, NSMinY(cb) + 80), b = NSMakePoint(NSMinX(cb) + 200, NSMinY(cb) + 80);
                NSInteger win = [self.window windowNumber];
                [self.canvas mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:a modifierFlags:0 timestamp:0 windowNumber:win context:nil eventNumber:1 clickCount:1 pressure:1]];
                for (int i = 1; i <= 10; i++)
                    [self.canvas mouseDragged:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDragged location:NSMakePoint(a.x + (b.x - a.x) * i / 10, a.y) modifierFlags:0 timestamp:0 windowNumber:win context:nil eventNumber:1 clickCount:1 pressure:1]];
                [self.canvas mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:b modifierFlags:0 timestamp:0 windowNumber:win context:nil eventNumber:1 clickCount:1 pressure:0]];
                NSPoint mid = [self.canvas convertPoint:NSMakePoint((a.x + b.x) / 2, a.y) fromView:nil];
                NSColor *painted = [self.canvas paintColorAtPoint:mid];
                printf("mouse path: canvas point %.0f,%.0f colour %.2f %.2f %.2f a=%.2f tool=%d window=%ld first responder canvas=%d hit=%d\n", mid.x, mid.y, painted.redComponent, painted.greenComponent, painted.blueComponent, painted.alphaComponent, (int)self.canvas.tool, (long)win, [self.window firstResponder] == self.canvas, [[self.window contentView] hitTest:[[self.window contentView] convertPoint:a fromView:nil]] == self.canvas);
                EXPECT([painted alphaComponent] > 0.5 && [painted redComponent] > 0.7 && [painted blueComponent] < 0.4);   // a drag with the mouse leaves a red line
            }
            {   // Add to iTunes: the AppleScript it sends compiles (running it needs the Music app and a library)
                NSAppleScript *script = [[[NSAppleScript alloc] initWithSource:@"tell application \"Music\" to add POSIX file \"/tmp/none.mov\""] autorelease];
                NSDictionary *err = nil;
                EXPECT([script compileAndReturnError:&err]);
            }
            {   // the File menu's save and open actions through the chooser: the real panels are modal, the chooser stands in for the user's pick
                NSString *tmp = [NSTemporaryDirectory() stringByAppendingPathComponent:[NSString stringWithFormat:@"kp-menu-%d", getpid()]];
                [[NSFileManager defaultManager] createDirectoryAtPath:tmp withIntermediateDirectories:YES attributes:nil error:NULL];
                QDNavSetChooser(KPTestChooser);
                gChosenPath[0] = 0;
                int calls = gChooserCalls;
                [self saveSlideShow:nil];                                                   // cancelled: nothing is written
                EXPECT(gChooserCalls == calls + 1 && [[[NSFileManager defaultManager] contentsOfDirectoryAtPath:tmp error:NULL] count] == 0);
                NSString *ksd = [tmp stringByAppendingPathComponent:@"show.ksd"];
                strcpy(gChosenPath, [ksd fileSystemRepresentation]);
                [self saveSlideShow:nil];
                EXPECT([[NSFileManager defaultManager] fileExistsAtPath:ksd]);
                NSUInteger shown = self.slideShow.count;
                self.slideShow = [[[KPSlideShow alloc] init] autorelease];
                [self openSlideShow:nil];
                EXPECT(self.slideShow.count == shown);
                NSString *xml = [tmp stringByAppendingPathComponent:@"show.xml"];
                strcpy(gChosenPath, [xml fileSystemRepresentation]);
                [self exportSlideRegistry:nil];
                EXPECT([[NSFileManager defaultManager] fileExistsAtPath:xml]);
                self.slideShow = [[[KPSlideShow alloc] init] autorelease];
                [self importSlideRegistry:nil];
                EXPECT(self.slideShow.count == shown);
                NSString *kpx = [tmp stringByAppendingPathComponent:@"pic.kpx"], *png = [tmp stringByAppendingPathComponent:@"pic.png"];
                strcpy(gChosenPath, [kpx fileSystemRepresentation]);
                [self savePicture:nil];
                strcpy(gChosenPath, [png fileSystemRepresentation]);
                [self savePicture:nil];
                EXPECT([[NSFileManager defaultManager] fileExistsAtPath:kpx] && [[NSFileManager defaultManager] fileExistsAtPath:png]);
                [self.canvas clear];
                strcpy(gChosenPath, [kpx fileSystemRepresentation]);
                [self openPicture:nil];
                strcpy(gChosenPath, [png fileSystemRepresentation]);
                [self openPicture:nil];
                QDNavSetChooser(NULL);
                // the real panels: a timer in the common run loop modes (which include the modal one) looks at the panel that is up and cancels it
                for (int put = 0; put < 2; put++) {
                    __block NSString *seenTitle = nil;
                    __block BOOL seenPanel = NO;
                    NSTimer *timer = [NSTimer timerWithTimeInterval:0.3 repeats:NO block:^(NSTimer *t) {
                        NSWindow *modal = [NSApp modalWindow];
                        seenPanel = [modal isKindOfClass:[NSSavePanel class]];
                        seenTitle = [[modal title] copy];
                        [(NSSavePanel *)modal cancel:nil];
                    }];
                    [[NSRunLoop currentRunLoop] addTimer:timer forMode:NSRunLoopCommonModes];
                    NSUInteger textCount = self.canvas.textObjectCount;
                    if (put) [self savePicture:nil]; else [self openPicture:nil];
                    EXPECT(seenPanel && [seenTitle isEqualToString:put ? @"Save Picture" : @"Open Picture"]);       // the panel came up with the action's title, and Cancel changed nothing
                    EXPECT(self.canvas.textObjectCount == textCount);
                    [seenTitle release];
                }
                [[NSFileManager defaultManager] removeItemAtPath:tmp error:NULL];
            }
            NSBitmapImageRep *rep = [self.panelView bitmapImageRepForCachingDisplayInRect:[self.panelView bounds]];
            [self.panelView cacheDisplayInRect:[self.panelView bounds] toBitmapImageRep:rep];
            int dark = 0;
            for (NSInteger y = 0; y < [rep pixelsHigh]; y++) for (NSInteger x = 0; x < [rep pixelsWide]; x++) dark += [[rep colorAtX:x y:y] brightnessComponent] < 0.3;
            EXPECT(dark > 500);
            // the tab strip is the original's art (tSCR 18289, 18290, 18315 of Tp.MHK) when the app has it
            NSString *tp = KPResourcePath([[NSBundle mainBundle] resourcePath], @"en.lproj/Data/Tools/Tp.MHK");
            if ([[NSFileManager defaultManager] fileExistsAtPath:tp])
                EXPECT(self.panelView.hasChrome && (![self hasThreeDToons] || (self.panelView.hasHandles && self.panelView.panel->handleWidth == 42 && self.panelView.panel->topOffset == 0)));
            if (getenv("KP3D_PANEL_PNG"))
                [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithUTF8String:getenv("KP3D_PANEL_PNG")] atomically:YES];
            printf("toon panel: %d dark pixels, tab %d, played %s\n", dark, self.panelView.panel->list->tab, [[self.toonWindow title] UTF8String]);
            (void)ev;
            [self.panelWindow orderOut:nil];
        }
        if ([title isEqualToString:@"Sticker panel"]) {
            // the sticker panel: a double press on a row makes the sticker the stamp, the second tab lists the flags
            EXPECT([self.panelWindow isVisible] && self.panelKind == 1);
            QDFlushEvents(QDEveryEvent, 0);
            self.canvas.tool = KPToolPencil;
            QDPoint row0 = {(int16_t)(40 + self.panelView.panel->topOffset + 4), (int16_t)(40 + 20)};
            QDPostEvent(QDMouseDown, 0, row0, 0, 100);
            QDPostEvent(QDMouseDown, 0, row0, 0, 110);
            EXPECT([self.panelView drainEvents] == 2 && self.canvas.tool == KPToolStamp);
            QDPoint tab1 = KPTabPoint(self.panelView.panel, 1);
            QDPostEvent(QDMouseDown, 0, tab1, 0, 300);
            EXPECT([self.panelView drainEvents] == 1 && self.panelView.panel->list->tab == 1);
            EXPECT(RLibraryPanelRowCount(self.panelView.panel) > 100);
            int flagItem = RLibraryPanelItemAtRow(self.panelView.panel, 0);
            EXPECT(flagItem >= 0 && self.panelList->items[flagItem].category == 1 && strncmp(self.panelList->items[flagItem].name, "Flags", 5) == 0);
            printf("sticker panel: %d flags\n", RLibraryPanelRowCount(self.panelView.panel));
            [self.panelWindow orderOut:nil];
        }
        if ([title isEqualToString:@"Stamp set"]) {
            // the stamp sets: each Stamps/*.klb is a set that remembers its own stamp; the button shows the next set
            NSArray *sets = [self stampSetEntries];
            EXPECT(self.stampSets && self.stampSets->count == (int)[sets count]);
            if ([sets count] > 1) {
                EXPECT(self.stampSets->current == 1 % (int)[sets count] && self.stampSets->selection[1] == 0);
                [self nextStampSet:nil];
                EXPECT(self.stampSets->current == 2 % (int)[sets count]);
                [self nextStampSet:nil];
                self.stampSets->current = (int)[sets count] - 1;   // back round to set 0 and its remembered stamp
                [self nextStampSet:nil];
                EXPECT(self.stampSets->current == 0 && self.stampSets->selection[0] == 0);
            }
            printf("stamp sets: %d\n", self.stampSets ? self.stampSets->count : 0);
        }
        if ([title isEqualToString:@"Stamp panel"]) {
            // one tab per stamp set (Stamps/*.klb): the tabs' rows add up to all the pictures, a press on a tab shows that set
            RLibraryPanel *panel = self.panelView.panel;
            EXPECT([self.panelWindow isVisible] && self.panelKind == 2 && panel->tabCount == (int)[[self stampSetEntries] count] && panel->tabCount > 2);
            if (getenv("KP3D_STAMPPANEL_PNG")) {
                NSBitmapImageRep *srep = [self.panelView bitmapImageRepForCachingDisplayInRect:[self.panelView bounds]];
                [self.panelView cacheDisplayInRect:[self.panelView bounds] toBitmapImageRep:srep];
                [[srep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithUTF8String:getenv("KP3D_STAMPPANEL_PNG")] atomically:YES];
            }
            int total = 0;
            for (int t = 0; t < panel->tabCount; t++) {
                RLibraryListSelectTab(self.panelList, t);
                EXPECT(RLibraryPanelRowCount(panel) > 0);   // every set shows its pictures
                total += RLibraryPanelRowCount(panel);
            }
            RLibraryListSelectTab(self.panelList, 0);
            RLibraryPanelRefresh(panel);
            EXPECT(total == (int)[[self stampEntries] count]);
            QDFlushEvents(QDEveryEvent, 0);
            QDPoint tab2 = KPTabPoint(panel, 2);
            QDPostEvent(QDMouseDown, 0, tab2, 0, 50);
            EXPECT([self.panelView drainEvents] == 1 && self.panelList->tab == 2 && RLibraryPanelRowCount(panel) > 0);
            QDPoint tab0 = KPTabPoint(panel, 0);
            QDPostEvent(QDMouseDown, 0, tab0, 0, 60);
            EXPECT([self.panelView drainEvents] == 1 && self.panelList->tab == 0);
            QDFlushEvents(QDEveryEvent, 0);
            QDPoint row1 = {(int16_t)(40 + 24 + 16 + 4), (int16_t)(40 + 20)};
            QDPostEvent(QDMouseDown, 0, row1, 0, 100);
            QDPostEvent(QDMouseDown, 0, row1, 0, 110);
            EXPECT([self.panelView drainEvents] == 2);
            printf("stamp panel: %d stamps\n", RLibraryPanelRowCount(self.panelView.panel));
            [self.panelWindow orderOut:nil];
        }
        if ([title isEqualToString:@"Movie"] && [KPLibraryNames(@"Movies") count]) {      // 3X has no Movies library
            // on the console the movie goes on the page (a movie object), in the debug layout into the movie window
            EXPECT(self.movieAsset != nil && (self.easel ? self.canvas.movieObjectCount > 0 : [self.movieWindow isVisible]));
            printf("movie: %s, %lu on the page\n", [[self.movieWindow title] UTF8String] ?: "", (unsigned long)self.canvas.movieObjectCount);
            if (self.easel && self.canvas.movieObjectCount) {      // its Scale handles: a drag of the bottom right corner sizes it, keeping its proportions; Option-click is not needed
                NSView *mv = [self.canvas movieObjectAtIndex:0];
                NSRect f0 = mv.frame;
                NSPoint corner = NSMakePoint(NSMaxX(f0) - 4, NSMinY(f0) + 4);
                NSEvent *(^ev)(NSEventType, NSPoint) = ^NSEvent *(NSEventType t, NSPoint p) {
                    return [NSEvent mouseEventWithType:t location:[self.canvas convertPoint:p toView:nil] modifierFlags:0 timestamp:[NSProcessInfo processInfo].systemUptime windowNumber:[self.window windowNumber] context:nil eventNumber:0 clickCount:1 pressure:1];
                };
                [mv mouseDown:ev(NSEventTypeLeftMouseDown, corner)];
                [mv mouseDragged:ev(NSEventTypeLeftMouseDragged, NSMakePoint(corner.x + 60, corner.y - 45))];
                [mv mouseUp:ev(NSEventTypeLeftMouseUp, NSMakePoint(corner.x + 60, corner.y - 45))];
                NSRect f1 = mv.frame;
                EXPECT(f1.size.width > f0.size.width && fabs(f1.size.width / f1.size.height - f0.size.width / f0.size.height) < 0.02 && fabs(NSMinX(f1) - NSMinX(f0)) < 1.5 && fabs(NSMaxY(f1) - NSMaxY(f0)) < 1.5);
                corner = NSMakePoint(NSMaxX(f1) - 4, NSMinY(f1) + 4);
                [mv mouseDown:ev(NSEventTypeLeftMouseDown, corner)];
                [mv mouseDragged:ev(NSEventTypeLeftMouseDragged, NSMakePoint(NSMinX(f1) + f1.size.width / 2, NSMaxY(f1) - f1.size.height / 2))];
                [mv mouseUp:ev(NSEventTypeLeftMouseUp, NSMakePoint(NSMinX(f1) + f1.size.width / 2, NSMaxY(f1) - f1.size.height / 2))];
                EXPECT(mv.frame.size.width < f1.size.width && mv.frame.size.width >= 48);
                [mv mouseDown:ev(NSEventTypeLeftMouseDown, NSMakePoint(NSMidX(mv.frame), NSMidY(mv.frame)))];      // dragged far past every edge it stays on the page
                for (int k = 0; k < 4; k++) {
                    NSPoint far = NSMakePoint(k & 1 ? -5000 : 5000, k & 2 ? -5000 : 5000);
                    [mv mouseDragged:ev(NSEventTypeLeftMouseDragged, far)];
                    EXPECT(NSContainsRect(self.canvas.bounds, mv.frame));
                    [mv mouseDragged:ev(NSEventTypeLeftMouseDragged, NSMakePoint(NSMidX(self.canvas.bounds), NSMidY(self.canvas.bounds)))];
                }
                [mv mouseUp:ev(NSEventTypeLeftMouseUp, NSMakePoint(NSMidX(self.canvas.bounds), NSMidY(self.canvas.bounds)))];
                printf("movie sized: %.0f x %.0f, then %.0f x %.0f, then %.0f x %.0f\n", f0.size.width, f0.size.height, f1.size.width, f1.size.height, mv.frame.size.width, mv.frame.size.height);
            }
        }
        if ([title isEqualToString:@"Template"]) {
            EXPECT(self.canvas.backgroundImage != nil);
            printf("template window: %s\n", [[self.window title] UTF8String]);
        }
        if ([title isEqualToString:@"Clear"])
            EXPECT([[self.canvas paintColorAtPoint:NSMakePoint(100, 60)] alphaComponent] == 0);
        if ([title isEqualToString:@"Clear"] && self.easel && self.canvas.stickerCursor) {      // a floating sticker shows the hand, and the tool's cursor comes back when it is set down
            NSCursor *tool = self.canvas.toolCursor;
            CGColorSpaceRef scs = CGColorSpaceCreateDeviceRGB();
            CGContextRef sc = CGBitmapContextCreate(NULL, 40, 40, 8, 0, scs, kCGImageAlphaPremultipliedLast);
            CGContextSetRGBFillColor(sc, 1, 0, 0, 1);
            CGContextFillRect(sc, CGRectMake(0, 0, 40, 40));
            CGImageRef stickerImage = CGBitmapContextCreateImage(sc);
            CGContextRelease(sc); CGColorSpaceRelease(scs);
            [self.canvas floatSticker:stickerImage centredAt:NSMakePoint(200, 150)];
            CGImageRelease(stickerImage);
            EXPECT(self.canvas.toolCursor == self.canvas.stickerCursor);
            [self.canvas dropCutPiece];
            EXPECT(self.canvas.toolCursor == tool);
        }
        if ([title isEqualToString:@"Clear"] && self.easel && [self.easel undoGuyRect].size.width > 0) {      // a click on the undo guy undoes, and he moves
            [self.canvas strokeFrom:NSMakePoint(20, 90) to:NSMakePoint(100, 90)];
            [self.canvas beginUndoStep];
            NSUInteger changes = self.canvas.changeCount;
            NSRect g = [self.easel undoGuyRect];
            NSPoint at = [self.easel convertPoint:NSMakePoint(NSMidX(g), NSMinY(g) + 30) toView:nil];      // his head
            NSEvent *d = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:[NSProcessInfo processInfo].systemUptime windowNumber:[self.window windowNumber] context:nil eventNumber:0 clickCount:1 pressure:1];
            NSEvent *u = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:at modifierFlags:0 timestamp:[NSProcessInfo processInfo].systemUptime windowNumber:[self.window windowNumber] context:nil eventNumber:0 clickCount:1 pressure:1];
            [NSApp sendEvent:d];      // through the window, to whatever is under the guy's head
            [NSApp sendEvent:u];
            EXPECT([self.easel undoGuyPlaying] && self.canvas.changeCount != changes);
        }
        if ([title isEqualToString:@"Voice brush"] && getenv("KP3D_RESOURCES"))
            EXPECT(self.canvas.voiceAmplitudeBias > 0 && self.canvas.tool == KPToolCustomBrush);
    }
    // the Transition button steps through all sixteen, naming the next one on itself, and comes back round to the first
    NSButton *transition = buttons[@"Transition"];
    EXPECT(transition != nil);
    NSMutableSet *names = [NSMutableSet set];
    for (int i = 0; i < KPTransitionCount; i++) {
        [self.canvas setTool:KPToolBrush];
        [self.canvas strokeFrom:NSMakePoint(40, 60) to:NSMakePoint(160, 60)];
        [transition performClick:nil];
        [self.canvas endTransition];
        [names addObject:[transition title]];
    }
    EXPECT([names count] == (NSUInteger)KPTransitionCount);
    EXPECT([[transition title] isEqualToString:KPTransitionName(KPTransitionFade)]);
    // the Frame panel (Frames.klb): the frames of the three categories, as many in each as FramesCategories.plist lists (25, 5 and 6 in
    // 2.2.4 and the Spanish Edition; 12, 5 and 6 in the UK Edition), and choosing one puts a 3D object on the page
    if (getenv("KP3D_LIBRARIES") && [[self frameEntries] count]) {      // 3X has no costume frames
        NSArray *frames = [self frameEntries];
        NSDictionary *listed = [NSDictionary dictionaryWithContentsOfFile:KPResourcePath([NSString stringWithUTF8String:getenv("KP3D_RESOURCES")], @"en.lproj/FramesCategories.plist")];
        NSArray *categories = KPFrameCategoryNames();
        int perCategory[3] = {0, 0, 0};
        for (NSArray *frame in frames) perCategory[[frame[4] intValue] % 3]++;
        EXPECT([frames count] > 0 && [categories count] == 3);
        for (NSUInteger c = 0; c < 3 && c < [categories count]; c++) EXPECT(perCategory[c] == (int)[listed[categories[c]] count]);
        printf("frames: %lu (%d, %d, %d)\n", (unsigned long)[frames count], perCategory[0], perCategory[1], perCategory[2]);
        [self showFramePanel:nil];
        EXPECT([self.panelWindow isVisible] && [[self.panelWindow title] isEqualToString:@"Frame panel"]);
        NSUInteger before = [self.canvas threeDObjectCount];
        [self useFrameEntry:frames[0]];
        EXPECT([self.canvas threeDObjectCount] == before + 1);
        [self.panelWindow close];
    }
    // the Preferences window opens with the four pages, and a changed setting is stored and applied
    [self showPreferences:nil];
    EXPECT([self.preferencesWindow isVisible]);
    NSTabView *prefTabs = nil;
    for (NSView *view in [[self.preferencesWindow contentView] subviews]) if ([view isKindOfClass:[NSTabView class]]) prefTabs = (NSTabView *)view;
    EXPECT(prefTabs && [prefTabs numberOfTabViewItems] == 4);
    NSInteger savedInterval = [KPPreferences doubleForTag:KPPrefSlideInterval];
    [KPPreferences setValue:@6.0 forTag:KPPrefSlideInterval];
    EXPECT([KPPreferences doubleForTag:KPPrefSlideInterval] == 6.0);
    [KPPreferences setValue:@((double)savedInterval) forTag:KPPrefSlideInterval];
    [self.preferencesWindow close];
    printf("click test: %d problems\n", problems);
    fflush(stdout);
    exit(problems);
}

// Plays the first sound of the first sound library under KP3D_LIBRARIES.
- (void)playSound:(id)sender
{
    const char *root = getenv("KP3D_LIBRARIES");
    if (!root)
        return;
    NSArray *names = KPLibraryNames(@"Sounds");
    for (NSString *name in names) {
        if (![[name pathExtension] isEqualToString:@"klb"])
            continue;
        MHKArchive *archive = MHKArchiveOpen([KPLibraryPath(@"Sounds", name) fileSystemRepresentation]);
        if (!archive)
            continue;
        if (!self.sound)
            self.sound = [[[KPSoundPlayer alloc] init] autorelease];
        uint16_t ids[64];
        uint32_t count = MHKArchiveResourceIDs(archive, MHK_TYPE('t', 'W', 'A', 'V'), ids, 64);
        NSTimeInterval length = count ? [self.sound playSound:ids[0] fromArchive:archive] : 0;
        MHKArchiveClose(archive);
        if (length > 0)
            return;
    }
}

// The stamp picture number index (counted over the libraries under KP3D_LIBRARIES/Stamps in
// name order, wrapping around) becomes the canvas's stamp.
// The stamp pictures of Stamps/*.klb (the tBMP resources) as {library path, resource id}.
- (NSArray *)stampEntries
{
    const char *root = getenv("KP3D_LIBRARIES");
    if (!root)
        return nil;
    NSArray *names = KPLibraryNames(@"Stamps");
    NSMutableArray *pictures = [NSMutableArray array];
    for (NSString *name in names) {
        if (![[name pathExtension] isEqualToString:@"klb"])
            continue;
        NSString *path = KPLibraryPath(@"Stamps", name);
        MHKArchive *archive = MHKArchiveOpen([path fileSystemRepresentation]);
        if (!archive)
            continue;
        uint16_t ids[4096];
        uint32_t count = MHKArchiveResourceIDs(archive, MHK_TYPE('t', 'B', 'M', 'P'), ids, 4096);
        for (uint32_t i = 0; i < count && i < 4096; i++)
            [pictures addObject:@[path, @(ids[i])]];
        MHKArchiveClose(archive);
    }
    return pictures;
}

// The stamp pictures grouped by library: one array of entries per Stamps/*.klb (the sets of RStampPanel).
- (NSArray *)stampSetEntries
{
    NSMutableArray *sets = [NSMutableArray array];
    NSString *last = nil;
    for (NSArray *entry in [self stampEntries]) {
        if (![entry[0] isEqualToString:last]) {
            [sets addObject:[NSMutableArray array]];
            last = entry[0];
        }
        [[sets lastObject] addObject:entry];
    }
    return sets;
}

// The "Stamp set" button: shows the next set (message 0x1f42), makes its remembered stamp the stamp (the first one when the set has none).
- (void)nextStampSet:(id)sender
{
    NSArray *sets = [self stampSetEntries];
    if (![sets count])
        return;
    if (!self.stampSets || self.stampSets->count != (int)[sets count]) {
        if (!self.stampSets)
            self.stampSets = malloc(sizeof(RStampSets));
        RStampSetsInit(self.stampSets);
        for (NSArray *set in sets)
            RStampSetsAdd(self.stampSets, (int)[set count]);
        RStampSetsShow(self.stampSets, 0);
        RStampSetsSelect(self.stampSets, 0);
    }
    int next = (self.stampSets->current + 1) % self.stampSets->count;
    int remembered = RStampSetsShow(self.stampSets, next);
    if (remembered < 0)
        remembered = RStampSetsSelect(self.stampSets, 0);
    if (remembered >= 0 && [self useStampEntry:sets[next][remembered]]) {
        self.canvas.tool = KPToolStamp;
        self.stampIndex = [[self stampEntries] indexOfObject:sets[next][remembered]];
    }
}

// Makes a stamp picture the stamp; NO when it cannot be decoded.
- (BOOL)useStampEntry:(NSArray *)entry
{
    MHKArchive *archive = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
    size_t length;
    const uint8_t *data = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), [entry[1] unsignedShortValue], &length) : NULL;
    CGImageRef image = data ? MHKImageCreate(data, length, NULL) : NULL;
    if (archive)
        MHKArchiveClose(archive);
    if (!image)
        return NO;
    [self.canvas setStampImage:image];
    CGImageRelease(image);
    return YES;
}

- (void)loadStampAtIndex:(NSUInteger)index
{
    NSArray *pictures = [self stampEntries];
    for (NSUInteger tries = 0; tries < [pictures count]; tries++) {
        if ([self useStampEntry:pictures[(index + tries) % [pictures count]]]) {
            self.stampIndex = (index + tries) % [pictures count];
            return;
        }
    }
}

// Steps through the 16 custom brushes of the original app; needs KP3D_RESOURCES (the app's Contents/Resources folder).
- (void)nextCustomBrush:(id)sender
{
    const char *root = getenv("KP3D_RESOURCES");
    if (!root)
        return;
    self.customBrush = self.customBrush % 16 + 1;
    if ([self.canvas selectCustomBrush:self.customBrush resourcesPath:[NSString stringWithUTF8String:root]])
        self.canvas.tool = KPToolCustomBrush;
}

// Runs the next screen transition (shell versions of the names in the engine's tool table) and names it on the button.
- (void)runTransition:(NSButton *)sender
{
    KPTransition kind = (KPTransition)(self.transition % KPTransitionCount);
    self.transition = self.transition + 1;
    [sender setTitle:KPTransitionName((KPTransition)(self.transition % KPTransitionCount))];
    [self.canvas runTransition:kind duration:1.0];
}

// Steps through the 10 custom voice brushes. The original's strokes follow the microphone level (amplitudeBias and
// frequencyBias of the section); the shell has no microphone and paints them like the custom brushes.
// The starry sky backdrop of Data/StarySky.MHK (tBMP 6000, 2560 x 1440: a planet, a spiral galaxy and a nebula on black) as the page background;
// needs KP3D_RESOURCES. The archive also holds five 256 x 256 star field tiles (tBMP 5001 to 5005) and a 30 x 30 five frame twinkle (tBMH 3600,
// scripts 3600 and 3601), whose use is not known.
- (void)useStarrySky:(id)sender
{
    const char *root = getenv("KP3D_RESOURCES");
    if (!root) return;
    MHKArchive *archive = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:root], @"Data/StarySky.MHK") fileSystemRepresentation]);
    size_t length = 0;
    const uint8_t *data = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), 6000, &length) : NULL;
    CGImageRef image = data ? MHKImageCreate(data, length, NULL) : NULL;
    if (image) {
        self.canvas.backgroundImage = [[[NSImage alloc] initWithCGImage:image size:NSZeroSize] autorelease];
        CGImageRelease(image);
    } else NSBeep();
    if (archive) MHKArchiveClose(archive);
}

// Steps through the ten cut shapes of Data/Tools/CutRgns.MHK (needs KP3D_RESOURCES) and then back to the plain cut; the shape applies to
// Cut square and Cut circle, so the button chooses Cut square.
- (void)nextCutShape:(NSButton *)sender
{
    if (!getenv("KP3D_RESOURCES")) return;
    int next = (self.canvas.cutShapeIndex + 1) % 11;
    self.canvas.tool = KPToolCutSquare;
    self.canvas.cutShapeIndex = next;
    [sender setTitle:next ? [NSString stringWithFormat:@"Cut shape %d", next] : @"Cut shape"];
}

// Steps through the 20 movie tool animations of Data/Tools/Anims.MHK (needs KP3D_RESOURCES); the next click on the picture plays one.
- (void)nextMovieTool:(NSButton *)sender
{
    if (!getenv("KP3D_RESOURCES")) return;
    int next = self.canvas.movieToolIndex % 20 + 1;
    self.canvas.movieToolIndex = next;
    [sender setTitle:[NSString stringWithFormat:@"Movie tool %d", next]];
}

- (void)nextVoiceBrush:(id)sender
{
    const char *root = getenv("KP3D_RESOURCES");
    if (!root)
        return;
    self.voiceBrush = self.voiceBrush % 10 + 1;
    if ([self.canvas selectRealBrushSection:[NSString stringWithFormat:@"CustomVoiceBrush%d", self.voiceBrush] resourcesPath:[NSString stringWithUTF8String:root]])
        self.canvas.tool = KPToolCustomBrush;
}

// Steps through the 10 touchless brushes of the original app (a brush that moves by itself after a click).
- (void)nextTouchless:(id)sender
{
    const char *root = getenv("KP3D_RESOURCES");
    if (!root)
        return;
    self.touchless = self.touchless % 10 + 1;
    if ([self.canvas selectRealBrushSection:[NSString stringWithFormat:@"Touchless%d", self.touchless] resourcesPath:[NSString stringWithUTF8String:root]])
        self.canvas.tool = KPToolTouchless;
}

// Steps through the 20 texture maps of the original app (then none): the real brushes mix with the texture's bytes.
- (void)nextTexture:(id)sender
{
    const char *root = getenv("KP3D_RESOURCES");
    if (!root)
        return;
    self.texture = (self.texture + 1) % 21;
    [self.canvas selectTexture:self.texture resourcesPath:[NSString stringWithUTF8String:root]];
}

// Steps through the 48 gradients of the original's gradient picker and selects the Gradient tool.
- (void)nextGradient:(id)sender
{
    const char *root = getenv("KP3D_RESOURCES");
    if (!root)
        return;
    self.gradient = (self.gradient + 1) % 48;
    if ([self.canvas selectGradient:self.gradient resourcesPath:[NSString stringWithUTF8String:root]])
        self.canvas.tool = KPToolGradient;
}

// Steps through the 91 pattern tiles of the original (49 colour, 42 grey) and selects the Pattern tool.
- (void)nextPattern:(id)sender
{
    const char *root = getenv("KP3D_RESOURCES");
    if (!root)
        return;
    self.pattern = (self.pattern + 1) % 91;
    if ([self.canvas selectPattern:self.pattern resourcesPath:[NSString stringWithUTF8String:root]])
        self.canvas.tool = KPToolPattern;
}

- (void)nextStamp:(id)sender
{
    [self loadStampAtIndex:self.stampIndex + 1];
}

// Plays the next movie of the libraries under KP3D_LIBRARIES/Movies in a window.
- (void)playMovie:(id)sender
{
    const char *root = getenv("KP3D_LIBRARIES");
    if (!root)
        return;
    NSArray *names = KPLibraryNames(@"Movies");
    NSMutableArray *movies = [NSMutableArray array]; // {library path, id}
    for (NSString *name in names) {
        if (![[name pathExtension] isEqualToString:@"klb"])
            continue;
        NSString *path = KPLibraryPath(@"Movies", name);
        MHKArchive *archive = MHKArchiveOpen([path fileSystemRepresentation]);
        if (!archive)
            continue;
        uint16_t ids[512];
        uint32_t count = MHKArchiveResourceIDs(archive, MHK_TYPE('t', 'M', 'O', 'V'), ids, 512);
        for (uint32_t i = 0; i < count; i++)
            [movies addObject:@[path, @(ids[i])]];
        MHKArchiveClose(archive);
    }
    if (![movies count])
        return;
    [self playMovieEntry:movies[self.movieIndex++ % [movies count]]];
}

// Plays one movie of a library ({library path, tMOV id}) in the movie window.
- (BOOL)playMovieEntry:(NSArray *)entry
{
    MHKArchive *archive = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
    if (!archive)
        return NO;
    uint16_t movieID = [entry[1] unsignedShortValue];
    // the last movie's file is kept: a movie on the page may still be playing it (the files are the archive's movies, in the temporary folder)
    self.movieAsset = MHKMovieCreateAsset(archive, [entry[0] fileSystemRepresentation], movieID);
    NSString *title = MHKMovieTitle(archive, movieID);
    MHKArchiveClose(archive);
    if (!self.movieAsset)
        return NO;
    [self showMovieAsset:self.movieAsset title:title];
    return YES;
}

- (void)showMovieAsset:(AVAsset *)asset title:(NSString *)title
{
    // the movie goes on the page, where it plays and can be dragged about, as the original's movies do; the movie window is left for the
    // debug layout, which has no page in the console
    if (self.canvas && self.easel && [self.canvas addMovieObjectWithAsset:asset]) return;
    if (!self.movieWindow) {
        KPDialogPanel *w = [[[KPDialogPanel alloc] initWithContentRect:NSMakeRect(0, 0, 720, 542) styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskResizable backing:NSBackingStoreBuffered defer:NO] autorelease];
        [w setReleasedWhenClosed:NO];
        AVPlayerView *view = [[[AVPlayerView alloc] initWithFrame:NSMakeRect(0, 0, 720, 542)] autorelease];
        [w setContentView:view];
        w.closesOnOutsidePress = YES;      // inside the app's window: a press beside the movie closes it
        __block AVPlayerView *pv = view;
        w.closeHandler = ^{ [pv.player pause]; };
        self.movieWindow = w;
    }
    AVPlayerView *view = (AVPlayerView *)[(KPDialogPanel *)self.movieWindow dialogView];
    AVPlayer *player = [AVPlayer playerWithPlayerItem:[AVPlayerItem playerItemWithAsset:asset]];
    [view setPlayer:player];
    [self.movieWindow setTitle:title ?: @"Movie"];
    [self.movieWindow center];
    [self.movieWindow makeKeyAndOrderFront:nil];
    [player play];
}

// The Sounds & Movies tray's Import movie file: a movie file of the user's, put on the page (showMovieAsset:).
- (void)importMovieFile
{
    QDNavOptions options;
    QDNavDefaultOptions(&options);
    strcpy(options.title, "Import Movie");
    static const char *types[] = {"mov", "mp4", "m4v"};
    for (int i = 0; i < 3; i++) strcpy(options.fileExtensions[i], types[i]);
    options.fileExtensionCount = 3;
    QDFSSpec spec;
    char path[1536];
    if (QDNavGetFile(&options, &spec) != QDNavNoErr || QDFSSpecPath(&spec, path, sizeof path) != QDFileNoErr) return;
    NSURL *url = [NSURL fileURLWithPath:[NSString stringWithUTF8String:path]];
    [self showMovieAsset:[AVURLAsset URLAssetWithURL:url options:nil] title:[[url lastPathComponent] stringByDeletingPathExtension]];
}

// The "Idea Machine" templates of the app's resources (en.lproj/Idea Machine/*.kpt, archives whose first
// picture is a line-art page): the next one becomes the canvas background and the paint is cleared.
- (void)nextTemplate:(id)sender
{
    NSString *folder = KPResourcePath([[NSBundle mainBundle] resourcePath], @"en.lproj/Idea Machine");
    NSArray *names = [[[NSFileManager defaultManager] contentsOfDirectoryAtPath:folder error:NULL] sortedArrayUsingSelector:@selector(compare:)];
    NSMutableArray *templates = [NSMutableArray array];
    for (NSString *name in names)
        if ([[name pathExtension] isEqualToString:@"kpt"])
            [templates addObject:name];
    for (NSUInteger tries = 0; tries < [templates count]; tries++) {
        NSString *name = templates[(self.templateIndex + tries) % [templates count]];
        MHKArchive *archive = MHKArchiveOpen([[folder stringByAppendingPathComponent:name] fileSystemRepresentation]);
        size_t length = 0;
        const uint8_t *data = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', 'B', 'M', 'P'), 1, &length) : NULL;
        CGImageRef image = data ? MHKImageCreate(data, length, NULL) : NULL;
        if (archive)
            MHKArchiveClose(archive);
        if (image) {
            [self.canvas clear];
            self.canvas.backgroundImage = [[[NSImage alloc] initWithCGImage:image size:NSZeroSize] autorelease];
            CGImageRelease(image);
            [self.window setTitle:[NSString stringWithFormat:@"Kid Pix 3D - %@", [name stringByDeletingPathExtension]]];
            self.templateIndex = (self.templateIndex + tries + 1) % [templates count];
            return;
        }
    }
}

// Whether the edition has 3D toons (Toons/3D*.klb): Kid Pix 3D does; Kid Pix Deluxe 3X has only the 2D ones, and no 3D tab in its
// Animations tray (Tp.MHK has no MBTN 18902, the 3D and Regular tabs).
- (BOOL)hasThreeDToons
{
    if (!getenv("KP3D_LIBRARIES")) return NO;
    for (NSString *name in KPLibraryNames(@"Toons"))
        if ([name hasPrefix:@"3D"] && [[name pathExtension] isEqualToString:@"klb"]) return YES;
    return NO;
}

// Plays the next toon of Toons/*.klb in a window: the 2D (Flash) toons, then the 3D ones.
// The toons of Toons/*.klb: the 2D (Flash) toons, then the 3D ones, as {library path, id, is3D}.
- (NSArray *)toonEntries
{
    const char *root = getenv("KP3D_LIBRARIES");
    if (!root)
        return nil;
    NSArray *names = KPLibraryNames(@"Toons");
    NSMutableArray *toons = [NSMutableArray array]; // {library path, id, is3D}
    for (int pass = 0; pass < 2; pass++) {
        for (NSString *name in names) {
            if (![[name pathExtension] isEqualToString:@"klb"] || [name hasPrefix:@"3D"] != (pass == 1))
                continue;
            NSString *path = KPLibraryPath(@"Toons", name);
            MHKArchive *archive = MHKArchiveOpen([path fileSystemRepresentation]);
            if (!archive)
                continue;
            uint16_t ids[1024];
            uint32_t count = MHKArchiveResourceIDs(archive, MHK_TYPE('t', pass ? '3' : 'S', pass ? 'D' : 'W', pass ? 'A' : 'F'), ids, 1024);
            for (uint32_t i = 0; i < count && i < 1024; i++)
                [toons addObject:@[path, @(ids[i]), @(pass)]];
            MHKArchiveClose(archive);
        }
    }
    return toons;
}

- (void)playToon:(id)sender
{
    NSArray *toons = [self toonEntries];
    if (![toons count])
        return;
    // The toons panel keeps its selected toon in the preferences (slots 20 and 21 of RToonsPanel load and save the 'TOON' record, id 10:
    // a 32 bit id and a 16 bit index); the shell keeps the position of the last toon played, except while testing.
    BOOL testing = getenv("KP3D_SELFTEST") || getenv("KP3D_CLICKTEST");
    if (!testing && self.playIndex == 0)
        self.playIndex = (NSUInteger)[[NSUserDefaults standardUserDefaults] integerForKey:@"KPLastToon"];
    NSArray *entry = toons[self.playIndex++ % [toons count]];
    if (!testing)
        [[NSUserDefaults standardUserDefaults] setInteger:(NSInteger)self.playIndex forKey:@"KPLastToon"];
    [self playToonEntry:entry];
}

// Place toon: the toon last played, when it is a 3D one, goes on the page as a 3D object at the centre of the picture (the canvas keeps
// the t3DA data and the point; see KPCanvasView addThreeDObject:atPoint:).
// The scale a 3D toon goes on the page at: Animations.plist lists a defaultSizeOnCanvas for each of the 3D toons, which is the toon's frame times
// 1.28 for 93 of the 119 listed (the pre-rendered frames are 500 wide for a 640 wide page); a toon the plist does not list gets 1.28 too.
- (double)defaultToonScaleForName:(NSString *)name nativeWidth:(size_t)width
{
    const char *root = getenv("KP3D_RESOURCES");
    if (!root || !width || ![name length]) return 1.28;
    static NSArray *categories;
    if (!categories) categories = [[NSArray arrayWithContentsOfFile:[[NSString stringWithUTF8String:root] stringByAppendingPathComponent:@"Animations.plist"]] retain];
    for (NSDictionary *category in categories) {
        if (![category[@"categoryIdentifier"] isEqualToString:@"Animations-3D"]) continue;
        for (NSDictionary *sub in category[@"subcategories"])
            for (NSDictionary *item in sub[@"items"])
                if ([item[@"name"] isEqualToString:name]) {
                    double w = NSSizeFromString(item[@"defaultSizeOnCanvas"]).width;
                    return w > 0 ? MAX(0.3, MIN(3, w / (double)width)) : 1.28;
                }
    }
    return 1.28;
}

- (void)placeToon:(id)sender
{
    if (![self placeToonEntry:self.lastToonEntry]) NSBeep();
}

- (BOOL)placeToonEntry:(NSArray *)entry
{
    NSSize size = [self.canvas bounds].size;
    return [self placeToonEntry:entry atPoint:NSMakePoint(size.width, size.height)];   // the centre, in bitmap pixels (twice the view)
}

// The scale a 3D toon of the tray is placed at: the costume frames (5 fields) as they are, the others by their name and width.
- (double)placedScaleOfToonEntry:(NSArray *)entry data:(NSData *)copy name:(NSString *)name
{
    if ([entry count] >= 5 || !copy) return 1;
    MHK3DA *toon = MHK3DACreate([copy bytes], [copy length]);
    size_t width = 0, height = 0;
    if (toon) MHK3DASize(toon, &width, &height);
    MHK3DAFree(toon);
    if (![entry[2] boolValue] && width) return MAX(0.3, MIN(3, [self.canvas bounds].size.width * 2 * 0.3 / (double)width));      // a 2D toon: its stage about a third of the page wide
    return [self defaultToonScaleForName:name nativeWidth:width];
}

// A 2D toon of a tray entry (tSWF) as t3DA data on a transparent background (KPToonDataFromSWF); the last one is kept, as a drag asks for it again at every step.
- (NSData *)toonDataOfSWFEntry:(NSArray *)entry name:(NSString **)nameOut
{
    static NSString *keptKey, *keptName;
    static NSData *keptData;
    NSString *key = [NSString stringWithFormat:@"%@#%@", entry[0], entry[1]];
    if (![key isEqualToString:keptKey]) {
        MHKArchive *archive = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
        size_t length = 0, nameLength = 0;
        const uint8_t *swf = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', 'S', 'W', 'F'), [entry[1] unsignedShortValue], &length) : NULL;
        NSData *converted = swf ? KPToonDataFromSWF([NSData dataWithBytes:swf length:length]) : nil;
        const uint8_t *text = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', 'A', 'T', 'X'), [entry[1] unsignedShortValue], &nameLength) : NULL;
        NSString *name = text ? [[[NSString alloc] initWithBytes:text length:nameLength encoding:NSMacOSRomanStringEncoding] autorelease] : nil;
        if (archive) MHKArchiveClose(archive);
        if (!converted) return nil;
        [keptKey release]; [keptData release]; [keptName release];
        keptKey = [key retain]; keptData = [converted retain]; keptName = [name retain];
    }
    if (nameOut) *nameOut = keptName;
    return keptData;
}

// The toon of a tray entry: its t3DA data and its tATX name (nil when the library has no such toon).
- (NSData *)toonDataOfEntry:(NSArray *)entry name:(NSString **)nameOut
{
    if (!entry || ![entry[0] length]) return nil;
    if (![entry[2] boolValue]) return [self toonDataOfSWFEntry:entry name:nameOut];
    MHKArchive *archive = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
    size_t length = 0, nameLength = 0;
    const uint8_t *data = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', '3', 'D', 'A'), [entry[1] unsignedShortValue], &length) : NULL;
    NSData *copy = data ? [NSData dataWithBytes:data length:length] : nil;
    const uint8_t *text = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', 'A', 'T', 'X'), [entry[1] unsignedShortValue], &nameLength) : NULL;
    if (nameOut) *nameOut = text ? [[[NSString alloc] initWithBytes:text length:nameLength encoding:NSMacOSRomanStringEncoding] autorelease] : nil;
    if (archive) MHKArchiveClose(archive);
    return copy;
}

// A 3D toon on the page at `point` (the page's pixels, top-left origin: [canvas threeDPointForViewPoint:]).
- (BOOL)placeToonEntry:(NSArray *)entry atPoint:(NSPoint)point
{
    NSString *name = nil;
    NSData *copy = [self toonDataOfEntry:entry name:&name];
    return copy && [self.canvas addThreeDObject:copy atPoint:point scale:[self placedScaleOfToonEntry:entry data:copy name:name]];
}

- (void)playToonEntry:(NSArray *)entry
{
    self.lastToonEntry = entry;
    BOOL is3D = [entry[2] boolValue];
    MHKArchive *archive = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
    if (!archive)
        return;
    size_t length = 0;
    uint32_t tag = is3D ? MHK_TYPE('t', '3', 'D', 'A') : MHK_TYPE('t', 'S', 'W', 'F');
    uint16_t toonID = [entry[1] unsignedShortValue];
    const uint8_t *data = MHKArchiveResourceData(archive, tag, toonID, &length);
    if (!self.toonWindow) {
        KPDialogPanel *w = [[[KPDialogPanel alloc] initWithContentRect:NSMakeRect(0, 0, 480, 360) styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskResizable backing:NSBackingStoreBuffered defer:NO] autorelease];
        [w setReleasedWhenClosed:NO];
        w.closesOnOutsidePress = YES;      // inside the app's window: a press beside the toon closes it
        self.toonWindow = w;
        self.toonView = [[[KPToonView alloc] initWithFrame:NSMakeRect(0, 0, 480, 360)] autorelease];
        [self.toonWindow setContentView:self.toonView];
        __block KPToonView *tv = self.toonView;
        ((KPDialogPanel *)self.toonWindow).closeHandler = ^{ [tv stop]; };
    }
    if (is3D) {
        // The 3D toon points into the archive's data, so keep a private copy for as long as it plays.
        NSData *copy = [NSData dataWithBytes:data length:length];
        MHK3DA *toon = MHK3DACreate([copy bytes], length);
        self.toonDataKeeper = copy;
        [self.toonView play3D:toon framesPerSecond:12];
    } else {
        [self.toonView playSWF:data ? MHKSWFCreate(data, length) : NULL];
    }
    MHKArchiveClose(archive);
    NSString *title = [NSString stringWithFormat:@"%@ #%u%@", [[entry[0] lastPathComponent] stringByDeletingPathExtension], toonID, is3D ? @" (3D)" : @""];
    [self.toonWindow setTitle:title];
    [self.toonWindow center];
    [self.toonWindow makeKeyAndOrderFront:nil];
}

// The toon list: RToonsPanel's two tabs (the 2D toons and the 3D ones, a selection remembered for each) over a list of the toons,
// kept by RLibraryList; Return or a double click plays the selected toon.
- (int)pickerCategory   // RToonsPanel and RStickersPanel: the tab index is the category, except that the toons list the regular toons (1) first
{
    NSInteger tab = self.pickerTabs.selectedSegment;
    if (self.pickerStamps)
        return 0;
    return self.pickerStickers ? (int)tab : (tab == 0 ? 1 : 0);
}

- (NSArray<NSNumber *> *)pickerRows   // the model indexes of the items shown by the current tab
{
    NSMutableArray *rows = [NSMutableArray array];
    for (int i = 0; i < self.pickerList->count; i++)
        if (self.pickerList->items[i].category == [self pickerCategory])
            [rows addObject:@(i)];
    return rows;
}

- (void)showToonPicker:(id)sender { self.pickerStamps = NO; [self showPickerForStickers:NO]; }
- (void)showStickerPicker:(id)sender { self.pickerStamps = NO; [self showPickerForStickers:YES]; }
- (void)showStampPicker:(id)sender { self.pickerStamps = YES; [self showPickerForStickers:NO]; }

- (void)showPickerForStickers:(BOOL)stickers
{
    NSArray *toons = self.pickerStamps ? [self stampEntries] : stickers ? [self stickerEntries] : [self toonEntries];
    if (![toons count])
        return;
    self.pickerStickers = stickers;
    if (!self.pickerList)
        self.pickerList = malloc(sizeof(RLibraryList));
    RLibraryListInit(self.pickerList);
    self.pickerEntries = [NSMutableDictionary dictionary];
    for (NSArray *entry in toons) {
        NSString *name = [NSString stringWithFormat:@"%@ #%@", [[entry[0] lastPathComponent] stringByDeletingPathExtension], entry[1]];
        self.pickerEntries[name] = entry;
        // the stickers' second category is the flags (RStickersPanel: the "flagsStickers" table), here the "Flags - ..." libraries
        RLibraryListAdd(self.pickerList, [name UTF8String], self.pickerStamps ? 0 : stickers ? [[entry[0] lastPathComponent] hasPrefix:@"Flags"] : ![entry[2] boolValue]);
    }
    RLibraryListSort(self.pickerList);
    BOOL fresh = self.pickerWindow == nil;
    if (fresh) {
        self.pickerWindow = [[[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 300, 420) styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
        [self.pickerWindow setReleasedWhenClosed:NO];
        [self.pickerWindow setTitle:@"Toons"];
        NSView *content = [self.pickerWindow contentView];
        self.pickerTabs = [NSSegmentedControl segmentedControlWithLabels:@[@"Toons", @"3D toons"] trackingMode:NSSegmentSwitchTrackingSelectOne target:self action:@selector(pickerTabChanged:)];
        [self.pickerTabs setFrame:NSMakeRect(10, 386, 280, 24)];
        [self.pickerTabs setSelectedSegment:0];
        [content addSubview:self.pickerTabs];
        NSScrollView *scroll = [[[NSScrollView alloc] initWithFrame:NSMakeRect(10, 10, 280, 366)] autorelease];
        self.pickerTable = [[[NSTableView alloc] initWithFrame:NSMakeRect(0, 0, 260, 366)] autorelease];
        NSTableColumn *column = [[[NSTableColumn alloc] initWithIdentifier:@"name"] autorelease];
        [column setWidth:260];
        [self.pickerTable addTableColumn:column];
        [self.pickerTable setHeaderView:nil];
        [self.pickerTable setDataSource:self];
        [self.pickerTable setDelegate:self];
        [self.pickerTable setTarget:self];
        [self.pickerTable setDoubleAction:@selector(pickerPlay:)];
        [scroll setDocumentView:self.pickerTable];
        [scroll setHasVerticalScroller:YES];
        [content addSubview:scroll];
    }
    [self.pickerWindow setTitle:self.pickerStamps ? @"Stamps" : stickers ? @"Stickers" : @"Toons"];
    [self.pickerTabs setHidden:self.pickerStamps || (!stickers && ![self hasThreeDToons])];      // 3X: its toons are all 2D
    [self.pickerTabs setLabel:stickers ? @"Stickers" : @"Toons" forSegment:0];
    [self.pickerTabs setLabel:stickers ? @"Flags" : @"3D toons" forSegment:1];
    [self.pickerTabs setSelectedSegment:0];
    RLibraryListSelectTab(self.pickerList, 0);
    [self.pickerTable reloadData];
    [self selectPickerRowForTab];
    [self.pickerWindow center];
    [self.pickerWindow makeKeyAndOrderFront:nil];
    [self.pickerWindow makeFirstResponder:self.pickerTable];
}

// Selects the row of the tab's remembered item (the first one when it has none yet).
- (void)selectPickerRowForTab
{
    NSArray *rows = [self pickerRows];
    if (![rows count])
        return;
    NSUInteger row = [rows indexOfObject:@(self.pickerList->selection[self.pickerTabs.selectedSegment])];
    if (row == NSNotFound)
        row = 0;
    [self.pickerTable selectRowIndexes:[NSIndexSet indexSetWithIndex:row] byExtendingSelection:NO];
    [self.pickerTable scrollRowToVisible:(NSInteger)row];
}

- (void)pickerTabChanged:(id)sender
{
    RLibraryListSelectTab(self.pickerList, (int)self.pickerTabs.selectedSegment);   // codes 0x12e and 0x12f
    [self.pickerTable reloadData];
    [self selectPickerRowForTab];
}

- (void)pickerPlay:(id)sender
{
    NSInteger row = [self.pickerTable selectedRow];
    NSArray *rows = [self pickerRows];
    if (row < 0 || (NSUInteger)row >= [rows count])
        return;
    RLibraryItem *item = &self.pickerList->items[[rows[(NSUInteger)row] intValue]];
    NSArray *entry = self.pickerEntries[[NSString stringWithUTF8String:item->name]];
    if (!entry)
        return;
    if (self.pickerStamps)
        [self useStampEntry:entry];
    else if (self.pickerStickers)
        [self useStickerEntry:entry];
    else
        [self playToonEntry:entry];
}

- (NSInteger)numberOfRowsInTableView:(NSTableView *)table { return (NSInteger)[[self pickerRows] count]; }

- (id)tableView:(NSTableView *)table objectValueForTableColumn:(NSTableColumn *)column row:(NSInteger)row
{
    NSArray *rows = [self pickerRows];
    return (NSUInteger)row < [rows count] ? [NSString stringWithUTF8String:self.pickerList->items[[rows[(NSUInteger)row] intValue]].name] : @"";
}

- (void)tableViewSelectionDidChange:(NSNotification *)note
{
    NSInteger row = [self.pickerTable selectedRow];
    NSArray *rows = [self pickerRows];
    if (row >= 0 && (NSUInteger)row < [rows count])
        RLibraryListSelect(self.pickerList, [rows[(NSUInteger)row] intValue]);   // remembered for this tab
}

// The library panels on the QuickDraw shim (RLibraryPanel on QDWindow and QDControl), their presses and keys going through the QDEvent
// queue: kind 0 the toons (tabs: toons, 3D toons), 1 the stickers (stickers, flags), 2 the stamp pictures (one list).
// The frames of Libraries/Frames/Frames.klb (the original's movie frame window, RMovieFrameWindowController: 36 costume frames, each a t3DA with a
// tATX name and tTHM thumbnail, sorted into Adventure, Everyday and Fantasy by en.lproj/FramesCategories.plist), as {library path, id, YES, name, category}.
// The frame categories as FramesCategories.plist names them, in name order: Adventure, Everyday, Fantasy in 2.2.4 and
// Aventura, Diario, Fantasía in the Spanish Edition (the same three, in the same order); the UK Edition's are 2.2.4's.
static NSArray *KPFrameCategoryNames(void)
{
    const char *resources = getenv("KP3D_RESOURCES");
    NSDictionary *plist = resources ? [NSDictionary dictionaryWithContentsOfFile:KPResourcePath([NSString stringWithUTF8String:resources], @"en.lproj/FramesCategories.plist")] : nil;
    NSArray *names = [[plist allKeys] sortedArrayUsingSelector:@selector(localizedStandardCompare:)];
    return [names count] == 3 ? names : @[@"Adventure", @"Everyday", @"Fantasy"];
}

- (NSArray *)frameEntries
{
    const char *root = getenv("KP3D_LIBRARIES"), *resources = getenv("KP3D_RESOURCES");
    if (!root) return nil;
    NSString *path = KPLibraryPath(@"Frames", @"Frames.klb");
    MHKArchive *archive = MHKArchiveOpen([path fileSystemRepresentation]);
    if (!archive) return nil;
    NSMutableDictionary *categoryOf = [NSMutableDictionary dictionary];   // FrameName -> 0 Adventure, 1 Everyday, 2 Fantasy
    NSDictionary *plist = resources ? [NSDictionary dictionaryWithContentsOfFile:KPResourcePath([NSString stringWithUTF8String:resources], @"en.lproj/FramesCategories.plist")] : nil;
    NSArray *categoryNames = KPFrameCategoryNames();
    for (NSUInteger c = 0; c < [categoryNames count]; c++)
        for (NSDictionary *frame in plist[categoryNames[c]]) categoryOf[frame[@"FrameName"]] = @(c);
    NSMutableArray *frames = [NSMutableArray array];
    uint16_t ids[256];
    uint32_t count = MHKArchiveResourceIDs(archive, MHK_TYPE('t', '3', 'D', 'A'), ids, 256);
    for (uint32_t i = 0; i < count; i++) {
        size_t length = 0;
        const uint8_t *text = MHKArchiveResourceData(archive, MHK_TYPE('t', 'A', 'T', 'X'), ids[i], &length);
        NSString *name = text ? [[[NSString alloc] initWithBytes:text length:length encoding:NSMacOSRomanStringEncoding] autorelease] : [NSString stringWithFormat:@"Frame %u", ids[i]];
        [frames addObject:@[path, @(ids[i]), @YES, name, categoryOf[name] ?: @1]];
    }
    MHKArchiveClose(archive);
    return frames;
}

// A chosen frame goes on the page as a 3D object at the centre of the picture, like a placed 3D toon (the original puts it around the video
// being recorded, which the shell cannot record).
- (void)useFrameEntry:(NSArray *)entry
{
    self.lastToonEntry = entry;
    [self placeToon:nil];
}

- (void)showFramePanel:(id)sender { [self showLibraryPanelKind:3]; }
- (void)showToonPanel:(id)sender { [self showLibraryPanelKind:0]; }
- (void)showStickerPanel:(id)sender { [self showLibraryPanelKind:1]; }

- (void)dropTrayBrowser
{
    if (self.trayLibraryShown && KPOptionsShown == KPOptionsLibrary) { [self.easel setOptions:nil firstSlot:0 chosen:-1]; KPOptionsShown = KPOptionsNone; }
    self.trayLibraryShown = NO;
    self.trayEntries = nil;
}

// The Backgrounds tray's three tabs as en.lproj/BGCategories.plist orders them: kind 0 its colorBackgroundsNames, 1 blackAndWhiteOutlines (the
// projects), 9 countries (the maps); each {name, localizedName}, only those with a library.
static NSArray *KPBackgroundCategories(int kind)
{
    const char *res = getenv("KP3D_RESOURCES");
    NSDictionary *plist = res ? [NSDictionary dictionaryWithContentsOfFile:KPResourcePath([NSString stringWithUTF8String:res], @"en.lproj/BGCategories.plist")] : nil;
    NSArray *list = plist[kind == 0 ? @"colorBackgroundsNames" : kind == 1 ? @"blackAndWhiteOutlines" : @"countries"];
    NSArray *have = KPLibraryNames(@"Backgrounds");
    NSMutableArray *found = [NSMutableArray array];
    for (NSDictionary *c in list)
        if ([c isKindOfClass:[NSDictionary class]] && [have containsObject:[c[@"name"] stringByAppendingPathExtension:@"klb"]]) [found addObject:c];
    return found;
}

// The library files of a Libraries folder, sorted: for kind 2 the sticker sets that are not flags, for 3 the flags, for 7 the 3D toons, for 8 the
// others; for the Backgrounds tray's kinds (0, 1, 9) its tab's libraries in the plist's order.
- (NSArray *)trayLibrariesOfKind:(int)kind
{
    if (kind == 0 || kind == 1 || kind == 9) {
        NSMutableArray *paths = [NSMutableArray array];
        for (NSDictionary *c in KPBackgroundCategories(kind)) [paths addObject:KPLibraryPath(@"Backgrounds", [c[@"name"] stringByAppendingPathExtension:@"klb"])];
        return paths;
    }
    NSString *folder = kind == 0 ? @"Backgrounds" : kind == 4 ? @"Stamps" : kind == 5 ? @"Sounds" : kind == 6 ? @"Movies" : kind >= 7 ? @"Toons" : @"Stickers";
    NSMutableArray *found = [NSMutableArray array];
    for (NSString *name in [KPLibraryNames(folder) sortedArrayUsingSelector:@selector(localizedStandardCompare:)]) {
        if (![[name pathExtension] isEqualToString:@"klb"]) continue;
        if ((kind == 2 || kind == 3) && [name hasPrefix:@"Flags"] != (kind == 3)) continue;
        if ((kind == 7 || kind == 8) && [name hasPrefix:@"3D "] != (kind == 7)) continue;
        [found addObject:KPLibraryPath(folder, name)];
    }
    return found;
}

// Kind 0 the Backgrounds libraries, 1 the Idea Machine projects, 2 the sticker libraries, 3 the flags, 4 the stamp libraries, 5 the sound
// libraries, 6 the movie libraries, 7 the 3D toons, 8 the regular toons and the movie tools, in the tray as the user guide's pictures show
// them: the list of categories (one library each) in the field under the tabs with its arrows (Tp.MHK MBTN 18900 under the 3D animations'
// short tabs, the lower 18901 under the others'), the chosen one's items in one row of cells after the panel's buttons with the row arrows and number at its end, and the
// name field under the row.
// The edition's own lists of what to call things, read once from its localized folder: the libraries' shown names
// (ToonsCategories, StickersCategories, MoviesAndAudioCategories: {name, localizedName}; StampsCategories: name -> shown name) and the
// items' (LibraryItems.strings: "Library.Item" -> shown name). English 2.2.4's give the English names; the Spanish Edition's Spanish ones.
static id KPLocalizedList(NSString *file)
{
    static NSMutableDictionary *cache;
    if (!cache) cache = [[NSMutableDictionary alloc] init];
    if (cache[file]) return cache[file] == [NSNull null] ? nil : cache[file];
    const char *res = getenv("KP3D_RESOURCES");
    NSString *path = res ? KPResourcePath([NSString stringWithUTF8String:res], [@"en.lproj" stringByAppendingPathComponent:file]) : nil;
    id list = path ? [NSDictionary dictionaryWithContentsOfFile:path] : nil;      // a .strings file reads as a dictionary too
    cache[file] = list ?: [NSNull null];
    return list;
}

// A library's name as its tray shows it: kind 7 and 8 the toons, 2 and 3 the stickers, 4 the stamp sets, 5 and 6 sounds and movies.
static NSString *KPLibraryShownName(int kind, NSString *stem)
{
    NSString *file = kind == 7 || kind == 8 ? @"ToonsCategories.plist" : kind == 2 || kind == 3 ? @"StickersCategories.plist" : kind == 4 ? @"StampsCategories.plist" : kind == 5 || kind == 6 ? @"MoviesAndAudioCategories.plist" : nil;
    NSDictionary *list = file ? KPLocalizedList(file) : nil;
    for (id value in [list allValues]) {
        if ([value isKindOfClass:[NSString class]]) { if ([list[stem] isKindOfClass:[NSString class]]) return list[stem]; break; }
        if (![value isKindOfClass:[NSArray class]]) continue;
        for (NSDictionary *c in value)
            if ([c isKindOfClass:[NSDictionary class]] && [c[@"name"] isEqual:stem] && [c[@"localizedName"] length]) return c[@"localizedName"];
    }
    return kind == 7 && [stem hasPrefix:@"3D "] ? [stem substringFromIndex:3] : stem;
}

static NSString *KPLibraryItemName(NSString *stem, NSString *item)
{
    NSString *shown = [KPLocalizedList(@"LibraryItems.strings") objectForKey:[NSString stringWithFormat:@"%@.%@", stem, item]];
    return [shown length] ? shown : item;
}

static int KPTrayLibrarySlot(int kind) { return kind <= 1 || kind == 9 ? 1 : kind == 5 || kind == 6 ? 2 : 0; }      // the Backgrounds tray's Trash Can, Remove and Import column, the Sounds and Movies panels' two
- (void)showTrayBrowserKind:(int)kind
{
    if (!self.easel) { if (kind >= 7) [self showToonPanel:nil]; else if (kind == 5) [self playSound:nil]; else if (kind == 6) [self playMovie:nil]; else if (kind == 4) [self showStampPanel:nil]; else if (kind >= 2) [self showStickerPanel:nil]; else [self nextTemplate:nil]; return; }
    if (NSIsEmptyRect([self.easel rectForMessage:18801])) [self.easel addTrayTable:18901 backdrop:0];      // the Backgrounds, Stickers and Sounds & Movies trays take the regular animations' list (the 3D one's covers their tabs' names)
    self.trayBrowserKind = kind;
    self.trayLibraryShown = YES;
    if (self.easel.trayTable == 9384 && (kind == 0 || kind == 1 || kind == 9)) [self.easel chooseTrayButton:kind == 9 ? 2 : kind ofTable:9384];      // the chosen tab stands up in the tray's colour (its s[3] art)
    NSMutableArray *names = [NSMutableArray array];
    if (kind == 0 || kind == 1 || kind == 9) for (NSDictionary *c in KPBackgroundCategories(kind)) [names addObject:c[@"localizedName"] ?: c[@"name"]];
    else for (NSString *path in [self trayLibrariesOfKind:kind])
        [names addObject:KPLibraryShownName(kind, [[path lastPathComponent] stringByDeletingPathExtension])];
    if (kind == 8 && getenv("KP3D_RESOURCES")) [names addObject:@"Movie Tools"];      // the 20 animations of Data/Tools/Anims.MHK, which a press on the picture plays
    self.trayCategories = names;
    [self fillTrayBrowserCategory:0];
}

// The item names of a background library (a subcategory of Resources/Backgrounds.plist) in the order the original's tray shows them.
static NSArray *KPBackgroundItemOrder(NSString *library)
{
    static NSArray *plist;
    const char *res = getenv("KP3D_RESOURCES");
    if (!plist && res) plist = [[NSArray arrayWithContentsOfFile:[[NSString stringWithUTF8String:res] stringByAppendingPathComponent:@"Backgrounds.plist"]] retain];
    for (NSDictionary *category in plist)
        for (NSDictionary *sub in category[@"subcategories"])
            if ([sub[@"name"] isEqualToString:library]) return [sub[@"items"] valueForKey:@"name"];
    return nil;
}

// Where a name comes in such an order (a "3D " prefix aside); unknown names after all the known ones.
static NSUInteger KPOrderIndex(NSArray *order, NSString *name)
{
    NSUInteger i = [order indexOfObject:name];
    if (i == NSNotFound && [name hasPrefix:@"3D "]) i = [order indexOfObject:[name substringFromIndex:3]];
    return i == NSNotFound ? [order count] : i;
}

static id KPThumbnail(CGImageRef image)
{
    return image ? (id)image : (id)[NSNull null];
}

- (void)fillTrayBrowserCategory:(NSInteger)category
{
    NSMutableArray *thumbs = [NSMutableArray array], *names = [NSMutableArray array], *entries = [NSMutableArray array];
    if (self.trayBrowserKind == 8 && category == (NSInteger)[[self trayLibrariesOfKind:8] count]) {
        for (int k = 1; k <= 20; k++) {
            [thumbs addObject:[NSNull null]];
            [names addObject:[NSString stringWithFormat:@"Movie tool %d", k]];
            [entries addObject:@[@"", @(k)]];
        }
    } else {
        NSArray *libraries = [self trayLibrariesOfKind:self.trayBrowserKind];
        NSString *path = category >= 0 && category < (NSInteger)[libraries count] ? libraries[(NSUInteger)category] : nil;
        MHKArchive *a = path ? MHKArchiveOpen([path fileSystemRepresentation]) : NULL;
        uint32_t type = self.trayBrowserKind <= 1 || self.trayBrowserKind == 9 || self.trayBrowserKind == 4 ? MHK_TYPE('t', 'B', 'M', 'P') : self.trayBrowserKind == 5 ? MHK_TYPE('t', 'W', 'A', 'V') : self.trayBrowserKind == 6 ? MHK_TYPE('t', 'M', 'O', 'V') : self.trayBrowserKind == 7 ? MHK_TYPE('t', '3', 'D', 'A') : MHK_TYPE('t', 'S', 'W', 'F');
        uint16_t ids[1024];
        uint32_t count = a ? MHKArchiveResourceIDs(a, type, ids, 1024) : 0;
        for (uint32_t i = 0; i < count; i++) {
            size_t n = 0;
            const uint8_t *d = MHKArchiveResourceData(a, self.trayBrowserKind == 4 ? type : MHK_TYPE('t', 'T', 'H', 'M'), ids[i], &n);      // the library's own 48 x 48 thumbnail (a stamp is small enough to be its own)
            CGImageRef img = d ? MHKImageCreate(d, n, NULL) : NULL;
            [thumbs addObject:KPThumbnail(img)];
            if (img) CGImageRelease(img);
            const uint8_t *t = MHKArchiveResourceData(a, MHK_TYPE('t', 'A', 'T', 'X'), ids[i], &n);       // its name
            NSString *title = t ? [[[NSString alloc] initWithBytes:t length:n encoding:NSMacOSRomanStringEncoding] autorelease] : nil;
            [names addObject:title ?: @""];
            [entries addObject:@[path, @(ids[i]), @(self.trayBrowserKind == 7)]];     // a toon's third field: whether it is a 3D one
        }
        if (a) MHKArchiveClose(a);
        int k = self.trayBrowserKind;
        if ((k == 0 || k == 1 || k == 9) && path) {      // a background library's items in Backgrounds.plist's order (Castle, Desert, Dungeon...), not the archive's
            NSArray *order = KPBackgroundItemOrder([[path lastPathComponent] stringByDeletingPathExtension]);
            if ([order count]) {
                NSMutableArray *idx = [NSMutableArray array];
                for (NSUInteger i = 0; i < [names count]; i++) [idx addObject:@(i)];
                [idx sortWithOptions:NSSortStable usingComparator:^NSComparisonResult(NSNumber *x, NSNumber *y) {
                    NSUInteger p = KPOrderIndex(order, names[x.unsignedIntegerValue]), q = KPOrderIndex(order, names[y.unsignedIntegerValue]);
                    return p < q ? NSOrderedAscending : p > q ? NSOrderedDescending : NSOrderedSame;
                }];
                NSMutableArray *t2 = [NSMutableArray array], *n2 = [NSMutableArray array], *e2 = [NSMutableArray array];
                for (NSNumber *i in idx) { [t2 addObject:thumbs[i.unsignedIntegerValue]]; [n2 addObject:names[i.unsignedIntegerValue]]; [e2 addObject:entries[i.unsignedIntegerValue]]; }
                thumbs = t2; names = n2; entries = e2;
            }
        }
        if (path) {      // the items' shown names (LibraryItems.strings), after the order, which goes by their own names
            NSString *stem = [[path lastPathComponent] stringByDeletingPathExtension];
            for (NSUInteger i = 0; i < [names count]; i++) names[i] = KPLibraryItemName(stem, names[i]);
        }
    }
    self.trayEntries = entries;
    self.trayCategory = category;
    KPEaselView *e = self.easel;
    NSString *title = category >= 0 && category < (NSInteger)[self.trayCategories count] ? self.trayCategories[(NSUInteger)category] : @"";
    NSDictionary *attrs = KPTrayFieldAttributes();
    NSRect field = self.trayBrowserKind != 7 ? NSMakeRect(165, 708, 155, 28) : NSMakeRect(157, 683, 170, 28);      // the list's field: 18901's is lower and narrower than the 3D animations' 18900
    [e setLabel:[[[NSAttributedString alloc] initWithString:title attributes:attrs] autorelease] inRect:field forMessage:18801];
    KPOptionsShown = KPOptionsLibrary;
    [e setOptions:thumbs firstSlot:KPTrayLibrarySlot(self.trayBrowserKind) chosen:-1];
    BOOL k0IsDraggable = self.trayBrowserKind == 0 || self.trayBrowserKind == 1 || self.trayBrowserKind == 9 || self.trayBrowserKind == 8;      // backgrounds and toons are picked when the press lets go, so a drag does not pick them
    e.optionActsOnRelease = k0IsDraggable;
    e.optionNames = names;
}

- (void)chooseTrayEntry:(NSInteger)i
{
    if (i < 0 || i >= (NSInteger)[self.trayEntries count]) return;
    NSArray *entry = self.trayEntries[(NSUInteger)i];
    if (self.trayBrowserKind == 4) {      // a stamp
        if (![self useStampEntry:entry]) NSBeep();
        return;
    }
    if (self.trayBrowserKind == 5) {      // a sound: on the page as a sound object, played once
        if (![self addLibrarySound:entry]) NSBeep();
        return;
    }
    if (self.trayBrowserKind == 6) {      // a movie: the shell has no movie objects on the page, so it plays in the movie window
        if (![self playMovieEntry:entry]) NSBeep();
        return;
    }
    if (self.trayBrowserKind == 7) {      // a 3D toon: picked, to be dragged onto the page (dragTrayItem places it where it is let go)
        self.lastToonEntry = entry;
        return;
    }
    if (self.trayBrowserKind == 8) {      // a regular toon plays in the toon window (the page takes only 3D ones); a movie tool waits for a press on the picture
        if (![entry[0] length]) self.canvas.movieToolIndex = [entry[1] intValue];
        else [self playToonEntry:entry];
        return;
    }
    if (self.trayBrowserKind == 2 || self.trayBrowserKind == 3) {      // a sticker: held for a drag onto the page (the tool in hand stays; it is not a stamp)
        CGImageRef image = [self copyStickerImage:entry];
        if (!image) { NSBeep(); return; }
        CGImageRelease(KPHeldSticker);
        KPHeldSticker = image;
        return;
    }
    if (![self setBackgroundFromEntry:entry]) NSBeep();
}

// The picture of a Backgrounds tray entry (the caller releases it), nil when the archive has none.
- (CGImageRef)copyBackgroundImage:(NSArray *)entry
{
    MHKArchive *a = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
    size_t n = 0;
    const uint8_t *d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), [entry count] > 1 ? [entry[1] unsignedShortValue] : 1, &n) : NULL;
    CGImageRef img = d ? MHKImageCreate(d, n, NULL) : NULL;
    if (a) MHKArchiveClose(a);
    return img;
}

// A Backgrounds tray entry as the page's background (a click, or a drag let go over the page).
- (BOOL)setBackgroundFromEntry:(NSArray *)entry
{
    CGImageRef img = [self copyBackgroundImage:entry];
    if (!img) return NO;
    self.canvas.backgroundImage = [[[NSImage alloc] initWithCGImage:img size:NSZeroSize] autorelease];
    CGImageRelease(img);
    return YES;
}

// A sticker, a stamp or a 3D toon dragged off the option row (the press has picked it): it follows the pointer at the size it will have on the
// page. Let go over the page, a sticker floats there to be dragged into place (a press beside it sets it down), a stamp is stamped there as a
// click of the stamp tool would, a 3D toon is placed there (and a press on it while its tray is up drags it again); let go off the page, nothing.
- (void)dragTrayItem:(NSInteger)index to:(NSPoint)at dropped:(BOOL)dropped
{
    static NSImageView *ghost;
    NSView *content = [self.window contentView];
    BOOL sticker = KPOptionsShown == KPOptionsLibrary && (self.trayBrowserKind == 2 || self.trayBrowserKind == 3) && KPHeldSticker;
    BOOL stamp = ((KPOptionsShown == KPOptionsLibrary && self.trayBrowserKind == 4) || KPOptionsShown == KPOptionsStamps) && self.canvas.tool == KPToolStamp;
    BOOL toon = KPOptionsShown == KPOptionsLibrary && (self.trayBrowserKind == 7 || self.trayBrowserKind == 8) && index >= 0 && index < (NSInteger)[self.trayEntries count] && [self.trayEntries[(NSUInteger)index][0] length];      // a movie tool (no archive) is not a toon
    BOOL background = KPOptionsShown == KPOptionsLibrary && (self.trayBrowserKind == 0 || self.trayBrowserKind == 1 || self.trayBrowserKind == 9) && index >= 0 && index < (NSInteger)[self.trayEntries count];
    if ((!sticker && !stamp && !toon && !background) || !content) { [ghost removeFromSuperview]; return; }
    if (!dropped) {
        CGImageRef img = NULL;
        double toonScale = 1;
        if (toon) {      // the toon's first frame at the size it will have on the page
            NSString *name = nil;
            NSData *data = [self toonDataOfEntry:self.trayEntries[(NSUInteger)index] name:&name];
            MHK3DA *t = data ? MHK3DACreate([data bytes], [data length]) : NULL;
            if (t && MHK3DAFrameCount(t)) img = MHK3DACreateImage(t, 0, 0);
            MHK3DAFree(t);
            toonScale = [self placedScaleOfToonEntry:self.trayEntries[(NSUInteger)index] data:data name:name];
        } else if (background) img = [self copyBackgroundImage:self.trayEntries[(NSUInteger)index]];
        else img = sticker ? CGImageRetain(KPHeldSticker) : [self.canvas copyStampImage];
        CGFloat k = self.canvas.pixelsPerPoint;
        NSSize points = background && img ? NSMakeSize(180, 180.0 * (double)CGImageGetHeight(img) / (double)MAX((size_t)1, CGImageGetWidth(img))) : sticker || toon ? NSMakeSize(CGImageGetWidth(img) * toonScale / k, CGImageGetHeight(img) * toonScale / k) : [self.canvas stampViewSize];
        NSSize size = [self.canvas convertSize:points toView:content];
        if (!img || size.width == 0) { CGImageRelease(img); return; }
        if (!ghost) { ghost = [[NSImageView alloc] initWithFrame:NSZeroRect]; ghost.imageScaling = NSImageScaleAxesIndependently; ghost.alphaValue = 0.85; }
        if (ghost.superview != content) { ghost.image = nil; [content addSubview:ghost positioned:NSWindowAbove relativeTo:nil]; }
        if (!ghost.image) ghost.image = [[[NSImage alloc] initWithCGImage:img size:NSZeroSize] autorelease];
        CGImageRelease(img);
        NSPoint p = [content convertPoint:at fromView:nil];
        size = NSMakeSize(fabs(size.width), fabs(size.height));
        ghost.frame = NSMakeRect(round(p.x - size.width / 2), round(p.y - size.height / 2), size.width, size.height);
        return;
    }
    [ghost removeFromSuperview];
    ghost.image = nil;
    NSPoint p = [self.canvas convertPoint:at fromView:nil];
    if (self.canvas.isHiddenOrHasHiddenAncestor || !NSPointInRect(p, self.canvas.bounds)) return;      // let go off the page: nothing
    if (sticker) { [self.canvas floatSticker:KPHeldSticker centredAt:p]; return; }
    if (background) { if (![self setBackgroundFromEntry:self.trayEntries[(NSUInteger)index]]) NSBeep(); return; }      // a background let go over the page becomes it
    if (toon) {
        NSArray *entry = self.trayEntries[(NSUInteger)index];
        self.lastToonEntry = entry;
        if (![self placeToonEntry:entry atPoint:[self.canvas threeDPointForViewPoint:p]]) NSBeep();
        return;
    }
    for (int up = 0; up < 2; up++) {
        NSEvent *e = [NSEvent mouseEventWithType:up ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:0 windowNumber:self.window.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1];
        if (up) [self.canvas mouseUp:e]; else [self.canvas mouseDown:e];
    }
}

// The Animations tray (MBTN 18902 the tabs over 18900, the 3D list and its arrows, or 18901, the regular one's) with its libraries in the browser.
- (void)showAnimationsTab:(BOOL)threeD
{
    [self dropTrayBrowser];
    if (![self hasThreeDToons]) {      // 3X: the tray is the regular toons' list alone, with no 3D and Regular tabs
        [self.easel showTrayTables:@[@18901] backdrop:0];
        [self showTrayBrowserKind:8];
        return;
    }
    [self.easel showTrayTables:@[@18902, threeD ? @18900 : @18901] backdrop:0];      // the regular list's own field (18901, messages 18801 to 18803 too)
    [self showTrayBrowserKind:threeD ? 7 : 8];
}

// The previous or next library of the tray's list, round from the last to the first.
- (void)stepTrayLibrary:(int)step
{
    NSInteger n = (NSInteger)[self.trayCategories count];
    if (!n || !self.trayLibraryShown) { NSBeep(); return; }
    [self fillTrayBrowserCategory:((self.trayCategory + step) % n + n) % n];
}

// A library tray's field (the category list, the stamp set's name): the name centred in Lucida Grande 12, plain and black, as the
// original's (the system font of 10.6; the recording's "3D Scenes", "Celebrate", "Ad Lib").
static NSDictionary *KPTrayFieldAttributes(void)
{
    NSMutableParagraphStyle *centred = [[[NSMutableParagraphStyle alloc] init] autorelease];
    centred.alignment = NSTextAlignmentCenter;
    centred.lineBreakMode = NSLineBreakByTruncatingTail;
    NSFont *font = [NSFont fontWithName:@"LucidaGrande" size:12] ?: [NSFont systemFontOfSize:12];
    return @{NSFontAttributeName: font, NSForegroundColorAttributeName: [NSColor blackColor], NSParagraphStyleAttributeName: centred};
}

// A field's menu as the original's pop-up: the checked item over the field, the menu at least as wide as it, in the field's font.
static void KPPopUpFieldMenu(NSMenu *menu, KPEaselView *easel, int message, NSInteger chosen)
{
    menu.font = KPTrayFieldAttributes()[NSFontAttributeName];
    NSRect field = [easel rectForMessage:message];
    NSMenuItem *on = chosen >= 0 && chosen < [menu numberOfItems] ? [menu itemAtIndex:chosen] : nil;
    if (NSIsEmptyRect(field)) {
        NSEvent *e = [NSApp currentEvent];
        [menu popUpMenuPositioningItem:on atLocation:e ? [easel convertPoint:e.locationInWindow fromView:nil] : NSZeroPoint inView:easel];
        return;
    }
    menu.minimumWidth = field.size.width;
    [menu popUpMenuPositioningItem:on atLocation:NSMakePoint(NSMinX(field), NSMinY(field) + 4) inView:easel];      // the easel is flipped: the item's top on the field's
}

// A press on the list's field: its categories as a menu, the one shown checked.
- (void)showTrayLibraryMenu
{
    if (![self.trayCategories count] || !self.trayLibraryShown) { NSBeep(); return; }
    NSMenu *menu = [[[NSMenu alloc] initWithTitle:@"Libraries"] autorelease];
    for (NSUInteger k = 0; k < [self.trayCategories count]; k++) {
        NSMenuItem *item = [[[NSMenuItem alloc] initWithTitle:self.trayCategories[k] action:@selector(chooseTrayLibrary:) keyEquivalent:@""] autorelease];
        item.target = self;
        item.tag = (NSInteger)k;
        item.state = (NSInteger)k == self.trayCategory ? NSControlStateValueOn : NSControlStateValueOff;
        [menu addItem:item];
    }
    if (getenv("KP3D_CLICKTEST") || getenv("KP3D_SELFTEST")) { [self chooseTrayLibrary:[menu itemAtIndex:[menu numberOfItems] - 1]]; return; }
    KPPopUpFieldMenu(menu, self.easel, 18801, self.trayCategory);
}

- (void)chooseTrayLibrary:(NSMenuItem *)item { if (self.trayLibraryShown) [self fillTrayBrowserCategory:item.tag]; }

- (BOOL)addLibrarySound:(NSArray *)entry
{
    MHKArchive *a = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
    size_t n = 0;
    const uint8_t *d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'W', 'A', 'V'), [entry[1] unsignedShortValue], &n) : NULL;
    int16_t *samples = NULL;
    unsigned rate = 0;
    size_t count = d ? MHKSoundDecode(d, n, &samples, &rate) : 0;
    if (a) MHKArchiveClose(a);
    BOOL added = count && rate && [self.canvas addSoundSamples:samples count:count rate:rate];
    free(samples);
    if (added) [self.canvas playSoundObjectAtIndex:self.canvas.soundObjectCount - 1];
    return added;
}

- (void)showStampPanel:(id)sender { [self showLibraryPanelKind:2]; }

- (void)showLibraryPanelKind:(int)kind
{
    NSArray *entries = kind == 0 ? [self toonEntries] : kind == 1 ? [self stickerEntries] : kind == 3 ? [self frameEntries] : [self stampEntries];
    if (![entries count])
        return;
    // the stamp panel has a tab per set (one Stamps library each, RStampPanel's sets), at most RLIB_MAX_TABS of them
    NSMutableArray *stampSetPaths = [NSMutableArray array];
    for (NSArray *set in [self stampSetEntries])
        if ([stampSetPaths count] < RLIB_MAX_TABS)
            [stampSetPaths addObject:set[0][0]];
    if (!self.panelList)
        self.panelList = malloc(sizeof(RLibraryList));
    RLibraryListInit(self.panelList);
    self.panelEntries = [NSMutableDictionary dictionary];
    self.panelKind = kind;
    for (NSArray *entry in entries) {
        NSString *name = kind == 3 ? entry[3] : [NSString stringWithFormat:@"%@ #%@", [[entry[0] lastPathComponent] stringByDeletingPathExtension], entry[1]];
        self.panelEntries[name] = entry;
        // the toons' first category is the 2D ones (1), the stickers' second the flags, the stamps have one list
        int category = kind == 3 ? [entry[4] intValue] : kind == 0 ? ![entry[2] boolValue] : kind == 1 ? [[entry[0] lastPathComponent] hasPrefix:@"Flags"] : (int)[stampSetPaths indexOfObject:entry[0]];
        RLibraryListAddCategory(self.panelList, [name UTF8String], category);
    }
    RLibraryListSort(self.panelList);
    static const int toonCategories[2] = {1, 0}, stickerCategories[2] = {0, 1}, frameCategories[3] = {0, 1, 2};
    int stampCategories[RLIB_MAX_TABS];
    NSMutableArray *stampTitles = [NSMutableArray array];
    for (NSUInteger t = 0; t < RLIB_MAX_TABS; t++) {
        stampCategories[t] = (int)t;
        // the set's library name cut to the tab's width ("Adv" for Adventure.klb)
        NSString *setName = t < [stampSetPaths count] ? [[stampSetPaths[t] lastPathComponent] stringByDeletingPathExtension] : @"";
        NSString *cut = [setName substringToIndex:MIN((NSUInteger)3, [setName length])];
        unichar last = [setName length] > 3 ? [setName characterAtIndex:[setName length] - 1] : 0;
        if (last >= '0' && last <= '9')     // "To1" and "To2" for 3X's Toonies1 and Toonies2
            cut = [NSString stringWithFormat:@"%@%C", [setName substringToIndex:2], last];
        [stampTitles addObject:cut];
    }
    while ([stampTitles count] > MAX([stampSetPaths count], 2))
        [stampTitles removeLastObject];
    NSCountedSet *cuts = [[[NSCountedSet alloc] initWithArray:stampTitles] autorelease];
    for (NSUInteger t = 0; t < [stampSetPaths count] && t < [stampTitles count]; t++) {      // two sets cut to the same title ("Write Away",
        NSString *setName = [[stampSetPaths[t] lastPathComponent] stringByDeletingPathExtension];      // "Write Stuff"): the second word's initial
        NSArray *words = [setName componentsSeparatedByString:@" "];
        if ([words count] < 2 || [[words lastObject] length] == 0 || [setName length] < 2) continue;
        if ([cuts countForObject:stampTitles[t]] > 1) stampTitles[t] = [NSString stringWithFormat:@"%@%@", [setName substringToIndex:2], [[words lastObject] substringToIndex:1]];
    }
    NSMutableArray *frameTitles = [NSMutableArray array];   // "Adv", "Eve", "Fan" (2.2.4); "Ave", "Dia", "Fan" (Spanish Edition)
    for (NSString *c in KPFrameCategoryNames()) {
        NSString *plain = [c stringByFoldingWithOptions:NSDiacriticInsensitiveSearch locale:nil];
        [frameTitles addObject:[plain substringToIndex:MIN((NSUInteger)3, [plain length])]];
    }
    KPAppDelegate *me = self;
    NSArray *titles = kind == 0 ? ([self hasThreeDToons] ? @[@"Toons", @"3D toons"] : @[@"Toons"]) : kind == 1 ? @[@"Stickers", @"Flags"] : kind == 3 ? frameTitles : stampTitles;
    self.panelView = [[[KPLibraryPanelView alloc] initWithList:self.panelList categories:kind == 0 ? toonCategories : kind == 1 ? stickerCategories : kind == 3 ? frameCategories : stampCategories tabTitles:titles onChoose:^(int item) {
        NSArray *entry = me.panelEntries[[NSString stringWithUTF8String:me.panelList->items[item].name]];
        if (!entry)
            return;
        if (me.panelKind == 0)
            [me playToonEntry:entry];
        else if (me.panelKind == 3)
            [me useFrameEntry:entry];
        else if (me.panelKind == 1)
            [me useStickerEntry:entry];
        else
            [me useStampEntry:entry];
    }] autorelease];
    if (!self.panelWindow) {
        self.panelWindow = [[[NSWindow alloc] initWithContentRect:[self.panelView frame] styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
        [self.panelWindow setReleasedWhenClosed:NO];
    }
    [self.panelWindow setTitle:kind == 0 ? @"Toon panel" : kind == 1 ? @"Sticker panel" : kind == 3 ? @"Frame panel" : @"Stamp panel"];
    [self.panelWindow setContentView:self.panelView];
    [self.panelWindow center];
    [self.panelWindow makeKeyAndOrderFront:nil];
    [self.panelWindow makeFirstResponder:self.panelView];
}

// Makes the next sticker (the SWF of Stickers/*.klb, drawn at twice its stage size) the stamp.
// The stickers of Stickers/*.klb as {library path, id}.
- (NSArray *)stickerEntries
{
    const char *root = getenv("KP3D_LIBRARIES");
    if (!root)
        return nil;
    NSArray *names = KPLibraryNames(@"Stickers");
    NSMutableArray *stickers = [NSMutableArray array]; // {library path, id}
    for (NSString *name in names) {
        if (![[name pathExtension] isEqualToString:@"klb"])
            continue;
        NSString *path = KPLibraryPath(@"Stickers", name);
        MHKArchive *archive = MHKArchiveOpen([path fileSystemRepresentation]);
        if (!archive)
            continue;
        uint16_t ids[1024];
        uint32_t count = MHKArchiveResourceIDs(archive, MHK_TYPE('t', 'S', 'W', 'F'), ids, 1024);
        for (uint32_t i = 0; i < count && i < 1024; i++)
            [stickers addObject:@[path, @(ids[i])]];
        MHKArchiveClose(archive);
    }
    return stickers;
}

// Makes the sticker (the SWF of a Stickers library entry, drawn at twice its stage size) the stamp; NO when it cannot be drawn.
// A sticker's picture (its SWF drawn at twice its size, as the page's pixels are), NULL when it has none; the caller releases it.
- (CGImageRef)copyStickerImage:(NSArray *)entry
{
    MHKArchive *archive = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
    size_t length = 0;
    const uint8_t *data = archive ? MHKArchiveResourceData(archive, MHK_TYPE('t', 'S', 'W', 'F'), [entry[1] unsignedShortValue], &length) : NULL;
    MHKSWF *swf = data ? MHKSWFCreate(data, length) : NULL;
    if (archive)
        MHKArchiveClose(archive);
    double w = 0, h = 0;
    if (swf)
        MHKSWFSize(swf, &w, &h);
    CGImageRef image = NULL;
    if (swf && w >= 1 && h >= 1 && w <= 1000 && h <= 1000) {
        CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
        CGContextRef context = CGBitmapContextCreate(NULL, (size_t)ceil(w * 2), (size_t)ceil(h * 2), 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
        CGColorSpaceRelease(space);
        MHKSWFDrawFrame(swf, 0, context, 2);
        image = CGBitmapContextCreateImage(context);
        CGContextRelease(context);
    }
    MHKSWFFree(swf);
    return image;
}

// The debug layout's sticker panels: the sticker becomes the stamp.
- (BOOL)useStickerEntry:(NSArray *)entry
{
    CGImageRef image = [self copyStickerImage:entry];
    if (!image) return NO;
    self.canvas.tool = KPToolStamp;
    [self.canvas setStampImage:image natural:YES];      // drawn at twice its size, as the page's pixels are: it goes down at its own size
    CGImageRelease(image);
    return YES;
}

static CGImageRef KPHeldSticker;      // the sticker picked in the Stickers tray, waiting to be dragged onto the page

// Makes the next sticker the stamp.
- (void)nextSticker:(id)sender
{
    NSArray *stickers = [self stickerEntries];
    for (NSUInteger tries = 0; tries < [stickers count]; tries++) {
        if ([self useStickerEntry:stickers[(self.stickerIndex + tries) % [stickers count]]]) {
            self.stickerIndex = (self.stickerIndex + tries + 1) % [stickers count];
            return;
        }
    }
}

// Makes the next 3D toon (first frame of each t3DA resource of Toons/3D*.klb) the stamp.
- (void)nextToon:(id)sender
{
    const char *root = getenv("KP3D_LIBRARIES");
    if (!root)
        return;
    NSArray *names = KPLibraryNames(@"Toons");
    NSMutableArray *toons = [NSMutableArray array]; // {library path, id}
    for (NSString *name in names) {
        if (![[name pathExtension] isEqualToString:@"klb"] || ![name hasPrefix:@"3D"])
            continue;
        NSString *path = KPLibraryPath(@"Toons", name);
        MHKArchive *archive = MHKArchiveOpen([path fileSystemRepresentation]);
        if (!archive)
            continue;
        uint16_t ids[512];
        uint32_t count = MHKArchiveResourceIDs(archive, MHK_TYPE('t', '3', 'D', 'A'), ids, 512);
        for (uint32_t i = 0; i < count; i++)
            [toons addObject:@[path, @(ids[i])]];
        MHKArchiveClose(archive);
    }
    if (![toons count])
        return;
    NSArray *entry = toons[self.toonIndex++ % [toons count]];
    MHKArchive *archive = MHKArchiveOpen([entry[0] fileSystemRepresentation]);
    if (!archive)
        return;
    size_t length;
    const uint8_t *data = MHKArchiveResourceData(archive, MHK_TYPE('t', '3', 'D', 'A'), [entry[1] unsignedShortValue], &length);
    MHK3DA *toon = MHK3DACreate(data, length);
    CGImageRef image = toon ? MHK3DACreateImage(toon, 0, 0) : NULL;
    if (image) {
        self.canvas.tool = KPToolStamp;
        [self.canvas setStampImage:image];
        CGImageRelease(image);
    }
    MHK3DAFree(toon);
    MHKArchiveClose(archive);
}

// File > Open Picture and Save Picture: the Navigation shim's dialogs (QDNavGetFile and QDNavPutFile) and the canvas's picture calls.
- (void)openPicture:(id)sender
{
    QDNavOptions options;
    QDNavDefaultOptions(&options);
    strcpy(options.title, "Open Picture");
    static const char *types[] = {"kpx", "png", "jpg", "jpeg", "tif", "tiff", "gif", "bmp"};
    for (int i = 0; i < 8; i++) strcpy(options.fileExtensions[i], types[i]);
    options.fileExtensionCount = 8;
    QDFSSpec spec;
    char path[1536];
    if (QDNavGetFile(&options, &spec) != QDNavNoErr || QDFSSpecPath(&spec, path, sizeof path) != QDFileNoErr) return;
    NSString *file = [NSString stringWithUTF8String:path];
    BOOL document = [[[file pathExtension] lowercaseString] isEqualToString:@"kpx"];   // a document is the original's resource archive
    if (!(document ? [self.canvas openDocumentAtPath:file] : [self.canvas openPictureAtPath:file])) NSBeep();
    else { self.savedChangeCount = self.canvas.changeCount; self.pictureName = [[file lastPathComponent] stringByDeletingPathExtension]; }
}

- (void)savePicture:(id)sender { [self savePictureAsked]; }

// The save panel, then the save; YES when the picture was written.
- (BOOL)savePictureAsked
{
    QDNavOptions options;
    QDNavDefaultOptions(&options);
    strcpy(options.title, "Save Picture");
    strcpy(options.defaultName, "My Picture.kpx");
    if (self.pictureName.length) snprintf(options.defaultName, sizeof options.defaultName, "%s.kpx", [self.pictureName UTF8String]);      // the page's name, KidPix2 for a new one
    if (self.pendingSaveName.length) {
        snprintf(options.defaultName, sizeof options.defaultName, "%s.kpx", [self.pendingSaveName UTF8String]);
        self.pendingSaveName = nil;
    }
    QDFSSpec spec;
    char path[1536];
    if (QDNavPutFile(&options, &spec) != QDNavNoErr || QDFSSpecPath(&spec, path, sizeof path) != QDFileNoErr) return NO;
    NSString *file = [NSString stringWithUTF8String:path];
    BOOL document = [[[file pathExtension] lowercaseString] isEqualToString:@"kpx"];
    if (!(document ? [self.canvas saveDocumentToPath:file] : [self.canvas savePictureToPath:file])) { NSBeep(); return NO; }
    self.savedChangeCount = self.canvas.changeCount;
    self.pictureName = [[file lastPathComponent] stringByDeletingPathExtension];
    return YES;
}

- (void)openUserGuide:(id)sender
{
    const char *res = getenv("KP3D_RESOURCES");
    if (res) [[NSWorkspace sharedWorkspace] openURL:[NSURL fileURLWithPath:KPResourcePath([NSString stringWithUTF8String:res], @"en.lproj/Kid Pix User Guide.pdf")]];
}

- (void)chooseTextFont:(NSMenuItem *)item
{
    [self.canvas setTextFontName:item.representedObject];
    [self showTextTrayLabels];
    [self.window makeFirstResponder:self.canvas];
}

static NSArray<AVSpeechSynthesisVoice *> *KPReadAloudVoices(void);
static NSString *KPReadVoiceID(void);
static AVSpeechSynthesisVoice *KPDefaultReadAloudVoice(void);

// The Text tray's three fields: the font's name in its own face, the size, and the read-aloud voice (measured on the tray's art). 3X draws them further right than 2.2.4.
- (void)showTextTrayLabels
{
    if (self.easel.trayTable != 9383) return;
    NSString *ps = self.canvas.textFontName ?: @"Helvetica";
    NSFont *face = [NSFont fontWithName:ps size:15] ?: [NSFont systemFontOfSize:15];
    NSDictionary *dark = @{NSForegroundColorAttributeName: [NSColor colorWithDeviceRed:0.1 green:0.12 blue:0.3 alpha:1]};
    NSMutableDictionary *attrs = [[dark mutableCopy] autorelease];
    attrs[NSFontAttributeName] = face;
    [self.easel setLabel:[[[NSAttributedString alloc] initWithString:face.displayName ?: ps attributes:attrs] autorelease] inRect:NSMakeRect(171, 659, 100, 30) forMessage:210];
    attrs[NSFontAttributeName] = KPLoginFont();      // Lucida Grande bold, as the original's fields
    NSString *size = [NSString stringWithFormat:@"%.0f", self.canvas.textSize / [self.canvas pageScale]];      // in the original's points
    [self.easel setLabel:[[[NSAttributedString alloc] initWithString:size attributes:attrs] autorelease] inRect:NSMakeRect(322, 659, 26, 30) forMessage:211];
    NSString *voiceID = KPReadVoiceID();
    AVSpeechSynthesisVoice *voice = voiceID ? [AVSpeechSynthesisVoice voiceWithIdentifier:voiceID] : nil;
    NSString *name = voice.name ?: KPDefaultReadAloudVoice().name ?: @"";
    attrs[NSFontAttributeName] = KPMenuFont();       // the voice's name in the original's Lucida Grande, not today's system font
    [self.easel setLabel:[[[NSAttributedString alloc] initWithString:name attributes:attrs] autorelease] inRect:NSMakeRect(654, 675, 98, 30) forMessage:231];
}

// The arrows beside the size: the open text's selection (or all of it) two points bigger or smaller, else the size of the next box.
- (void)stepTextSize:(double)step
{
    step *= [self.canvas pageScale];      // the sizes are the original's points; the page is in its own pixels
    if (self.canvas.editingText) [self.canvas changeTextStyleBold:0 italic:0 sizeStep:step];
    else self.canvas.nextTextSize = MAX(8, self.canvas.textSize + step);
}

// The arrows beside the Text tray's font name: the previous or next of the original's fonts, wrapping.
- (void)stepTextFont:(int)step
{
    NSArray *fonts = KPTextFonts();
    if (![fonts count]) { NSBeep(); return; }
    NSUInteger at = self.canvas.textFontName ? [fonts indexOfObject:self.canvas.textFontName] : NSNotFound;
    NSInteger next = at == NSNotFound ? (step > 0 ? 0 : (NSInteger)[fonts count] - 1) : (((NSInteger)at + step) % (NSInteger)[fonts count] + (NSInteger)[fonts count]) % (NSInteger)[fonts count];
    [self.canvas setTextFontName:fonts[(NSUInteger)next]];
}

// The size box: the sizes to pick from, applied to the open text (its selection, else all of it).
- (void)showTextSizeMenu
{
    NSMenu *menu = [[[NSMenu alloc] initWithTitle:@"Sizes"] autorelease];
    for (NSNumber *n in @[@9, @12, @14, @18, @24, @36, @48, @72]) {
        NSMenuItem *item = [[[NSMenuItem alloc] initWithTitle:[n stringValue] action:@selector(chooseTextSize:) keyEquivalent:@""] autorelease];
        item.target = self;
        item.tag = [n integerValue];
        item.state = (NSInteger)round(self.canvas.textSize / [self.canvas pageScale]) == [n integerValue] ? NSControlStateValueOn : NSControlStateValueOff;
        [menu addItem:item];
    }
    menu.font = KPMenuFont();
    NSEvent *e = [NSApp currentEvent];
    [menu popUpMenuPositioningItem:nil atLocation:e ? [self.easel convertPoint:e.locationInWindow fromView:nil] : NSZeroPoint inView:self.easel];
}

- (void)chooseTextSize:(NSMenuItem *)item
{
    [self stepTextSize:(double)item.tag - self.canvas.textSize / [self.canvas pageScale]];
    [self showTextTrayLabels];
    [self.window makeFirstResponder:self.canvas];
}

// Read out loud: the page's words in the chosen voice (the KPReadAloudVoice default), with the Say It This Way pronunciations put in.
static AVSpeechSynthesizer *KPReadAloudSynth;
static NSArray<AVSpeechSynthesisVoice *> *KPReadAloudVoices(void)      // once a run: the Text tray's fields ask on every key
{
    static NSArray *found;
    if (found) return found;
    NSString *lang = [[[NSLocale preferredLanguages] firstObject] substringToIndex:2] ?: @"en";
    NSMutableArray *voices = [NSMutableArray array];
    for (AVSpeechSynthesisVoice *v in [AVSpeechSynthesisVoice speechVoices]) if ([v.language hasPrefix:lang]) [voices addObject:v];
    [voices sortUsingComparator:^NSComparisonResult(AVSpeechSynthesisVoice *a, AVSpeechSynthesisVoice *b) { return [a.name compare:b.name]; }];
    found = [voices copy];
    return found;
}

// The voice before one is chosen: Alex, as the original opens, when the system has it; else the first.
static AVSpeechSynthesisVoice *KPDefaultReadAloudVoice(void)
{
    for (AVSpeechSynthesisVoice *v in KPReadAloudVoices()) if ([v.name isEqualToString:@"Alex"]) return v;
    return [KPReadAloudVoices() firstObject];
}

// The chosen read-aloud voice (the KPReadAloudVoice default), else the opening one.
static NSString *KPReadVoiceID(void)
{
    return [[NSUserDefaults standardUserDefaults] stringForKey:@"KPReadAloudVoice"] ?: KPDefaultReadAloudVoice().identifier;
}

// The words as they are said: each Say It This Way word (the "Pronunciations" default), whole and in any case, spelled the way it sounds.
static NSString *KPSayItThisWay(NSString *text)
{
    NSDictionary *say = [[NSUserDefaults standardUserDefaults] dictionaryForKey:@"Pronunciations"];
    for (NSString *word in say) {
        NSString *pattern = [NSString stringWithFormat:@"\\b%@\\b", [NSRegularExpression escapedPatternForString:word]];
        NSRegularExpression *re = [NSRegularExpression regularExpressionWithPattern:pattern options:NSRegularExpressionCaseInsensitive error:NULL];
        if (re) text = [re stringByReplacingMatchesInString:text options:0 range:NSMakeRange(0, text.length) withTemplate:[NSRegularExpression escapedTemplateForString:say[word]]];
    }
    return text;
}

- (void)readTextAloud { if (![self speakPageText]) NSBeep(); }

// The page's words said in the chosen voice with the Say It This Way spellings put in; NO when the page has none.
- (BOOL)speakPageText
{
    NSString *text = [self.canvas textToReadAloud];
    if (!text.length) return NO;
    text = KPSayItThisWay(text);
    if (getenv("KP3D_SOUNDLOG")) NSLog(@"read aloud: %@", text);
    if (getenv("KP3D_NOSOUND")) return YES;
    if (!KPReadAloudSynth) KPReadAloudSynth = [[AVSpeechSynthesizer alloc] init];
    [KPReadAloudSynth stopSpeakingAtBoundary:AVSpeechBoundaryImmediate];
    AVSpeechUtterance *u = [AVSpeechUtterance speechUtteranceWithString:text];
    NSString *voice = KPReadVoiceID();
    if (voice) u.voice = [AVSpeechSynthesisVoice voiceWithIdentifier:voice];
    [KPReadAloudSynth speakUtterance:u];
    return YES;
}

- (void)showReadVoiceMenu
{
    NSArray *voices = KPReadAloudVoices();
    if (![voices count]) { NSBeep(); return; }
    NSString *current = KPReadVoiceID();
    NSMenu *menu = [[[NSMenu alloc] initWithTitle:@"Voices"] autorelease];
    for (AVSpeechSynthesisVoice *v in voices) {
        NSMenuItem *item = [[[NSMenuItem alloc] initWithTitle:v.name action:@selector(chooseReadVoice:) keyEquivalent:@""] autorelease];
        item.target = self;
        item.representedObject = v.identifier;
        item.state = [v.identifier isEqualToString:current] ? NSControlStateValueOn : NSControlStateValueOff;
        [menu addItem:item];
    }
    menu.font = KPMenuFont();
    NSEvent *e = [NSApp currentEvent];
    [menu popUpMenuPositioningItem:nil atLocation:e ? [self.easel convertPoint:e.locationInWindow fromView:nil] : NSZeroPoint inView:self.easel];
}

- (void)chooseReadVoice:(NSMenuItem *)item { [[NSUserDefaults standardUserDefaults] setObject:item.representedObject forKey:@"KPReadAloudVoice"]; [self showTextTrayLabels]; }

// The arrows beside the voice list: the previous or next voice, wrapping; its name is said in it.
- (void)stepReadVoice:(int)step
{
    NSArray<AVSpeechSynthesisVoice *> *voices = KPReadAloudVoices();
    if (![voices count]) { NSBeep(); return; }
    NSString *current = KPReadVoiceID();
    NSInteger at = -1, n = (NSInteger)[voices count];
    for (NSInteger i = 0; i < n; i++) if ([voices[(NSUInteger)i].identifier isEqualToString:current]) at = i;
    NSInteger next = at < 0 ? (step > 0 ? 0 : n - 1) : ((at + step) % n + n) % n;
    AVSpeechSynthesisVoice *v = voices[(NSUInteger)next];
    [[NSUserDefaults standardUserDefaults] setObject:v.identifier forKey:@"KPReadAloudVoice"];
    if (getenv("KP3D_NOSOUND")) return;
    if (!KPReadAloudSynth) KPReadAloudSynth = [[AVSpeechSynthesizer alloc] init];
    [KPReadAloudSynth stopSpeakingAtBoundary:AVSpeechBoundaryImmediate];
    AVSpeechUtterance *u = [AVSpeechUtterance speechUtteranceWithString:v.name];
    u.voice = v;
    [KPReadAloudSynth speakUtterance:u];
}

// "Give your page a name" (EnterName of the original): its OK (1396) hands the typed name to `done`, Cancel (1395) closes without it.
- (void)askPageName:(void (^)(NSString *name))done
{
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"EnterName"] : nil;
    if (!view) { done(nil); return; }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Page Name";
    w.releasedWhenClosed = NO;
    NSTextField *field = [[[NSTextField alloc] initWithFrame:NSMakeRect(92, 79, 254, 24)] autorelease];     // in 3X's name box (script 7201, its outline at 88, 76, 262 x 30)
    field.stringValue = @"My Picture";
    field.bordered = NO;
    field.drawsBackground = NO;
    field.focusRingType = NSFocusRingTypeNone;
    field.font = KPLoginFont();
    field.textColor = KPLoginGreen();
    [view addSubview:field];
    __block KPAppDelegate *me = self;
    __block NSWindow *win = w;
    void (^finish)(NSString *) = [[done copy] autorelease];
    view.messageHandler = ^(int message) {
        if (message != KPDialogOK && message != KPDialogCancel) return;
        NSString *name = message == KPDialogOK ? [field.stringValue stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet] : nil;
        [win close];
        me.nameDialog = nil;
        // after the button's press is over and the dialog is down: the save panel's modal run started inside the press left it unseen
        dispatch_async(dispatch_get_main_queue(), ^{ finish(name.length ? name : nil); });
    };
    w.contentView = view;
    self.nameDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
    [w makeFirstResponder:field];
}

- (void)toggleReduced:(NSMenuItem *)item
{
    self.canvas.exportReducedSize = !self.canvas.exportReducedSize;
    [item setState:self.canvas.exportReducedSize ? NSControlStateValueOn : NSControlStateValueOff];
}
- (void)toggleGlasses:(NSMenuItem *)item
{
    self.canvas.threeDGlasses = !self.canvas.threeDGlasses;
    if (item) [item setState:self.canvas.threeDGlasses ? NSControlStateValueOn : NSControlStateValueOff];
}
- (void)undoPainting:(id)sender { if (![self.canvas undo]) NSBeep(); }
- (void)redoPainting:(id)sender { if (![self.canvas redo]) NSBeep(); }

- (BOOL)validateMenuItem:(NSMenuItem *)item
{
    if ([item action] == @selector(toggleSlideManualAdvance:)) { [item setState:self.slideManualAdvance ? NSControlStateValueOn : NSControlStateValueOff]; return YES; }
    if ([item action] == @selector(undoPainting:)) return self.canvas.canUndo;
    if ([item action] == @selector(redoPainting:)) return self.canvas.canRedo;
    return YES;
}

// File > Export With Toons / Export As Anaglyph (tag 1): the painting with the placed 3D toons laid in, as a PNG, JPEG, TIFF, GIF or BMP.
- (void)exportPicture:(NSMenuItem *)item
{
    QDNavOptions options;
    QDNavDefaultOptions(&options);
    strcpy(options.title, [item tag] == 1 ? "Export As Anaglyph" : "Export With Toons");
    strcpy(options.defaultName, "My Picture.png");
    QDFSSpec spec;
    char path[1536];
    if (QDNavPutFile(&options, &spec) != QDNavNoErr || QDFSSpecPath(&spec, path, sizeof path) != QDFileNoErr) return;
    if (![self.canvas exportPictureToPath:[NSString stringWithUTF8String:path] anaglyph:[item tag] == 1]) NSBeep();
}

// File > Add Page to Slide Show: the page as it is (with its toons) joins the Slide Show, 3 seconds on screen. Save Slide Show, Open Slide Show and
// Export Slide Show Movie work on that show; opening one replaces it.
- (void)addSlide:(id)sender
{
    CGImageRef page = [self.canvas flattenedPictureWithToons:YES anaglyph:self.canvas.threeDGlasses];
    if (!self.slideShow) self.slideShow = [[[KPSlideShow alloc] init] autorelease];
    BOOL added = page && [self.slideShow addPage:page seconds:[KPPreferences doubleForTag:KPPrefSlideInterval]];
    CGImageRelease(page);
    if (!added) { NSBeep(); return; }
    if (self.pictureName) [self.slideShow setName:self.pictureName atIndex:[self.slideShow count] - 1];
    [self.slideShow setText:[self.canvas textToReadAloud] atIndex:[self.slideShow count] - 1];     // for Play Text
    if (self.slideListView.changeHandler) self.slideListView.changeHandler();     // an open slide list grows with the show
    [self updateFlipbookCounter];
    if (self.canvas.soundObjectCount) {   // the page's sounds, mixed, start with the slide
        NSMutableArray *sounds = [NSMutableArray array];
        for (NSUInteger i = 0; i < self.canvas.soundObjectCount; i++)
            [sounds addObject:@{@"pcm": [self.canvas soundObjectSamplesAtIndex:i], @"rate": @([self.canvas soundObjectRateAtIndex:i])}];
        NSData *mix = KPMixSounds(sounds, 44100);
        if (mix) [self.slideShow setSoundSamples:[mix bytes] count:[mix length] / sizeof(int16_t) rate:44100 atIndex:self.slideShow.count - 1];
    }
}

- (NSString *)slideShowPathFor:(BOOL)save title:(const char *)title name:(const char *)name extension:(const char *)ext
{
    QDNavOptions options;
    QDNavDefaultOptions(&options);
    strcpy(options.title, title);
    if (save) strcpy(options.defaultName, name);
    if (ext) { strcpy(options.fileExtensions[0], ext); options.fileExtensionCount = 1; }
    QDFSSpec spec;
    char path[1536];
    int16_t err = save ? QDNavPutFile(&options, &spec) : QDNavGetFile(&options, &spec);
    if (err != QDNavNoErr || QDFSSpecPath(&spec, path, sizeof path) != QDFileNoErr) return nil;
    return [NSString stringWithUTF8String:path];
}

- (void)saveSlideShow:(id)sender
{
    NSString *path = [self slideShowPathFor:YES title:"Save Slide Show" name:"My Slide Show.ksd" extension:NULL];
    if (!path) return;
    if (![self.slideShow saveToPath:path]) { NSBeep(); return; }
    self.slideShowTitle = [[path lastPathComponent] stringByDeletingPathExtension];
    self.slideShowPath = path;
    [self rememberSavedSlideShow:path];
    [self showSlideTitles];
}

// The Saved Slide Shows tube "shows only those Slide Shows which were saved by the current Kid Pix user" (user guide): each user's saved shows
// are kept in the KidPixSavedSlideShows default (user name -> paths, oldest first; "" with no user), and the tube lists those still on disk.
- (NSString *)slideShowUser { return [[NSUserDefaults standardUserDefaults] stringForKey:@"KidPixCurrentUser"] ?: @""; }

- (NSArray *)savedSlideShowPaths
{
    NSArray *all = [[NSUserDefaults standardUserDefaults] dictionaryForKey:@"KidPixSavedSlideShows"][[self slideShowUser]];
    NSMutableArray *kept = [NSMutableArray array];
    for (id path in all) if ([path isKindOfClass:[NSString class]] && [[NSFileManager defaultManager] fileExistsAtPath:path]) [kept addObject:path];
    return kept;
}

- (void)rememberSavedSlideShow:(NSString *)path
{
    NSUserDefaults *d = [NSUserDefaults standardUserDefaults];
    NSMutableDictionary *all = [[[d dictionaryForKey:@"KidPixSavedSlideShows"] mutableCopy] autorelease] ?: [NSMutableDictionary dictionary];
    NSMutableArray *mine = [[[self savedSlideShowPaths] mutableCopy] autorelease];
    [mine removeObject:path];
    [mine addObject:path];
    all[[self slideShowUser]] = mine;
    [d setObject:all forKey:@"KidPixSavedSlideShows"];
}

// The Edit Transitions switch shows its side: ON lit (5031's last frame, the light coming on) or dim (5032's), OFF lit (5266's) or dim (5265's),
// the slider's knob at the left (5268, sliding to ON) or the right (5269).
- (void)showEditTransitionsSwitch
{
    BOOL on = self.lightboard.editingTransitions;
    [self.slideConsoleView setMessage:1530 restScript:on ? 5031 : 5032];
    [self.slideConsoleView setMessage:1531 restScript:on ? 5265 : 5266];
    [self.slideConsoleView setMessage:1371 restScript:on ? 5268 : 5269];
}

// The console's two fields, as the user guide's picture fills them: the show's name on the title plate (1463, its dark face 286, 70, 205 x 53)
// and the soundtrack's name, or No Sound, in the field between the music notes (323, 153, 146 x 32; drawn with the Import soundtrack button).
- (void)showSlideTitles
{
    KPEaselView *console = self.slideConsoleView;
    if (!console) return;
    self.savedShowsTube.paths = [self savedSlideShowPaths];
    self.savedShowsTube.currentPath = self.slideShowPath;
    NSMutableParagraphStyle *centred = [[[NSMutableParagraphStyle alloc] init] autorelease];
    centred.alignment = NSTextAlignmentCenter;
    centred.lineBreakMode = NSLineBreakByTruncatingTail;
    NSColor *ink = [NSColor colorWithCalibratedRed:0.45 green:0.8 blue:1 alpha:1];
    NSString *title = self.slideShowTitle;
    [console setLabel:title.length ? [[[NSAttributedString alloc] initWithString:title attributes:@{NSFontAttributeName: [NSFont boldSystemFontOfSize:17], NSForegroundColorAttributeName: ink, NSParagraphStyleAttributeName: centred}] autorelease] : nil
               inRect:NSMakeRect(292, 74, 193, 45) forMessage:1463];
    NSString *song = self.slideSoundtrackPath ? [[self.slideSoundtrackPath lastPathComponent] stringByDeletingPathExtension] : @"No Sound";
    [console setLabel:[[[NSAttributedString alloc] initWithString:song attributes:@{NSFontAttributeName: [NSFont boldSystemFontOfSize:12], NSForegroundColorAttributeName: ink, NSParagraphStyleAttributeName: centred}] autorelease]
               inRect:NSMakeRect(325, 155, 142, 28) forMessage:1521];
}

- (void)openSlideShow:(id)sender
{
    NSString *path = [self slideShowPathFor:NO title:"Open Slide Show" name:"" extension:"ksd"];
    if (path) [self openSlideShowAtPath:path];
}

- (void)openSlideShowAtPath:(NSString *)path
{
    KPSlideShow *show = [KPSlideShow slideShowAtPath:path];
    if (!show) { NSBeep(); return; }
    [self.slideListWindow close];      // a list of the old show goes
    self.slideListView = nil;
    self.slideShow = show;
    self.slideShowTitle = [[path lastPathComponent] stringByDeletingPathExtension];
    self.slideShowPath = path;
    [self showSlideTitles];
}

// File > Play Slide Show: a window that plays the show (Space and the arrows move, P pauses, Escape or the end closes it).
// File > Slide Time: how long every slide stays (0.5 to 60 seconds), asked in a small dialog.
- (void)setSlideTime:(id)sender
{
    if (![self.slideShow count]) { NSBeep(); return; }
    NSAlert *alert = [[[NSAlert alloc] init] autorelease];
    [alert setMessageText:@"Seconds each slide stays on screen"];
    NSTextField *field = [[[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 80, 24)] autorelease];
    [field setStringValue:[NSString stringWithFormat:@"%g", [self.slideShow secondsAtIndex:0]]];
    [alert setAccessoryView:field];
    [alert addButtonWithTitle:KPLocalized(@"OK", @"OK")];
    [alert addButtonWithTitle:KPLocalized(@"Cancel", @"Cancel")];
    if (KPRunAlert(alert) != NSAlertFirstButtonReturn) return;
    double seconds = [[field stringValue] doubleValue];
    if (seconds <= 0 || ![self.slideShow setSecondsForAllSlides:seconds]) NSBeep();
}

- (void)exportSlideRegistry:(id)sender
{
    if (![self.slideShow count]) { NSBeep(); return; }
    NSString *path = [self slideShowPathFor:YES title:"Export Slide Show Registry" name:"My Slide Show.xml" extension:NULL];
    if (path && ![self.slideShow saveRegistryToPath:path transitionName:KPTransitionName((KPTransition)self.slideTransition)]) NSBeep();
}

- (void)importSlideRegistry:(id)sender
{
    NSString *path = [self slideShowPathFor:NO title:"Import Slide Show Registry" name:"" extension:"xml"];
    if (!path) return;
    NSString *transition = nil;
    KPSlideShow *show = [KPSlideShow slideShowFromRegistryAtPath:path transitionName:&transition];
    if (!show) { NSBeep(); return; }
    [self.slideListWindow close];
    self.slideListView = nil;
    self.slideShow = show;
    self.slideShowTitle = [[path lastPathComponent] stringByDeletingPathExtension];
    self.slideShowPath = nil;
    [self showSlideTitles];
    for (NSInteger k = 0; k < KPTransitionCount; k++) if ([KPTransitionName((KPTransition)k) isEqualToString:transition]) self.slideTransition = k;
}

// App > Preferences: the original's panel (RPrefPanelWindowController) with its General, Drawing, Slide Show and Help pages; each control is one of
// the numbered settings of KPPreferences and saves at once. The shell honours Tool Sounds, the slide interval, transition, transition sound and slide
// sounds; the other settings are kept for the features it does not have yet. The Updates page is not offered (there is no updater).
- (void)preferenceChanged:(id)sender
{
    int tag = (int)[sender tag];
    id value = nil;
    if ([sender isKindOfClass:[NSButton class]]) value = @([(NSButton *)sender state] == NSControlStateValueOn);
    else if ([sender isKindOfClass:[NSPopUpButton class]]) value = @([[(NSPopUpButton *)sender selectedItem] tag]);
    else if ([sender isKindOfClass:[NSColorWell class]]) {
        NSColor *rgb = [[(NSColorWell *)sender color] colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        value = @[@([rgb redComponent]), @([rgb greenComponent]), @([rgb blueComponent])];
    } else if ([sender isKindOfClass:[NSTextField class]]) {
        id current = [KPPreferences defaultForTag:tag];
        value = [current isKindOfClass:[NSString class]] ? [(NSTextField *)sender stringValue] : @([(NSTextField *)sender doubleValue]);
    }
    if (!value) return;
    [KPPreferences setValue:value forTag:tag];
    if (tag == KPPrefTransition) self.slideTransition = [value integerValue];
    if (tag == KPPrefTransitionSound) self.slideTransitionSound = [value integerValue];
}

- (void)showPreferences:(id)sender
{
    if (self.preferencesWindow.sheetParent) return;      // down already
    if (self.preferencesWindow && !KPSheetParent(self.preferencesWindow)) { [self.preferencesWindow makeKeyAndOrderFront:nil]; return; }
    if (self.preferencesWindow) { [KPSheetParent(self.preferencesWindow) beginSheet:self.preferencesWindow completionHandler:nil]; return; }
    NSRect frame = NSMakeRect(0, 0, 480, 370);      // the tabs, and Done under them
    NSWindow *window = [[[NSWindow alloc] initWithContentRect:frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    [window setReleasedWhenClosed:NO];
    [window setTitle:@"Kid Pix Preferences"];
    NSTabView *tabs = [[[NSTabView alloc] initWithFrame:NSMakeRect(8, 44, 464, 318)] autorelease];
    NSButton *done = [NSButton buttonWithTitle:@"Done" target:self action:@selector(closePreferences:)];
    done.frame = NSMakeRect(380, 10, 90, 30);
    done.keyEquivalent = @"\r";
    [[window contentView] addSubview:done];
    NSArray *pages = [KPPreferences pageNames];
    for (NSUInteger p = 0; p < [pages count]; p++) {
        NSTabViewItem *item = [[[NSTabViewItem alloc] initWithIdentifier:@(p)] autorelease];
        [item setLabel:pages[p]];
        NSView *view = [[[NSView alloc] initWithFrame:NSMakeRect(0, 0, 440, 260)] autorelease];
        CGFloat y = 230;
        for (NSNumber *number in [KPPreferences tagsOfPage:(NSInteger)p]) {
            int tag = [number intValue];
            id value = [KPPreferences valueForTag:tag];
            NSString *name = [KPPreferences nameForTag:tag];
            NSControl *control = nil;
            if (tag == KPPrefTransition || tag == KPPrefTransitionSound) {
                NSPopUpButton *popup = [[[NSPopUpButton alloc] initWithFrame:NSMakeRect(230, y - 3, 190, 24) pullsDown:NO] autorelease];
                if (tag == KPPrefTransition) {
                    for (NSUInteger k = 0; k < sizeof picker / sizeof picker[0]; k++) {
                        [popup addItemWithTitle:[NSString stringWithUTF8String:picker[k].title]];
                        [[popup lastItem] setTag:picker[k].kind];
                    }
                } else {
                    [popup addItemWithTitle:@"Transition's own"]; [[popup lastItem] setTag:-1];
                    [popup addItemWithTitle:@"No Sound"]; [[popup lastItem] setTag:-2];
                    [popup addItemWithTitle:@"Random sound"]; [[popup lastItem] setTag:-3];
                    for (int k = 0; k < 30; k++) { [popup addItemWithTitle:[NSString stringWithFormat:@"Sound %d", k + 1]]; [[popup lastItem] setTag:k]; }
                }
                [popup selectItemWithTag:[value integerValue]];
                KPUseMenuFont(popup);
                control = popup;
            } else if (tag == KPPrefBackgroundColor) {
                NSColorWell *well = [[[NSColorWell alloc] initWithFrame:NSMakeRect(230, y - 4, 44, 24)] autorelease];
                NSArray *rgb = value;
                [well setColor:[NSColor colorWithDeviceRed:[rgb[0] doubleValue] green:[rgb[1] doubleValue] blue:[rgb[2] doubleValue] alpha:1]];
                control = well;
            } else if ([value isKindOfClass:[NSString class]] || ([value isKindOfClass:[NSNumber class]] && strcmp([value objCType], "c") != 0 && strcmp([value objCType], "B") != 0)) {
                NSTextField *field = [NSTextField textFieldWithString:[value isKindOfClass:[NSString class]] ? value : [NSString stringWithFormat:@"%g", [value doubleValue]]];
                [field setFrame:NSMakeRect(230, y - 3, 150, 22)];
                control = field;
            } else {
                NSButton *box = [NSButton checkboxWithTitle:@"" target:nil action:nil];
                [box setFrame:NSMakeRect(230, y - 2, 24, 20)];
                [box setState:[value boolValue] ? NSControlStateValueOn : NSControlStateValueOff];
                control = box;
            }
            [control setTag:tag];
            [control setTarget:self];
            [control setAction:@selector(preferenceChanged:)];
            NSTextField *label = [NSTextField labelWithString:name];
            [label setFrame:NSMakeRect(10, y, 210, 18)];
            [view addSubview:label];
            [view addSubview:control];
            y -= 30;
        }
        [item setView:view];
        [tabs addTabViewItem:item];
    }
    [tabs selectTabViewItemAtIndex:MIN((NSInteger)[pages count] - 1, MAX(0, [KPPreferences integerForTag:KPPrefLastPage]))];
    [[window contentView] addSubview:tabs];
    self.preferencesWindow = window;
    NSWindow *parent = KPSheetParent(window);
    if (parent) { [parent beginSheet:window completionHandler:nil]; return; }      // it comes down inside the app's window
    [window center];
    [window makeKeyAndOrderFront:nil];
}

- (void)closePreferences:(id)sender
{
    [self.preferencesWindow makeFirstResponder:nil];      // a field being typed in keeps its value
    if (self.preferencesWindow.sheetParent) [self.preferencesWindow.sheetParent endSheet:self.preferencesWindow];
    [self.preferencesWindow orderOut:nil];
}

- (void)chooseSlideTransitionSound:(NSMenuItem *)item
{
    self.slideTransitionSound = [item tag];
    [KPPreferences setValue:@([item tag]) forTag:KPPrefTransitionSound];
    for (NSMenuItem *other in [[item menu] itemArray]) [other setState:other == item ? NSControlStateValueOn : NSControlStateValueOff];
}

- (void)chooseSlideTransition:(NSMenuItem *)item
{
    self.slideTransition = [item tag];
    [KPPreferences setValue:@([item tag]) forTag:KPPrefTransition];
    for (NSMenuItem *other in [[item menu] itemArray]) [other setState:other == item ? NSControlStateValueOn : NSControlStateValueOff];
}

// Slides > Replace Slide: the page as it is now takes the place of the slide selected in the list, keeping its time (and its sound, unless
// the page has sounds of its own, which then replace it).
- (void)replaceSlide:(id)sender
{
    NSInteger at = self.slideListView.selectedIndex;
    if (at < 0 || (NSUInteger)at >= [self.slideShow count]) { NSBeep(); return; }
    NSUInteger index = (NSUInteger)at;
    CGImageRef page = [self.canvas flattenedPictureWithToons:YES anaglyph:self.canvas.threeDGlasses];
    BOOL ok = page && [self.slideShow replacePageAtIndex:index withImage:page];      // its time, sound, name and options stay
    CGImageRelease(page);
    if (!ok) { NSBeep(); return; }
    if (self.pictureName) [self.slideShow setName:self.pictureName atIndex:index];
    [self.slideShow setText:[self.canvas textToReadAloud] atIndex:index];
    if (self.canvas.soundObjectCount) {
        NSMutableArray *sounds = [NSMutableArray array];
        for (NSUInteger i = 0; i < self.canvas.soundObjectCount; i++)
            [sounds addObject:@{@"pcm": [self.canvas soundObjectSamplesAtIndex:i], @"rate": @([self.canvas soundObjectRateAtIndex:i])}];
        NSData *mix = KPMixSounds(sounds, 44100);
        if (mix) [self.slideShow setSoundSamples:[mix bytes] count:[mix length] / sizeof(int16_t) rate:44100 atIndex:index];
    }
    if (self.slideListView.changeHandler) self.slideListView.changeHandler();
}

- (void)chooseToolSize:(NSSegmentedControl *)control
{
    static const int sizes[3] = {6, 12, 24};
    NSInteger index = [control selectedSegment];
    if (index >= 0 && index < 3) [self.canvas setBrushSize:sizes[index]];
}

- (void)showSlideList:(id)sender
{
    if (![self.slideShow count]) { NSBeep(); return; }
    if (self.slideListWindow) [self.slideListWindow close];
    self.slideListView = [[[KPSlideListView alloc] initWithFrame:NSZeroRect slideShow:self.slideShow] autorelease];
    NSSize size = [self.slideListView contentSize];
    NSRect frame = NSMakeRect(0, 0, MIN(MAX(size.width, 240), 900), size.height + 2);
    NSScrollView *scroll = [[[NSScrollView alloc] initWithFrame:frame] autorelease];
    [scroll setHasHorizontalScroller:YES];
    [self.slideListView setFrame:NSMakeRect(0, 0, MAX(size.width, frame.size.width), size.height)];
    [scroll setDocumentView:self.slideListView];
    KPDialogPanel *listPanel = [[[KPDialogPanel alloc] initWithContentRect:frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskResizable backing:NSBackingStoreBuffered defer:NO] autorelease];
    listPanel.closesOnOutsidePress = YES;      // inside the app's window: a press beside the list closes it
    self.slideListWindow = listPanel;
    [self.slideListWindow setReleasedWhenClosed:NO];
    [self.slideListWindow setTitle:@"Slides"];
    [self.slideListWindow setContentView:scroll];
    KPSlideListView *list = self.slideListView;
    list.openHandler = ^(NSUInteger index) { [self openSlideInCanvas:index]; };
    list.changeHandler = ^{ [list setFrameSize:NSMakeSize(MAX([list contentSize].width, 240), [list contentSize].height)]; [list setNeedsDisplay:YES]; };
    [self.slideListWindow center];
    [self.slideListWindow makeKeyAndOrderFront:nil];
}

- (void)openSlideInCanvas:(NSUInteger)index
{
    CGImageRef page = [self.slideShow pageAtIndex:index];
    if (!page || ![self.canvas setPaintingFromImage:page]) { NSBeep(); return; }
    self.pictureName = [self.slideShow nameAtIndex:index];
    self.editedSlide = index + 1;
    [self updateFlipbookCounter];
}

// The slide show's own console (Picker.MHK): its art, the buttons' sounds, and the two buttons whose job is clear from the user guide's picture
// (Extended Help, and the dark round window at the top right in the place of the Paint Zone's play button, which plays the show).
- (void)showSlideShowConsole:(id)sender
{
    const char *res = getenv("KP3D_RESOURCES");
    if (!res) { [self playSlideShow:nil]; return; }
    // in the shipped window the slide show is a screen of the stage, as the original swaps its Paint Zone for it; only the debug layout opens a window
    KPStageView *stage = [self.window.contentView isKindOfClass:[KPStageView class]] ? (KPStageView *)self.window.contentView : nil;
    [self.lightboard setNeedsDisplay:YES];      // slides added in the Paint Zone since
    if (stage && self.slideConsoleView) { [stage showOverlay:self.slideConsoleView]; [self.window makeFirstResponder:self.lightboard]; return; }
    if (!stage && self.slideConsole) { [self.slideConsole makeKeyAndOrderFront:nil]; return; }
    KPEaselView *view = [KPEaselView slideShowViewWithResourcesPath:[NSString stringWithUTF8String:res]];
    if (!view) { [self playSlideShow:nil]; return; }
    __block KPEaselView *console = view;      // not retained by its own handler
    __block KPAppDelegate *me = self;
    view.messageHandler = ^(int message) {
        if (message == 1374) {                                         // Extended Help, as on the Paint Zone: resting on a button then speaks what it does
            console.helpMode = !console.helpMode;
            if (console.helpMode) [console speakHelpForMessage:1374];
        }
        else if (message == 1370) [me playSlideShow:nil];
        else if (message == 5567) [me hideSlideShowConsole:nil];      // Go to Paint Zone (bottom right)
        else if (message == 1365) [me newSlideShow:nil];              // Create New Slide Show (bottom left)
        else if (message == 1363) [me trashSelectedSlide:nil];        // the Trash Can (bottom right of the tray)
        else if (message == 1463) [me saveSlideShow:nil];             // the Slide Show Title plate: "double-click the Slide Show title, and then type a name" (user guide)
        else if (message == 1373) [me saveSlideShow:nil];             // the orange Save button (a disk), as the guide's picture names it
        else if (message == 1372) [me printSlideShow:nil];            // the green Print button
        else if (message == 300) [me exportSlideShow:nil];            // the purple glasses: Export to 3D; the movie export is the shell's nearest (it has no anaglyph for slides)
        else if (message == 1530 || message == 1531 || message == 1371) {      // the Edit Transitions switch: its ON light, its OFF light and the slider between
            me.lightboard.editingTransitions = message == 1371 ? !me.lightboard.editingTransitions : message == 1530;
            [me showEditTransitionsSwitch];
        }
        else if (message == 1521) [me importSlideSoundtrack:nil];     // the music note left of the title: Import soundtrack
        else if (message == 1522) [me removeSlideSoundtrack:nil];     // and the one at its right: Remove soundtrack
        else if (message == 302) [me undoSlideEdit:nil];              // the blue pair at the left, as on the Paint Zone: undo and redo of the slide list
        else if (message == 303) [me redoSlideEdit:nil];
    };
    self.slideConsoleView = view;
    if (!self.slideShow) self.slideShow = [[[KPSlideShow alloc] init] autorelease];
    KPLightboardView *board = [[[KPLightboardView alloc] initWithConsole:view slideShow:self.slideShow] autorelease];
    board.openHandler = ^(NSUInteger index) { [me openSlideInCanvas:index]; [me hideSlideShowConsole:nil]; };      // "double-click it and it will open in the Paint Zone"
    __block KPLightboardView *shown = board;      // not retained by its own handler
    board.changeHandler = ^{ [shown setNeedsDisplay:YES]; };
    board.loadHandler = ^(NSUInteger index) { [me loadPictureIntoSlide:index]; };
    board.transitionIcon = ^CGImageRef(NSInteger kind) { return KPTransitionIcon(kind); };
    board.optionHandler = ^(NSUInteger index, KPSlideOption option) {      // a slide's option buttons in Edit Transitions mode, each opening the guide's dialog
        if (option == KPSlideOptionAdvance) [me showTimerSettingsForSlide:(NSInteger)index];
        else if (option == KPSlideOptionTransition) [me showTransitionSettingsForSlide:(NSInteger)index];      // the transition into that slide
        else [me showSlideShowOptionsForSlide:(NSInteger)index];      // that slide's Play Sound and Play Text
    };
    [view addSubview:board];
    self.lightboard = board;
    KPSavedShowsTube *tube = [[[KPSavedShowsTube alloc] initWithConsole:view] autorelease];
    tube.openHandler = ^(NSString *path) { [me openSlideShowAtPath:path]; };
    [view addSubview:tube];
    self.savedShowsTube = tube;
    [self showSlideTitles];
    [self showEditTransitionsSwitch];
    if (stage) { [stage showOverlay:view]; [self.window makeFirstResponder:board]; return; }
    NSWindow *w = [[[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 1024, 768) styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Kid Pix 3D - Slide Show";
    w.releasedWhenClosed = NO;
    w.contentView = view;
    self.slideConsole = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// A slide holder's Load Picture icon: a picture or a Kid Pix document from the Open dialog, flattened as Add Slide flattens the page, takes the
// place of slide `index` (keeping its time and sound) or, past the last slide, joins the end of the show.
- (void)loadPictureIntoSlide:(NSUInteger)index
{
    QDNavOptions options;
    QDNavDefaultOptions(&options);
    strcpy(options.title, "Load Picture");
    static const char *types[] = {"kpx", "png", "jpg", "jpeg", "tif", "tiff", "gif", "bmp"};
    for (int i = 0; i < 8; i++) strcpy(options.fileExtensions[i], types[i]);
    options.fileExtensionCount = 8;
    QDFSSpec spec;
    char path[1536];
    if (QDNavGetFile(&options, &spec) != QDNavNoErr || QDFSSpecPath(&spec, path, sizeof path) != QDFileNoErr) return;
    if (![self loadPictureAtPath:[NSString stringWithUTF8String:path] intoSlide:index]) NSBeep();
}

- (BOOL)loadPictureAtPath:(NSString *)file intoSlide:(NSUInteger)index
{
    NSSize size = self.canvas.frame.size;
    KPCanvasView *v = [[[KPCanvasView alloc] initWithFrame:NSMakeRect(0, 0, size.width, size.height) size:NSMakeSize(size.width * 2, size.height * 2)] autorelease];
    BOOL document = [[[file pathExtension] lowercaseString] isEqualToString:@"kpx"];
    if (!(document ? [v openDocumentAtPath:file] : [v openPictureAtPath:file])) return NO;
    CGImageRef page = [v flattenedPictureWithToons:YES anaglyph:NO];
    if (!page) return NO;
    if (!self.slideShow) self.slideShow = [[[KPSlideShow alloc] init] autorelease];
    BOOL ok;
    if (index < [self.slideShow count] && ![self.slideShow isBlankAtIndex:index]) ok = [self.slideShow replacePageAtIndex:index withImage:page];      // its time, sound and options stay
    else ok = [self.slideShow addPage:page seconds:[KPPreferences doubleForTag:KPPrefSlideInterval] atHolder:index];      // an empty holder: the ones before it left blank
    CGImageRelease(page);
    if (!ok) return NO;
    [self.slideShow setName:[[file lastPathComponent] stringByDeletingPathExtension] atIndex:index];
    [self.slideShow setText:[v textToReadAloud] atIndex:index];
    self.lightboard.selectedIndex = (NSInteger)index;
    if (self.slideListView.changeHandler) self.slideListView.changeHandler();
    return YES;
}

// The slide show's Print button: one slide to a page through the print panel.
- (void)printSlideShow:(id)sender
{
    if (![self.slideShow count]) { NSBeep(); return; }
    NSPrintInfo *info = [[[NSPrintInfo sharedPrintInfo] copy] autorelease];
    NSSize paper = info.paperSize;
    NSSize page = NSMakeSize(paper.width - info.leftMargin - info.rightMargin, paper.height - info.topMargin - info.bottomMargin);
    KPSlideShowPrintView *view = [[[KPSlideShowPrintView alloc] initWithSlideShow:self.slideShow pageSize:page] autorelease];
    NSPrintOperation *op = [NSPrintOperation printOperationWithView:view printInfo:info];
    [op runOperation];
}

// "Click the Import soundtrack button ... choose your favorite song ... To remove the background music, click the Remove soundtrack button" (user guide).
// The song plays from the start of the show. (The original read the iTunes library; the shell asks for an audio file.)
- (void)importSlideSoundtrack:(id)sender
{
    NSOpenPanel *panel = [NSOpenPanel openPanel];
    panel.title = @"Import soundtrack";
    panel.allowedContentTypes = @[[UTType typeWithIdentifier:@"public.audio"]];
    if (KPRunSavePanel(panel) != NSModalResponseOK || !panel.URL) return;
    self.slideSoundtrackPath = panel.URL.path;
    [self showSlideTitles];
}

- (void)removeSlideSoundtrack:(id)sender
{
    self.slideSoundtrackPath = nil;
    [self showSlideTitles];
    [self.soundtrackPlayer stop];
    self.soundtrackPlayer = nil;
}

- (void)hideSlideShowConsole:(id)sender
{
    KPStageView *stage = [self.window.contentView isKindOfClass:[KPStageView class]] ? (KPStageView *)self.window.contentView : nil;
    if (stage) [stage dismissOverlay];
    [self.slideConsole orderOut:nil];
    [[self.canvas window] makeKeyAndOrderFront:nil];
    [self updateFlipbookCounter];      // slides added or removed on the slide show's console
    [self.window makeFirstResponder:self.canvas];
}

- (void)newSlideShow:(id)sender
{
    if (self.slideWindow) [self.slideWindow close];
    if (self.slideListWindow) [self.slideListWindow close];
    self.slideListView = nil;
    self.slideShow = [[[KPSlideShow alloc] init] autorelease];
    self.slideShowTitle = nil;
    self.slideShowPath = nil;
    [self showSlideTitles];
}

- (void)trashSelectedSlide:(id)sender
{
    NSInteger at = self.slideListView ? self.slideListView.selectedIndex : -1;
    // nothing chosen: nothing happens, and quietly (the engine's 1363 hands the list's selection to a delete, FUN_0002c61e, and beeps nowhere;
    // the trash's own press sound, 5004, has played)
    if (at < 0 || (NSUInteger)at >= [self.slideShow count] || ![self.slideShow removePageAtIndex:(NSUInteger)at]) return;
    self.slideListView.selectedIndex = MIN(at, (NSInteger)[self.slideShow count] - 1);
    if (self.slideListView.changeHandler) self.slideListView.changeHandler();
}

- (void)toggleSlideManualAdvance:(id)sender { self.slideManualAdvance = !self.slideManualAdvance; self.slideView.manualAdvance = self.slideManualAdvance; }

- (void)undoSlideEdit:(id)sender { [self stepSlideEdit:[self.slideShow undo]]; }
- (void)redoSlideEdit:(id)sender { [self stepSlideEdit:[self.slideShow redo]]; }

- (void)stepSlideEdit:(BOOL)changed
{
    if (!changed) { NSBeep(); return; }
    if (self.slideListView) {
        self.slideListView.selectedIndex = MIN(self.slideListView.selectedIndex, (NSInteger)[self.slideShow count] - 1);
        if (self.slideListView.changeHandler) self.slideListView.changeHandler();
    }
}

- (void)playSlideShow:(id)sender
{
    if (![self.slideShow count]) { NSBeep(); return; }
    if (self.slideWindow) [self.slideWindow close];
    NSRect frame = NSMakeRect(0, 0, 800, 600);
    KPDialogPanel *player = [[[KPDialogPanel alloc] initWithContentRect:frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    player.fillsWindow = YES;      // on the stage the show plays in the app's window, filling it, as the original's does over its whole screen
    self.slideWindow = player;
    BOOL inside = KPDialogStage() != nil;
    [self.slideWindow setReleasedWhenClosed:NO];
    [self.slideWindow setTitle:@"Slide Show"];
    self.slideView = [[[KPSlideShowView alloc] initWithFrame:frame slideShow:self.slideShow] autorelease];
    NSWindow *window = self.slideWindow;
    KPSlideShowView *view = self.slideView;
    NSInteger playKind = self.slideTransition == -2 ? (NSInteger)(arc4random_uniform(KPTransitionCount)) : self.slideTransition;   // Random picks one per play
    self.slideView.transition = playKind < 0 ? KPTransitionFade : (KPTransition)playKind;
    self.slideView.transitionSeconds = playKind < 0 ? 0.1 : (playKind == KPTransitionFade ? 0.4 : 1.0);   // No Transition is the shortest cut the player has
    self.slideView.soundEnabled = [KPPreferences boolForTag:KPPrefSlideShowSounds];
    self.slideView.readsText = [KPPreferences boolForTag:KPPrefSlideShowReadAloud];        // Play Text for the slides that keep the show's audio
    self.slideView.voiceIdentifier = KPReadVoiceID();
    self.slideView.textFilter = ^NSString *(NSString *text) { return KPSayItThisWay(text); };
    self.slideView.manualAdvance = self.slideManualAdvance;
    NSArray *back = [KPPreferences valueForTag:KPPrefBackgroundColor];
    self.slideView.backgroundColor = [NSColor colorWithDeviceRed:[back[0] doubleValue] green:[back[1] doubleValue] blue:[back[2] doubleValue] alpha:1];
    KPSlideShowControls *controls = [[[KPSlideShowControls alloc] init] autorelease];
    self.slideControls = controls;
    self.slideView.stopHandler = ^{ [view stop]; [controls.panel orderOut:nil]; [window removeChildWindow:controls.panel]; [window close]; };
    [controls setEventsHandler:^(int event) {
        if (event == KPSlideControlPrevious) [view previousSlide];
        else if (event == KPSlideControlNext) [view nextSlide];
        else if (event == KPSlideControlStop) { [view stop]; [controls.panel orderOut:nil]; [window removeChildWindow:controls.panel]; [window close]; }
    }];
    NSInteger showsSound = self.slideTransitionSound;
    KPSlideShow *show = self.slideShow;      // kept by the block
    self.slideView.transitionHandler = ^(KPTransition kind, NSUInteger fromIndex) {      // the transition's sound: TransitionSounds.MHK's, else the cfg's [<Name>Snd]
        const char *root = getenv("KP3D_RESOURCES");
        NSInteger own = [show count] ? [show transitionSoundAtIndex:(fromIndex + 1) % [show count]] : KPSlideShowsTransitionSound;      // the next slide's own, else the show's
        NSInteger soundChoice = own == KPSlideShowsTransitionSound ? showsSound : own;
        if (soundChoice == -2 || !root || getenv("KP3D_NOSOUND") || getenv("KP3D_CLICKTEST")) return;
        NSInteger index = soundChoice;
        if (soundChoice == -3) index = (NSInteger)arc4random_uniform(30);
        else if (soundChoice == -1) {
            index = -1;
            for (NSInteger k = 0; k < 30; k++) if (picker[k].kind == (NSInteger)kind) index = k;
        }
        if (index >= 0) {
            static MHKArchive *sounds;
            static KPSoundPlayer *player;
            if (!sounds) sounds = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:root], @"Data/Soundfx/TransitionSounds.MHK") fileSystemRepresentation]);
            if (!player) player = [[KPSoundPlayer alloc] init];
            if (sounds) { [player playSound:(uint16_t)(12000 + index) fromArchive:sounds]; return; }
        }
        NSString *section = [KPToolSound sectionForTransitionName:KPTransitionName(kind)];
        if (!section) return;
        static KPToolSound *transitionSound;
        if (!transitionSound) transitionSound = [[KPToolSound alloc] initWithResourcesPath:[NSString stringWithUTF8String:root]];
        [transitionSound beginSection:section];
        [transitionSound end];
    };
    [self.slideWindow setContentView:self.slideView];
    [self.slideWindow center];
    [self.slideWindow makeKeyAndOrderFront:nil];
    [self.slideWindow makeFirstResponder:self.slideView];
    [self.slideView start];
    if (inside) {      // Previous, Stop and Next at the bottom of the show, inside the window
        NSView *bar = [controls detachBar];
        bar.frame = NSMakeRect(floor((self.slideView.bounds.size.width - bar.frame.size.width) / 2), 20, bar.frame.size.width, bar.frame.size.height);
        bar.autoresizingMask = NSViewMinXMargin | NSViewMaxXMargin | NSViewMaxYMargin;
        [self.slideView addSubview:bar];
    } else {
        [controls setCanvasRect:[self.slideWindow frame]];
        [self.slideWindow addChildWindow:controls.panel ordered:NSWindowAbove];
    }
    [self.soundtrackPlayer stop];
    self.soundtrackPlayer = nil;
    if (self.slideSoundtrackPath) {     // the soundtrack runs for the show and stops with its window
        self.soundtrackPlayer = [[[AVAudioPlayer alloc] initWithContentsOfURL:[NSURL fileURLWithPath:self.slideSoundtrackPath] error:NULL] autorelease];
        [self.soundtrackPlayer play];
        __block KPAppDelegate *me = self;
        __block id token = [[NSNotificationCenter defaultCenter] addObserverForName:NSWindowWillCloseNotification object:self.slideWindow queue:nil usingBlock:^(NSNotification *n) {
            [me.soundtrackPlayer stop];
            me.soundtrackPlayer = nil;
            [[NSNotificationCenter defaultCenter] removeObserver:token];
        }];
    }
}

- (void)exportSlideShow:(id)sender
{
    NSString *path = [self slideShowPathFor:YES title:"Export Slide Show Movie" name:"My Slide Show.mov" extension:NULL];
    NSInteger kind = self.slideTransition == -2 ? (NSInteger)(arc4random_uniform(KPTransitionCount)) : self.slideTransition;
    double seconds = kind < 0 ? 0 : (kind == KPTransitionFade ? 0.4 : 1.0);                    // the player's transition and length (a cut for No Transition)
    if (path && ![self.slideShow exportMovieToPath:path reduced:self.canvas.exportReducedSize transition:kind < 0 ? KPTransitionFade : kind seconds:seconds]) NSBeep();
}

// Play picture: the page's sounds mixed and played once, and in the shipped window the console hidden for the page alone (KPPagePlayView)
// until a press or a key; the debug layout, which has no stage, only plays the sounds with the stop square (244) up while they last.
- (void)playPage
{
    [self.canvas dropCutPiece];      // a chosen sticker is set down: it plays with the others
    self.canvas.playStart = [NSDate date];
    [self.canvas restartMovieObjects];      // the page's movies play from their start
    NSData *mix = nil;
    if (self.canvas.soundObjectCount) {
        NSMutableArray *sounds = [NSMutableArray array];
        for (NSUInteger i = 0; i < self.canvas.soundObjectCount; i++)
            [sounds addObject:@{@"pcm": [self.canvas soundObjectSamplesAtIndex:i], @"rate": @([self.canvas soundObjectRateAtIndex:i])}];
        mix = KPMixSounds(sounds, 44100);
    }
    if (!self.pagePlayer) self.pagePlayer = [[[KPSoundPlayer alloc] init] autorelease];
    NSTimeInterval length = mix && !getenv("KP3D_NOSOUND") ? [self.pagePlayer playSamples:[mix bytes] count:[mix length] / sizeof(int16_t) rate:44100] : 0;
    // Play reads the page's words too, with the Say It This Way pronunciations, while the Read Aloud Text preference is on (3X's default)
    BOOL reads = !self.pagePlayView && [KPPreferences boolForTag:KPPrefReadAloud] && [self speakPageText];
    if (reads && length <= 0) length = 1;      // a page of words alone still plays
    KPStageView *stage = [[self.window contentView] isKindOfClass:[KPStageView class]] ? (KPStageView *)[self.window contentView] : nil;
    if (stage) {
        if (self.pagePlayView) return;
        KPPagePlayView *v = [[[KPPagePlayView alloc] initWithFrame:stage.bounds] autorelease];
        v.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
        v.canvas = self.canvas;
        __block KPAppDelegate *me = self;
        v.stopHandler = ^{ [me stopPlayingPage]; };
        self.pagePlayView = v;
        stage.console.hidden = YES;
        [stage addSubview:v];
        return;
    }
    if (length <= 0 && !self.canvas.movieObjectCount) { NSBeep(); return; }
    [self.easel setMessage:243 hidden:YES];
    [self.easel setMessage:244 hidden:NO];
    NSInteger run = ++self.pagePlayRun;
    __block KPAppDelegate *me = self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(length * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
        if (me.pagePlayRun == run) { [me.easel setMessage:244 hidden:YES]; [me.easel setMessage:243 hidden:NO]; }
    });
}

- (void)stopPlayingPage
{
    self.canvas.playStart = nil;
    self.pagePlayRun++;
    [self.pagePlayer stop];
    [KPReadAloudSynth stopSpeakingAtBoundary:AVSpeechBoundaryImmediate];
    [self.easel setMessage:244 hidden:YES];
    [self.easel setMessage:243 hidden:NO];
    if (!self.pagePlayView) return;
    NSView *v = [[self.pagePlayView retain] autorelease];      // stopped from its own mouse down: it must outlive that event
    KPStageView *stage = (KPStageView *)v.superview;
    [v removeFromSuperview];
    self.pagePlayView = nil;
    stage.console.hidden = NO;
    [self.window makeFirstResponder:self.canvas];
}

// File > Export Movie: the page with its placed toons animating, 3 seconds (36 frames at 12 a second), as a QuickTime movie; the glasses
// menu setting chooses the anaglyph mix.
- (void)exportMovie:(id)sender
{
    QDNavOptions options;
    QDNavDefaultOptions(&options);
    strcpy(options.title, "Export Movie");
    strcpy(options.defaultName, "My Movie.mov");
    // the Export panel's accessory: Include 3D (the glasses), Reduce Movie Size and Add to iTunes
    KPExportAccessory *accessory = [[[KPExportAccessory alloc] initWithTypes:@{@"QuickTime Movie": @"mov"} movieType:@"mov" dialogType:12] autorelease];
    [accessory setInclude3D:self.canvas.threeDGlasses];
    [accessory setReduceMovieSize:self.canvas.exportReducedSize];
    QDNavSetAccessoryView([accessory view]);
    QDFSSpec spec;
    char path[1536];
    if (QDNavPutFile(&options, &spec) != QDNavNoErr || QDFSSpecPath(&spec, path, sizeof path) != QDFileNoErr) return;
    NSDictionary *chosen = [accessory outputOptions];
    BOOL savedReduced = self.canvas.exportReducedSize;
    self.canvas.exportReducedSize = [chosen[@"reduceMovieSize"] boolValue];
    NSString *file = [NSString stringWithUTF8String:path];
    BOOL ok = [self.canvas exportMovieToPath:file frames:36 anaglyph:[chosen[@"include3D"] boolValue]];
    self.canvas.exportReducedSize = savedReduced;
    if (!ok) { NSBeep(); return; }
    if ([chosen[@"addToITunes"] boolValue]) {
        NSDictionary *error = nil;
        NSAppleScript *script = [[NSAppleScript alloc] initWithSource:[NSString stringWithFormat:@"tell application \"Music\" to add POSIX file \"%@\"", file]];
        if (![script executeAndReturnError:&error]) NSBeep();
        [script release];
    }
}

// File > Export Movie to Music (the original's ExportIsToITunesKey): the movie is written to a temporary file and added to the Music library.
- (void)exportMovieToMusic:(id)sender
{
    NSString *path = [NSTemporaryDirectory() stringByAppendingPathComponent:@"Kid Pix Movie.mov"];
    if (![self.canvas exportMovieToPath:path frames:36 anaglyph:self.canvas.threeDGlasses]) { NSBeep(); return; }
    NSString *source = [NSString stringWithFormat:@"tell application \"Music\" to add POSIX file \"%@\"", path];
    NSDictionary *error = nil;
    NSAppleScript *script = [[NSAppleScript alloc] initWithSource:source];
    if (![script executeAndReturnError:&error]) NSBeep();
    [script release];
}

// File > Record Video: the camera window; Import copies the take into Movies/Kid Pix 3D and shows it in the Finder.
- (void)recordVideo:(id)sender
{
    KPVideoRecordingController *c = [[KPVideoRecordingController alloc] initWithImportHandler:^(NSURL *movie, BOOL guideline) {
        NSURL *dir = [[[NSFileManager defaultManager] URLsForDirectory:NSMoviesDirectory inDomains:NSUserDomainMask][0] URLByAppendingPathComponent:@"Kid Pix 3D"];
        [[NSFileManager defaultManager] createDirectoryAtURL:dir withIntermediateDirectories:YES attributes:nil error:nil];
        NSDateFormatter *f = [[[NSDateFormatter alloc] init] autorelease];
        f.dateFormat = @"yyyy-MM-dd HH.mm.ss";
        NSURL *dest = [dir URLByAppendingPathComponent:[NSString stringWithFormat:@"Video %@.mov", [f stringFromDate:[NSDate date]]]];
        if ([[NSFileManager defaultManager] copyItemAtURL:movie toURL:dest error:nil]) [[NSWorkspace sharedWorkspace] activateFileViewerSelectingURLs:@[dest]];
        else NSBeep();
    }];
    [c runModal];
    [c release];
}

// File > Import Picture: an Open panel with the import accessory (type filter, preview, how the picture fills the page);
// the picture is laid out on a page-sized white canvas as the accessory previews it and becomes the painting.
- (void)importPicture:(id)sender { [self importPictureAsBackground:NO]; }

// Import > Background (user guide, "Importing Backgrounds"): the same panel and fill options; the picture becomes the page's background, not its paint.
- (void)importBackground:(id)sender { [self importPictureAsBackground:YES]; }

- (void)importPictureAsBackground:(BOOL)background
{
    NSOpenPanel *panel = [NSOpenPanel openPanel];
    NSDictionary *types = @{@"PNG": @"png", @"JPEG": @"jpg", @"TIFF": @"tiff", @"GIF": @"gif", @"BMP": @"bmp"};
    CGImageRef current = [self.canvas flattenedPictureWithToons:NO anaglyph:NO];
    NSSize page = current ? NSMakeSize(CGImageGetWidth(current), CGImageGetHeight(current)) : NSMakeSize(640, 480);
    KPImportAccessory *accessory = [[KPImportAccessory alloc] initWithPanel:panel types:types canvasSize:page];
    panel.accessoryView = [accessory view];
    if (KPRunSavePanel(panel) == NSModalResponseOK && panel.URL) {
        [accessory openPanelSelectionDidChangeToURL:panel.URL];
        CGImageRef image = [[accessory previewImage] CGImageForProposedRect:NULL context:nil hints:nil];
        if (!image) NSBeep();
        else if (background) self.canvas.backgroundImage = [[[NSImage alloc] initWithCGImage:image size:NSZeroSize] autorelease];
        else if (![self.canvas setPaintingFromImage:image]) NSBeep();
    }
    [accessory release];
}

// File > Choose Frame: the movie frame picker over the 36 frames of Frames.klb, one tab per category; Add places the chosen frame.
- (void)chooseFrame:(id)sender
{
    NSArray *entries = [self frameEntries];
    if (![entries count]) { NSBeep(); return; }
    NSArray *categories = KPFrameCategoryNames();
    NSMutableArray *items = [NSMutableArray array];
    for (NSArray *e in entries)
        [items addObject:[[[KPFrameItem alloc] initWithId:[e[1] intValue] libraryURL:[NSURL fileURLWithPath:e[0]] image:nil title:e[3] category:categories[[e[4] intValue]]] autorelease]];
    KPMovieFramePicker *picker = [[KPMovieFramePicker alloc] initWithFrameItems:items categories:categories];
    if ([picker runModal] == 1) {
        int chosen = [[picker outputOptions][@"RSelectedFrameIdKey"] intValue];
        for (NSArray *e in entries) if ([e[1] intValue] == chosen) { [self useFrameEntry:e]; break; }
    }
    [picker release];
}

// File > Idea Machine: the original's list of ready-made pages (en.lproj/Idea Machine), each previewed from its own tBMP 2; Open loads it.
- (void)openIdeaMachine:(id)sender
{
    const char *resources = getenv("KP3D_RESOURCES");
    if (!resources) { NSBeep(); return; }
    NSURL *dir = [NSURL fileURLWithPath:KPResourcePath([NSString stringWithUTF8String:resources], @"en.lproj/Idea Machine") isDirectory:YES];
    KPChooseFileDialog *d = [[KPChooseFileDialog alloc] initWithTitle:KPLocalized(@"OpenDialogTitlesMac.IdeaMachine", @"Idea Machine") searchDirectory:dir];
    if ([d runModal] == 1 && [d selectedFileURL]) {
        if (![self.canvas openDocumentAtPath:[[d selectedFileURL] path]]) NSBeep();
        else self.pictureName = [[[d selectedFileURL] lastPathComponent] stringByDeletingPathExtension];
    }
    [d release];
}

// The Sounds tray's recorder: Record (201) starts a take, Stop (202) ends it (or its playing), Play (203) plays it, Delete (208) throws it
// away and Save (207) puts it on the page as a sound object. The take is a 44.1 kHz mono file in the temporary folder.
- (void)soundTakeMessage:(int)message
{
    NSString *path = [NSTemporaryDirectory() stringByAppendingPathComponent:@"KidPixSoundTake.wav"];
    if (!self.soundTake) self.soundTake = [[[KPInputDeviceFile alloc] initWithFilename:path] autorelease];
    KPInputDeviceFile *take = self.soundTake;
    BOOL ok = YES;
    switch (message) {
        case 201: [self.soundTakePlayer stop]; ok = getenv("KP3D_CLICKTEST") ? NO : [take start]; break;
        case 202: if ([take isRunning]) [take stop]; else if ([self.soundTakePlayer isPlaying]) [self.soundTakePlayer stop]; else ok = NO; break;
        case 203:
            if ([take isRunning] || ![take hasData]) { ok = NO; break; }
            self.soundTakePlayer = [[[NSSound alloc] initWithContentsOfFile:path byReference:YES] autorelease];
            ok = self.soundTakePlayer && (getenv("KP3D_NOSOUND") || [self.soundTakePlayer play]);
            break;
        case 208: [take invalidate]; ok = [[NSFileManager defaultManager] removeItemAtPath:path error:NULL]; break;
        case 207:
            if ([take isRunning]) [take stop];
            ok = [take hasData] && [self.canvas addSoundFromFile:path];
            if (ok) { [take invalidate]; [[NSFileManager defaultManager] removeItemAtPath:path error:NULL]; }
            break;
        default: return;
    }
    if (!ok) NSBeep();
}

// The tool tray's tables put up by hand (a tool without a segment of its own), remembered so the next tool's tray replaces them.
- (void)showToolTrayTables:(NSArray *)tables
{
    if (!self.easel) return;
    [self.easel showTrayTables:tables backdrop:KPTrayBackdrop([tables.firstObject intValue])];
    self.shownTrayTables = tables;
}

- (void)chooseSoundArt:(NSMenuItem *)item
{
    NSInteger tag = item ? item.tag : 1;
    if (tag >= 100) { self.touchless = (int)tag - 101; [self nextTouchless:nil]; }      // the steppers go one on: start one before
    else { self.voiceBrush = (int)tag - 1; [self nextVoiceBrush:nil]; }
}

- (void)removeLastSound:(id)sender
{
    if (!self.canvas.soundObjectCount || ![self.canvas removeSoundObjectAtIndex:self.canvas.soundObjectCount - 1]) NSBeep();
}

// File > Add Sound: an audio file attached to the page as a sound object, played once to confirm it.
- (void)addSound:(id)sender
{
    QDNavOptions options;
    QDNavDefaultOptions(&options);
    strcpy(options.title, "Add Sound");
    static const char *types[] = {"wav", "aif", "aiff", "mp3", "m4a", "caf"};
    for (int i = 0; i < 6; i++) strcpy(options.fileExtensions[i], types[i]);
    options.fileExtensionCount = 6;
    QDFSSpec spec;
    char path[1536];
    if (QDNavGetFile(&options, &spec) != QDNavNoErr || QDFSSpecPath(&spec, path, sizeof path) != QDFileNoErr) return;
    if (![self.canvas addSoundFromFile:[NSString stringWithUTF8String:path]]) { NSBeep(); return; }
    [self.canvas playSoundObjectAtIndex:self.canvas.soundObjectCount - 1];
}

- (void)installMenus
{
    NSString *appName = KPAppName();
    BOOL threeD = [self hasThreeDToons];      // Kid Pix Deluxe 3X: no 3D toons, frames, anaglyph or glasses
    NSMenu *bar = [[[NSMenu alloc] init] autorelease];
    NSMenuItem *appItem = [[[NSMenuItem alloc] init] autorelease];
    [bar addItem:appItem];
    NSMenu *appMenu = [[[NSMenu alloc] initWithTitle:appName] autorelease];
    [[appMenu addItemWithTitle:KPLocalized(@"Preferences\u2026", @"Preferences\u2026") action:@selector(showPreferences:) keyEquivalent:@","] setTarget:self];
    [appMenu addItemWithTitle:[NSString stringWithFormat:@"%@ %@", KPLocalized(@"Quit", @"Quit"), appName] action:@selector(terminate:) keyEquivalent:@"q"];
    [appItem setSubmenu:appMenu];
    NSMenuItem *fileItem = [[[NSMenuItem alloc] init] autorelease];
    [bar addItem:fileItem];
    NSMenu *file = [[[NSMenu alloc] initWithTitle:KPLocalized(@"File", @"File")] autorelease];
    [[file addItemWithTitle:KPLocalized(@"Open Picture\u2026", @"Open Picture\u2026") action:@selector(openPicture:) keyEquivalent:@"o"] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Save Picture\u2026", @"Save Picture\u2026") action:@selector(savePicture:) keyEquivalent:@"s"] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Export With Toons\u2026", @"Export With Toons\u2026") action:@selector(exportPicture:) keyEquivalent:@""] setTarget:self];
    if (threeD) {
        NSMenuItem *anaglyphItem = [file addItemWithTitle:KPLocalized(@"Export As Anaglyph\u2026", @"Export As Anaglyph\u2026") action:@selector(exportPicture:) keyEquivalent:@""];
        [anaglyphItem setTarget:self];
        [anaglyphItem setTag:1];
    }
    [[file addItemWithTitle:KPLocalized(@"Add Page to Slide Show", @"Add Page to Slide Show") action:@selector(addSlide:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Save Slide Show\u2026", @"Save Slide Show\u2026") action:@selector(saveSlideShow:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Open Slide Show\u2026", @"Open Slide Show\u2026") action:@selector(openSlideShow:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Export Slide Show Registry\u2026", @"Export Slide Show Registry\u2026") action:@selector(exportSlideRegistry:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Import Slide Show Registry\u2026", @"Import Slide Show Registry\u2026") action:@selector(importSlideRegistry:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Export Slide Show Movie\u2026", @"Export Slide Show Movie\u2026") action:@selector(exportSlideShow:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Slide Time\u2026", @"Slide Time\u2026") action:@selector(setSlideTime:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Show Slides\u2026", @"Show Slides\u2026") action:@selector(showSlideList:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Replace Selected Slide", @"Replace Selected Slide") action:@selector(replaceSlide:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Play Slide Show", @"Play Slide Show") action:@selector(playSlideShow:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Slide Show Timer\u2026", @"Slide Show Timer\u2026") action:@selector(showTimerSettings:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Slide Show Click to Advance", @"Slide Show Click to Advance") action:@selector(toggleSlideManualAdvance:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Slide Show Background Color\u2026", @"Slide Show Background Color\u2026") action:@selector(showSlideBackgroundColor:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Flatten\u2026", @"Flatten\u2026") action:@selector(showFlattenDialog:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Stamp Editor\u2026", @"Stamp Editor\u2026") action:@selector(showStampEditor:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Login\u2026", @"Login\u2026") action:@selector(showLoginDialog:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Slide Show Options\u2026", @"Slide Show Options\u2026") action:@selector(showSlideShowOptions:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Say It This Way\u2026", @"Say It This Way\u2026") action:@selector(showPronounceDialog:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Slide Show Transitions\u2026", @"Slide Show Transitions\u2026") action:@selector(showTransitionSettings:) keyEquivalent:@""] setTarget:self];
    NSMenuItem *transitionsItem = [[[NSMenuItem alloc] initWithTitle:KPLocalized(@"Slide Show Transition", @"Slide Show Transition") action:nil keyEquivalent:@""] autorelease];
    NSMenu *transitions = [[[NSMenu alloc] initWithTitle:KPLocalized(@"Slide Show Transition", @"Slide Show Transition")] autorelease];
    // The picker of the original's Slide Show (GFXTransitions.MHK: STRL 7500 names in this order, tBMP 7500 on the icons), then the shell's
    // own Vanish, Marching Ants and Firecracker; tags -1 and -2 are No Transition (a cut) and Random.
    MHKArchive *transitionArchive = NULL;
    if (getenv("KP3D_RESOURCES"))
        transitionArchive = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:getenv("KP3D_RESOURCES")], @"Data/GFXTransitions.MHK") fileSystemRepresentation]);
    for (NSUInteger k = 0; k < sizeof picker / sizeof picker[0]; k++) {
        NSMenuItem *entry = [transitions addItemWithTitle:[NSString stringWithUTF8String:picker[k].title] action:@selector(chooseSlideTransition:) keyEquivalent:@""];
        [entry setTarget:self];
        [entry setTag:picker[k].kind];
        [entry setState:picker[k].kind == self.slideTransition ? NSControlStateValueOn : NSControlStateValueOff];
        size_t length = 0;
        const uint8_t *icon = k < 32 && transitionArchive ? MHKArchiveResourceData(transitionArchive, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(7500 + k), &length) : NULL;
        CGImageRef image = icon ? MHKImageCreate(icon, length, NULL) : NULL;
        if (image) {
            NSImage *picture = [[[NSImage alloc] initWithCGImage:image size:NSMakeSize(29, 26)] autorelease];
            [entry setImage:picture];
            CGImageRelease(image);
        }
    }
    if (transitionArchive) MHKArchiveClose(transitionArchive);
    [transitionsItem setSubmenu:transitions];
    [file addItem:transitionsItem];
    // The transition sound picker (STRL 8500 of TransitionSounds.MHK: 30 sounds, No Sound, Random sound); needs the original's Resources folder.
    self.slideTransitionSound = [KPPreferences integerForTag:KPPrefTransitionSound];
    if (getenv("KP3D_RESOURCES")) {
        MHKArchive *soundArchive = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:getenv("KP3D_RESOURCES")], @"Data/Soundfx/TransitionSounds.MHK") fileSystemRepresentation]);
        size_t listLength = 0;
        const uint8_t *list = soundArchive ? MHKArchiveResourceData(soundArchive, MHK_TYPE('S', 'T', 'R', 'L'), 8500, &listLength) : NULL;
        if (list && listLength > 1) {
            NSMenuItem *soundsItem = [[[NSMenuItem alloc] initWithTitle:KPLocalized(@"Slide Show Transition Sound", @"Slide Show Transition Sound") action:nil keyEquivalent:@""] autorelease];
            NSMenu *soundsMenu = [[[NSMenu alloc] initWithTitle:KPLocalized(@"Slide Show Transition Sound", @"Slide Show Transition Sound")] autorelease];
            NSMenuItem *own = [soundsMenu addItemWithTitle:KPLocalized(@"Transition's own", @"Transition's own") action:@selector(chooseSlideTransitionSound:) keyEquivalent:@""];
            [own setTarget:self]; [own setTag:-1]; [own setState:self.slideTransitionSound == -1 ? NSControlStateValueOn : NSControlStateValueOff];
            size_t start = 1;                                   // the first byte is the count of names (32)
            NSInteger n = 0;
            for (size_t k = 1; k <= listLength; k++) {
                if (k < listLength && list[k]) continue;
                if (k > start) {
                    NSString *name = [[[NSString alloc] initWithBytes:list + start length:k - start encoding:NSMacOSRomanStringEncoding] autorelease];
                    NSMenuItem *entry = [soundsMenu addItemWithTitle:name action:@selector(chooseSlideTransitionSound:) keyEquivalent:@""];
                    [entry setTarget:self];
                    [entry setTag:n < 30 ? n : (n == 30 ? -2 : -3)];
                    [entry setState:[entry tag] == self.slideTransitionSound ? NSControlStateValueOn : NSControlStateValueOff];
                    n++;
                }
                start = k + 1;
            }
            [soundsItem setSubmenu:soundsMenu];
            [file addItem:soundsItem];
        }
        if (soundArchive) MHKArchiveClose(soundArchive);
    }
    [[file addItemWithTitle:KPLocalized(@"Reduced Size Exports", @"Reduced Size Exports") action:@selector(toggleReduced:) keyEquivalent:@""] setTarget:self];
    [file addItemWithTitle:KPLocalized(@"Export Movie to Music\u2026", @"Export Movie to Music\u2026") action:@selector(exportMovieToMusic:) keyEquivalent:@""].target = self;
    NSMenuItem *movieItem = [file addItemWithTitle:KPLocalized(@"Export Movie\u2026", @"Export Movie\u2026") action:@selector(exportMovie:) keyEquivalent:@""];
    [movieItem setTarget:self];
    if ([[self frameEntries] count]) [[file addItemWithTitle:KPLocalized(@"Choose Frame\u2026", @"Choose Frame\u2026") action:@selector(chooseFrame:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Idea Machine\u2026", @"Idea Machine\u2026") action:@selector(openIdeaMachine:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Import Picture\u2026", @"Import Picture\u2026") action:@selector(importPicture:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Import Background\u2026", @"Import Background\u2026") action:@selector(importBackground:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Record Video\u2026", @"Record Video\u2026") action:@selector(recordVideo:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Add Sound\u2026", @"Add Sound\u2026") action:@selector(addSound:) keyEquivalent:@""] setTarget:self];
    [[file addItemWithTitle:KPLocalized(@"Remove Last Sound", @"Remove Last Sound") action:@selector(removeLastSound:) keyEquivalent:@""] setTarget:self];
    if (threeD) [[file addItemWithTitle:KPLocalized(@"3D Glasses", @"3D Glasses") action:@selector(toggleGlasses:) keyEquivalent:@""] setTarget:self];
    [fileItem setSubmenu:file];
    NSMenuItem *editItem = [[[NSMenuItem alloc] init] autorelease];
    [bar addItem:editItem];
    NSMenu *edit = [[[NSMenu alloc] initWithTitle:KPLocalized(@"Edit", @"Edit")] autorelease];
    [[edit addItemWithTitle:KPLocalized(@"Undo", @"Undo") action:@selector(undoPainting:) keyEquivalent:@"z"] setTarget:self];
    NSMenuItem *redo = [edit addItemWithTitle:KPLocalized(@"Redo", @"Redo") action:@selector(redoPainting:) keyEquivalent:@"Z"];
    [redo setTarget:self];
    [edit addItem:[NSMenuItem separatorItem]];
    [[edit addItemWithTitle:KPLocalized(@"Colors\u2026", @"Colors\u2026") action:@selector(showColorPicker:) keyEquivalent:@""] setTarget:self];
    [[edit addItemWithTitle:KPLocalized(@"Eye Dropper", @"Eye Dropper") action:@selector(armEyeDropper:) keyEquivalent:@"i"] setTarget:self];
    [[edit addItemWithTitle:KPLocalized(@"Alphabet Text\u2026", @"Alphabet Text\u2026") action:@selector(showAlphabetTextDialog:) keyEquivalent:@""] setTarget:self];
    [editItem setSubmenu:edit];
    NSMenuItem *helpItem = [[[NSMenuItem alloc] init] autorelease];
    [bar addItem:helpItem];
    NSMenu *help = [[[NSMenu alloc] initWithTitle:KPLocalized(@"Help", @"Help")] autorelease];
    [[help addItemWithTitle:KPLocalized(@"Kid Pix User Guide", @"Kid Pix User Guide") action:@selector(openUserGuide:) keyEquivalent:@"?"] setTarget:self];
    [helpItem setSubmenu:help];
    [NSApp setHelpMenu:help];
    [NSApp setMainMenu:bar];
}

- (void)selectToolNamed:(NSString *)name
{
    for (NSInteger i = 0; i < [self.toolControl segmentCount]; i++)
        if ([[self.toolControl labelForSegment:i] isEqualToString:name]) { [self.toolControl setSelectedSegment:i]; [self toolChanged:self.toolControl]; return; }
}

- (void)observeValueForKeyPath:(NSString *)keyPath ofObject:(id)object change:(NSDictionary *)change context:(void *)context
{
    if ([keyPath isEqualToString:@"color"] && object == self.canvas) {
        [self.easel setSplatColor:self.canvas.color];
        [self repaintRealisticRow];
        if (self.toolControl.selectedSegment >= 0) [self refreshToolCursorNamed:[self.toolControl labelForSegment:self.toolControl.selectedSegment]];
    }
    else [super observeValueForKeyPath:keyPath ofObject:object change:change context:context];
}

// The name a tool's cursor goes by: the Mixer Wand's effects take the stick blender (tCUR 10011), the Mega Mixer's the hand mixer (10010);
// the colour effects are in both rows, so it is the mixer in use that says which.
- (NSString *)cursorNameForTool:(NSString *)name
{
    if (name && !self.canvas.wholePicture && [KPMixerWandTools() containsObject:name]) return @"Wand";
    return name;
}

// The tool's cursor, its cyan art in the drawing colour.
- (void)refreshToolCursorNamed:(NSString *)name
{
    const char *res = getenv("KP3D_RESOURCES");
    if (res && !self.canvas.stickerCursor) self.canvas.stickerCursor = [KPCursors cursorForToolNamed:@"Hand" resourcesPath:[NSString stringWithUTF8String:res]];     // the hand a floating sticker shows
    if (!res || !name || self.canvas.eyeDropper) return;     // the dropper keeps its own cursor until it picks
    self.canvas.toolCursor = [KPCursors cursorForToolNamed:[self cursorNameForTool:name] resourcesPath:[NSString stringWithUTF8String:res] color:self.canvas.color];
}

- (void)toolChanged:(NSSegmentedControl *)sender
{
    self.canvas.tool = (KPTool)[sender selectedSegment];
    if (self.canvas.tool == KPToolStamp)
        [self loadStampAtIndex:self.stampIndex];
    // the original's tool trays (Tp.MHK): the text options for Text (MBTN 9383), the hand and scissors for the cut tools (MBTN 926)
    NSString *name = [sender labelForSegment:[sender selectedSegment]];
    if (!(self.canvas.tool == KPToolStamp && self.trayBrowserKind >= 2 && self.trayBrowserKind <= 4)) [self dropTrayBrowser];     // a sticker or stamp chosen keeps its tray up
    if (getenv("KP3D_RESOURCES") && !self.canvas.grabCursor) self.canvas.grabCursor = [KPCursors cursorForToolNamed:@"Grab" resourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]];
    [self refreshToolCursorNamed:name];      // the original's cursor for the tool, in the current colour
    // the Text and Grab trays have no option row: the last tray's tables go, so its row does not stay up behind theirs
    if ([name isEqualToString:@"Text"]) { self.shownTrayTables = nil; [self.easel showTrayTable:9383 backdrop:18039]; [self showTextTrayLabels]; }
    else if ([name hasPrefix:@"Cut "]) { self.shownTrayTables = nil; [self.easel showTrayTable:926 backdrop:18050]; [self showGrabTrayButtons]; }
    else if (self.canvas.tool == KPToolStamp && self.trayLibraryShown && (self.trayBrowserKind == 2 || self.trayBrowserKind == 3)) {}      // a sticker chosen: its tray stays
    else {
        NSArray *tables = KPToolTrayTables(name);
        if ([name isEqualToString:@"Eraser"] && self.canvas.roundEraser) tables = @[@18500, @18202, @18203];
        if (!tables) { if (self.easel.trayTable) [self.easel showTrayTable:0 backdrop:0]; }
        else if ([tables[0] intValue] != self.easel.trayTable || ![tables isEqualToArray:self.shownTrayTables]) [self.easel showTrayTables:tables backdrop:KPTrayBackdrop([tables[0] intValue])];
        self.shownTrayTables = tables;
    }
    if (self.canvas.tool == KPToolFill) self.fillKind = 0;
    else if (self.canvas.tool == KPToolGradient) self.fillKind = 1;
    else if (self.canvas.tool == KPToolPattern) self.fillKind = self.pattern >= 49 ? 0 : 2;
    [self showToolOptions];
}

// The Grab tray's right panel holds two sets in one place, past Cut, Copy and Paste: Make Sticker for the scissors' piece, and Select next and
// previous with the four order buttons for the grab hand's objects (Make Sticker's slot covers the select column and the first order button).
- (void)showGrabTrayButtons
{
    BOOL hand = self.canvas.grabHand;
    [self.easel setMessage:22361 hidden:hand];
    for (NSNumber *m in @[@22355, @22360, @22356, @22357, @22358, @22359]) [self.easel setMessage:[m intValue] hidden:!hand];
}

// A 48 x 48 swatch of gradient `index` of the 'grad' table (the archive's own swatches, tBMP 21300 + n, are not in the install): left to right,
// top to bottom or rings from the centre, as the fill lays it.
static CGImageRef KPGradientSwatch(const uint8_t *data, size_t length, int index)
{
    KPGradient g;
    if (!data || KPGradientRead(data, length, index, &g) != 0 || g.stops < 1) return NULL;
    CGFloat comps[KPGRADIENT_MAX_STOPS * 4], locs[KPGRADIENT_MAX_STOPS];
    for (int k = 0; k < g.stops; k++) {
        for (int c = 0; c < 4; c++) comps[k * 4 + c] = g.color[k][c] / 255.0;
        comps[k * 4 + 3] = 1;      // the swatch shows the colours whole
        locs[k] = g.position[k] / 100.0;
    }
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGGradientRef grad = CGGradientCreateWithColorComponents(cs, comps, locs, (size_t)g.stops);
    CGContextRef c = CGBitmapContextCreate(NULL, 48, 48, 8, 0, cs, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(cs);
    if (!c || !grad) { if (c) CGContextRelease(c); CGGradientRelease(grad); return NULL; }
    CGGradientDrawingOptions ends = kCGGradientDrawsBeforeStartLocation | kCGGradientDrawsAfterEndLocation;
    if (g.type == 0) CGContextDrawRadialGradient(c, grad, CGPointMake(24, 24), 0, CGPointMake(24, 24), 34, ends);
    else if (g.type == 1) CGContextDrawLinearGradient(c, grad, CGPointMake(0, 48), CGPointMake(0, 0), ends);
    else CGContextDrawLinearGradient(c, grad, CGPointMake(0, 0), CGPointMake(48, 0), ends);
    CGImageRef img = CGBitmapContextCreateImage(c);
    CGContextRelease(c);
    CGGradientRelease(grad);
    return img;
}

// The option row's kinds, as showToolOptions put it up.

// The stamp libraries (Stamps/*.klb) as RStampPanel's sets, read once: their entries ({library path, tBMP id}) and the panel's remembered stamp per set.
- (NSArray *)stampLibraries
{
    static NSArray *sets;
    if (!sets) sets = [[self stampSetEntries] copy];
    if (!self.stampSets || self.stampSets->count != (int)[sets count]) {
        if (!self.stampSets) self.stampSets = malloc(sizeof(RStampSets));
        RStampSetsInit(self.stampSets);
        for (NSArray *set in sets) RStampSetsAdd(self.stampSets, (int)[set count]);
        RStampSetsShow(self.stampSets, 0);
    }
    return sets;
}

// The Rubber Stamp tray's arrows beside the library's name: the previous or next library, round from the last to the first; its remembered
// stamp (if any) becomes the stamp.
- (void)stepStampLibrary:(int)step
{
    NSArray *sets = [self stampLibraries];
    if (![sets count]) { NSBeep(); return; }
    int n = (int)[sets count];
    [self showStampLibrary:((self.stampSets->current + step) % n + n) % n];
}

- (void)showStampLibrary:(int)set
{
    NSArray *sets = [self stampLibraries];
    if (set < 0 || set >= (int)[sets count]) return;
    int remembered = RStampSetsShow(self.stampSets, set);
    if (remembered >= 0 && remembered < (int)[sets[(NSUInteger)set] count]) [self useStampEntry:sets[(NSUInteger)set][(NSUInteger)remembered]];
    [self showToolOptions];
}

// A press on the library's name: the libraries to pick from.
- (void)showStampLibraryMenu
{
    NSArray *sets = [self stampLibraries];
    if (![sets count]) { NSBeep(); return; }
    NSMenu *menu = [[[NSMenu alloc] initWithTitle:@"Stamps"] autorelease];
    for (NSUInteger k = 0; k < [sets count]; k++) {
        NSString *title = KPLibraryShownName(4, [[[sets[k] firstObject][0] lastPathComponent] stringByDeletingPathExtension] ?: @"");
        NSMenuItem *item = [[[NSMenuItem alloc] initWithTitle:title action:@selector(chooseStampLibrary:) keyEquivalent:@""] autorelease];
        item.target = self;
        item.tag = (NSInteger)k;
        item.state = (int)k == self.stampSets->current ? NSControlStateValueOn : NSControlStateValueOff;
        [menu addItem:item];
    }
    if (getenv("KP3D_CLICKTEST") || getenv("KP3D_SELFTEST")) { [self chooseStampLibrary:[menu itemAtIndex:0]]; return; }
    KPPopUpFieldMenu(menu, self.easel, 18702, self.stampSets->current);
}

- (void)chooseStampLibrary:(NSMenuItem *)item { [self showStampLibrary:(int)item.tag]; }

// Each mixer effect's picture in Icons.MHK: the butterfly as that effect leaves it, the number its engine tool's constructor gives
// (FUN_00129368 / FUN_000183ca for the brushes, SmearBrush 0x57 → 3800 to MosaicBrush 0x62 → 3811; FUN_0001832e, FUN_0001ac5c and
// FUN_0001b2f6 for the whole picture's, XRay 0x41 → 3900 to Mosaic 0x56 → 3921, the starburst the shell calls Kaleido). 0 for the shell's
// effects with no engine tool of their own (Darken, Flip V).
static int KPMixerIcon(NSString *name)
{
    static NSDictionary *icons;
    if (!icons) icons = [@{@"Smear": @3800, @"Blur": @3801, @"Grey": @3802, @"Colorize": @3803, @"X-ray": @3804, @"Emboss": @3805,
                           @"Edge": @3806, @"Nuclear": @3807, @"Solarize": @3808, @"Hue": @3809, @"Poster": @3810, @"Mosaic": @3811,
                           @"Lighten": @3903, @"Sepia": @3904, @"ColorCycle": @3906, @"Strip": @3907, @"Pointilize": @3908,
                           @"Pinch": @3911, @"Spherize": @3912, @"Ripple": @3913, @"Bubbles": @3914, @"Burlap": @3915, @"Whirl": @3916,
                           @"Pulse": @3917, @"Wavelet": @3918, @"Shear": @3919, @"Flip": @3920, @"Kaleido": @3921} retain];
    return [icons[name] intValue];
}

// The Mixer tray's previews: each effect over the butterfly, its own picture of Icons.MHK as the original's tray shows it. An effect with
// none has the plain butterfly (3923, no tool's) run through it: pressed in its middle (a Mega Mixer) or dragged over all of it (a Wand).
- (NSArray *)mixerPreviewsOf:(NSArray *)names
{
    KPCanvasView *v = nil;
    NSMutableArray *images = [NSMutableArray array];
    BOOL mega = names == KPMegaMixerTools() || [names isEqualToArray:KPMegaMixerTools()];
    for (NSString *name in names) {
        int icon = mega ? 3900 + (int)[names indexOfObject:name] : KPMixerIcon(name);      // the Mega Mixer's own pictures, in its order
        CGImageRef own = icon ? KPToolIcon(icon - 3500) : NULL;
        if (own) { [images addObject:(id)own]; continue; }
        CGImageRef plain = KPToolIcon(3923 - 3500);
        if (!plain) return nil;      // no resources
        if (!v) v = [[[KPCanvasView alloc] initWithFrame:NSMakeRect(0, 0, 48, 48) size:NSMakeSize(48, 48)] autorelease];
        v.color = self.canvas.color;
        [v setPaintingFromImage:plain];
        NSInteger tool = -1;
        for (NSInteger k = 0; k < self.toolControl.segmentCount; k++) if ([[self.toolControl labelForSegment:k] isEqualToString:name]) tool = k;
        if (tool >= 0) {
            v.tool = (KPTool)tool;
            v.brushSize = 12;
            v.wholePicture = mega;
            if (mega) [v strokeFrom:NSMakePoint(24, 24) to:NSMakePoint(24, 24)];
            else for (CGFloat y = 4; y < 48; y += 8) [v strokeFrom:NSMakePoint(0, y) to:NSMakePoint(48, y)];
        }
        CGImageRef img = [v flattenedPictureWithToons:NO anaglyph:NO];
        if (!img) break;
        [images addObject:(id)img];
        CGImageRelease(img);
    }
    return images;
}

// The Realistic Paint row shows its brushes' paint in the current colour: a new colour paints it again (its page of the row kept), and the
// row made for another colour is dropped.
static NSMutableDictionary *KPOptionRows;      // each kind's pictures, made once (the Realistic row once per colour)
- (void)repaintRealisticRow
{
    [KPOptionRows removeObjectForKey:@(KPOptionsRealistic * 1000)];
    [KPOptionRows removeObjectForKey:@(KPOptionsSingleFill * 1000)];      // the one-colour patterns take the colour too
    if (KPOptionsShown != KPOptionsRealistic && KPOptionsShown != KPOptionsSingleFill) return;
    int kind = KPOptionsShown;
    KPEaselView *e = self.easel;
    NSArray *images = [self optionImagesOfKind:kind];
    if (![images count] || (NSUInteger)e.optionCount != [images count]) return;
    if (KPOptionRows) KPOptionRows[@(kind * 1000)] = images;
    NSInteger row = e.optionRow, chosen = e.optionChosen;
    [e setOptions:images firstSlot:2 chosen:chosen];
    e.optionRow = row;
}

// The pictures of an option row (CGImageRef), nil when the resources are not there.
- (NSArray *)optionImagesOfKind:(int)kind
{
    const char *res = getenv("KP3D_RESOURCES");
    if (!res) return nil;
    NSMutableArray *images = [NSMutableArray array];
    if (kind == KPOptionsEraseEffects) {      // each effect's butterfly of en.lproj/Data/Tools/Icons.MHK, tBMP 3701 on
        MHKArchive *a = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:res], @"en.lproj/Data/Tools/Icons.MHK") fileSystemRepresentation]);
        for (NSUInteger k = 0; a && k < [KPEraseEffects() count]; k++) {
            size_t n = 0;
            const uint8_t *d = MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(3701 + k), &n);
            CGImageRef i = d ? MHKImageCreate(d, n, NULL) : NULL;
            if (!i) break;
            [images addObject:(id)i];
            CGImageRelease(i);
        }
        if (a) MHKArchiveClose(a);
    } else if (kind == KPOptionsCutShapes) {      // tBMP 13000...13013 of Data/Tools/CutRgns.MHK: free hand, polygon, oval, box, then the ten shapes
        MHKArchive *a = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:res], @"Data/Tools/CutRgns.MHK") fileSystemRepresentation]);
        for (int k = 0; a && k < 14; k++) {
            size_t n = 0;
            const uint8_t *d = MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(13000 + k), &n);
            CGImageRef i = d ? MHKImageCreate(d, n, NULL) : NULL;
            if (!i) break;
            [images addObject:(id)i];
            CGImageRelease(i);
        }
        if (a) MHKArchiveClose(a);
    } else if (kind == KPOptionsRealistic) {
        NSColor *paint = self.canvas.color;      // the brushes' pictures are their paint in the picker's colour
        for (NSNumber *t in @[@0, @1, @2, @3]) { CGImageRef i = KPToolIconPainted(t.intValue, paint); if (i) [images addObject:(id)i]; CGImageRelease(i); }
        for (int n = 0; n < 16; n++) { CGImageRef i = KPToolIconPainted(4 + n, paint); if (i) [images addObject:(id)i]; CGImageRelease(i); }
    } else if (kind == KPOptionsWacky) {
        for (NSUInteger n = 0; n < [KPWackyPaintTools() count]; n++) { CGImageRef i = KPToolIcon(KPWackyPaintIcon(n)); if (i) [images addObject:(id)i]; }
    } else if (kind == KPOptionsPaintShapes || kind == KPOptionsMovingPaints) {
        // each set's own picture, the tBMP of its id beside its cels (tBMH 24000 + 100 k) in Cyclic.MHK or Anims.MHK; the set's largest
        // cel only where an archive has no picture. The sets run on while there are cels (the panel, FUN_000f8900, counts tBMP 24000,
        // 24100, ... to the first missing): 2.2.2's Cyclic.MHK has 16 Paint Shapes where 2.2.4's has 15
        BOOL moving = kind == KPOptionsMovingPaints;
        MHKArchive *a = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:res], moving ? @"Data/Tools/Anims.MHK" : @"en.lproj/Data/Tools/Cyclic.MHK") fileSystemRepresentation]);
        for (int k = 0; k < 90; k++) {
            size_t n = 0;
            const uint8_t *d = a ? MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)(24000 + 100 * k), &n) : NULL;
            CGImageRef own = d ? MHKImageCreate(d, n, NULL) : NULL;
            if (own) { [images addObject:(id)own]; CGImageRelease(own); continue; }
            NSArray *cels = KPSprayCels(moving, k);
            CGImageRef best = NULL;
            for (id c in cels) if (!best || CGImageGetWidth((CGImageRef)c) * CGImageGetHeight((CGImageRef)c) > CGImageGetWidth(best) * CGImageGetHeight(best)) best = (CGImageRef)c;
            if (!best) break;
            [images addObject:(id)best];
        }
        if (a) MHKArchiveClose(a);
    } else if (kind == KPOptionsVoice || kind == KPOptionsTouchless) {
        for (int n = 0; n < 10; n++) { CGImageRef i = (kind == KPOptionsTouchless ? KPToolIcon(57 + n) : NULL) ?: KPToolIcon(47 + n); if (i) [images addObject:(id)i]; }     // the touchless ones past 3558 are not in the install: their voice brush's picture stands in
    } else {
        MHKArchive *a = MHKArchiveOpen([KPResourcePath([NSString stringWithUTF8String:res], @"en.lproj/Data/Tools/Tp.MHK") fileSystemRepresentation]);
        if (!a) return nil;
        size_t n = 0;
        if (kind == KPOptionsBlendFill) {
            const uint8_t *grad = MHKArchiveResourceData(a, MHK_TYPE('g', 'r', 'a', 'd'), 21300, &n);
            for (int k = 0; k < 48; k++) { CGImageRef i = KPGradientSwatch(grad, n, k); if (!i) break; [images addObject:(id)i]; CGImageRelease(i); }
        } else {      // the solid fill and the one-colour patterns (tBMP 20500 on), or the multicolour ones (20400 on): the tiles themselves
            uint16_t first = kind == KPOptionsSingleFill ? 20500 : 20400;
            for (uint16_t tile = first; tile < first + 49; tile++) {
                const uint8_t *d = MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), tile, &n);
                CGImageRef i = d ? MHKImageCreate(d, n, NULL) : NULL;
                if (!i) break;
                if (kind == KPOptionsSingleFill) {      // the grey tiles are shown in the picker's colour, as the fill lays them
                    NSColor *rgb = [self.canvas.color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
                    uint8_t c[3] = {(uint8_t)lround([rgb redComponent] * 255), (uint8_t)lround([rgb greenComponent] * 255), (uint8_t)lround([rgb blueComponent] * 255)};
                    CGImageRef t = KPTintGreyTile(i, c);
                    if (t) { CGImageRelease(i); i = t; }
                }
                [images addObject:(id)i];
                CGImageRelease(i);
            }
        }
        MHKArchiveClose(a);
    }
    return images;
}

// The tool tray's chosen buttons (the size, the paint mode, the mixer, the eraser, the grab tool) and its option row for the tool in hand,
// as the user guide's pictures of the Draw, Paint, Fill and Mixer trays show them.
- (void)showToolOptions
{
    KPEaselView *e = self.easel;
    if (!e) return;
    NSString *name = self.toolControl.selectedSegment >= 0 ? [self.toolControl labelForSegment:self.toolControl.selectedSegment] : @"";
    KPTool tool = self.canvas.tool;
    double b = self.canvas.brushSize;
    int size = b < 13 ? 0 : b < 25 ? 1 : 2;      // the nearest of 8, 18 and 32
    for (NSNumber *t in @[@18200, @18201, @18202]) [e chooseTrayButton:size ofTable:t.intValue];
    [e chooseTrayButton:self.canvas.roundEraser ? 0 : 1 ofTable:18203];
    [e chooseTrayButton:self.canvas.bigEraser ? 0 : 1 ofTable:18500];
    [e chooseTrayButton:self.canvas.grabHand ? 1 : 0 ofTable:926];
    BOOL megaTool = [KPMegaMixerTools() containsObject:name] && (self.canvas.wholePicture || ![KPMixerWandTools() containsObject:name]);      // the colour effects are in both rows
    [e chooseTrayButton:megaTool ? 0 : [KPMixerWandTools() containsObject:name] ? 1 : -1 ofTable:18600];
    BOOL voice = tool == KPToolCustomBrush && self.canvas.voiceAmplitudeBias > 0;
    if (tool == KPToolTouchless) self.paintMode = 3;
    else if (voice && self.paintMode < 2) self.paintMode = 2;
    [e chooseTrayButton:self.paintMode == 1 ? 1 : 0 ofTable:18001];
    [e chooseTrayButton:self.paintMode == 3 ? 1 : 0 ofTable:18002];
    [e chooseTrayButton:self.sprayMode ofTable:18003];
    if (self.trayLibraryShown && [@[@9384, @9385, @18902, @678] containsObject:@(e.trayTable)]) return;      // a library tray's row is up (a sticker chosen keeps it)
    self.trayLibraryShown = NO;
    NSArray *tables = self.shownTrayTables ?: @[];
    int kind = KPOptionsNone;
    NSInteger chosen = -1;
    if ([tables containsObject:@18002] || (e.trayTable == 18000 && (voice || tool == KPToolTouchless))) {
        kind = self.paintMode == 3 ? KPOptionsTouchless : KPOptionsVoice;
        chosen = kind == KPOptionsTouchless ? (tool == KPToolTouchless ? self.touchless - 1 : -1) : (voice ? self.voiceBrush - 1 : -1);
    } else if ([tables containsObject:@18001]) {
        kind = self.paintMode == 1 ? KPOptionsWacky : KPOptionsRealistic;
        if (kind == KPOptionsWacky) chosen = (NSInteger)[KPWackyPaintTools() indexOfObject:name];
        else if (tool == KPToolCustomBrush && !voice) chosen = 4 + self.customBrush - 1;
        else chosen = (NSInteger)[KPRealisticPaintTools() indexOfObject:name];
    } else if ([tables containsObject:@18003]) {
        kind = self.sprayMode ? KPOptionsMovingPaints : KPOptionsPaintShapes;
        chosen = kind == KPOptionsMovingPaints ? self.canvas.movieToolIndex - 1 : (tool == KPToolStamp && self.sprayShape ? self.sprayShape - 1 : -1);
    } else if (e.trayTable == 18700) {
        kind = KPOptionsStamps;
        [self stampLibraries];
        NSArray *sets = [self stampLibraries];      // the stamp in hand, if it is of the library shown (stampEntries runs through the libraries in order)
        NSUInteger before = 0;
        for (int k = 0; k < self.stampSets->current && k < (int)[sets count]; k++) before += [sets[(NSUInteger)k] count];
        BOOL mine = self.stampIndex >= before && self.stampSets->current < (int)[sets count] && self.stampIndex < before + [sets[(NSUInteger)self.stampSets->current] count];
        chosen = tool == KPToolStamp && mine ? (NSInteger)(self.stampIndex - before) : -1;
    } else if (e.trayTable == 18600) {
        kind = ([KPMegaMixerTools() containsObject:name] && (self.canvas.wholePicture || ![KPMixerWandTools() containsObject:name])) ? KPOptionsMegaMixer : KPOptionsMixerWand;
        chosen = (NSInteger)[(kind == KPOptionsMegaMixer ? KPMegaMixerTools() : KPMixerWandTools()) indexOfObject:name];
    } else if (e.trayTable == 18500 && self.canvas.bigEraser) {      // the Big Eraser's effects
        kind = KPOptionsEraseEffects;
        chosen = (NSInteger)[KPEraseEffects() indexOfObject:@(self.canvas.bigEraserEffect - 1)];
    } else if (e.trayTable == 926 && !self.canvas.grabHand) {      // the scissors: the cut shapes of CutRgns.MHK
        kind = KPOptionsCutShapes;
        int shape = self.canvas.cutShapeIndex;
        chosen = tool == KPToolCutFree ? (KPCutPolyChosen ? 1 : 0) : shape > 0 && (tool == KPToolCutSquare || tool == KPToolCutCircle) ? 3 + shape : tool == KPToolCutCircle ? 2 : tool == KPToolCutSquare ? 3 : -1;
    } else if (e.trayTable == 18300) {
        kind = self.fillKind == 1 ? KPOptionsBlendFill : self.fillKind == 2 ? KPOptionsPatternFill : KPOptionsSingleFill;
        if (kind == KPOptionsSingleFill) chosen = tool == KPToolFill ? 0 : tool == KPToolPattern && self.pattern >= 49 ? self.pattern - 49 : -1;
        else if (kind == KPOptionsBlendFill) chosen = tool == KPToolGradient ? self.gradient : -1;
        else chosen = tool == KPToolPattern && self.pattern < 49 ? self.pattern : -1;
    }
    if (chosen == NSNotFound) chosen = -1;
    if (kind == KPOptionsNone) { KPOptionsShown = kind; [e setOptions:nil firstSlot:0 chosen:-1]; return; }
    int set = kind == KPOptionsStamps ? self.stampSets->current : 0;
    if (kind == KPOptionsStamps) {      // the library's name in the field beside its arrows
        NSArray *sets = [self stampLibraries];
        NSString *title = set < (int)[sets count] ? KPLibraryShownName(4, [[[sets[(NSUInteger)set] firstObject][0] lastPathComponent] stringByDeletingPathExtension]) : @"";
        [e setLabel:[[[NSAttributedString alloc] initWithString:title ?: @"" attributes:KPTrayFieldAttributes()] autorelease] inRect:NSMakeRect(157, 683, 170, 28) forMessage:18702];      // centred in the field's light inside
    }
    if (!KPOptionRows) KPOptionRows = [[NSMutableDictionary alloc] init];
    NSMutableDictionary *rows = KPOptionRows;
    BOOL mixer = kind == KPOptionsMegaMixer || kind == KPOptionsMixerWand;
    NSNumber *key = @(kind * 1000 + set);
    NSArray *images = rows[key];
    if (!images) {
        images = (mixer ? [self mixerPreviewsOf:kind == KPOptionsMegaMixer ? KPMegaMixerTools() : KPMixerWandTools()] : kind == KPOptionsStamps ? [self stampImagesOfSet:set] : [self optionImagesOfKind:kind]) ?: @[];
        rows[key] = images;
    }
    int slot = mixer ? 1 : kind == KPOptionsStamps || kind >= KPOptionsPaintShapes ? 2 : kind >= KPOptionsSingleFill ? 0 : 2;      // the Mixer tray's row starts after its sizes, the Fill tray's at the panel's left, the Paint and Stamp trays' after their sizes and mode or editor buttons
    if (kind == KPOptionsShown && set == KPOptionsShownSet && e.optionCount == [images count]) {      // the same row: only the choice moves (its row comes up if it is not shown)
        if (e.optionChosen != chosen) { NSInteger row = e.optionRow; [e setOptions:images firstSlot:slot chosen:chosen]; if (chosen < 0) e.optionRow = row; }
        return;
    }
    KPOptionsShown = kind;
    KPOptionsShownSet = set;
    [e setOptions:images firstSlot:slot chosen:chosen];
}

// The pictures of one stamp library, each its own (a stamp is small enough to be its thumbnail).
- (NSArray *)stampImagesOfSet:(int)set
{
    NSArray *sets = [self stampLibraries];
    if (set < 0 || set >= (int)[sets count]) return nil;
    NSArray *entries = sets[(NSUInteger)set];
    MHKArchive *a = MHKArchiveOpen([[entries firstObject][0] fileSystemRepresentation]);
    if (!a) return nil;
    NSMutableArray *images = [NSMutableArray array];
    for (NSArray *entry in entries) {
        size_t n = 0;
        const uint8_t *d = MHKArchiveResourceData(a, MHK_TYPE('t', 'B', 'M', 'P'), [entry[1] unsignedShortValue], &n);
        CGImageRef i = d ? MHKImageCreate(d, n, NULL) : NULL;
        if (!i) { MHKArchiveClose(a); return images; }      // the cells stay in step with the entries: stop at a picture that does not decode
        [images addObject:(id)i];
        CGImageRelease(i);
    }
    MHKArchiveClose(a);
    return images;
}

// A press on the option row's picture `index`: that brush, pattern or blend.
- (void)chooseToolOption:(NSInteger)index
{
    const char *res = getenv("KP3D_RESOURCES");
    NSString *root = res ? [NSString stringWithUTF8String:res] : nil;
    switch (KPOptionsShown) {
        case KPOptionsRealistic:
            if (index < 4) {
                [self selectToolNamed:KPRealisticPaintTools()[(NSUInteger)index]];
                if (index == 1) {      // the Airbrush is the spray can's tool too: chosen here, the brush's trays and this row stay up
                    NSArray *tables = KPToolTrayTables(@"Brush");
                    [self.easel showTrayTables:tables backdrop:KPTrayBackdrop([tables.firstObject intValue])];
                    self.shownTrayTables = tables;
                    [self showToolOptions];
                }
            }
            else { self.customBrush = (int)index - 4; [self nextCustomBrush:nil]; }      // the stepper goes one on: start one before
            break;
        case KPOptionsWacky: if (index < (NSInteger)[KPWackyPaintTools() count]) [self selectToolNamed:KPWackyPaintTools()[(NSUInteger)index]]; break;
        case KPOptionsPaintShapes: {      // the spray can lays that set's shapes, a random one each time (the stamp tool with the set's cels)
            NSArray *cels = KPSprayCels(NO, (int)index);
            if (![cels count]) break;
            if (self.canvas.tool != KPToolAirbrush && self.canvas.tool != KPToolStamp) [self selectToolNamed:@"Airbrush"];
            self.canvas.movieToolIndex = 0;
            self.canvas.tool = KPToolStamp;
            self.canvas.stampCels = cels;
            self.sprayShape = (int)index + 1;
            break;
        }
        case KPOptionsMovingPaints:       // a press plays that animation (Anims.MHK) where it is
            if (self.canvas.tool != KPToolAirbrush && self.canvas.tool != KPToolStamp) [self selectToolNamed:@"Airbrush"];
            self.canvas.movieToolIndex = (int)index + 1;
            break;
        case KPOptionsVoice: case KPOptionsTouchless: {
            NSMenuItem *item = [[[NSMenuItem alloc] init] autorelease];
            item.tag = (KPOptionsShown == KPOptionsTouchless ? 100 : 0) + index + 1;
            [self chooseSoundArt:item];
            break;
        }
        case KPOptionsSingleFill:
            if (index == 0) [self selectToolNamed:@"Fill"];
            else if (root && [self.canvas selectPattern:49 + (int)index resourcesPath:root]) { self.pattern = 49 + (int)index; [self selectToolNamed:@"Pattern"]; }
            break;
        case KPOptionsBlendFill:
            if (root && [self.canvas selectGradient:(int)index resourcesPath:root]) { self.gradient = (int)index; [self selectToolNamed:@"Gradient"]; }
            break;
        case KPOptionsPatternFill:
            if (root && [self.canvas selectPattern:(int)index resourcesPath:root]) { self.pattern = (int)index; [self selectToolNamed:@"Pattern"]; }
            break;
        case KPOptionsEraseEffects:
            if (index < (NSInteger)[KPEraseEffects() count]) self.canvas.bigEraserEffect = [KPEraseEffects()[(NSUInteger)index] integerValue] + 1;
            [self showToolOptions];
            break;
        case KPOptionsCutShapes:      // free hand, the polygon (corners pressed one at a time), the oval, the box, or a shape cut with the box
            KPCutPolyChosen = index == 1;
            [self selectToolNamed:index <= 1 ? @"Cut free" : index == 2 ? @"Cut oval" : @"Cut box"];
            self.canvas.cutPolygon = index == 1;
            self.canvas.cutShapeIndex = index >= 4 ? (int)index - 3 : 0;
            [self showToolOptions];
            break;
        case KPOptionsStamps: {
            NSArray *sets = [self stampLibraries];
            int set = self.stampSets->current;
            if (set < (int)[sets count] && index < (NSInteger)[sets[(NSUInteger)set] count] && [self useStampEntry:sets[(NSUInteger)set][(NSUInteger)index]]) {
                RStampSetsSelect(self.stampSets, (int)index);
                self.stampIndex = [[self stampEntries] indexOfObject:sets[(NSUInteger)set][(NSUInteger)index]];
                if (self.canvas.tool != KPToolStamp) [self selectToolNamed:@"Stamp"];
            }
            break;
        }
        case KPOptionsMegaMixer: case KPOptionsMixerWand: {
            NSArray *names = KPOptionsShown == KPOptionsMegaMixer ? KPMegaMixerTools() : KPMixerWandTools();
            self.canvas.wholePicture = KPOptionsShown == KPOptionsMegaMixer;      // a colour effect of both rows: the Mega Mixer's takes the whole picture
            if (index < (NSInteger)[names count]) [self selectToolNamed:names[(NSUInteger)index]];
            break;
        }
    }
    [self showToolOptions];
}

// The Mixer tray's Mega Mixer and Mixer Wand: the effect last used with that mixer (the first at the start), and its row of previews.
- (void)chooseMixer:(BOOL)wand
{
    static NSString *last[2];
    NSString *name = self.toolControl.selectedSegment >= 0 ? [self.toolControl labelForSegment:self.toolControl.selectedSegment] : nil;
    BOOL wasMega = self.canvas.wholePicture || ![KPMixerWandTools() containsObject:name];
    if (name && [KPMegaMixerTools() containsObject:name] && wasMega) { [last[0] release]; last[0] = [name copy]; }
    if (name && [KPMixerWandTools() containsObject:name] && !wasMega) { [last[1] release]; last[1] = [name copy]; }
    self.canvas.wholePicture = !wand;
    [self selectToolNamed:last[wand] ?: (wand ? KPMixerWandTools() : KPMegaMixerTools())[0]];
}

// The Fill tray's buckets: each brings up its own row and takes its last choice (the solid fill, the blend, the multicolour pattern).
- (void)chooseFillKind:(int)kind
{
    const char *res = getenv("KP3D_RESOURCES");
    self.fillKind = kind;
    if (kind == 0) [self selectToolNamed:@"Fill"];
    else if (kind == 1) { if (res) [self.canvas selectGradient:self.gradient resourcesPath:[NSString stringWithUTF8String:res]]; [self selectToolNamed:@"Gradient"]; }
    else {
        if (self.pattern >= 49) self.pattern = 0;
        if (res) [self.canvas selectPattern:self.pattern resourcesPath:[NSString stringWithUTF8String:res]];
        [self selectToolNamed:@"Pattern"];
    }
    [self showToolOptions];
}

// The Letters brush's text (RABCTextDlg of the original: OK (1396), Cancel (1395)); the entry field sits over the dialog's white box.
- (void)showAlphabetTextDialog:(id)sender
{
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"RABCTextDlg"] : nil;
    if (!view) { NSBeep(); return; }
    if (self.abcDialog) {
        for (NSView *sub in [[(KPDialogPanel *)self.abcDialog dialogView] subviews]) if ([sub isKindOfClass:[NSTextField class]]) [(NSTextField *)sub setStringValue:self.canvas.abcText ?: @""];
        [self.abcDialog makeKeyAndOrderFront:nil];
        return;
    }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Alphabet Text";
    w.releasedWhenClosed = NO;
    NSTextField *field = [[[NSTextField alloc] initWithFrame:NSMakeRect(90, view.frame.size.height - 214, 325, 62)] autorelease];
    field.stringValue = self.canvas.abcText ?: @"";
    field.font = [NSFont systemFontOfSize:22];
    field.bordered = NO;
    field.drawsBackground = NO;
    field.focusRingType = NSFocusRingTypeNone;
    [view addSubview:field];
    __block KPAppDelegate *me = self;
    view.messageHandler = ^(int message) {
        if (message == KPDialogOK) me.canvas.abcText = field.stringValue;
        if (message == KPDialogOK || message == KPDialogCancel) [me.abcDialog close];
    };
    w.contentView = view;
    self.abcDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// Advance to Next Slide (TimerSettings of the original): the seconds a slide stays (the arrows 1410 and 1412 step them) and the way it gives
// way (the radio buttons 1407 to 1470); OK (1396) saves the seconds as the slide interval, "Apply to all slides" 1462 sets every slide of the show.
- (void)showTimerSettings:(id)sender { [self showTimerSettingsForSlide:-1]; }

// The same for one slide (a slide's Page Advance Options button in Edit Transitions mode): the box and the buttons start at that slide's
// seconds and way, and OK sets them.
- (void)showTimerSettingsForSlide:(NSInteger)slide
{
    if (slide >= (NSInteger)[self.slideShow count]) slide = -1;
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"TimerSettings"] : nil;
    if (!view) { NSBeep(); return; }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Slide Show Timer";
    w.releasedWhenClosed = NO;
    NSTextField *field = [[[NSTextField alloc] initWithFrame:NSMakeRect(187, 83, 33, 22)] autorelease];     // on the seconds box (script 17006), right of 3X's arrows
    field.stringValue = [NSString stringWithFormat:@"%g", slide >= 0 ? [self.slideShow secondsAtIndex:(NSUInteger)slide] : [KPPreferences doubleForTag:KPPrefSlideInterval]];
    field.textColor = NSColor.whiteColor;      // the box is navy
    field.alignment = NSTextAlignmentCenter;
    field.bordered = NO;
    field.drawsBackground = NO;
    field.focusRingType = NSFocusRingTypeNone;
    [view addSubview:field];
    // the five ways to advance, top to bottom as the guide lists them: After [Number] Seconds, On Mouse Click, On Pressing Any Key, When Text
    // Reading Finishes, When Music or Sound Ends
    NSArray *ways = @[@1407, @1408, @1409, @1411, @1470];
    [view chooseMessage:[ways[slide >= 0 ? (NSUInteger)[self.slideShow advanceAtIndex:(NSUInteger)slide] : 0] intValue] among:ways];
    __block KPAppDelegate *me = self;
    __block NSWindow *win = w;
    __block KPEaselView *dialog = view;      // not retained by its own handler
    view.messageHandler = ^(int message) {
        double seconds = MAX(1.0, field.doubleValue);
        KPSlideAdvance advance = KPSlideAdvanceTimer;
        for (NSUInteger k = 0; k < [ways count]; k++) if ([dialog isMessageChosen:[ways[k] intValue]]) advance = (KPSlideAdvance)k;
        if ([ways containsObject:@(message)]) [dialog chooseMessage:message among:ways];
        else if (message == 1410) field.stringValue = [NSString stringWithFormat:@"%g", seconds + 1];
        else if (message == 1412) field.stringValue = [NSString stringWithFormat:@"%g", MAX(1.0, seconds - 1)];
        else if (message == 1462) { [me.slideShow setSecondsForAllSlides:seconds]; [me.slideShow setAdvanceForAllSlides:advance]; [me.lightboard setNeedsDisplay:YES]; }
        else if (message == KPDialogOK && slide >= 0) { [me.slideShow setSeconds:seconds atIndex:(NSUInteger)slide]; [me.slideShow setAdvance:advance atIndex:(NSUInteger)slide]; [me.lightboard setNeedsDisplay:YES]; [win close]; }
        else if (message == KPDialogOK) { [KPPreferences setValue:@(seconds) forTag:KPPrefSlideInterval]; [win close]; }
        else if (message == KPDialogCancel) [win close];
    };
    w.contentView = view;
    self.timerDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// Transitions and Sounds (TransSound of the original): the transition the slide show uses and the sound it plays with it; the original's picture
// grids are replaced by two pop-up menus laid over its Transition and Sound fields. OK (1396) and "Apply to all slides" 1462 keep the choice,
// Cancel (1395) closes; Preview 1433 is not supported.
- (void)showTransitionSettings:(id)sender { [self showTransitionSettingsForSlide:-1]; }

// The same for the transition into one slide (its Transition Effect Options arrow in Edit Transitions mode): the list starts with the show's own
// and shows the slide's choice; OK sets the slide's, "Apply to all slides" makes the choice the show's and clears every slide's own.
- (void)showTransitionSettingsForSlide:(NSInteger)slide
{
    if (slide >= (NSInteger)[self.slideShow count]) slide = -1;
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"TransSound"] : nil;
    if (!view) { NSBeep(); return; }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Transitions and Sounds";
    w.releasedWhenClosed = NO;
    NSPopUpButton *trans = [[[NSPopUpButton alloc] initWithFrame:NSMakeRect(173, 81, 165, 28) pullsDown:NO] autorelease];
    NSInteger kinds[] = {-1, -2};
    NSArray *special = @[@"No Transition", @"Random"];
    if (slide >= 0) { [trans addItemWithTitle:@"Slide Show's Transition"]; trans.lastItem.tag = KPSlideShowsTransition; }
    for (int k = 0; k < 2; k++) { [trans addItemWithTitle:special[k]]; trans.lastItem.tag = kinds[k]; }
    for (NSInteger k = 0; k < KPTransitionCount; k++) { [trans addItemWithTitle:KPTransitionName((KPTransition)k)]; trans.lastItem.tag = k; }
    [trans selectItemWithTag:slide >= 0 ? [self.slideShow transitionAtIndex:(NSUInteger)slide] : self.slideTransition];
    NSPopUpButton *snd = [[[NSPopUpButton alloc] initWithFrame:NSMakeRect(173, 199, 165, 28) pullsDown:NO] autorelease];
    NSArray *sounds = @[@"Transition's own", @"No sound", @"Random"];
    NSInteger soundTags[] = {-1, -2, -3};
    for (int k = 0; k < 3; k++) { [snd addItemWithTitle:sounds[k]]; snd.lastItem.tag = soundTags[k]; }
    if (slide >= 0) { [snd insertItemWithTitle:@"Slide Show's Sound" atIndex:0]; [snd itemAtIndex:0].tag = KPSlideShowsTransitionSound; }
    [snd selectItemWithTag:slide >= 0 ? [self.slideShow transitionSoundAtIndex:(NSUInteger)slide] : self.slideTransitionSound];
    KPUseMenuFont(trans);
    KPUseMenuFont(snd);
    [view addSubview:trans];
    [view addSubview:snd];
    __block KPAppDelegate *me = self;
    __block NSWindow *win = w;
    view.messageHandler = ^(int message) {
        if (message == KPDialogOK || message == 1462) {
            NSInteger kind = trans.selectedItem.tag;
            NSInteger sound = snd.selectedItem.tag;
            if (slide >= 0 && message == KPDialogOK) {
                [me.slideShow setTransition:kind atIndex:(NSUInteger)slide];
                [me.slideShow setTransitionSound:sound atIndex:(NSUInteger)slide];
            } else {
                if (slide >= 0) [me.slideShow setTransitionForAllSlides:KPSlideShowsTransition];      // clears the slides' own sounds too
                if (kind != KPSlideShowsTransition) {
                    me.slideTransition = kind;
                    [KPPreferences setValue:@(kind) forTag:KPPrefTransition];
                }
                if (sound != KPSlideShowsTransitionSound) {
                    me.slideTransitionSound = sound;
                    [KPPreferences setValue:@(sound) forTag:KPPrefTransitionSound];
                }
            }
            [me.lightboard setNeedsDisplay:YES];
            [win close];
        } else if (message == KPDialogCancel) [win close];
    };
    w.contentView = view;
    self.transitionDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// Background Color (RPickBgColorDlg of the original): the colour behind the slide show's pages, picked from the 7 by 3 swatches (their colours read
// from the dialog's art; the grid is located by it too), shown in the "Current" box; OK (1396) keeps it in the Background Color preference, Cancel (1395) closes.
- (void)showSlideBackgroundColor:(id)sender
{
    static const unsigned swatches[3][7] = {{0xeaeaea, 0xfd878b, 0xfec28b, 0xffff8b, 0x8fff8b, 0x8effff, 0xc2bfff},
                                            {0x606060, 0xfb0007, 0xfc4a26, 0xffff0a, 0x15a103, 0x0545ff, 0x4d00ff},
                                            {0x000000, 0x9a0003, 0x6f2302, 0x687203, 0x094301, 0x0000e9, 0x2300c2}};
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"RPickBgColorDlg"] : nil;
    if (!view) { NSBeep(); return; }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Background Color";
    w.releasedWhenClosed = NO;
    NSArray *rgb = [KPPreferences valueForTag:KPPrefBackgroundColor];
    // Kid Pix Deluxe 3X's dialog has the "current" box left of its title (39 x 31 at 65, 27) and a grid of black cells under it (7 by 3, each
    // 42 x 23, 44 across and 25 down from 64, 65) that the app fills: the swatches are laid into them (2.2.4's art carries its colours)
    enum { kGridX = 64, kGridY = 65, kCellW = 42, kCellH = 23, kPitchX = 44, kPitchY = 25 };
    NSColorWell *current = [[[NSColorWell alloc] initWithFrame:NSMakeRect(65, 27, 39, 31)] autorelease];
    current.bordered = NO;
    current.enabled = NO;
    current.color = [NSColor colorWithDeviceRed:[rgb[0] doubleValue] green:[rgb[1] doubleValue] blue:[rgb[2] doubleValue] alpha:1];
    [view addSubview:current];
    for (int row = 0; row < 3; row++)
        for (int col = 0; col < 7; col++) {      // plain views: a press passes through them to the dialog's own handling
            NSView *cell = [[[NSView alloc] initWithFrame:NSMakeRect(kGridX + kPitchX * col, kGridY + kPitchY * row, kCellW, kCellH)] autorelease];
            unsigned c = swatches[row][col];
            cell.wantsLayer = YES;
            cell.layer.backgroundColor = [NSColor colorWithDeviceRed:((c >> 16) & 255) / 255.0 green:((c >> 8) & 255) / 255.0 blue:(c & 255) / 255.0 alpha:1].CGColor;
            [view addSubview:cell];
        }
    __block NSWindow *win = w;
    __block KPAppDelegate *me = self;
    view.pictureHandler = ^(NSPoint p) {
        int col = (int)floor((p.x - kGridX) / kPitchX), row = (int)floor((p.y - kGridY) / kPitchY);
        if (col < 0 || col > 6 || row < 0 || row > 2) return;
        unsigned c = swatches[row][col];
        current.color = [NSColor colorWithDeviceRed:((c >> 16) & 255) / 255.0 green:((c >> 8) & 255) / 255.0 blue:(c & 255) / 255.0 alpha:1];
    };
    view.messageHandler = ^(int message) {
        if (message == KPDialogOK) {
            NSColor *c = [current.color colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
            [KPPreferences setValue:@[@(c.redComponent), @(c.greenComponent), @(c.blueComponent)] forTag:KPPrefBackgroundColor];
            if (me.slideView) me.slideView.backgroundColor = c;
            [win close];
        } else if (message == KPDialogCancel) [win close];
    };
    w.contentView = view;
    self.backgroundDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// Flatten (RFlattenDlg of the original): the placed objects become part of the painting. The picture has no selection of objects, so both choices
// (1600 and 1601, the two buttons of the second row) flatten them all; 1395 closes the dialog.
- (void)showFlattenDialog:(id)sender
{
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"RFlattenDlg"] : nil;
    if (!view) { NSBeep(); return; }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Flatten";
    w.releasedWhenClosed = NO;
    __block NSWindow *win = w;
    __block KPAppDelegate *me = self;
    view.messageHandler = ^(int message) {
        if (message == 1600 || message == 1601) {
            CGImageRef flat = [me.canvas flattenedPictureWithToons:YES anaglyph:NO];
            if (flat) { [me.canvas beginUndoStep]; [me.canvas setPaintingFromImage:flat]; CGImageRelease(flat); }
            [win close];
        } else if (message == 1395) [win close];
    };
    w.contentView = view;
    self.flattenDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// Stamp Editor (StampEd of the original): the stamp the Stamp tool puts down, painted at twice its size. The left column's tools are named by their
// art: 19000 pencil, 19001 brush, 19003 eraser (wipes the whole stamp white), 19005 turn, 19004 flip, 19002 the Undo Guy; 19006 Restore Original, 19007 Cancel, 19008 OK (puts the
// picture back as the stamp). Kid Pix Deluxe 3X's palette (6 across, 11 rows and 2 grey rows) is read from the dialog's own art where it is pressed.
- (void)showStampEditor:(id)sender
{
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"StampEd"] : nil;
    if (!view) { NSBeep(); return; }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Stamp Editor";
    w.releasedWhenClosed = NO;
    CGImageRef stamp = [self.canvas copyStampImage];
    NSBitmapImageRep *art = [view bitmapImageRepForCachingDisplayInRect:view.bounds];      // the dialog's own picture, for its palette's colours
    [view cacheDisplayInRect:view.bounds toBitmapImageRep:art];
    objc_setAssociatedObject(view, "kpPaletteArt", art, OBJC_ASSOCIATION_RETAIN);
    KPStampPaintView *paint = [[[KPStampPaintView alloc] initWithFrame:NSMakeRect(108, 45, 254, 254) stampImage:stamp] autorelease];      // inside 3X's dark square's black line
    CGImageRelease(stamp);
    NSImageView *preview = [[[NSImageView alloc] initWithFrame:NSMakeRect(423, 38, 30, 30)] autorelease];      // the small dark box at the top right
    NSView *bar = [[[NSView alloc] initWithFrame:NSMakeRect(398, 98, 55, 9)] autorelease];      // the chosen colour, plain (a colour well would fade it)
    bar.wantsLayer = YES;
    bar.layer.backgroundColor = paint.color.CGColor;
    __block KPStampPaintView *pv = paint;
    __block NSImageView *pi = preview;
    paint.changeHandler = ^{
        CGImageRef img = [pv copyImage];
        pi.image = [[[NSImage alloc] initWithCGImage:img size:NSMakeSize(44, 44)] autorelease];
        CGImageRelease(img);
    };
    paint.changeHandler();
    [view addSubview:paint];
    [view addSubview:preview];
    [view addSubview:bar];
    __block NSWindow *win = w;
    __block KPAppDelegate *me = self;
    __block NSView *barWell = bar;
    view.pictureHandler = ^(NSPoint p) {
        // the cells are 13 square, 14 apart from 385, 112 (11 rows), and two grey rows from 270; the colour is the middle of the pressed cell
        int col = (int)floor((p.x - 384) / 14), cy;
        if (p.y >= 111 && p.y < 265) cy = 111 + 14 * (int)floor((p.y - 111) / 14) + 7;
        else if (p.y >= 269 && p.y < 297) cy = 269 + 14 * (int)floor((p.y - 269) / 14) + 7;
        else return;
        if (col < 0 || col > 5) return;
        double k = art.size.width > 0 ? art.pixelsWide / art.size.width : 1;      // pixels per point of the cached picture
        NSColor *color = [[art colorAtX:(NSInteger)((384 + 14 * col + 7) * k) y:(NSInteger)(cy * k)] colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
        if (!color) return;
        pv.color = color;
        barWell.layer.backgroundColor = color.CGColor;
    };
    view.messageHandler = ^(int message) {
        switch (message) {
            case 19000: pv.tool = KPStampPaintPencil; break;
            case 19001: pv.tool = KPStampPaintBrush; break;
            case 19003: [pv clear]; break;
            case 19005: [pv rotate]; break;
            case 19004: [pv flip]; break;
            case 19002: [pv undo]; break;
            case 19006: [pv restoreOriginal]; break;
            case 19007: [win close]; break;
            case 19008: {
                CGImageRef img = [pv copyImage];
                [me.canvas setStampImage:img];
                CGImageRelease(img);
                [win close];
                break;
            }
        }
    };
    w.contentView = view;
    self.stampDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// Say It This Way (RPronounceDlg of the original): the Original button (1802) speaks the word typed in the first box, Pronounce (1803) speaks the
// phonetic spelling of the second; Enter (1801) keeps the pair in the "Pronunciations" user default, Done (1395) closes. Speech is the system voice.
- (void)showPronounceDialog:(id)sender
{
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"RPronounceDlg"] : nil;
    if (!view) { NSBeep(); return; }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Say It This Way";
    w.releasedWhenClosed = NO;
    NSTextField *fields[2];
    for (int k = 0; k < 2; k++) {
        fields[k] = [[[NSTextField alloc] initWithFrame:NSMakeRect(70, k ? 129 : 66, 207, 24)] autorelease];      // in 3X's two boxes (outlines 66, 63 and 66, 126, 215 x 30)
        fields[k].bordered = NO;
        fields[k].drawsBackground = NO;
        fields[k].focusRingType = NSFocusRingTypeNone;
        fields[k].font = [NSFont fontWithName:@"LucidaGrande" size:16] ?: [NSFont systemFontOfSize:16];
        [view addSubview:fields[k]];
    }
    NSTextField *original = fields[0], *phonetic = fields[1];
    __block NSWindow *win = w;
    static AVSpeechSynthesizer *voice;
    if (!voice) voice = [[AVSpeechSynthesizer alloc] init];
    view.messageHandler = ^(int message) {
        if (message == 1802 || message == 1803) {
            NSString *text = message == 1802 ? original.stringValue : phonetic.stringValue;
            if (text.length && !getenv("KP3D_NOSOUND")) {      // in the read-aloud voice, as the page's words are said
                [voice stopSpeakingAtBoundary:AVSpeechBoundaryImmediate];
                AVSpeechUtterance *u = [AVSpeechUtterance speechUtteranceWithString:text];
                NSString *vid = KPReadVoiceID();
                if (vid) u.voice = [AVSpeechSynthesisVoice voiceWithIdentifier:vid];
                [voice speakUtterance:u];
            }
        } else if (message == 1801) {
            NSString *word = [original.stringValue lowercaseString];
            if (!word.length || !phonetic.stringValue.length) { NSBeep(); return; }
            NSMutableDictionary *all = [[[NSUserDefaults standardUserDefaults] dictionaryForKey:@"Pronunciations"] mutableCopy] ?: [NSMutableDictionary dictionary];
            all[word] = phonetic.stringValue;
            [[NSUserDefaults standardUserDefaults] setObject:all forKey:@"Pronunciations"];
            [all release];
        } else if (message == 1395) [win close];
    };
    w.contentView = view;
    self.pronounceDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// Login (RDlgLogin of the original, its first table, MBTN 777, as the original's start-up screen shows it): Go (1500, or Return) makes the chosen
// name, or the one typed in the box (which joins the list), the current user ("KidPixCurrentUser"); Quit (1502) leaves; Cancel (1395) is only for
// the login opened from the menu once the console is up, and is hidden at start-up. The second table (778: Done, Add, Delete, Quit) is the
// list editor's and is not this screen.
- (void)showLoginDialog:(id)sender
{
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"RDlgLogin" table:777] : nil;
    if (!view) { NSBeep(); return; }
    BOOL midSession = sender != nil;      // the File menu's Login…: the console is already up, so the login can be cancelled
    if (!midSession) [view setMessage:1395 hidden:YES];
    // In the shipped window the login is a screen of the stage (over the stars, the console out of the way); only the debug layout has no stage and opens a panel.
    KPStageView *stage = [self.window.contentView isKindOfClass:[KPStageView class]] ? (KPStageView *)self.window.contentView : nil;
    NSPanel *w = nil;
    if (!stage) {
        w = [[[NSPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
        w.title = @"Login";
        w.releasedWhenClosed = NO;
    }
    NSTextField *field = [[[NSTextField alloc] initWithFrame:NSMakeRect(70, 77, 207, 24)] autorelease];      // in 3X's name box (outline 66, 74, 215 x 30)
    field.bordered = NO;
    field.drawsBackground = NO;
    field.focusRingType = NSFocusRingTypeNone;
    [view addSubview:field];
    KPUserListSource *source = [[[KPUserListSource alloc] init] autorelease];
    source.names = [[[[NSUserDefaults standardUserDefaults] arrayForKey:@"KidPixUsers"] mutableCopy] autorelease] ?: [NSMutableArray array];
    NSScrollView *scroll = [[[NSScrollView alloc] initWithFrame:NSMakeRect(69, 144, 198, 200)] autorelease];      // over 3X's eight green rows (25 apart from 144), left of its scroll bar
    NSTableView *table = [[[KPLoginTable alloc] initWithFrame:scroll.bounds] autorelease];
    table.selectionHighlightStyle = NSTableViewSelectionHighlightStyleNone;      // KPLoginTable draws the chosen row's bar
    table.delegate = source;
    table.rowHeight = 23;
    table.intercellSpacing = NSMakeSize(0, 2);
    NSTableColumn *column = [[[NSTableColumn alloc] initWithIdentifier:@"name"] autorelease];
    column.width = 180;
    column.editable = NO;           // a double click must not open the name for editing
    [table addTableColumn:column];
    table.headerView = nil;
    table.backgroundColor = [NSColor clearColor];
    table.dataSource = source;
    scroll.documentView = table;
    scroll.drawsBackground = NO;
    scroll.hasVerticalScroller = NO;
    scroll.borderType = NSNoBorder;
    table.focusRingType = NSFocusRingTypeNone;
    [view addSubview:scroll];
    objc_setAssociatedObject(view, "kpUsers", source, OBJC_ASSOCIATION_RETAIN);
    __block NSWindow *win = w;
    __block KPAppDelegate *me = self;
    void (^finish)(void) = ^{
        if (stage) { [stage dismissOverlay]; [me.window makeFirstResponder:me.canvas]; }
        else [win close];
        [me.easel replayTrayTurn];      // the console comes up: its tray's tools turn over into place with their sounds
    };
    view.messageHandler = ^(int message) {
        NSString *name = [field.stringValue stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
        NSUserDefaults *d = [NSUserDefaults standardUserDefaults];
        if (message == 1604 && name.length && ![source.names containsObject:name]) {
            [source.names addObject:name];
            field.stringValue = @"";
        } else if (message == 1606 && table.selectedRow >= 0) [source.names removeObjectAtIndex:(NSUInteger)table.selectedRow];
        else if (message == 1395) { finish(); return; }
        else if (message == 1500 || message == 1603) {
            NSString *chosen = table.selectedRow >= 0 ? source.names[(NSUInteger)table.selectedRow] : name;
            if (chosen.length && ![source.names containsObject:chosen]) [source.names addObject:chosen];     // a new name typed and Done: it joins the list
            if (chosen.length) [d setObject:chosen forKey:@"KidPixCurrentUser"];
            [d setObject:source.names forKey:@"KidPixUsers"];
            [me showSlideTitles];      // the Saved Slide Shows tube lists the new user's shows
            finish();
            return;
        } else if (message == 1502) {      // the table's fourth button reads Quit: on the stage it leaves Kid Pix, as in the original; the debug panel only closes
            if (stage) [NSApp terminate:nil];
            else finish();
            return;
        }
        [d setObject:source.names forKey:@"KidPixUsers"];
        [table reloadData];
    };
    field.delegate = source;
    __block KPEaselView *login = view;      // not retained: the source belongs to the view
    source.returnHandler = ^{ if (login.messageHandler) login.messageHandler(1500); };     // Return is Go
    if (getenv("KP3D_AUTOLOGIN")) dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{ if (login.messageHandler) login.messageHandler(1500); });     // KP3D_AUTOLOGIN: Go a second after it opens (for tests)
    if (getenv("KP3D_LOGINFIELD")) field.stringValue = [NSString stringWithUTF8String:getenv("KP3D_LOGINFIELD")];      // debug: a typed name, and KP3D_LOGINSEL the chosen row (for KP3D_LOGINSHOT)
    if (getenv("KP3D_LOGINSEL")) { [table reloadData]; [table selectRowIndexes:[NSIndexSet indexSetWithIndex:(NSUInteger)atoi(getenv("KP3D_LOGINSEL"))] byExtendingSelection:NO]; }
    if (stage) {
        [stage showOverlay:view];
        [self.window makeFirstResponder:field];
        NSTextView *editor = (NSTextView *)[field currentEditor];      // green caret on the dark box; the typed name is not shown selected (no grey block)
        editor.insertionPointColor = KPLoginGreen();
        editor.font = KPLoginFont();
        editor.textColor = KPLoginGreen();
        editor.selectedTextAttributes = @{NSBackgroundColorAttributeName: [NSColor colorWithSRGBRed:0.35 green:0.35 blue:1 alpha:1], NSForegroundColorAttributeName: KPLoginGreen()};
        editor.selectedRange = NSMakeRange(editor.string.length, 0);
        return;
    }
    w.contentView = view;
    self.loginDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

// Slide Show options (SlideShow of the original, which draws two stacked cards): Play Sound (1415) and Play Text (1416) are check boxes, shown here
// by a tick laid over each, kept as the Slide Show Sounds and Read Aloud preferences by OK (1396); Cancel (1395) closes. "Apply to all slides" (1462)
// is the same as OK, as the show's choices are show-wide.
- (void)showSlideShowOptions:(id)sender { [self showSlideShowOptionsForSlide:-1]; }

// The same for one slide (its Audio Options speaker in Edit Transitions mode): the boxes start at the slide's own options (else the show's),
// OK gives the slide its own, "Apply to all slides" makes them the show's and clears every slide's own.
- (void)showSlideShowOptionsForSlide:(NSInteger)slide
{
    if (slide >= (NSInteger)[self.slideShow count]) slide = -1;
    const char *res = getenv("KP3D_RESOURCES");
    KPEaselView *view = res ? [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"SlideShow"] : nil;
    if (!view) { NSBeep(); return; }
    NSPanel *w = [[[KPDialogPanel alloc] initWithContentRect:view.frame styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.title = @"Slide Show";
    w.releasedWhenClosed = NO;
    NSTextField *ticks[2];
    NSRect spots[2] = {NSMakeRect(228, 204, 22, 22), NSMakeRect(398, 204, 22, 22)};
    for (int k = 0; k < 2; k++) {       // 3X: each box is the left end of its button (PLAY SOUND 1415, PLAY TEXT 1416)
        NSRect b = [view rectForMessage:k ? 1416 : 1415];
        if (!NSIsEmptyRect(b)) spots[k] = NSMakeRect(b.origin.x + 1, b.origin.y + 1, 22, 22);
    }
    int tags[2] = {KPPrefSlideShowSounds, KPPrefSlideShowReadAloud};
    BOOL init[2];
    NSInteger own = slide >= 0 ? [self.slideShow audioAtIndex:(NSUInteger)slide] : KPSlideShowsAudio;
    for (int k = 0; k < 2; k++) {
        init[k] = own == KPSlideShowsAudio ? [KPPreferences boolForTag:tags[k]] : (own & (k ? KPSlideAudioText : KPSlideAudioSound)) != 0;
        ticks[k] = [[[NSTextField alloc] initWithFrame:spots[k]] autorelease];
        ticks[k].editable = NO;
        ticks[k].bordered = NO;
        ticks[k].drawsBackground = NO;
        ticks[k].textColor = [NSColor whiteColor];
        ticks[k].font = [NSFont boldSystemFontOfSize:16];
        ticks[k].alignment = NSTextAlignmentCenter;
        ticks[k].stringValue = init[k] ? @"\u2713" : @"";
        [view addSubview:ticks[k]];
    }
    __block NSTextField *t0 = ticks[0], *t1 = ticks[1];
    __block BOOL on0 = init[0], on1 = init[1];
    __block NSWindow *win = w;
    __block KPAppDelegate *me = self;
    view.messageHandler = ^(int message) {
        if (message == 1415) { on0 = !on0; t0.stringValue = on0 ? @"\u2713" : @""; }
        else if (message == 1416) { on1 = !on1; t1.stringValue = on1 ? @"\u2713" : @""; }
        else if (message == KPDialogOK && slide >= 0) {
            [me.slideShow setAudio:(on0 ? KPSlideAudioSound : 0) | (on1 ? KPSlideAudioText : 0) atIndex:(NSUInteger)slide];
            [win close];
        } else if (message == KPDialogOK || message == 1462) {
            if (slide >= 0) [me.slideShow setAudioForAllSlides:KPSlideShowsAudio];
            [KPPreferences setValue:@(on0) forTag:KPPrefSlideShowSounds];
            [KPPreferences setValue:@(on1) forTag:KPPrefSlideShowReadAloud];
            [win close];
        } else if (message == KPDialogCancel) [win close];
    };
    w.contentView = view;
    self.slideOptionsDialog = w;
    [w center];
    [w makeKeyAndOrderFront:nil];
}

- (void)showColorPicker:(id)sender
{
    const char *res = getenv("KP3D_RESOURCES");
    if (!res) { [[NSColorPanel sharedColorPanel] orderFront:nil]; return; }
    if (self.colorPickerWindow && [self.colorPickerWindow isVisible]) { [self.colorPickerWindow orderOut:nil]; return; }
    KPStageView *stage = KPDialogStage();
    if (stage && self.easel) {      // the splat pops out of the console's colour wheel inside the window, at the console's scale, and a press anywhere else puts it away
        if ([stage showsDialog:self.colorPickerView]) { [stage dismissDialog:self.colorPickerView]; return; }
        KPColorPicker *splat = [KPColorPicker splatPickerWithResourcesPath:[NSString stringWithUTF8String:res] scale:1];
        if (!splat) { NSBeep(); return; }
        __block KPAppDelegate *me = self;
        __block KPStageView *st = stage;
        __block KPColorPicker *sp = splat;
        void (^away)(void) = ^{ [st dismissDialog:sp]; [me.window makeFirstResponder:me.canvas]; };
        splat.pickHandler = ^(NSColor *c) { me.canvas.color = c; away(); };
        splat.dropperHandler = ^{ away(); [me armEyeDropper:nil]; };
        self.colorPickerView = splat;
        NSSize size = splat.frame.size;
        // the sprite's own rectangle (tSCR 1502's origin, -14, 399 from the console's top left in 3X), as the original draws it: its top left on that
        // point, in the console's bottom left origin coordinates. Its lower edge runs past the console's, so it is not pushed back inside the window.
        CGPoint so = splat.scriptOrigin;
        [stage showDialog:splat anchor:NSMakePoint(0, size.height) at:NSMakePoint(so.x, 768 - so.y) outside:away];
        [stage letDialogOverhang:splat];
        [splat playOpening];
        return;
    }
    // the splat pops out of the console's colour wheel, at the console's scale
    CGFloat k = self.easel ? self.easel.superview.bounds.size.width ? self.easel.frame.size.width / self.easel.bounds.size.width : 1 : 1;
    NSView *stageInner = self.easel.superview;
    if (stageInner && stageInner.bounds.size.width > 0) k = stageInner.frame.size.width / stageInner.bounds.size.width;
    KPColorPicker *picker = [KPColorPicker splatPickerWithResourcesPath:[NSString stringWithUTF8String:res] scale:k];
    if (!picker) { [[NSColorPanel sharedColorPanel] orderFront:nil]; return; }
    CGPoint so = picker.scriptOrigin;                                              // the sprite's top left, in the console's own (top left origin) coordinates
    NSPoint topLeft = [self.easel convertPoint:NSMakePoint(so.x, so.y) toView:nil];
    NSPoint onScreen = [self.window convertPointToScreen:topLeft];
    NSSize size = picker.frame.size;
    NSRect frame = NSMakeRect(onScreen.x, onScreen.y - size.height, size.width, size.height);
    NSRect visible = [[self.window screen] ?: [NSScreen mainScreen] frame];
    frame.origin.x = MAX(NSMinX(visible), MIN(frame.origin.x, NSMaxX(visible) - size.width));
    frame.origin.y = MAX(NSMinY(visible), MIN(frame.origin.y, NSMaxY(visible) - size.height));
    NSPanel *w = [[[KPSplatPanel alloc] initWithContentRect:frame styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO] autorelease];
    w.releasedWhenClosed = NO;
    w.opaque = NO;
    w.backgroundColor = [NSColor clearColor];
    w.hasShadow = NO;
    w.level = NSFloatingWindowLevel;
    w.collectionBehavior = NSWindowCollectionBehaviorFullScreenAuxiliary | NSWindowCollectionBehaviorMoveToActiveSpace;
    w.contentView = picker;
    __block KPAppDelegate *me = self;
    __block NSPanel *panel = w;
    picker.pickHandler = ^(NSColor *c) { me.canvas.color = c; [panel orderOut:nil]; };
    picker.dropperHandler = ^{ [panel orderOut:nil]; [me armEyeDropper:nil]; };
    self.colorPickerWindow = w;
    [w makeKeyAndOrderFront:nil];
    [picker playOpening];
}

- (void)armEyeDropper:(id)sender
{
    self.canvas.eyeDropper = YES;
    const char *res = getenv("KP3D_RESOURCES");
    if (!res) return;
    NSString *resources = [NSString stringWithUTF8String:res];
    NSCursor *dropper = [KPCursors cursorForToolNamed:@"Dropper" resourcesPath:resources];   // tCUR 10006
    if (dropper) self.canvas.toolCursor = dropper;
    __block KPAppDelegate *me = self;
    self.canvas.eyeDropperHandler = ^{
        NSString *tool = [me.toolControl labelForSegment:[me.toolControl selectedSegment]];
        me.canvas.toolCursor = [KPCursors cursorForToolNamed:[me cursorNameForTool:tool] resourcesPath:resources color:me.canvas.color];
    };
}

- (void)colorChanged:(NSColorWell *)sender
{
    self.canvas.color = [sender color];
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender
{
    return YES;
}

// The original's save question in its own alert (the strings of its Localizable.strings, the Save, Don't Save and Cancel buttons): 0 Save,
// 1 Don't Save, 2 Cancel.
- (NSInteger)askToSave:(NSString *)message
{
    NSString *save = KPLocalized(@"Save", @"Save"), *dontSave = KPLocalized(@"Don't Save", @"Don't Save"), *cancel = KPLocalized(@"Cancel", @"Cancel");
    NSInteger r = [KPAlert runWithMessage:message information:nil buttons:@[save, dontSave, cancel]
                                resources:[[NSBundle mainBundle] resourcePath] overWindow:self.window];
    if (r < 0) {      // the original's alert art is missing: a standard alert
        NSAlert *alert = [[[NSAlert alloc] init] autorelease];
        alert.messageText = [message stringByReplacingOccurrencesOfString:@"\n" withString:@" "];
        [alert addButtonWithTitle:save];
        [alert addButtonWithTitle:dontSave];
        [alert addButtonWithTitle:cancel];
        r = KPRunAlert(alert) - NSAlertFirstButtonReturn;
    }
    return r;
}

// Create New Picture: a page drawn on since its last save asks first (RDlgWarnings.AboutToCreateNew), as quitting does.
- (void)createNewPicture:(id)sender
{
    if (self.canvas.changeCount == self.savedChangeCount || KPDebugUI() || getenv("KP3D_UITEST")) { [self.canvas clear]; self.savedChangeCount = self.canvas.changeCount; self.pictureName = nil; self.editedSlide = 0; [self updateFlipbookCounter]; return; }
    NSInteger r = [self askToSave:KPLocalized(@"RDlgWarnings.AboutToCreateNew", @"Do you want to save your\npicture before\ncreating a new one?")];
    if (r == 2) return;
    if (r == 1) { [self.canvas clear]; self.savedChangeCount = self.canvas.changeCount; self.pictureName = nil; self.editedSlide = 0; [self updateFlipbookCounter]; return; }
    __block KPAppDelegate *me = self;
    [self askPageName:^(NSString *name) {
        if (!name) return;
        me.pendingSaveName = name;
        if ([me savePictureAsked]) { [me.canvas clear]; me.savedChangeCount = me.canvas.changeCount; me.pictureName = nil; me.editedSlide = 0; [me updateFlipbookCounter]; }
    }];
}

// The door, Quit on the login and Command-Q all come here: a page drawn on since its last save asks first, so one press cannot throw it away.
- (NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication *)sender
{
    if (self.canvas.changeCount == self.savedChangeCount || KPDebugUI() || getenv("KP3D_UITEST") || getenv("KP3D_PLAYTEST") || getenv("KP3D_LOGINSHOT") || getenv("KP3D_FLOWSHOT") || getenv("KP3D_CONSOLESHOT")) return NSTerminateNow;
    NSInteger r = [self askToSave:KPLocalized(@"FileStrings.SaveChangesPrompt", @"Do you want to save\nyour picture\nbefore closing it?")];      // the original's FileStrings.SaveChangesPrompt
    if (r == 1) return NSTerminateNow;
    if (r == 2) return NSTerminateCancel;
    __block KPAppDelegate *me = self;
    [self askPageName:^(NSString *name) {      // as the Save button does: the page's name, then the save panel; quits once it is saved
        if (!name) return;
        me.pendingSaveName = name;
        if ([me savePictureAsked]) [NSApp terminate:nil];
    }];
    return NSTerminateCancel;
}

- (void)dealloc
{
    [_window release];
    [_canvas release];
    [_sound release];
    [_pagePlayer release];
    [_soundTake release];
    [_soundTakePlayer release];
    [_shownTrayTables release];
    [_toonWindow release];
    [_toonView release];
    [_pagePlayView release];
    [_toonDataKeeper release];
    [_movieWindow release];
    [_movieAsset release];
    [super dealloc];
}

@end

int main(int argc, const char *argv[])
{
    @autoreleasepool {
        // Launched from Finder there is no environment: a bundle that carries its resources and libraries finds them itself.
        NSBundle *bundle = [NSBundle mainBundle];
        if (!getenv("KP3D_RESOURCES") && [bundle resourcePath])
            setenv("KP3D_RESOURCES", [[bundle resourcePath] fileSystemRepresentation], 0);
        NSString *libraries = [[bundle bundlePath] stringByAppendingPathComponent:@"Contents/Libraries"];
        if (!getenv("KP3D_LIBRARIES") && [[NSFileManager defaultManager] fileExistsAtPath:libraries])
            setenv("KP3D_LIBRARIES", [libraries fileSystemRepresentation], 0);
        // An edition whose installer puts the libraries inside Resources (the Spanish Edition's Resources/Bibliotecas, as its
        // KPD3.cfg says) uses that folder.
        if (!getenv("KP3D_LIBRARIES") && getenv("KP3D_RESOURCES")) {
            NSString *own = KPResourcePath([NSString stringWithUTF8String:getenv("KP3D_RESOURCES")], @"en.lproj/Libraries");
            if ([[NSFileManager defaultManager] fileExistsAtPath:own]) setenv("KP3D_LIBRARIES", [own fileSystemRepresentation], 0);
        }
        NSApplication *app = [NSApplication sharedApplication];
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
        KPAppDelegate *delegate = [[KPAppDelegate alloc] init];
        [app setDelegate:delegate];
        [app run];
    }
    return 0;
}
