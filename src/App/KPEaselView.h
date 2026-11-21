// The original's interface: Easel.MHK, the 1024 x 768 console with the library ovals, the tool wells, the colour wheel and the buttons around
// the drawing area. The background is tBMP 1000; the buttons are the records of MBTN 75 (four 16 bit ids per record: normal, pressed and two
// more tSCR scripts, a message, the rect in the script), their pictures frame 0 of those scripts; a press plays the tWAV the pressed script's
// sound op (op 3, first argument + 1000) names. Needs the app's Resources folder (KP3D_RESOURCES) for en.lproj/Data/Easel.MHK.
#import <Cocoa/Cocoa.h>

@interface KPEaselView : NSView
// nil when the archive is missing.
+ (instancetype)easelViewWithResourcesPath:(NSString *)resources;
// The slide show's console: en.lproj/Data/Picker.MHK, the 1024 x 768 picture tBMP 5000 and the buttons of MBTN 888 (28 records; the twelve
// slide holders, records 8 to 19, have no art of their own). Same behaviour as the paint console, without a drawing area.
+ (instancetype)slideShowViewWithResourcesPath:(NSString *)resources;
// One of the original's dialogs, en.lproj/Data/<name>.MHK (EnterName, EnterSnd, SlideShow, TimerSettings, TransSound, RDlgLogin, RFlattenDlg,
// RPickBgColorDlg, RPronounceDlg, RABCTextDlg, StampEd, PickerUndo): the lowest tSCR is the dialog's picture, the first MBTN its buttons. The view is
// the size of the picture and the button rects are moved to it. nil when the archive has no such script. The dialog's own sounds start with the
// picture's id.
+ (instancetype)dialogViewWithResourcesPath:(NSString *)resources name:(NSString *)name;
+ (instancetype)dialogViewWithResourcesPath:(NSString *)resources name:(NSString *)name table:(int)mbtn;   // the buttons of that MBTN table, and no table's button scripts in the picture
// A press on the picture itself (no button there), in view coordinates: the colour wheel and the like, which have no MBTN record.
@property(copy) void (^pictureHandler)(NSPoint point);
@property(copy) void (^messageHandler)(int message);    // called when a button is released over itself
@property(readonly) NSRect drawingRect;                  // the white area of the picture, view coordinates (flipped: origin at the top)
@property(readonly) NSUInteger buttonCount;
- (NSArray *)buttonMessages;
- (BOOL)hasButtonAtPoint:(NSPoint)p;
- (int)messageAtPoint:(NSPoint)p;                        // the message of the button on top there, -1 for none                     // an opaque spot of a button's art, in this view's coordinates
- (NSRect)rectForMessage:(int)message;                   // NSZeroRect when there is none
// The Flipbook button's (301) counter on the band of its can, "current of slides" (the current slide is 0 unless one is being edited; the
// user guide's "Loading Pictures"); nil shows none.
@property (nonatomic, copy) NSString *flipbookCounter;
// The page's name on the plate at the top of the console (nil, before the page has one, leaves the plate empty).
@property (nonatomic, copy) NSString *pageName;
// Called when the pointer comes over the colour wheel at the bottom left (the original's splat picker opens on the hover).
@property (nonatomic, copy) void (^wheelHoverHandler)(void);
- (CGImageRef)copyImageOfScript:(int)script rect:(NSRect *)rect;   // frame 0 of a script of the console's archive and where it lies (console coordinates); NULL when missing
- (NSArray *)imagesOfScript:(int)script rect:(NSRect *)rect;      // every frame of a script (CGImages), where the first lies; empty when missing
- (void)pressMessage:(int)message;                       // a click on that button (for tests): sound, pressed art, then the handler
- (NSString *)lastSoundName;                             // the tWAV id the last press played, for tests
// The pointer over a button: its record's s[10] script plays from its first frame (with its sound op), starting over at its end while the
// record's s[11] is set (the console's buttons) and else holding its last frame (the trays'), until the pointer leaves; the tray tools' are drawn in the current colour. For tests: hoverMessage: puts the pointer over that button (0 none),
// lastVoiceName is the tWAV id of the last hover or turn sound.
- (void)hoverMessage:(int)message;
- (int)hoverFrameCountForMessage:(int)message;            // 0 when that button has no hover animation
- (int)hoverFrameForMessage:(int)message;                 // the hover frame that button shows now
- (int)pressAnimationFramesForMessage:(int)message;      // the frames a press plays through on a still button (the slide show's trash: 11), 0 for one that holds its pressed art
// The slide show's dome, for tests: whether the girl (0), boy (1) or dog (2) is playing, the pointer at a console point, and the undo guy.
- (BOOL)domeFigurePlaying:(int)figure;
- (NSRect)domeFigureRect:(int)figure;
- (void)pointDomeAt:(NSPoint)point;
- (BOOL)undoGuyPlaying;
- (void)playUndoGuy;                                       // one of his moves, as on an undo or redo
- (NSRect)undoGuyRect;
- (NSString *)lastVoiceName;
// The tray's tools turn over again with their sounds, as when the tray comes up (the console showing after the login).
- (void)replayTrayTurn;
- (void)setSoundEnabled:(BOOL)enabled;
- (void)playArchiveSound:(int)sound;                     // a tWAV of the console's archive (the slides area's and the tube's own sounds), unless sound is off
// The tool tray at the bottom of the console: a button table of en.lproj/Data/Tools/Tp.MHK (MBTN 678, 926, 9383, 9384, 9385...) with the
// tray's backdrop script (18039...) drawn first; the rects of both are console coordinates. Passing 0 for the table clears the tray.
// Returns the number of buttons made (0 when Tp.MHK or the table is missing).
- (NSUInteger)showTrayTable:(int)mbtn backdrop:(int)script;
@property(copy) void (^trayHandler)(int message);        // a tray button released over itself
@property(readonly) int trayTable;
@property(readonly) int lastTrayTable;                   // the table (MBTN id) of the button just released, and its position in that table below
@property(readonly) int lastTrayIndex;
- (void)pressTrayTable:(int)table index:(int)index;     // as a release over that tray button (KP3D_TRAY's tTABLE.INDEX)                   // the position among the tray's buttons of the one just released (several share a message)
@property(nonatomic) int trayGroup;                      // the Sounds & Movies tray's panel: 1 the sound buttons, 2 the open recorder, 3 the movie buttons
- (void)setMessage:(int)message hidden:(BOOL)hidden;       // a hidden button is neither drawn nor pressed (the stop square until a show plays)
- (void)setMessage:(int)message disabled:(BOOL)disabled;     // a console button greyed (its record's s[3] art) and deaf to presses: the Play triangle on a page with nothing to play
- (void)setMessage:(int)message restScript:(int)script;    // that button at rest shows the last frame of another script of the archive (a switch's side that is on), without its idle animation
- (void)setLabel:(NSAttributedString *)text inRect:(NSRect)rect forMessage:(int)message;     // words drawn over a tray button's box (the font, size and voice fields), nil to clear; a new tray clears them all
- (NSUInteger)showTrayTables:(NSArray *)tables backdrop:(int)script;     // several tables at once (the left and right panels of a tool's tray) over a backdrop script (0 none)
- (void)chooseTrayButton:(int)position ofTable:(int)table;     // that table's button at `position` shows its chosen art (the lit size, the picked bucket), the table's others not; -1 none
- (void)chooseMessage:(int)message among:(NSArray *)messages;   // of a dialog's radio buttons (those messages), that one shows its chosen art (MBTN word 3), the others not; 0 none
- (BOOL)isMessageChosen:(int)message;
// The option row of a tool tray's right panel (the user guide's Paint Style Options, Single Color Pattern Option, Mixer Effect Preview): the
// pictures (CGImageRef) in the cells from `slot` on (0 at x 434 to 3 at x 623, the panel's sizes and mode buttons before them; 7 - slot cells a
// row), the chosen one in its red frame, the row arrows and the row number at the panel's right end (Tp.MHK scripts 18015 to 18034, 18275 to
// 18277). A press on a picture chooses it and calls optionHandler with its index. A new tray clears the row.
- (void)setOptions:(NSArray *)images firstSlot:(int)slot chosen:(NSInteger)chosen;
@property(nonatomic, copy) void (^optionHandler)(NSInteger index);
// A picture of the row dragged off it (a sticker or a stamp onto the page): called at each move once the pointer has gone 4 points from the
// press (dropped NO), then at the release (dropped YES), with the pointer in the window's coordinates.
// YES: a press on a picture only chooses it; optionHandler is called when the press lets go without a drag (setOptions turns it off).
@property(nonatomic, assign) BOOL optionActsOnRelease;
@property(nonatomic, copy) void (^optionDragHandler)(NSInteger index, NSPoint windowPoint, BOOL dropped);
@property(readonly) NSUInteger optionCount;
@property(readonly) NSInteger optionChosen;
@property(nonatomic) NSInteger optionRow;                // the row shown, from 0
- (NSRect)rectForOption:(NSInteger)index;                  // its cell while its row is shown, else NSZeroRect
- (void)pressOption:(NSInteger)index;                      // a press on that option (for tests): its row comes up and it is chosen
@property(nonatomic, copy) NSArray *optionNames;           // a library tray's: the items' names, the chosen one's shown in the name field under the row (Tp.MHK 18037); setOptions clears them
@property(readonly) NSString *optionName;                 // the chosen one's name, nil for none
- (NSUInteger)addTrayTable:(int)mbtn backdrop:(int)script;
- (void)setSplatColor:(NSColor *)color;                    // the colour well's splat takes the current colour
- (void)playUndoGuy;                                       // one of the undo guy's animations (Easel.MHK 1095 to 1115), as an undo or redo plays it
// The firehose's water (Data/Eraser.MHK script 3900, the cfg's WaterCleanerSnd sound of WackyBrushSounds, 7434 here) sweeping over the page, drawn
// above `page`; `wash` runs when the water covers the page (the page is cleared then), the spray ends a moment later.
- (void)playFirehoseOver:(NSView *)page wash:(void (^)(void))wash;
// Help, as the "?" button turns it on and off: resting the pointer on a button speaks its help (ExtendedHelp.plist, HelpSounds.strings, EaselHelp.MHK).
@property(nonatomic) BOOL helpMode;
// Speaks the help of the button with this message; NO when it has none.
- (BOOL)speakHelpForMessage:(int)message;
- (NSString *)helpBubbleText;       // the words Help's bubble shows, nil while it is hidden
// The Paper Texture Canister (message 238): the film strip of script 1055 unrolls from it, holding seven of the 21 paper textures' swatches (tBMP
// 17021 + n, palette 17000; n is the texture map 12300 + n of TextureMaps.MHK, 0 none) in the cells of scripts 1056 to 1070 (the chosen one in
// red), seven to a page, the arrows 1071 and 1074 turning the pages. A press on a swatch calls `chosen` with its number and rolls the strip
// back; a press anywhere else rolls it back. Opening it again while it is out rolls it back.
- (void)toggleTexturePicker:(int)current chosen:(void (^)(int index))chosen;
@property(readonly) BOOL texturePickerOpen;
- (void)chooseTextureSwatch:(int)index;                  // a press on that texture's swatch (for tests), the strip out or not
- (NSArray *)trayMessages;
- (void)pressTrayMessage:(int)message;
- (void)pressTrayMessage:(int)message position:(int)n;
@end
