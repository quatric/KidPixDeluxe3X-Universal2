// The colour picker of Data/BigPicker.MHK: tBMP 1500 (152 x 146) is the hexagon mask of the swatches. The mask is filled here with a colour wheel (hue
// around the centre, paler in the middle, darker toward the rim) quantised to one colour per swatch; the original's own swatch colours are not read from
// the archive. Pressing a swatch picks its colour.
#import <Cocoa/Cocoa.h>

@interface KPColorPicker : NSView
// nil when BigPicker.MHK is missing.
+ (instancetype)pickerWithResourcesPath:(NSString *)resources;
@property(copy) void (^pickHandler)(NSColor *color);
// The picker as the original shows it: the paint splat of BigPicker.MHK (tSCR 1502, 372 x 398, the real swatch colours and the eye dropper), drawn at
// scale and with a transparent surround. A press on a swatch picks its colour; one on the dropper calls dropperHandler. The swatch area (an ellipse)
// and the dropper's spot were measured from the picture, not read from the archive. nil when BigPicker.MHK is missing.
+ (instancetype)splatPickerWithResourcesPath:(NSString *)resources scale:(CGFloat)scale;
@property(copy) void (^dropperHandler)(void);
// The splat's sprite rectangle's top left on the console (tSCR 1502's origin, top left origin coordinates), where the original draws it.
@property(readonly) CGPoint scriptOrigin;
// The splat growing out of the colour wheel (tSCR 1500, seven frames at tempo 30) with its sound, then the picker at rest.
- (void)playOpening;
// The swatch colour at a point of the view (bottom-left origin), nil between swatches.
- (NSColor *)colorAtPoint:(NSPoint)point;
@end
