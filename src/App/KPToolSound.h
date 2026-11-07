// The sounds a tool makes while it paints: the [XxxSnd] sections of KPD3.cfg (startSoundID, stopSoundID, loopSoundID, directionNorth /
// East / South / West, continuous) name tWAV resources of Data/Tools/WackyBrushSounds.MHK. The per-move schedule is the base tool's
// slot 24 (FUN_0013bdc8, read in full): while the start sound plays nothing else happens; the loop sound plays while the pointer moves
// (always with `continuous`, else it stops after 50 ms without movement); every move picks the horizontal or the vertical axis (vertical
// when |dy| >= |dx|) and, when that direction has a sound and it is not the one already sounding on that axis, plays it in place of the
// others (dx > 0 East, dx < 0 West, dy > 0 North, dy < 0 South, the engine's y running down the page). The stop sound at the release
// is the shell's reading.
#import <Foundation/Foundation.h>
#import "KPCanvasView.h"

@interface KPToolSound : NSObject
// `path` is the app's Resources folder (KP3D_RESOURCES): en.lproj/KPD3.cfg and en.lproj/Data/Tools/WackyBrushSounds.MHK.
- (id)initWithResourcesPath:(NSString *)path;
// What plays a sound: the id, whether it repeats. The default plays through KPSoundPlayer from the archive; a test replaces it.
@property (nonatomic, copy) NSTimeInterval (^play)(uint16_t soundID, BOOL loop);   // returns the sound's length in seconds, 0 when unknown
@property (nonatomic, copy) void (^stopLoop)(void);
// The cfg section of a tool's sounds ("GarlandSnd"), nil for a tool that has none. `custom` is the custom brush number (1 to 16).
// The cfg section of a slide show transition by KPTransitionName ("WipeRight" -> "WipeRightSnd"; Vanish is "DisolveSnd").
+ (NSString *)sectionForTransitionName:(NSString *)name;
+ (NSString *)sectionForTool:(KPTool)tool custom:(int)custom;
+ (NSString *)sectionForTool:(KPTool)tool custom:(int)custom wholePicture:(BOOL)whole;   // whole: the Mega Mixer's colour effect
- (BOOL)beginSection:(NSString *)section;      // the press: NO when the section does not exist (nothing plays)
- (void)moveByX:(double)dx y:(double)dy;       // pointer movement since the last event, y down
- (void)end;                                    // the release
- (void)playStartOf:(NSString *)section;       // the section's startSoundID once, outside a stroke (the CutShape sounds)
- (void)loopStartOf:(NSString *)section;       // the same, repeating until stopStartLoop (CutShapeDragSnd while a piece is carried)
- (void)stopStartLoop;
- (void)playSpecialFx:(BOOL)onlyIfIdle;         // the section's specialFxID once (Dot to Dot per dot, Drippy on a timer, only when the last one is over)
@property (nonatomic, readonly) BOOL active;
@end
