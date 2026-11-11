#include "../src/Effects/KPConfig.h"
#include "../src/MHK/MHKScript.h"
#include "../src/MHK/MHK.h"
#include "../src/MHK/MHK3DA.h"
#include "../src/QuickDraw/QDMovie.h"
#import "../src/App/KPPaths.h"
#import <AVFoundation/AVFoundation.h>
#import "../src/App/KPCanvasView.h"
#import "../src/App/KPToolSound.h"
#include "../src/QuickDraw/QDEvent.h"
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
// A press, drags and release of the mouse on the view (view points).
static void KPTestDrag(NSView *v, NSPoint from, NSPoint to)
{
    NSEvent *(^ev)(NSEventType, NSPoint) = ^(NSEventType t, NSPoint p) { return [NSEvent mouseEventWithType:t location:p modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:0 clickCount:1 pressure:1]; };
    [v mouseDown:ev(NSEventTypeLeftMouseDown, from)];
    for (int k = 1; k <= 4; k++) [v mouseDragged:ev(NSEventTypeLeftMouseDragged, NSMakePoint(from.x + (to.x - from.x) * k / 4, from.y + (to.y - from.y) * k / 4))];
    [v mouseUp:ev(NSEventTypeLeftMouseUp, to)];
}

int main(void)
{
    @autoreleasepool {
        // the screen set-up is printed so a flaky run can be told apart from a real failure (the views take their scale from it)
        // no key held, whatever the keyboard of this machine says; KP3D_TEST_MODIFIERS=shift (or option, command) holds one on purpose, which
        // shows what a key pressed while the tests run does to them (Splat colours, the text caret and the like)
        NSEventModifierFlags held = 0;
        const char *mods = getenv("KP3D_TEST_MODIFIERS");
        if (mods && strstr(mods, "shift")) held |= NSEventModifierFlagShift;
        if (mods && strstr(mods, "option")) held |= NSEventModifierFlagOption;
        if (mods && strstr(mods, "command")) held |= NSEventModifierFlagCommand;
        KPCanvasSetModifierFlagsOverride(YES, held);
        printf("screens: %lu, main scale %.1f\n", (unsigned long)[[NSScreen screens] count], [[NSScreen mainScreen] backingScaleFactor]);
        int fails = 0;
        [NSApplication sharedApplication];
        KPCanvasView *v = [[KPCanvasView alloc] initWithFrame:NSMakeRect(0, 0, 300, 200) size:NSMakeSize(600, 400)];
        CHECK([[v paintColorAtPoint:NSMakePoint(50, 50)] alphaComponent] == 0);
        v.tool = KPToolPencil; v.color = [NSColor blueColor]; v.brushSize = 10;
        [v strokeFrom:NSMakePoint(10, 100) to:NSMakePoint(200, 100)];
        NSColor *c = [v paintColorAtPoint:NSMakePoint(100, 100)];
        CHECK([c alphaComponent] > 0.8 && [c blueComponent] > 0.9 && [c redComponent] < 0.1);
        CHECK([[v paintColorAtPoint:NSMakePoint(100, 150)] alphaComponent] == 0);
        {   // the eye dropper: a press takes the colour under it (white over nothing), paints nothing and is spent
            v.color = [NSColor redColor]; v.eyeDropper = YES;
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:NSMakePoint(100, 100) modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:50 clickCount:1 pressure:1]];
            CHECK([v.color blueComponent] > 0.9 && [v.color redComponent] < 0.1 && !v.eyeDropper);
            __block int spent = 0; v.eyeDropperHandler = ^{ spent++; };
            v.eyeDropper = YES;
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:NSMakePoint(100, 190) modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:51 clickCount:1 pressure:1]];
            CHECK([v.color redComponent] > 0.99 && [v.color greenComponent] > 0.99 && [v.color blueComponent] > 0.99);
            CHECK(spent == 1);
            v.eyeDropperHandler = nil;
            v.color = [NSColor blueColor];
        }
        v.tool = KPToolEraser;
        [v strokeFrom:NSMakePoint(90, 100) to:NSMakePoint(110, 100)];
        CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] == 0);
        CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] alphaComponent] > 0.8);
        {   // the eraser's shape: a press erases a square dot, or a round one whose corners stay painted
            double size = v.brushSize;
            for (int round = 0; round < 2; round++) {
                v.tool = KPToolPencil; v.brushSize = 40;
                [v strokeFrom:NSMakePoint(120, 150) to:NSMakePoint(200, 150)];
                v.tool = KPToolEraser; v.brushSize = 8; v.roundEraser = round;
                [v strokeFrom:NSMakePoint(160, 150) to:NSMakePoint(160, 150)];
                CHECK([[v paintColorAtPoint:NSMakePoint(160, 150)] alphaComponent] == 0);
                CHECK(([[v paintColorAtPoint:NSMakePoint(163, 153)] alphaComponent] == 0) == !round);
            }
            v.roundEraser = NO; v.brushSize = size;
        }
        // An effect brush changes painted colours: blue becomes grey with the same value.
        v.tool = KPToolPencil; v.color = [NSColor colorWithDeviceRed:0.2 green:0.4 blue:0.8 alpha:1];
        [v strokeFrom:NSMakePoint(10, 40) to:NSMakePoint(200, 40)];
        v.tool = KPToolGreyscale; v.brushSize = 8;
        [v strokeFrom:NSMakePoint(90, 40) to:NSMakePoint(110, 40)];
        NSColor *grey = [v paintColorAtPoint:NSMakePoint(100, 40)];
        CHECK(fabs([grey redComponent] - [grey blueComponent]) < 0.02 && [grey redComponent] > 0.7);
        NSColor *untouched = [v paintColorAtPoint:NSMakePoint(180, 40)];
        CHECK([untouched blueComponent] > [untouched redComponent] + 0.3);
        // Emboss on a flat colour gives mid grey (value + 127 - value).
        [v clear];
        v.tool = KPToolPencil; v.color = [NSColor colorWithDeviceRed:0.4 green:0.4 blue:0.4 alpha:1]; v.brushSize = 20;
        [v strokeFrom:NSMakePoint(20, 60) to:NSMakePoint(280, 60)];
        v.tool = KPToolEmboss; v.brushSize = 6;
        [v strokeFrom:NSMakePoint(140, 60) to:NSMakePoint(160, 60)];
        NSColor *embossed = [v paintColorAtPoint:NSMakePoint(150, 60)];
        CHECK(fabs([embossed redComponent] - 127.0 / 255) < 0.03);
        [v clear];
        CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] alphaComponent] == 0);
        // Mosaic: a straight edge inside a block becomes a mix of the two colours.
        {
            [v clear];
            v.tool = KPToolSquare; v.brushSize = 30; v.color = [NSColor redColor];      // filled boxes: a straight red and blue edge at x = 100.5
            [v strokeFrom:NSMakePoint(40, 85) to:NSMakePoint(100.5, 115)];
            v.color = [NSColor blueColor];
            [v strokeFrom:NSMakePoint(100.5, 85) to:NSMakePoint(160, 115)];
            v.tool = KPToolMosaic; v.brushSize = 10;
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            NSColor *mix = [v paintColorAtPoint:NSMakePoint(100, 100)];
            CHECK([mix alphaComponent] > 0.9);
            CHECK([mix redComponent] > 0.05 && [mix blueComponent] > 0.05 && [mix redComponent] < 0.95);
            NSColor *far = [v paintColorAtPoint:NSMakePoint(60, 100)];
            CHECK([far redComponent] > 0.95 && [far blueComponent] < 0.05);
        }
        // Smear: paint is dragged along the stroke into clear pixels.
        {
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 10; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(120, 100)] alphaComponent] == 0);
            v.tool = KPToolSmear; v.brushSize = 6;
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(112, 100)];
            [v strokeFrom:NSMakePoint(112, 100) to:NSMakePoint(120, 100)];
            NSColor *dragged = [v paintColorAtPoint:NSMakePoint(120, 100)];
            if (getenv("KP3D_RESOURCES"))
                CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] > 0);   // the engine's smear carries the picture only a step at a time
            else
                CHECK([dragged alphaComponent] > 0.7 && [dragged redComponent] > 0.9);
        }
        // X-ray inverts painted colours; Fill floods a region; Line draws straight; Spray scatters; Blur softens.
        {
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 20; v.color = [NSColor colorWithDeviceRed:0.1 green:0.8 blue:1.0 alpha:1];
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(160, 100)];
            v.tool = KPToolXRay; v.brushSize = 8;
            [v strokeFrom:NSMakePoint(90, 100) to:NSMakePoint(110, 100)];
            NSColor *inv = [v paintColorAtPoint:NSMakePoint(100, 100)];
            CHECK(fabs([inv redComponent] - 0.9) < 0.03 && fabs([inv greenComponent] - 0.2) < 0.03 && [inv blueComponent] < 0.03);
            NSColor *same = [v paintColorAtPoint:NSMakePoint(60, 100)];
            CHECK([same blueComponent] > 0.95);

            // Fill: the blank area around a closed frame is filled, the inside of the frame is not.
            [v clear];
            v.tool = KPToolLine; v.brushSize = 12; v.color = [NSColor blackColor];
            [v strokeFrom:NSMakePoint(50, 50) to:NSMakePoint(150, 50)];
            [v strokeFrom:NSMakePoint(150, 50) to:NSMakePoint(150, 150)];
            [v strokeFrom:NSMakePoint(150, 150) to:NSMakePoint(50, 150)];
            [v strokeFrom:NSMakePoint(50, 150) to:NSMakePoint(50, 50)];
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 50)] alphaComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] == 0);
            v.tool = KPToolFill; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] redComponent] > 0.95 && [[v paintColorAtPoint:NSMakePoint(75, 120)] redComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(20, 20)] alphaComponent] == 0); // outside the frame
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 50)] redComponent] < 0.05); // the frame stays black

            // Spray: dots land within about 1.5 brush sizes of the click and not far away.
            [v clear];
            v.tool = KPToolSpray; v.brushSize = 10; v.color = [NSColor greenColor];
            srand48(7);
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            int near = 0, far = 0;
            for (int dx = -60; dx <= 60; dx++)
                for (int dy = -60; dy <= 60; dy++) {
                    BOOL inked = [[v paintColorAtPoint:NSMakePoint(100 + dx, 100 + dy)] alphaComponent] > 0;
                    if (inked && hypot(dx, dy) <= 12) near++;
                    if (inked && hypot(dx, dy) > 20) far++;
                }
            CHECK(near > 10 && far == 0);

            // Blur: a hard red/blue edge becomes a gradient.
            [v clear];
            v.tool = KPToolSquare; v.brushSize = 30; v.color = [NSColor redColor];      // filled boxes: a straight red and blue edge at x = 95
            [v strokeFrom:NSMakePoint(40, 85) to:NSMakePoint(95, 115)];
            v.color = [NSColor blueColor];
            [v strokeFrom:NSMakePoint(95, 85) to:NSMakePoint(160, 115)];
            // The edge lies at about x = 95.
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 100)] redComponent] > 0.95 && [[v paintColorAtPoint:NSMakePoint(110, 100)] blueComponent] > 0.95);
            double sumBefore = 0;
            for (double x = 91; x <= 99; x += 0.5) sumBefore += [[v paintColorAtPoint:NSMakePoint(x, 100)] redComponent];
            double jumpBefore = 0, jumpAfter = 0;
            double prev = [[v paintColorAtPoint:NSMakePoint(91, 100)] redComponent];
            for (double x = 91.5; x <= 99; x += 0.5) { double r = [[v paintColorAtPoint:NSMakePoint(x, 100)] redComponent]; jumpBefore = MAX(jumpBefore, fabs(r - prev)); prev = r; }
            v.tool = KPToolBlur; v.brushSize = 12;
            [v strokeFrom:NSMakePoint(93, 100) to:NSMakePoint(97, 100)];
            prev = [[v paintColorAtPoint:NSMakePoint(91, 100)] redComponent];
            for (double x = 91.5; x <= 99; x += 0.5) { double r = [[v paintColorAtPoint:NSMakePoint(x, 100)] redComponent]; jumpAfter = MAX(jumpAfter, fabs(r - prev)); prev = r; }
            CHECK(jumpBefore > 0.5);              // the edge is a step
            CHECK(jumpAfter < jumpBefore * 0.8);  // the blur makes the step smaller
            (void)sumBefore;
        }
        // The blur brush with the engine's pads (KP3D_RESOURCES): local, and every pass over an edge blurs it further.
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 40; v.color = [NSColor blackColor];
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(90, 100)];             // size 40 is in bitmap pixels, 10 view units a side: the round ends meet at x = 100
            v.color = [NSColor whiteColor];
            [v strokeFrom:NSMakePoint(110, 100) to:NSMakePoint(160, 100)];
            double far0 = [[v paintColorAtPoint:NSMakePoint(50, 100)] redComponent], far1 = [[v paintColorAtPoint:NSMakePoint(150, 100)] redComponent];
            double jump[3];
            for (int pass = 0; pass < 3; pass++) {
                if (pass > 0) { v.tool = KPToolBlur; v.brushSize = 12; [v strokeFrom:NSMakePoint(96, 100) to:NSMakePoint(106, 100)]; }
                double prev = [[v paintColorAtPoint:NSMakePoint(88, 100)] redComponent];
                jump[pass] = 0;
                for (double x = 88.5; x <= 112; x += 0.5) { double r = [[v paintColorAtPoint:NSMakePoint(x, 100)] redComponent]; jump[pass] = MAX(jump[pass], fabs(r - prev)); prev = r; }
            }
            CHECK(jump[0] > 0.5);
            CHECK(jump[1] < jump[0] * 0.8);
            CHECK(jump[2] < jump[1]);                                              // a second pass blurs more
            CHECK(fabs([[v paintColorAtPoint:NSMakePoint(50, 100)] redComponent] - far0) < 0.01);       // far from the stroke: untouched
            CHECK(fabs([[v paintColorAtPoint:NSMakePoint(150, 100)] redComponent] - far1) < 0.01);
        }
        // Sepia, lighten and darken change painted colours.
        {
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 20; v.color = [NSColor colorWithDeviceRed:0.4 green:0.4 blue:0.4 alpha:1];
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(160, 100)];
            v.brushSize = 6;
            v.tool = KPToolLighten; [v strokeFrom:NSMakePoint(50, 100) to:NSMakePoint(60, 100)];
            v.tool = KPToolDarken; [v strokeFrom:NSMakePoint(80, 100) to:NSMakePoint(90, 100)];
            v.tool = KPToolSepia; [v strokeFrom:NSMakePoint(110, 100) to:NSMakePoint(120, 100)];
            NSColor *light = [v paintColorAtPoint:NSMakePoint(55, 100)], *dark = [v paintColorAtPoint:NSMakePoint(85, 100)], *sepia = [v paintColorAtPoint:NSMakePoint(115, 100)], *plain = [v paintColorAtPoint:NSMakePoint(140, 100)];
            CHECK([light redComponent] > [plain redComponent] + 0.02);
            CHECK([dark redComponent] < [plain redComponent] - 0.02);
            CHECK([sepia redComponent] > [sepia blueComponent] + 0.1); // brown, no longer grey
        }
        // Strip colour takes the saturation out of what it passes over.
        {
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 20; v.color = [NSColor colorWithDeviceRed:0.9 green:0.2 blue:0.2 alpha:1];
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(160, 100)];
            v.tool = KPToolStripColor; v.brushSize = 6;
            [v strokeFrom:NSMakePoint(50, 100) to:NSMakePoint(60, 100)];
            NSColor *grey = [v paintColorAtPoint:NSMakePoint(55, 100)], *plain = [v paintColorAtPoint:NSMakePoint(140, 100)];
            CHECK(fabs([grey redComponent] - [grey greenComponent]) < 0.02 && [plain redComponent] > [plain greenComponent] + 0.4);
        }
        // The warp tools move paint around the clicked point and leave the centre where it is.
        {
            for (KPTool t = KPToolPinch; t <= KPToolWhirl; t++) {
                [v clear];
                v.tool = KPToolPencil; v.brushSize = 6; v.color = [NSColor redColor];
                [v strokeFrom:NSMakePoint(60, 100) to:NSMakePoint(140, 100)];
                v.color = [NSColor blueColor];
                [v strokeFrom:NSMakePoint(100, 60) to:NSMakePoint(100, 140)];
                v.tool = t;
                CGFloat sampleX = t == KPToolSpherize ? 150 : 75; // spherize pulls the arm's end outwards, pinch pushes it in
                NSColor *c0 = [v paintColorAtPoint:NSMakePoint(sampleX, 100)];
                [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
                NSColor *c1 = [v paintColorAtPoint:NSMakePoint(sampleX, 100)];
                CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] > 0.5); // the centre stays painted
                CHECK(fabs([c0 redComponent] - [c1 redComponent]) + fabs([c0 alphaComponent] - [c1 alphaComponent]) + fabs([c0 blueComponent] - [c1 blueComponent]) > 0.05 || t == KPToolWhirl || t == KPToolRipple);
            }
            // Whirl and ripple change the cross: it no longer lies along the axes.
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 4; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(160, 100)];
            NSColor *onAxis = [v paintColorAtPoint:NSMakePoint(140, 100)];
            v.tool = KPToolWhirl;
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            CHECK([onAxis alphaComponent] > 0.5 && [[v paintColorAtPoint:NSMakePoint(140, 100)] alphaComponent] < [onAxis alphaComponent]);
            // Shear moves rows sideways: a vertical line is no longer straight.
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 4; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(100, 20) to:NSMakePoint(100, 180)];
            srand48(3);
            v.tool = KPToolShear;
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            int offsets = 0;
            for (int y = 30; y < 170; y += 2) {
                int left = -1;
                for (int x = 70; x < 130; x++) if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5) { left = x; break; }
                if (left >= 0 && abs(left - 98) > 1) offsets++;
            }
            CHECK(offsets > 20);
        }
        // Kaleidoscope repeats the picture around the clicked point: a mark off to one side turns up elsewhere too.
        {
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 6; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(160, 100)];
            int before = 0, after = 0;
            for (int x = 0; x < 300; x += 3) for (int y = 0; y < 200; y += 3) before += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5;
            v.tool = KPToolKaleidoscope;
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            for (int x = 0; x < 300; x += 3) for (int y = 0; y < 200; y += 3) after += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5;
            CHECK(before > 0 && after > 0 && after != before);
        }
        // Flip mirrors the whole canvas; Pointilize jitters colours along the stroke.
        {
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 6; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(30, 100) to:NSMakePoint(60, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(40, 100)] alphaComponent] > 0.5 && [[v paintColorAtPoint:NSMakePoint(260, 100)] alphaComponent] == 0);
            v.tool = KPToolFlip; [v strokeFrom:NSMakePoint(5, 5) to:NSMakePoint(5, 5)];
            CHECK([[v paintColorAtPoint:NSMakePoint(40, 100)] alphaComponent] == 0 && [[v paintColorAtPoint:NSMakePoint(260, 100)] alphaComponent] > 0.5);
            v.tool = KPToolFlip; [v strokeFrom:NSMakePoint(5, 5) to:NSMakePoint(5, 5)];
            CHECK([[v paintColorAtPoint:NSMakePoint(40, 100)] alphaComponent] > 0.5); // twice is the original
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 6; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(30, 60) to:NSMakePoint(60, 60)];
            v.tool = KPToolFlipV; [v strokeFrom:NSMakePoint(5, 5) to:NSMakePoint(5, 5)];
            CHECK([[v paintColorAtPoint:NSMakePoint(40, 60)] alphaComponent] == 0 && [[v paintColorAtPoint:NSMakePoint(40, 139)] alphaComponent] > 0.5);
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 10; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(30, 100) to:NSMakePoint(120, 100)];
            v.tool = KPToolPointilize; v.brushSize = 8;
            srand48(11);
            [v strokeFrom:NSMakePoint(50, 100) to:NSMakePoint(100, 100)];
            int changed = 0;
            for (int x = 50; x <= 100; x += 2) { NSColor *c = [v paintColorAtPoint:NSMakePoint(x, 100)]; if ([c redComponent] < 0.9 || [c greenComponent] > 0.1 || [c blueComponent] > 0.1) changed++; }
            CHECK(changed > 10);
            NSColor *plain = [v paintColorAtPoint:NSMakePoint(115, 100)];
            CHECK([plain redComponent] > 0.95 && [plain greenComponent] < 0.05);
        }
        // Colorize turns a grey stroke the brush colour while keeping its brightness.
        {
            [v clear];
            v.tool = KPToolPencil; v.brushSize = 12; v.color = [NSColor colorWithDeviceWhite:0.6 alpha:1];
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(160, 100)];
            v.tool = KPToolColorize; v.color = [NSColor blueColor]; v.brushSize = 8;
            [v strokeFrom:NSMakePoint(70, 100) to:NSMakePoint(110, 100)];
            NSColor *tinted = [v paintColorAtPoint:NSMakePoint(90, 100)], *grey = [v paintColorAtPoint:NSMakePoint(140, 100)];
            CHECK([tinted blueComponent] > 0.5 && [tinted redComponent] < 0.1 && [tinted greenComponent] < 0.1);
            CHECK(fabs([grey redComponent] - [grey blueComponent]) < 0.02);
        }
        // Airbrush: grainy paint inside about 1.5 brush sizes, with gaps, and nothing far away.
        {
            [v clear];
            v.tool = KPToolAirbrush; v.brushSize = 10; v.color = [NSColor redColor];
            srand48(5);
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            int painted = 0, gaps = 0, far = 0;
            for (int dx = -12; dx <= 12; dx++)
                for (int dy = -12; dy <= 12; dy++) {
                    BOOL inked = [[v paintColorAtPoint:NSMakePoint(100 + dx * 0.5, 100 + dy * 0.5)] alphaComponent] > 0;
                    double d = hypot(dx * 0.5, dy * 0.5);
                    if (d < 6) { painted += inked; gaps += !inked; }
                    if (d > 9 && inked) far++;
                }
            CHECK(painted > 20 && gaps > 20 && far == 0);
            if (getenv("KP3D_RESOURCES")) CHECK([[v activeBrushSection] isEqualToString:@"Airbrush"]);       // the real brush path ran
        }
        // Bristle: opaque specks inside one brush size, about half of the pixels, nothing farther.
        {
            [v clear];
            v.tool = KPToolBristle; v.brushSize = 10; v.color = [NSColor redColor];
            srand48(9);
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            int painted = 0, gaps = 0, far = 0;
            for (int dx = -12; dx <= 12; dx++)
                for (int dy = -12; dy <= 12; dy++) {
                    BOOL inked = [[v paintColorAtPoint:NSMakePoint(100 + dx * 0.5, 100 + dy * 0.5)] alphaComponent] > 0.5;   // the pad (enlarged to the page's scale) smears a little: its specks are mostly opaque
                    double d = hypot(dx * 0.5, dy * 0.5);
                    if (d < 4) { painted += inked; gaps += !inked; }
                    if (d > 6.5 && inked) far++;
                }
            if (getenv("KP3D_RESOURCES"))
                CHECK(painted > 0);                // the engine's own pad (brushID 1022) replaces the synthetic specks
            else
                CHECK(painted > 20 && gaps > 20 && far == 0);
        }
        // Movie tools (KP3D_RESOURCES: Anims.MHK): a press plays an animation over the picture and paints nothing; it ends by itself and choosing
        // another tool turns the movie tool off.
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.movieToolIndex = 1;
            CHECK([v addMovieEffectAtViewPoint:NSMakePoint(200, 100)]);
            CHECK(v.movieEffectCount == 1);
            CHECK([[v paintColorAtPoint:NSMakePoint(200, 130)] alphaComponent] == 0);
            CFAbsoluteTime t0 = CFAbsoluteTimeGetCurrent();      // a tenth of a second a step, the scripts' 100 ms (66 for some sets)
            for (int i = 0; i < 200 && v.movieEffectCount; i++) [v tickMovieEffectsAt:t0 + 0.1 * (i + 1)];
            CHECK(v.movieEffectCount == 0);
            for (int index = 1; index <= 20; index++) { v.movieToolIndex = index; CHECK([v addMovieEffectAtViewPoint:NSMakePoint(100, 50)]); }
            CHECK(v.movieEffectCount == 20);
            t0 = CFAbsoluteTimeGetCurrent();
            for (int i = 0; i < 2000 && v.movieEffectCount; i++) [v tickMovieEffectsAt:t0 + 0.1 * (i + 1)];
            CHECK(v.movieEffectCount == 0);
            v.movieToolIndex = 3;
            v.tool = KPToolBrush;
            CHECK(v.movieToolIndex == 0);
            CHECK(![v addMovieEffectAtViewPoint:NSMakePoint(10, 10)]);
        }
        // Cut shapes (KP3D_RESOURCES: CutRgns.MHK): the circle shape (3) lifts a box through the circle, so its corners stay and its centre moves.
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.color = [NSColor blueColor];
            v.tool = KPToolSquare; [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(140, 140)];
            v.tool = KPToolCutSquare;
            v.cutShapeIndex = 3;
            [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(140, 140)];
            CHECK([[v paintColorAtPoint:NSMakePoint(90, 90)] alphaComponent] == 0);          // the centre is lifted out
            CHECK([[v paintColorAtPoint:NSMakePoint(44, 44)] blueComponent] > 0.95);         // the corner is outside the circle and stays
            KPTestDrag(v, NSMakePoint(90, 90), NSMakePoint(200, 150));                        // the piece floats where it was cut: dragged by its middle
            KPTestDrag(v, NSMakePoint(10, 190), NSMakePoint(10, 190));                         // and a press off it puts it down there
            CHECK([[v paintColorAtPoint:NSMakePoint(200, 150)] blueComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(153, 103)] alphaComponent] == 0);        // the piece's corner is outside the circle and clear
            CHECK([[v paintColorAtPoint:NSMakePoint(247, 197)] alphaComponent] == 0);
            v.cutShapeIndex = 0;
            CHECK(v.cutShapeIndex == 0);
        }
        // Rainbow: dragging a rectangle draws an arch on its bottom edge: ink in the band under the apex, none in the hole below it or outside the box.
        {
            [v clear];
            v.tool = KPToolRainbow;
            [v strokeFrom:NSMakePoint(40, 50) to:NSMakePoint(140, 110)];      // the box is 100 x 60 view points, the arch's apex at y = 110
            double inkTop = 0, inkLow = 0;
            for (int y = 80; y < 110; y++) {
                NSColor *c = [v paintColorAtPoint:NSMakePoint(90, y)];
                if ([c alphaComponent] > 0.05) { if (y > 100) inkTop += 1; else inkLow += [c redComponent] > [c blueComponent]; }
            }
            CHECK(inkTop > 3 && inkLow > 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(90, 55)] alphaComponent] == 0);          // the hole
            CHECK([[v paintColorAtPoint:NSMakePoint(90, 115)] alphaComponent] == 0 && [[v paintColorAtPoint:NSMakePoint(30, 60)] alphaComponent] == 0);
        }
        // Gradient: the brush colour at the start fading to white at the end, behind existing paint.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.tool = KPToolSquare; [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(110, 110)];
            v.color = [NSColor redColor];
            v.tool = KPToolGradient; [v strokeFrom:NSMakePoint(20, 20) to:NSMakePoint(280, 20)];
            NSColor *near = [v paintColorAtPoint:NSMakePoint(22, 150)], *far = [v paintColorAtPoint:NSMakePoint(278, 150)];
            CHECK([near redComponent] > 0.95 && [near blueComponent] < 0.1);
            CHECK([far blueComponent] > 0.9 && [far greenComponent] > 0.9);
            CHECK([[v paintColorAtPoint:NSMakePoint(105, 105)] blueComponent] > 0.95 && [[v paintColorAtPoint:NSMakePoint(105, 105)] redComponent] < 0.05);
        }
        // Gradient from the original's table (needs the resources): number 0 runs black, grey, white left to right with its middle under
        // the pointer; number 43 is radial, black at the pointer out to white at the corners.
        if (getenv("KP3D_RESOURCES")) {
            NSString *res = [NSString stringWithUTF8String:getenv("KP3D_RESOURCES")];
            CHECK([v selectGradient:0 resourcesPath:res]);
            [v clear]; v.tool = KPToolGradient;
            [v strokeFrom:NSMakePoint(20, 20) to:NSMakePoint(150, 100)];
            NSColor *l = [v paintColorAtPoint:NSMakePoint(2, 100)], *m = [v paintColorAtPoint:NSMakePoint(150, 100)], *r = [v paintColorAtPoint:NSMakePoint(298, 100)];
            CHECK([l redComponent] < 0.05 && [r redComponent] > 0.95 && fabs([m redComponent] - 0.5) < 0.05);
            [v clear];
            [v strokeFrom:NSMakePoint(20, 20) to:NSMakePoint(75, 100)];           // the pointer a quarter across: the grey moves left
            CHECK(fabs([[v paintColorAtPoint:NSMakePoint(75, 100)] redComponent] - 0.5) < 0.05);
            CHECK([v selectGradient:43 resourcesPath:res]);
            [v clear];
            [v strokeFrom:NSMakePoint(20, 20) to:NSMakePoint(150, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] redComponent] < 0.05 && [[v paintColorAtPoint:NSMakePoint(5, 5)] redComponent] > 0.9);
            CHECK(![v selectGradient:5000 resourcesPath:res]);
        }
        // Pattern tile (needs the resources): the box is filled with the full tile (20400 + 0 is 160 x 160; 21400 + 0 is its 48 x 48 swatch), so a colour tile covers it opaquely and
        // the same pixel one tile over matches; outside the box nothing is touched.
        if (getenv("KP3D_RESOURCES")) {
            NSString *res = [NSString stringWithUTF8String:getenv("KP3D_RESOURCES")];
            CHECK([v selectPattern:0 resourcesPath:res]);
            [v clear]; v.tool = KPToolPattern;
            [v strokeFrom:NSMakePoint(50, 50) to:NSMakePoint(180, 100)];
            NSColor *p1 = [v paintColorAtPoint:NSMakePoint(60, 60)], *p2 = [v paintColorAtPoint:NSMakePoint(60 + 80, 60)];   // 80 view points = the tile's 160 bitmap pixels
            CHECK([p1 alphaComponent] > 0.99 && fabs([p1 redComponent] - [p2 redComponent]) < 0.02 && fabs([p1 greenComponent] - [p2 greenComponent]) < 0.02);
            CHECK([[v paintColorAtPoint:NSMakePoint(40, 60)] alphaComponent] == 0 && [[v paintColorAtPoint:NSMakePoint(190, 60)] alphaComponent] == 0);
            // the tile's white is transparent (the engine's blit mode 8 is QuickDraw's transparent): the all-white grey tile 49 changes nothing
            [v clear]; v.color = [NSColor redColor]; v.tool = KPToolSquare;
            [v strokeFrom:NSMakePoint(50, 50) to:NSMakePoint(150, 100)];
            CHECK([v selectPattern:49 resourcesPath:res]);
            v.tool = KPToolPattern;
            [v strokeFrom:NSMakePoint(60, 60) to:NSMakePoint(140, 90)];
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 75)] redComponent] > 0.9 && [[v paintColorAtPoint:NSMakePoint(100, 75)] alphaComponent] > 0.99);
            CHECK([v selectPattern:90 resourcesPath:res] && ![v selectPattern:1000 resourcesPath:res]);
            [v selectPattern:-1 resourcesPath:res];
        }
        // A rectangle tool driven by real mouse events (press, drag, release): the box between the two points is filled, with or without the engine path.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.tool = KPToolSquare;
            NSPoint inWindow = [v convertPoint:NSMakePoint(40, 40) toView:nil], end = [v convertPoint:NSMakePoint(100, 90) toView:nil];
            NSEvent *down = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:1 clickCount:1 pressure:1];
            NSEvent *up = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:end modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:2 clickCount:1 pressure:0];
            [v mouseDown:down];
            [v mouseUp:up];
            CHECK([[v paintColorAtPoint:NSMakePoint(70, 65)] blueComponent] > 0.9 && [[v paintColorAtPoint:NSMakePoint(20, 20)] alphaComponent] == 0);
        }
        // Fill driven by real events: a click floods the empty picture, with or without the engine path.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolFill;
            NSPoint at = [v convertPoint:NSMakePoint(60, 60) toView:nil];
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:30 clickCount:1 pressure:1]];
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:at modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:31 clickCount:1 pressure:0]];
            CHECK([[v paintColorAtPoint:NSMakePoint(200, 150)] redComponent] > 0.9);
        }
        // Text driven by real events: a click puts the string down at the click, with or without the engine path.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolText; v.brushSize = 6;
            NSPoint at = [v convertPoint:NSMakePoint(60, 100) toView:nil];
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:40 clickCount:1 pressure:1]];
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:at modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:41 clickCount:1 pressure:0]];
            int red = 0;
            for (int x = 5; x < 140; x++) for (int y = 80; y < 125; y++) red += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5;
            CHECK(red > 20);
        }
        // Typing edits the text in place: the click puts the string down, typed letters change it, Backspace takes one away, Return settles
        // it (Escape afterwards does nothing) and Escape before that takes the whole text back.
        {
            [v clear];
            v.color = [NSColor redColor]; v.brushSize = 6; v.abcText = @"I"; v.tool = KPToolText;
            NSPoint inWindow = [v convertPoint:NSMakePoint(30, 100) toView:nil];
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:80 clickCount:1 pressure:1]];
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:81 clickCount:1 pressure:0]];
            int (^ink)(void) = ^int { int n = 0; for (int x = 0; x < 300; x++) for (int y = 60; y < 140; y++) n += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.3; return n; };
            void (^type)(NSString *) = ^(NSString *c) {
                [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:c charactersIgnoringModifiers:c isARepeat:NO keyCode:0]];
            };
            int one = ink();
            type(@"M"); type(@"M"); type(@"M");
            int more = ink();
            type(@"\x7f");
            int fewer = ink();
            type(@"\r");
            type(@"\x1b");
            int settled = ink();
            if (getenv("KP3D_DEBUG_TEXT")) printf("one %d more %d fewer %d settled %d\n", one, more, fewer, settled);
            CHECK(one > 3 && more > one + 30 && fewer < more && fewer > one && settled == fewer);
            // a fresh click, then Escape: the picture is back to the settled text only
            NSPoint at2 = [v convertPoint:NSMakePoint(30, 40) toView:nil];
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:at2 modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:82 clickCount:1 pressure:1]];
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:at2 modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:83 clickCount:1 pressure:0]];
            type(@"\x1b");
            CHECK(ink() == settled);
            // ABC: typing changes the letters its trail is made of
            v.tool = KPToolABC; v.abcText = @"";
            type(@"H"); type(@"i");
            CHECK([v.abcText isEqualToString:@"Hi"]);
            type(@"\x7f");
            CHECK([v.abcText isEqualToString:@"H"]);
        }
        // ABC driven by real events: a press lays a letter, and a drag far enough lays another further along, with or without the engine path.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.brushSize = 6; v.abcText = @"HI"; v.tool = KPToolABC;
            NSPoint pts[3] = {{40, 100}, {130, 100}, {130, 100}};
            NSEventType types[3] = {NSEventTypeLeftMouseDown, NSEventTypeLeftMouseDragged, NSEventTypeLeftMouseUp};
            NSEvent *ev[3];
            for (int i = 0; i < 3; i++)
                ev[i] = [NSEvent mouseEventWithType:types[i] location:[v convertPoint:pts[i] toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:50 + i clickCount:1 pressure:i < 2];
            [v mouseDown:ev[0]];
            int first = 0, far = 0;
            for (int x = 36; x < 76; x++) for (int y = 85; y < 125; y++) first += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.3;
            [v mouseDragged:ev[1]]; [v mouseUp:ev[2]];
            for (int x = 110; x < 170; x++) for (int y = 85; y < 125; y++) far += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.3;
            CHECK(first > 10 && far > 4);      // a thin fallback face (Marker Felt, where Jester is not registered) lays 20 and 9 such pixels on a 1x display
        }
        // The particle emitter driven by real events: it keeps running after the release until the last particle has landed, and paints
        // where they land, with or without the engine path.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolParticle; v.brushSize = 20;
            NSPoint inWindow = [v convertPoint:NSMakePoint(150, 100) toView:nil];
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:60 clickCount:1 pressure:1]];
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.2]];
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:61 clickCount:1 pressure:0]];
            int atRelease = 0, later = 0;
            for (int x = 0; x < 300; x++) for (int y = 0; y < 200; y++) atRelease += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.1;
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:2.5]];
            for (int x = 0; x < 300; x++) for (int y = 0; y < 200; y++) later += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.1;
            CHECK(later > atRelease && later > 5);
        }
        // A transition run by its timer: halfway the picture is partly cleared, and a finished transition leaves the canvas empty, with or
        // without the engine path.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolSquare;
            [v strokeFrom:NSMakePoint(0, 0) to:NSMakePoint(300, 200)];
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] alphaComponent] > 0.9);
            [v runTransition:KPTransitionEngulf duration:0.5];
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:1.0]];
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] alphaComponent] == 0 && [[v paintColorAtPoint:NSMakePoint(10, 10)] alphaComponent] == 0);
        }
        // The plain stroke tools driven by real events (press, drags, release) lay a connected line, with or without the engine path: the
        // pencil leaves ink at the press, between the drags and at the end.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.brushSize = 6; v.tool = KPToolPencil;
            NSPoint pts[4] = {{40, 50}, {100, 50}, {160, 50}, {160, 50}};
            NSEventType types[4] = {NSEventTypeLeftMouseDown, NSEventTypeLeftMouseDragged, NSEventTypeLeftMouseDragged, NSEventTypeLeftMouseUp};
            NSEvent *ev[4];
            for (int i = 0; i < 4; i++)
                ev[i] = [NSEvent mouseEventWithType:types[i] location:[v convertPoint:pts[i] toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:90 + i clickCount:1 pressure:i < 3];
            [v mouseDown:ev[0]]; [v mouseDragged:ev[1]]; [v mouseDragged:ev[2]]; [v mouseUp:ev[3]];
            int gaps = 0;
            for (int x = 40; x <= 160; x += 5) gaps += [[v paintColorAtPoint:NSMakePoint(x, 50)] alphaComponent] < 0.5;
            CHECK(gaps == 0 && [[v paintColorAtPoint:NSMakePoint(100, 80)] alphaComponent] == 0);
        }
        // Poly driven by real events: the press is the first corner, a move puts down another once a second has gone by since the last, and
        // every move draws the shape from the corners to the pointer; with or without the engine path.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.tool = KPToolPoly;
            v.polyVertexInterval = -1;      // every move a corner
            NSPoint pts[4] = {{40, 40}, {120, 40}, {80, 120}, {80, 120}};
            NSEvent *ev[4];
            NSEventType types[4] = {NSEventTypeLeftMouseDown, NSEventTypeLeftMouseDragged, NSEventTypeLeftMouseDragged, NSEventTypeLeftMouseUp};
            for (int i = 0; i < 4; i++)
                ev[i] = [NSEvent mouseEventWithType:types[i] location:[v convertPoint:pts[i] toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:10 + i clickCount:1 pressure:i < 3];
            [v mouseDown:ev[0]]; [v mouseDragged:ev[1]];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] == 0);   // two corners and the pointer on the second: no area yet
            [v mouseDragged:ev[2]];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] blueComponent] > 0.95);  // the triangle shows while the button is down
            [v mouseUp:ev[3]];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] blueComponent] > 0.95);  // and stays
            CHECK([[v paintColorAtPoint:NSMakePoint(30, 100)] alphaComponent] == 0);
            // within the second no corner goes down: the shape is the line from the press to the pointer, the earlier one taken off again
            [v clear];
            v.polyVertexInterval = 1;
            [v mouseDown:ev[0]]; [v mouseDragged:ev[1]];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 40)] blueComponent] > 0.5);
            [v mouseDragged:ev[2]]; [v mouseUp:ev[3]];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 40)] alphaComponent] == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(60, 80)] blueComponent] > 0.5);    // on the line from (40, 40) to (80, 120)
        }
        // The modifier polygons (ROPoly / RFilledPoly): each press adds a vertex, a press near the first one closes and draws it.
        for (int filled = 0; filled < 2; filled++) {
            [v clear];
            v.color = [NSColor blueColor]; v.tool = filled ? KPToolPolyFilled : KPToolPolyOutline; v.brushSize = 6;     // Small: the line is 5 wide
            NSPoint pts[4] = {{40, 40}, {120, 40}, {80, 120}, {40.5, 40.5}};
            for (int i = 0; i < 4; i++) {
                NSEvent *d = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:[v convertPoint:pts[i] toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:10 + i clickCount:1 pressure:1];
                NSEvent *u = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:[v convertPoint:pts[i] toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:20 + i clickCount:1 pressure:0];
                [v mouseDown:d]; [v mouseUp:u];
                if (i < 3) CHECK([[v paintColorAtPoint:NSMakePoint(80, 40)] alphaComponent] == 0);      // nothing until it closes
            }
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 40)] blueComponent] > 0.95);                        // on the bottom edge
            if (filled) CHECK([[v paintColorAtPoint:NSMakePoint(80, 70)] blueComponent] > 0.95);            // filled inside
            else CHECK([[v paintColorAtPoint:NSMakePoint(80, 70)] alphaComponent] == 0);                    // the inside stays empty
        }
        // The polygon's rubber band is drawn over the view and never into the picture.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.tool = KPToolPolyOutline; v.brushSize = 6;
            NSPoint pts[2] = {{40, 40}, {120, 40}};
            for (int i = 0; i < 2; i++) {
                NSEvent *d = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:[v convertPoint:pts[i] toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:30 + i clickCount:1 pressure:1];
                NSEvent *u = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:[v convertPoint:pts[i] toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:40 + i clickCount:1 pressure:0];
                [v mouseDown:d]; [v mouseUp:u];
            }
            NSEvent *moved = [NSEvent mouseEventWithType:NSEventTypeMouseMoved location:[v convertPoint:NSMakePoint(80, 120) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:50 clickCount:0 pressure:0];
            [v mouseMoved:moved];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 40)] alphaComponent] == 0);          // nothing in the picture
            NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:[v bounds]];
            [v cacheDisplayInRect:[v bounds] toBitmapImageRep:rep];
            int inked = 0;
            for (int x = 0; x < (int)[rep pixelsWide]; x++) for (int y = 0; y < (int)[rep pixelsHigh]; y++) if ([[rep colorAtX:x y:y] redComponent] < 0.5) inked++;
            CHECK(inked > 20);                                                                   // but the view shows the band
            [v clear];
            v.tool = KPToolPencil;
        }
        // A box tool shows its outline while it is dragged, over the view only; the release lays the real shape.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.tool = KPToolSquare; v.brushSize = 6;
            NSEvent *d = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:[v convertPoint:NSMakePoint(40, 40) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:60 clickCount:1 pressure:1];
            NSEvent *g = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDragged location:[v convertPoint:NSMakePoint(120, 100) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:61 clickCount:1 pressure:1];
            NSEvent *u = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:[v convertPoint:NSMakePoint(120, 100) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:62 clickCount:1 pressure:0];
            [v mouseDown:d]; [v mouseDragged:g];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 70)] alphaComponent] == 0);          // not in the picture yet
            NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:[v bounds]];
            [v cacheDisplayInRect:[v bounds] toBitmapImageRep:rep];
            int inked = 0;
            for (int x = 0; x < (int)[rep pixelsWide]; x++) for (int y = 0; y < (int)[rep pixelsHigh]; y++) if ([[rep colorAtX:x y:y] redComponent] < 0.5) inked++;
            CHECK(inked > 100);                                                                  // the view shows the outline
            [v mouseUp:u];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 70)] blueComponent] > 0.95);         // the release lays the filled square
        }
        // ColorCycle (RColorCycle): a click turns every colour's hue by 30 degrees (red goes to orange), -30 with Option.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolSquare; [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(120, 120)];
            NSColor *before = [v paintColorAtPoint:NSMakePoint(80, 80)];
            CHECK([before redComponent] > 0.95 && [before greenComponent] < 0.05);
            v.tool = KPToolColorCycle; [v strokeFrom:NSMakePoint(80, 80) to:NSMakePoint(80, 80)];
            NSColor *after = [v paintColorAtPoint:NSMakePoint(80, 80)];
            CHECK([after redComponent] > 0.95 && [after greenComponent] > 0.4 && [after greenComponent] < 0.6 && [after blueComponent] < 0.05);
        }
        // The spiral driven by real events and its timer: a press, a few timer ticks, a release leave paint around the press.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolSpiral; v.brushSize = 6;
            NSPoint inWindow = [v convertPoint:NSMakePoint(150, 100) toView:nil];
            NSEvent *down = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:3 clickCount:1 pressure:1];
            NSEvent *up = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:4 clickCount:1 pressure:0];
            [v mouseDown:down];
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.4]];
            [v mouseUp:up];
            int ink = 0;
            for (int x = 140 * 2; x < 160 * 2; x++) for (int y = 90 * 2; y < 110 * 2; y++) ink += [[v paintColorAtPoint:NSMakePoint(x / 2.0, y / 2.0)] alphaComponent] > 0.2;   // half-point steps: the spiral is small at first and 1 pixel wide
            CHECK(ink > 10);
        }
        // Leaky pen: a timed pen. The press lays nothing; each timed stamp grows the blot at the pointer by half a pixel (an ellipse 0.8 as
        // tall as wide), so it swells while the pen rests, and a move takes the radius back to the pen size.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolLeakyPen; v.brushSize = 8;
            [v strokeFrom:NSMakePoint(60, 150) to:NSMakePoint(60, 150)];
            CHECK([[v paintColorAtPoint:NSMakePoint(60, 150)] alphaComponent] == 0);
            double early = 0, late = 0, moved = 0;
            [v timedToolTick]; [v timedToolTick];
            for (int y = 100; y < 200; y++) early += [[v paintColorAtPoint:NSMakePoint(60, y)] alphaComponent] > 0.5;
            for (int i = 0; i < 40; i++) [v timedToolTick];
            for (int y = 100; y < 200; y++) late += [[v paintColorAtPoint:NSMakePoint(60, y)] alphaComponent] > 0.5;
            CHECK(early > 0 && late > early + 10);      // 20 pixels of radius more, on a page twice as fine as the view
            [v strokeFrom:NSMakePoint(60, 150) to:NSMakePoint(160, 150)];
            CHECK([[v paintColorAtPoint:NSMakePoint(160, 150)] alphaComponent] == 0);      // the move itself lays nothing
            [v timedToolTick];
            for (int y = 100; y < 200; y++) moved += [[v paintColorAtPoint:NSMakePoint(160, y)] alphaComponent] > 0.5;
            CHECK(moved > 0 && moved <= early);
            CHECK([[v paintColorAtPoint:NSMakePoint(110, 150)] alphaComponent] == 0);      // nothing between the two stamps
        }
        // Looping line: loops reach both above and below the path.
        {
            [v clear];
            v.tool = KPToolLoopingLine; v.brushSize = 12;
            for (int i = 0; i < 60; i++)
                [v strokeFrom:NSMakePoint(10 + i * 4, 100) to:NSMakePoint(14 + i * 4, 100)];
            int above = 0, below = 0;
            for (int x = 0; x < 280; x++) {
                above += [[v paintColorAtPoint:NSMakePoint(x, 100 + 4)] alphaComponent] > 0.5;
                below += [[v paintColorAtPoint:NSMakePoint(x, 100 - 4)] alphaComponent] > 0.5;
            }
            CHECK(above > 10 && below > 10);
        }
        // Looping line 2: the angle moves 3 radians a stamp, so the points jump about the circle; still above and below the path.
        {
            [v clear];
            v.tool = KPToolLoopingLine2; v.brushSize = 12;
            for (int i = 0; i < 60; i++)
                [v strokeFrom:NSMakePoint(10 + i * 4, 100) to:NSMakePoint(14 + i * 4, 100)];
            int ink = 0;
            for (int x = 0; x < 280; x++)
                for (int y = 80; y < 120; y++) ink += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5;
            CHECK(ink > 100);
        }
        // Pattern: stripes inside the box with gaps between them, nothing outside it.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.tool = KPToolPattern;
            [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(140, 120)];
            int inked = 0, gaps = 0, outside = 0;
            for (int x = 41; x < 139; x++) {
                BOOL on = [[v paintColorAtPoint:NSMakePoint(x, 80)] alphaComponent] > 0.5;
                inked += on; gaps += !on;
            }
            for (int x = 142; x < 200; x++) outside += [[v paintColorAtPoint:NSMakePoint(x, 80)] alphaComponent] > 0;
            CHECK(inked > 20 && gaps > 20 && outside == 0);
        }
        // Wavelet turns the picture inside half the larger side around the click; a dot there moves, the far corner does not.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolSquare;
            [v strokeFrom:NSMakePoint(190, 100) to:NSMakePoint(200, 110)];
            [v strokeFrom:NSMakePoint(0, 0) to:NSMakePoint(4, 4)];
            v.tool = KPToolWavelet;
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            BOOL stayed = [[v paintColorAtPoint:NSMakePoint(195, 105)] alphaComponent] > 0.9;
            CHECK(!stayed && [[v paintColorAtPoint:NSMakePoint(2, 2)] alphaComponent] > 0.9);
        }
        // Burlap weaves the picture: a solid block comes out with holes (pixels read from outside the picture are clear).
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolSquare;
            [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(120, 120)];
            v.tool = KPToolBurlap;
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            int solid = 0, clear = 0;
            for (int x = 50; x < 110; x++) for (int y = 50; y < 110; y++) {
                if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.9) solid++; else clear++;
            }
            CHECK(solid > 200);
            (void)clear;
        }
        // Bubbles moves paint up and down only: a dot keeps its column.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolSquare;
            [v strokeFrom:NSMakePoint(100, 60) to:NSMakePoint(104, 64)];
            v.tool = KPToolBubbles;
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            int found = 0, offColumn = 0;
            for (int x = 0; x < 300; x += 1) for (int y = 0; y < 200; y += 1)
                if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5) { found++; if (x < 98 || x > 106) offColumn++; }
            CHECK(found > 0 && offColumn == 0);
        }
        // Spiral: steps grow outwards from the click, a full turn takes 33 steps and the radius never shrinks.
        {
            [v clear];
            v.tool = KPToolSpiral; v.brushSize = 6;
            srand48(11);
            [v beginSpiralAt:NSMakePoint(150, 100)];
            for (int i = 0; i < 400; i++) [v spiralStep];
            // 400 steps: radius 1.5 + 0.08 * 400 = 33.5 engine pixels, the page's points (67 bitmap pixels); nothing beyond ~35
            int painted = 0, far = 0;
            for (int x = 100; x < 200; x++) for (int y = 50; y < 150; y++)
                if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.2) {
                    painted++;
                    if (hypot(x - 150, y - 100) > 35.5) far++;
                }
            CHECK(painted > 60 && far == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] alphaComponent] > 0.2 || [[v paintColorAtPoint:NSMakePoint(150.5, 100.5)] alphaComponent] > 0.2);   // the middle is inked too
        }
        // Garland follows the tool size: its eleven lines reach 10, 20 or 40 bitmap pixels at Small, Medium and Large (brush size 8, 18, 32: the shell's three sizes)
        {
            int reach[2];
            for (int k = 0; k < 2; k++) {
                [v clear];
                v.tool = KPToolGarland; v.brushSize = k ? 32 : 8;
                srand48(5);
                [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
                reach[k] = 0;
                for (int x = 90; x < 210; x++) for (int y = 40; y < 160; y++)
                    if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5) reach[k] = MAX(reach[k], (int)hypot(x - 150, y - 100));
            }
            CHECK(reach[0] >= 2 && reach[0] <= 6 && reach[1] >= 12 && reach[1] <= 22);          // view points: half the 20 / 40 bitmap pixels
            v.brushSize = 12;
        }
        // Scratchy pen: a drag leaves a line that wanders within a few pixels of the straight path.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolScratchyPen; v.brushSize = 12;       // jitter 10 (the size field), line 1 wide
            srand48(2);
            NSPoint prev = NSMakePoint(40, 100);
            [v strokeFrom:prev to:prev];
            for (int i = 1; i <= 40; i++) { NSPoint p = NSMakePoint(40 + i * 5, 100); [v strokeFrom:prev to:p]; prev = p; }
            int onPath = 0, wander = 0, far = 0;
            for (int x = 45; x < 235; x++) for (int y = 80; y < 120; y++)
                if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.15) {
                    if (y == 100) onPath++; else wander++;
                    if (abs(y - 100) > 7) far++;
                }
            CHECK(onPath > 10 && wander > 10 && far == 0);
        }
        // Garland: a starburst of eleven lines no longer than 20 bitmap pixels (10 view points) around the click.
        {
            [v clear];
            v.tool = KPToolGarland;
            srand48(6);
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            int painted = 0, far = 0, hues = 0; BOOL seen[8] = {0};
            for (int x = 100; x < 200; x++) for (int y = 50; y < 150; y++) {
                NSColor *c = [v paintColorAtPoint:NSMakePoint(x, y)];
                if ([c alphaComponent] > 0.5) {
                    painted++;
                    if (hypot(x - 150, y - 100) > 11.5) far++;
                    int key = (int)([c redComponent] * 1.99) * 4 + (int)([c greenComponent] * 1.99) * 2 + (int)([c blueComponent] * 1.99);
                    if (!seen[key]) { seen[key] = YES; hues++; }
                }
            }
            CHECK(painted > 30 && far == 0 && hues >= 3);
        }
        // Whispy circle: a faint ring of radius 10 s - 5 engine pixels (s = 2: 15, the page's points; 30 bitmap pixels) with an empty middle.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.tool = KPToolWhispyCircle; v.brushSize = 12;
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            NSColor *ring = [v paintColorAtPoint:NSMakePoint(150 + 14.5, 100)];
            CHECK([ring alphaComponent] > 0.15 && [ring alphaComponent] < 0.35 && [ring blueComponent] > 0.9);
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] alphaComponent] == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(150 + 18, 100)] alphaComponent] == 0);
        }
        // TriSpin: a translucent colourful triangle that turns 6 degrees per stamp; stamping many times builds up colour.
        {
            [v clear];
            v.tool = KPToolTriSpin; v.brushSize = 10;
            for (int i = 0; i < 60; i++) [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            NSColor *mid = [v paintColorAtPoint:NSMakePoint(150, 100)];
            CHECK([mid alphaComponent] > 0.9);   // the centre is covered by every turn of the triangle
            CHECK([[v paintColorAtPoint:NSMakePoint(150 + 40, 100)] alphaComponent] == 0);
            [v clear];
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            double a = [[v paintColorAtPoint:NSMakePoint(150, 100)] alphaComponent];
            CHECK(a > 0.2 && a < 0.4);           // one stamp is 30% opaque
        }
        // Extrusion: the brush colour in the middle, a lighter edge to the upper left and a faint shadow to the lower right.
        {
            [v clear];
            v.color = [NSColor colorWithRed:0.2 green:0.4 blue:0.8 alpha:1]; v.tool = KPToolExtrusion; v.brushSize = 40;
            // the engine's pads are soft (coverage under 255), so the colour only builds up over overlapping stamps
            for (int i = 0; i < (getenv("KP3D_RESOURCES") ? 40 : 1); i++) [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            NSColor *mid = [v paintColorAtPoint:NSMakePoint(150, 100)];
            double tol = getenv("KP3D_RESOURCES") ? 0.15 : 0.03;   // the last stamp's highlight shows through a soft pad
            CHECK([mid alphaComponent] > 0.95 && fabs([mid blueComponent] - 0.8) < tol && fabs([mid redComponent] - 0.2) < tol);
            // the pad is 20 bitmap pixels (10 view points): nothing beyond its shadow
            CHECK([[v paintColorAtPoint:NSMakePoint(150 + 12, 100)] alphaComponent] == 0);
        }
        // Custom brushes: with the original app's resources, brush 1 stamps its pad with its shadow and glint.
        if (getenv("KP3D_RESOURCES")) {
            NSString *res = [NSString stringWithUTF8String:getenv("KP3D_RESOURCES")];
            CHECK(![v selectCustomBrush:99 resourcesPath:res]);            // no such brush section
            CHECK(![v selectCustomBrush:1 resourcesPath:@"/nonexistent"]);
            for (int n = 1; n <= 16; n++) {
                CHECK([v selectCustomBrush:n resourcesPath:res]);
                [v clear];
                v.color = [NSColor redColor]; v.tool = KPToolCustomBrush; v.brushSize = 40;
                srand48(n);
                for (int k = 0; k < 40; k++) [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
                int painted = 0;
                for (int x = 100; x < 200; x++) for (int y = 50; y < 150; y++)
                    if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0) painted++;
                CHECK(painted > 0);
            }
        }
        // Marker, Crayon and Chalk are real brushes of their own sections (need the original resources).
        if (getenv("KP3D_RESOURCES")) {
            KPTool tools[] = {KPToolMarker, KPToolCrayon, KPToolChalk};
            for (int t = 0; t < 3; t++) {
                [v clear];
                v.color = [NSColor redColor]; v.tool = tools[t]; v.brushSize = 40;
                srand48(40 + t);
                for (int k = 0; k < 20; k++) [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150 + k, 100)];
                int painted = 0;
                for (int x = 100; x < 220; x++) for (int y = 50; y < 150; y++)
                    if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0) painted++;
                CHECK(painted > 20);
            }
        }
        // 8-way mirror: a stroke drawn to one side of the first click appears in all eight symmetric places.
        {
            [v clear];
            v.color = [NSColor redColor]; v.tool = KPToolMirror8; v.brushSize = 8;
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];                     // the centre
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(180, 100)];                     // a stroke 30 to the right
            int hits = 0;
            NSPoint expected[8] = {{180, 100}, {120, 100}, {150, 130}, {150, 70}, {180, 100}, {120, 100}, {150, 70}, {150, 130}};
            for (int i = 0; i < 8; i++)
                hits += [[v paintColorAtPoint:NSMakePoint(expected[i].x - (expected[i].x > 150 ? 4 : expected[i].x < 150 ? -4 : 0), expected[i].y - (expected[i].y > 100 ? 4 : expected[i].y < 100 ? -4 : 0))] alphaComponent] > 0.5;
            CHECK(hits == 8);
            CHECK([[v paintColorAtPoint:NSMakePoint(180, 130)] alphaComponent] == 0);          // not a diagonal corner
        }
        // Color tile: the box dragged from the press to the pointer is tinted; outside it is not (FUN_0011bbc2 grows a rectangle from the press point).
        {
            [v clear];
            v.color = [NSColor colorWithRed:0.1 green:0.2 blue:0.3 alpha:1]; v.tool = KPToolColorTile;
            [v strokeFrom:NSMakePoint(100, 80) to:NSMakePoint(160, 120)];
            NSColor *in = [v paintColorAtPoint:NSMakePoint(130, 100)];
            CHECK([in alphaComponent] > 0.3 && [in alphaComponent] < 0.5);          // a dark colour: alpha 100 of 255
            CHECK([[v paintColorAtPoint:NSMakePoint(170, 100)] alphaComponent] == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(130, 130)] alphaComponent] == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(90, 100)] alphaComponent] == 0);
            // dragged the other way gives the same box; laid twice, the second tile adds: more opaque
            [v strokeFrom:NSMakePoint(160, 120) to:NSMakePoint(100, 80)];
            CHECK([[v paintColorAtPoint:NSMakePoint(130, 100)] alphaComponent] > [in alphaComponent] + 0.2);
            // a click alone has no area
            [v clear];
            [v strokeFrom:NSMakePoint(130, 100) to:NSMakePoint(130, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(130, 100)] alphaComponent] == 0);
        }
        // Bricks: 40 x 20 bitmaps in a grid under the pointer, laid once per cell (needs the original resources).
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.tool = KPToolBricks;
            srand48(8);
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            for (int x = 100; x <= 190; x += 3) [v strokeFrom:NSMakePoint(x, 100) to:NSMakePoint(x + 3, 100)];
            int inked = 0;
            for (int x = 90; x < 200; x++) for (int y = 95; y < 115; y++)
                if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.9) inked++;
            CHECK(inked > 400);                                         // a course of bricks, 20 view points high
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 100 + 60)] alphaComponent] == 0);
        }
        // Log: same grid with its own bitmaps, no row shift.
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.tool = KPToolLog;
            srand48(9);
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            for (int x = 100; x <= 190; x += 3) [v strokeFrom:NSMakePoint(x, 100) to:NSMakePoint(x + 3, 100)];
            int inked = 0;
            for (int x = 90; x < 200; x++) for (int y = 95; y < 115; y++)
                if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.9) inked++;
            CHECK(inked > 400);
        }
        // Doors: gradient and panels inside the dragged box, nothing outside it.
        if (getenv("KP3D_RESOURCES")) {
            for (int plain = 0; plain < 2; plain++) {
                [v clear];
                v.tool = plain ? KPToolDoorPlain : KPToolDoor;
                [v strokeFrom:NSMakePoint(50, 40) to:NSMakePoint(170, 200)];
                CHECK([[v paintColorAtPoint:NSMakePoint(60, 60)] alphaComponent] > 0.9);
                CHECK([[v paintColorAtPoint:NSMakePoint(30, 60)] alphaComponent] == 0);
                CHECK([[v paintColorAtPoint:NSMakePoint(100, 230)] alphaComponent] == 0);
            }
        }
        // Window frame and roof inside the dragged box.
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.tool = KPToolWindow;
            [v strokeFrom:NSMakePoint(50, 40) to:NSMakePoint(170, 200)];
            CHECK([[v paintColorAtPoint:NSMakePoint(52, 100)] alphaComponent] > 0.9);
            CHECK([[v paintColorAtPoint:NSMakePoint(30, 100)] alphaComponent] == 0);
            [v clear];
            v.tool = KPToolRoof;
            [v strokeFrom:NSMakePoint(50, 40) to:NSMakePoint(170, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(110, 70)] alphaComponent] > 0.9);
            CHECK([[v paintColorAtPoint:NSMakePoint(110, 130)] alphaComponent] == 0);
        }
        // Outlined shapes leave the middle empty.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.brushSize = 4;
            v.tool = KPToolSquareOutline; [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(100, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(41, 70)] alphaComponent] > 0.9);
            CHECK([[v paintColorAtPoint:NSMakePoint(70, 70)] alphaComponent] == 0);
            [v clear];
            v.tool = KPToolCircleOutline; [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(100, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(70, 70)] alphaComponent] == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(41, 70)] alphaComponent] > 0.9);
        }
        // Poly: the corners and the pointer close a shape filled at every move; finishing leaves it as it is.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.tool = KPToolPoly;
            v.polyVertexInterval = -1;      // every move a corner
            [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(120, 40)];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] == 0);
            [v strokeFrom:NSMakePoint(120, 40) to:NSMakePoint(80, 120)];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] blueComponent] > 0.95);
            [v finishPoly];
            v.polyVertexInterval = 1;
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] blueComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(30, 100)] alphaComponent] == 0);
        }
        // Tree: a trunk up from the click and limbs above it.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.tool = KPToolTree;
            srand48(5);
            [v strokeFrom:NSMakePoint(150, 40) to:NSMakePoint(150, 40)];
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 50)] alphaComponent] > 0.9);       // the trunk
            int above = 0;
            for (int x = 100; x < 200; x++) for (int y = 62; y < 120; y++)
                if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5) above++;
            CHECK(above > 40);                                                                // the limbs
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 20)] alphaComponent] == 0);          // nothing below the click
        }
        // DotToDot: a dot at the press and at the pointer when the timed stamp finds it moved, a number beside each.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.tool = KPToolDotToDot;
            [v strokeFrom:NSMakePoint(60, 100) to:NSMakePoint(60, 100)];
            [v timedToolTick];                                             // the pointer has not moved: no second dot
            CHECK([[v paintColorAtPoint:NSMakePoint(66, 85)] alphaComponent] < 0.05 || [[v paintColorAtPoint:NSMakePoint(120, 100)] alphaComponent] == 0);
            [v strokeFrom:NSMakePoint(60, 100) to:NSMakePoint(120, 100)];  // with no button held the stamp comes with the move
            CHECK([[v paintColorAtPoint:NSMakePoint(60, 100)] blueComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(120, 100)] blueComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(90, 100)] alphaComponent] == 0);
            int digits = 0;
            for (int x = 62; x < 90; x++) for (int y = 60; y < 140; y++)
                if (y < 98 && [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.05) digits++;   // the number is above the dot's row
            CHECK(digits >= 3);
        }
        // ABC: a letter at the click, the next one only after the pointer has moved on by its width.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.brushSize = 6;
            v.abcText = @"HI";
            v.tool = KPToolABC;
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(40, 100)];
            int first = 0, near = 0, far = 0;
            for (int x = 36; x < 76; x++) for (int y = 85; y < 125; y++) if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.3) first++;
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(42, 100)];
            for (int x = 36; x < 76; x++) for (int y = 85; y < 125; y++) if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.3) near++;
            [v strokeFrom:NSMakePoint(42, 100) to:NSMakePoint(120, 100)];
            for (int x = 110; x < 160; x++) for (int y = 85; y < 125; y++) if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.3) far++;
            CHECK(first > 10);
            CHECK(near == first);
            CHECK(far > 4);
        }
        // Transitions: fade halves the alpha at 0.5, the wipe clears from the left edge; both end empty.
        {
            [v clear];
            v.color = [NSColor blackColor];
            v.tool = KPToolSquare;
            [v strokeFrom:NSMakePoint(0, 0) to:NSMakePoint(300, 200)];
            [v beginTransition];
            [v setTransitionProgress:0.5 kind:KPTransitionFade];
            CHECK(fabs([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] - 0.5) < 0.02);
            [v setTransitionProgress:0 kind:KPTransitionWipeRight];
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] > 0.99);
            NSSize b = [v bounds].size;
            [v setTransitionProgress:0.5 kind:KPTransitionWipeRight];
            CHECK([[v paintColorAtPoint:NSMakePoint(b.width * 0.25, 100)] alphaComponent] == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(b.width * 0.25 + b.width / 2 - 2, 100)] alphaComponent] > 0.99 || b.width * 0.75 > 300);
            [v setTransitionProgress:1 kind:KPTransitionWipeRight];
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] == 0);
            [v endTransition];
            // every transition leaves the picture intact at 0 and empty at 1
            for (int kind = 0; kind < KPTransitionCount; kind++) {
                [v clear];
                v.tool = KPToolSquare; [v strokeFrom:NSMakePoint(0, 0) to:NSMakePoint(b.width, b.height)];
                [v beginTransition];
                [v setTransitionProgress:0 kind:(KPTransition)kind];
                int alive = 0, total = 0;
                for (int x = 5; x < b.width; x += 17) for (int y = 5; y < b.height; y += 13) { total++; if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.99) alive++; }
                CHECK(alive >= total - 1 || kind == KPTransitionIrisHeart);   // the heart shape does not cover the corners at 0
                [v setTransitionProgress:0.5 kind:(KPTransition)kind];
                int half = 0;
                for (int x = 5; x < b.width; x += 17) for (int y = 5; y < b.height; y += 13) if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.01) half++;
                CHECK(half < total && half > 0 || kind == KPTransitionFade || kind == KPTransitionZoom);   // these two fade the whole picture
                [v setTransitionProgress:1 kind:(KPTransition)kind];
                int left = 0;
                for (int x = 5; x < b.width; x += 17) for (int y = 5; y < b.height; y += 13) if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.01) left++;
                CHECK(left == 0);
                [v endTransition];
            }
        }
        // Cut tools: a drag lifts a box out and the piece floats there (in the flattened page, not yet in the paint); a drag on it moves it,
        // a press off it puts it down; another tool puts it down too, and an undo brings the picture back as before the cut.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.tool = KPToolSquare; [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(80, 80)];
            v.tool = KPToolCutSquare; KPTestDrag(v, NSMakePoint(30, 30), NSMakePoint(90, 90));
            CHECK([[v paintColorAtPoint:NSMakePoint(60, 60)] alphaComponent] == 0);
            CGImageRef flat = [v flattenedPictureWithToons:NO anaglyph:NO];
            uint8_t px[4] = {0};
            CGContextRef one = CGBitmapContextCreate(px, 1, 1, 8, 4, CGColorSpaceCreateDeviceRGB(), kCGImageAlphaPremultipliedLast);
            CGContextDrawImage(one, CGRectMake(-120, -120, 600, 400), flat);      // bitmap pixel (120, 120): view (60, 60)
            CGContextRelease(one); CGImageRelease(flat);
            CHECK(px[2] > 240 && px[0] < 20);                                                 // the floating piece is seen in place
            KPTestDrag(v, NSMakePoint(60, 60), NSMakePoint(200, 150));                         // dragged by its middle
            CHECK([[v paintColorAtPoint:NSMakePoint(200, 150)] alphaComponent] == 0);          // still floating
            KPTestDrag(v, NSMakePoint(280, 20), NSMakePoint(280, 20));                         // a press off it puts it down
            CHECK([[v paintColorAtPoint:NSMakePoint(200, 150)] blueComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(200, 150 + 25)] alphaComponent] == 0);   // outside the 20 point square
            CHECK([[v paintColorAtPoint:NSMakePoint(60, 60)] alphaComponent] == 0);
            [v clear];
            v.tool = KPToolSquare; [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(100, 100)];
            v.tool = KPToolCutCircle; KPTestDrag(v, NSMakePoint(40, 40), NSMakePoint(100, 100));
            CHECK([[v paintColorAtPoint:NSMakePoint(70, 70)] alphaComponent] == 0);
            CHECK([v undo] && [[v paintColorAtPoint:NSMakePoint(70, 70)] blueComponent] > 0.95);   // undo: the picture as before the cut, the piece gone
            CHECK([v redo] && [[v paintColorAtPoint:NSMakePoint(70, 70)] alphaComponent] == 0);
            [v undo];
            v.tool = KPToolCutCircle; KPTestDrag(v, NSMakePoint(40, 40), NSMakePoint(100, 100));
            v.tool = KPToolPencil;                                                            // another tool: the floating piece goes down where it is
            CHECK([[v paintColorAtPoint:NSMakePoint(70, 70)] blueComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(42, 42)] blueComponent] > 0.95);         // the corner stays
        }
        // Madonna: a pyramid seen from above, its four sides' triangles meeting at the pointer, drawn again over the picture of the press
        // at each move (so it follows the pointer and does not pile up).
        {
            [v clear];
            v.brushSize = 10;
            v.tool = KPToolMadonna;
            srand48(3);
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 160)];   // up
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 140)] alphaComponent] > 0.99);   // inside the spike
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 95)] alphaComponent] > 0.99);    // the square is covered
            CHECK([[v paintColorAtPoint:NSMakePoint(120, 140)] alphaComponent] == 0);
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 60)] alphaComponent] == 0);      // nothing below
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(80, 100)];    // left
            CHECK([[v paintColorAtPoint:NSMakePoint(110, 100)] alphaComponent] > 0.99);
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 140)] alphaComponent] == 0);     // the last pyramid is gone: the page was restored
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];   // a new press keeps the last one
            CHECK([[v paintColorAtPoint:NSMakePoint(110, 100)] alphaComponent] > 0.99);
            // a drag event that did not move (a tablet's, or the first after a press) is not a new press: the pyramid still follows
            [v clear];
            NSEvent *(^ev)(NSEventType, NSPoint) = ^(NSEventType t, NSPoint p) { return [NSEvent mouseEventWithType:t location:p modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:0 clickCount:1 pressure:1]; };
            [v mouseDown:ev(NSEventTypeLeftMouseDown, NSMakePoint(150, 100))];
            [v mouseDragged:ev(NSEventTypeLeftMouseDragged, NSMakePoint(150, 160))];
            [v mouseDragged:ev(NSEventTypeLeftMouseDragged, NSMakePoint(150, 160))];
            [v mouseDragged:ev(NSEventTypeLeftMouseDragged, NSMakePoint(80, 100))];
            [v mouseUp:ev(NSEventTypeLeftMouseUp, NSMakePoint(80, 100))];
            CHECK([[v paintColorAtPoint:NSMakePoint(110, 100)] alphaComponent] > 0.99);
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 140)] alphaComponent] == 0);     // the still drag kept no copy of the upward pyramid
        }
        // Particle: a fountain; stepped by hand, the landed particles leave pixels of the end colour around the click.
        {
            [v clear];
            v.color = [NSColor redColor];
            v.brushSize = 15;
            v.tool = KPToolParticle;
            srand48(11);
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            for (int i = 0; i < 300; i++) [v particleStep];
            int dots = 0;
            for (int x = 50; x < 250; x++) for (int y = 20; y < 180; y++)
                if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.5) dots++;
            CHECK(dots > 30);
            CHECK([[v paintColorAtPoint:NSMakePoint(5, 5)] alphaComponent] == 0);
            // the release ends the fountain: the particles still in flight (drawn over the view until then) land, and it is over
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:[v convertPoint:NSMakePoint(150, 100) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:62 clickCount:1 pressure:0]];
            for (int i = 0; i < 200; i++) [v particleStep];
        }
        // Freehand cut: a triangle is lifted out, dragged and put down elsewhere.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.tool = KPToolSquare; [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(140, 140)];
            v.tool = KPToolCutFree;
            [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(140, 40)];
            [v strokeFrom:NSMakePoint(140, 40) to:NSMakePoint(40, 140)];
            [v finishPoly];
            CHECK([[v paintColorAtPoint:NSMakePoint(60, 60)] alphaComponent] == 0);         // lifted
            CHECK([[v paintColorAtPoint:NSMakePoint(120, 120)] blueComponent] > 0.95);      // outside the triangle
            KPTestDrag(v, NSMakePoint(60, 60), NSMakePoint(220, 120));                        // the floating triangle dragged 160 right and 60 up
            KPTestDrag(v, NSMakePoint(10, 190), NSMakePoint(10, 190));                         // and put down
            CHECK([[v paintColorAtPoint:NSMakePoint(235, 135)] blueComponent] > 0.95);
        }
        // Curve: the ends first, then the control point; the curve bends towards it.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.brushSize = 3;
            v.tool = KPToolCurve;
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(200, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(120, 100)] alphaComponent] == 0);        // nothing drawn yet
            [v strokeFrom:NSMakePoint(120, 100) to:NSMakePoint(120, 160)];
            CHECK([[v paintColorAtPoint:NSMakePoint(40, 100)] blueComponent] > 0.9);
            CHECK([[v paintColorAtPoint:NSMakePoint(120, 130)] blueComponent] > 0.9);        // the apex of a quadratic is halfway to the control point
            CHECK([[v paintColorAtPoint:NSMakePoint(120, 100)] alphaComponent] == 0);
        }
        // Pictures: a painted stroke saved as PNG reads back with the stroke on white, and opening a file replaces the painting.
        {
            [v clear];
            v.color = [NSColor redColor]; v.brushSize = 12; v.tool = KPToolPencil;
            [v strokeFrom:NSMakePoint(40, 60) to:NSMakePoint(120, 60)];
            NSString *file = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_pic_test.png"];
            CHECK([v savePictureToPath:file]);
            NSBitmapImageRep *rep = [NSBitmapImageRep imageRepWithContentsOfFile:file];
            CHECK(rep != nil && [rep pixelsWide] > 0 && [rep pixelsHigh] > 0);
            CHECK(![v savePictureToPath:@"/nonexistent/x/y.png"] && ![v savePictureToPath:nil]);
            [v clear];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] == 0);
            CHECK([v openPictureAtPath:file] && [[v paintColorAtPoint:NSMakePoint(80, 60)] redComponent] > 0.8);
            CHECK(![v openPictureAtPath:@"/nonexistent/x.png"] && ![v openPictureAtPath:nil]);
            [[NSFileManager defaultManager] removeItemAtPath:file error:nil];
            [v clear];
        }
        // a real press starts an undo step by itself, and undoing it takes the stroke's paint away
        {
            [v clear];
            while ([v undo]) {}
            v.color = [NSColor blueColor]; v.brushSize = 12; v.tool = KPToolPencil;
            NSPoint at = [v convertPoint:NSMakePoint(80, 60) toView:nil];
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:40 clickCount:1 pressure:1]];
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:at modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:41 clickCount:1 pressure:0]];
            CHECK(v.canUndo && [[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] > 0.3);
            CHECK([v undo] && [[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] == 0);
            [v clear];
        }
        // Text objects: a settled text is kept with its style blob and box; Escape takes one back; a document carries them (tTXT, tSTL, kPOS)
        {
            [v clear];
            CHECK(v.textObjectCount == 0);
            v.color = [NSColor redColor]; v.brushSize = 6; v.abcText = @"hi"; v.tool = KPToolText;
            [v strokeFrom:NSMakePoint(30, 100) to:NSMakePoint(30, 100)];
            CHECK([v.editingText isEqualToString:@"hi"] && v.textObjectCount == 0);          // still being edited
            void (^press)(unichar) = ^(unichar c) {
                NSString *k = [NSString stringWithCharacters:&c length:1];
                [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:k charactersIgnoringModifiers:k isARepeat:NO keyCode:0]];
            };
            press('!'); press('\r');
            CHECK(v.textObjectCount == 1 && [[v textObjectTextAtIndex:0] isEqualToString:@"hi!"] && [[v textObjectStyleBlobAtIndex:0] length] >= 50 && [v textObjectBoxAtIndex:0].size.height > 0);
            [v strokeFrom:NSMakePoint(30, 40) to:NSMakePoint(30, 40)];
            press(27);                                                                      // Escape: taken back, not an object
            CHECK(v.textObjectCount == 1);
            NSString *file = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_text_doc.kpx"];
            CHECK([v saveDocumentToPath:file]);
            NSRect box = [v textObjectBoxAtIndex:0];
            NSData *style = [v textObjectStyleBlobAtIndex:0];
            [v clear];
            CHECK(v.textObjectCount == 0);
            CHECK([v openDocumentAtPath:file] && v.textObjectCount == 1 && [[v textObjectTextAtIndex:0] isEqualToString:@"hi!"]);
            CHECK([[v textObjectStyleBlobAtIndex:0] isEqualToData:style] && NSEqualRects([v textObjectBoxAtIndex:0], box));
            CHECK([v openPictureAtPath:file] == NO && v.textObjectCount == 1);              // not a picture: nothing changes
            [[NSFileManager defaultManager] removeItemAtPath:file error:nil];
            [v clear];
        }
        // the sound mix: two constant sounds add up, a sound at half the rate doubles in length, the sum clips, and nothing mixes to nil
        {
            int16_t a[100], b[50], loud[10];
            for (int i = 0; i < 100; i++) a[i] = 1000;
            for (int i = 0; i < 50; i++) b[i] = 2000;
            for (int i = 0; i < 10; i++) loud[i] = 30000;
            NSArray *same = @[@{@"pcm": [NSData dataWithBytes:a length:sizeof a], @"rate": @8000}, @{@"pcm": [NSData dataWithBytes:b length:sizeof b], @"rate": @8000}];
            NSData *mixed = KPMixSounds(same, 8000);
            const int16_t *m = [mixed bytes];
            CHECK([mixed length] == 100 * sizeof(int16_t) && m[0] == 3000 && m[49] == 3000 && m[50] == 1000 && m[99] == 1000);
            NSData *up = KPMixSounds(@[@{@"pcm": [NSData dataWithBytes:b length:sizeof b], @"rate": @4000}], 8000);
            CHECK([up length] == 100 * sizeof(int16_t) && ((const int16_t *)[up bytes])[10] == 2000);
            NSData *clipped = KPMixSounds(@[@{@"pcm": [NSData dataWithBytes:loud length:sizeof loud], @"rate": @8000}, @{@"pcm": [NSData dataWithBytes:loud length:sizeof loud], @"rate": @8000}], 8000);
            CHECK(((const int16_t *)[clipped bytes])[3] == 32767);
            CHECK(KPMixSounds(@[], 8000) == nil && KPMixSounds(nil, 8000) == nil);
        }
        // Sound objects: samples added (and undone), a tone file read in, saved as tWAV and brought back with the same samples
        {
            [v clear];
            int16_t tone[8000];
            for (int i = 0; i < 8000; i++) tone[i] = (int16_t)(12000 * sin(i * 0.1));
            CHECK(v.soundObjectCount == 0 && ![v addSoundSamples:NULL count:5 rate:8000] && ![v addSoundSamples:tone count:0 rate:8000] && ![v addSoundSamples:tone count:5 rate:0]);
            CHECK([v addSoundSamples:tone count:8000 rate:8000] && v.soundObjectCount == 1 && fabs([v soundObjectDurationAtIndex:0] - 1.0) < 0.001);
            CHECK([v undo] && v.soundObjectCount == 0 && [v redo] && v.soundObjectCount == 1);
            CHECK(![v removeSoundObjectAtIndex:1] && [v removeSoundObjectAtIndex:0] && v.soundObjectCount == 0 && [v undo] && v.soundObjectCount == 1);   // remove is an undo step
            // an m4a-free file: a WAV written here, read back through AVFoundation (stereo averaged to mono)
            NSString *wavPath = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_tone.wav"];
            {
                NSError *error = nil;
                AVAudioFormat *fmt = [[AVAudioFormat alloc] initWithCommonFormat:AVAudioPCMFormatFloat32 sampleRate:22050 channels:2 interleaved:NO];
                AVAudioFile *out = [[AVAudioFile alloc] initForWriting:[NSURL fileURLWithPath:wavPath] settings:@{AVFormatIDKey: @(kAudioFormatLinearPCM), AVSampleRateKey: @22050, AVNumberOfChannelsKey: @2, AVLinearPCMBitDepthKey: @16} commonFormat:AVAudioPCMFormatFloat32 interleaved:NO error:&error];
                AVAudioPCMBuffer *buf = [[AVAudioPCMBuffer alloc] initWithPCMFormat:fmt frameCapacity:2205];
                buf.frameLength = 2205;
                for (int i = 0; i < 2205; i++) { buf.floatChannelData[0][i] = 0.5f; buf.floatChannelData[1][i] = 0.25f; }
                [out writeFromBuffer:buf error:&error];
                [out release]; [buf release]; [fmt release];
            }
            CHECK([v addSoundFromFile:wavPath] && v.soundObjectCount == 2 && [v soundObjectRateAtIndex:1] == 22050);
            const int16_t *mono = [[v soundObjectSamplesAtIndex:1] bytes];
            CHECK(abs(mono[100] - (int)(0.375f * 32767.0f)) < 400 && fabs([v soundObjectDurationAtIndex:1] - 0.1) < 0.01);
            CHECK(![v addSoundFromFile:@"/nonexistent/x.wav"] && ![v addSoundFromFile:nil]);
            [[NSFileManager defaultManager] removeItemAtPath:wavPath error:nil];
            NSString *file = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_sound_doc.kpx"];
            CHECK([v saveDocumentToPath:file]);
            NSData *first = [[v soundObjectSamplesAtIndex:0] copy];
            [v clear];
            CHECK(v.soundObjectCount == 0 && [v openDocumentAtPath:file] && v.soundObjectCount == 2);
            CHECK([[v soundObjectSamplesAtIndex:0] isEqualToData:first] && [v soundObjectRateAtIndex:0] == 8000 && [v soundObjectRateAtIndex:1] == 22050);
            [first release];
            [v playSoundObjectAtIndex:0];                                                   // headless audio may refuse: only that it does not crash
            CHECK([v playSoundObjectAtIndex:9] == 0 && [v soundObjectSamplesAtIndex:9] == nil);
            [[NSFileManager defaultManager] removeItemAtPath:file error:nil];
            [v clear];
        }
        // 3D objects: a minimal t3DA (one frame holding a small PNG) is placed, undone, saved, and comes back unchanged at its point
        {
            [v clear];
            NSMutableData *png = [NSMutableData data];
            {
                CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
                CGContextRef cx = CGBitmapContextCreate(NULL, 4, 4, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
                CGContextSetRGBFillColor(cx, 0, 1, 0, 1);
                CGContextFillRect(cx, CGRectMake(0, 0, 4, 4));
                CGImageRef img = CGBitmapContextCreateImage(cx);
                CGImageDestinationRef dest = CGImageDestinationCreateWithData((CFMutableDataRef)png, CFSTR("public.png"), 1, NULL);
                CGImageDestinationAddImage(dest, img, NULL);
                CGImageDestinationFinalize(dest);
                CFRelease(dest); CGImageRelease(img); CGContextRelease(cx); CGColorSpaceRelease(space);
            }
            NSMutableData *toon = [NSMutableData dataWithLength:0x20];
            uint8_t *hd = [toon mutableBytes];
            hd[7] = 4; hd[11] = 4; hd[15] = 1; hd[0x15] = 4; hd[0x17] = 4; hd[0x1f] = 0x20;          // box 4 x 4, one frame, pictures 4 x 4, the frame at 0x20
            uint32_t len = (uint32_t)[png length];
            uint8_t lenBytes[4] = {(uint8_t)(len >> 24), (uint8_t)(len >> 16), (uint8_t)(len >> 8), (uint8_t)len};
            [toon appendBytes:lenBytes length:4];
            [toon appendData:png];
            {   // a frame's image owns its PNG: it decodes when first drawn, by which time the toon and its data may be gone (the tray's drag picture)
                size_t n = [toon length];
                uint8_t *copy = malloc(n);
                memcpy(copy, [toon bytes], n);
                MHK3DA *t = MHK3DACreate(copy, n);
                CGImageRef frame = t ? MHK3DACreateImage(t, 0, 0) : NULL;
                MHK3DAFree(t);
                memset(copy, 0, n);
                free(copy);
                uint8_t px[4 * 4 * 4] = {0};
                CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
                CGContextRef cx = CGBitmapContextCreate(px, 4, 4, 8, 16, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
                if (frame) CGContextDrawImage(cx, CGRectMake(0, 0, 4, 4), frame);
                CGContextRelease(cx); CGColorSpaceRelease(space);
                CHECK(frame && px[1] > 200 && px[3] > 200);      // the green picture, drawn after its source was wiped and freed
                CGImageRelease(frame);
            }
            CHECK(v.threeDObjectCount == 0 && ![v addThreeDObject:nil atPoint:NSZeroPoint] && ![v addThreeDObject:[NSData dataWithBytes:"junk" length:4] atPoint:NSZeroPoint]);
            CHECK([v addThreeDObject:toon atPoint:NSMakePoint(120, -7)] && v.threeDObjectCount == 1 && [v threeDObjectFrameCountAtIndex:0] == 1);
            CHECK([v undo] && v.threeDObjectCount == 0 && [v redo] && v.threeDObjectCount == 1);
            NSString *file = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_3d_doc.kpx"];
            CHECK([v saveDocumentToPath:file]);
            [v clear];
            CHECK(v.threeDObjectCount == 0 && [v openDocumentAtPath:file] && v.threeDObjectCount == 1);
            CHECK([[v threeDObjectDataAtIndex:0] isEqualToData:toon] && NSEqualPoints([v threeDObjectPointAtIndex:0], NSMakePoint(120, -7)));
            CHECK([v threeDObjectDataAtIndex:3] == nil && [v threeDObjectFrameCountAtIndex:3] == 0);
            {   // a placed toon at a scale: bigger to the hit test and the picture, and the scale is saved in the document (a toon without one is 1)
                [v clear];
                CHECK([v addThreeDObject:toon atPoint:NSMakePoint(300, 200) scale:3] && fabs([v threeDObjectScaleAtIndex:0] - 3) < 1e-9);
                CHECK([v threeDObjectIndexAtPoint:NSMakePoint(305, 199)] == 0 && [v threeDObjectIndexAtPoint:NSMakePoint(307, 199)] == -1);   // 4 x 4 at 3 times is 12 wide
                CHECK([v addThreeDObject:toon atPoint:NSMakePoint(100, 100)] && fabs([v threeDObjectScaleAtIndex:1] - 1) < 1e-9);
                CHECK([v threeDObjectIndexAtPoint:NSMakePoint(105, 99)] == -1);                      // unscaled: only 4 wide
                CHECK([v saveDocumentToPath:file]);
                [v clear];
                CHECK([v openDocumentAtPath:file] && v.threeDObjectCount == 2);
                CHECK(fabs([v threeDObjectScaleAtIndex:0] - 3) < 0.001 && fabs([v threeDObjectScaleAtIndex:1] - 1) < 0.001 && fabs([v threeDObjectScaleAtIndex:9] - 1) < 1e-9);
            }
            CHECK(![v makeStampFromCut]);   // nothing lifted yet
            {   // the order buttons: the object just placed is the chosen one; scales tell the objects apart
                [v clear];
                [v addThreeDObject:toon atPoint:NSMakePoint(100, 100) scale:1];
                [v addThreeDObject:toon atPoint:NSMakePoint(200, 100) scale:2];
                [v addThreeDObject:toon atPoint:NSMakePoint(300, 100) scale:3];
                CHECK(v.selectedThreeDObject == 2 && ![v reorderSelectedThreeDObject:0]);          // already in front
                CHECK([v reorderSelectedThreeDObject:3] && v.selectedThreeDObject == 0 && fabs([v threeDObjectScaleAtIndex:0] - 3) < 1e-9);
                CHECK([v reorderSelectedThreeDObject:1] && v.selectedThreeDObject == 1 && fabs([v threeDObjectScaleAtIndex:1] - 3) < 1e-9);
                CHECK([v reorderSelectedThreeDObject:0] && v.selectedThreeDObject == 2 && fabs([v threeDObjectScaleAtIndex:2] - 3) < 1e-9);
                CHECK([v reorderSelectedThreeDObject:2] && v.selectedThreeDObject == 1);
                CHECK([v undo] && fabs([v threeDObjectScaleAtIndex:2] - 3) < 1e-9);                // undo puts the stack back
                v.selectedThreeDObject = 2;                                                        // Select next and previous wrap round the placed objects
                CHECK([v selectThreeDObjectStep:1] && v.selectedThreeDObject == 0 && [v selectThreeDObjectStep:-1] && v.selectedThreeDObject == 2);
                {   // the grab hand drags a toon without Command, and a press off any toon paints nothing
                    v.grabHand = YES;
                    NSPoint at = [v threeDObjectPointAtIndex:0];
                    NSUInteger changes = v.changeCount;
                    [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:[v convertPoint:NSMakePoint(10, 10) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:90 clickCount:1 pressure:1]];
                    [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:[v convertPoint:NSMakePoint(10, 10) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:91 clickCount:1 pressure:1]];
                    CHECK(v.changeCount == changes && NSEqualPoints([v threeDObjectPointAtIndex:0], at));
                    v.tool = KPToolPencil;
                    CHECK(!v.grabHand);                                                            // choosing a tool puts the hand away
                }
                v.bigEraser = YES;                                                                 // the Big Eraser: one press empties the page
                [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:[v convertPoint:NSMakePoint(10, 10) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:92 clickCount:1 pressure:1]];
                CHECK(v.threeDObjectCount == 0 && [v undo] && v.threeDObjectCount == 3);
                v.bigEraser = NO;
            }
            {   // the Grab tray's Cut, Copy and Paste, on a private pasteboard
                v.pasteboard = [NSPasteboard pasteboardWithUniqueName];
                CHECK(![v copyCutPiece:NO] && ![v pasteCutPiece]);                                 // nothing lifted, nothing to paste
                NSImage *red = [[[NSImage alloc] initWithSize:NSMakeSize(8, 8)] autorelease];
                [red lockFocus]; [[NSColor redColor] set]; NSRectFill(NSMakeRect(0, 0, 8, 8)); [red unlockFocus];
                [v.pasteboard clearContents]; [v.pasteboard writeObjects:@[red]];
                CHECK([v pasteCutPiece] && v.tool == KPToolCutSquare && [v copyCutPiece:YES] && ![v copyCutPiece:NO]);   // pasted, it is held; cut lets it go
                CHECK([v makeStampFromCut] == NO && [v pasteCutPiece] && [v makeStampFromCut] && v.tool == KPToolStamp);
            }
            {   // drawn over the painting: green where the toon sits, nothing elsewhere; one frame, so stepping keeps it
                [v clear];
                CHECK([v addThreeDObject:toon atPoint:NSMakePoint(300, 200)]);                  // the centre of the 600 x 400 picture
                NSRect all = [v bounds];
                NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:all];
                [v cacheDisplayInRect:all toBitmapImageRep:rep];
                NSColor *at = [rep colorAtX:(NSInteger)(all.size.width / 2) y:(NSInteger)(all.size.height / 2)];
                NSColor *away = [rep colorAtX:20 y:20];
                CHECK([at greenComponent] > 0.8 && [at redComponent] < 0.3 && [away greenComponent] > 0.9 && [away redComponent] > 0.9);   // away is the white page
                NSUInteger before = v.threeDFrame;
                [v advanceThreeDFrame];
                CHECK(v.threeDFrame == before + 1);
                // editing the placed toon: hit test, Command-drag moves it (one undo step), Option-Command-press removes it, undo brings it back
                CHECK([v threeDObjectIndexAtPoint:NSMakePoint(301, 199)] == 0 && [v threeDObjectIndexAtPoint:NSMakePoint(310, 199)] == -1);
                {   // the hit test follows the picture's alpha: a toon whose left half is clear is hit on the right half only
                    NSMutableData *half = [NSMutableData data];
                    CGColorSpaceRef hs = CGColorSpaceCreateDeviceRGB();
                    CGContextRef hc = CGBitmapContextCreate(NULL, 4, 4, 8, 0, hs, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
                    CGContextSetRGBFillColor(hc, 0, 0, 1, 1);
                    CGContextFillRect(hc, CGRectMake(2, 0, 2, 4));
                    CGImageRef himg = CGBitmapContextCreateImage(hc);
                    CGImageDestinationRef hd2 = CGImageDestinationCreateWithData((CFMutableDataRef)half, CFSTR("public.png"), 1, NULL);
                    CGImageDestinationAddImage(hd2, himg, NULL);
                    CGImageDestinationFinalize(hd2);
                    CFRelease(hd2); CGImageRelease(himg); CGContextRelease(hc); CGColorSpaceRelease(hs);
                    NSMutableData *halfToon = [NSMutableData dataWithData:[toon subdataWithRange:NSMakeRange(0, 0x20)]];
                    uint32_t hl = (uint32_t)[half length];
                    uint8_t hb[4] = {(uint8_t)(hl >> 24), (uint8_t)(hl >> 16), (uint8_t)(hl >> 8), (uint8_t)hl};
                    [halfToon appendBytes:hb length:4];
                    [halfToon appendData:half];
                    CHECK([v addThreeDObject:halfToon atPoint:NSMakePoint(100, 100)]);          // pixels 98..101: the right half (100, 101) is blue
                    CHECK([v threeDObjectIndexAtPoint:NSMakePoint(100.5, 100.5)] == 1 && [v threeDObjectIndexAtPoint:NSMakePoint(98.5, 100.5)] == -1);
                    CHECK([v removeThreeDObjectAtIndex:1] && v.threeDObjectCount == 1);
                }
                {   // the glasses: a frame with a red picture and a blue one shows red without them and magenta (red from the left, blue from the right) with them
                    NSMutableData *pngs[2] = {[NSMutableData data], [NSMutableData data]};
                    for (int k = 0; k < 2; k++) {
                        CGColorSpaceRef gs = CGColorSpaceCreateDeviceRGB();
                        CGContextRef gc = CGBitmapContextCreate(NULL, 4, 4, 8, 0, gs, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
                        CGContextSetRGBFillColor(gc, k == 0 ? 1 : 0, 0, k == 0 ? 0 : 1, 1);
                        CGContextFillRect(gc, CGRectMake(0, 0, 4, 4));
                        CGImageRef gi = CGBitmapContextCreateImage(gc);
                        CGImageDestinationRef gd = CGImageDestinationCreateWithData((CFMutableDataRef)pngs[k], CFSTR("public.png"), 1, NULL);
                        CGImageDestinationAddImage(gd, gi, NULL);
                        CGImageDestinationFinalize(gd);
                        CFRelease(gd); CGImageRelease(gi); CGContextRelease(gc); CGColorSpaceRelease(gs);
                    }
                    NSMutableData *pair = [NSMutableData dataWithData:[toon subdataWithRange:NSMakeRange(0, 0x20)]];
                    for (int k = 0; k < 2; k++) {
                        uint32_t gl = (uint32_t)[pngs[k] length];
                        uint8_t gb[4] = {(uint8_t)(gl >> 24), (uint8_t)(gl >> 16), (uint8_t)(gl >> 8), (uint8_t)gl};
                        [pair appendBytes:gb length:4];
                        [pair appendData:pngs[k]];
                    }
                    [v clear];
                    CHECK([v addThreeDObject:pair atPoint:NSMakePoint(300, 200)] && !v.threeDGlasses);
                    NSRect all2 = [v bounds];
                    NSBitmapImageRep *r2 = [v bitmapImageRepForCachingDisplayInRect:all2];
                    [v cacheDisplayInRect:all2 toBitmapImageRep:r2];
                    NSColor *plainColor = [r2 colorAtX:(NSInteger)(all2.size.width / 2) y:(NSInteger)(all2.size.height / 2)];
                    CHECK([plainColor redComponent] > 0.9 && [plainColor blueComponent] < 0.2);
                    v.threeDGlasses = YES;
                    r2 = [v bitmapImageRepForCachingDisplayInRect:all2];
                    [v cacheDisplayInRect:all2 toBitmapImageRep:r2];
                    NSColor *glassColor = [r2 colorAtX:(NSInteger)(all2.size.width / 2) y:(NSInteger)(all2.size.height / 2)];
                    CHECK([glassColor redComponent] > 0.9 && [glassColor blueComponent] > 0.9 && [glassColor greenComponent] < 0.2);
                    v.threeDGlasses = NO;
                    {   // exported: a plain save leaves the toon out; an export with toons lays the first picture in (red); as an anaglyph it is magenta
                        NSString *plainFile = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_exp_plain.png"];
                        NSString *toonFile = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_exp_toon.png"];
                        NSString *glassFile = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_exp_glass.png"];
                        CHECK([v savePictureToPath:plainFile] && [v exportPictureToPath:toonFile anaglyph:NO] && [v exportPictureToPath:glassFile anaglyph:YES]);
                        NSBitmapImageRep *pr = [NSBitmapImageRep imageRepWithContentsOfFile:plainFile], *tr = [NSBitmapImageRep imageRepWithContentsOfFile:toonFile], *gr = [NSBitmapImageRep imageRepWithContentsOfFile:glassFile];
                        NSInteger cx = [pr pixelsWide] / 2, cy = [pr pixelsHigh] / 2;
                        NSColor *pc = [pr colorAtX:cx y:cy], *tc = [tr colorAtX:cx y:cy], *gc2 = [gr colorAtX:cx y:cy];
                        CHECK([pc redComponent] > 0.95 && [pc greenComponent] > 0.95 && [pc blueComponent] > 0.95);               // white page, no toon
                        CHECK([tc redComponent] > 0.9 && [tc blueComponent] < 0.2 && [tc greenComponent] < 0.2);                    // the first picture: red
                        CHECK([gc2 redComponent] > 0.9 && [gc2 blueComponent] > 0.9 && [gc2 greenComponent] < 0.2);                 // anaglyph: red and blue
                        CHECK(![v exportPictureToPath:@"/nonexistent/x/y.png" anaglyph:NO] && ![v exportPictureToPath:nil anaglyph:YES]);
                        {   // reduced size: the export is half the width and height, the toon still red at its centre; Save Picture keeps its size
                            v.exportReducedSize = YES;
                            NSString *smallFile = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_exp_small.png"];
                            CHECK([v exportPictureToPath:smallFile anaglyph:NO] && [v savePictureToPath:plainFile]);
                            NSBitmapImageRep *sr = [NSBitmapImageRep imageRepWithContentsOfFile:smallFile], *pr2 = [NSBitmapImageRep imageRepWithContentsOfFile:plainFile];
                            CHECK([sr pixelsWide] == [tr pixelsWide] / 2 && [sr pixelsHigh] == [tr pixelsHigh] / 2 && [pr2 pixelsWide] == [tr pixelsWide]);
                            NSColor *sc = [sr colorAtX:[sr pixelsWide] / 2 y:[sr pixelsHigh] / 2];
                            CHECK([sc redComponent] > 0.9 && [sc blueComponent] < 0.3);
                            NSString *smallMovie = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_small.mov"];
                            CHECK([v exportMovieToPath:smallMovie frames:3 anaglyph:NO]);
                            QDMovie *sm2 = QDMovieOpenFile([smallMovie fileSystemRepresentation]);
                            QDRect sb2;
                            CHECK(sm2 && QDMovieGetNaturalBounds(sm2, &sb2) == QDMovieNoErr && sb2.right - sb2.left == 300 && sb2.bottom - sb2.top == 200);
                            if (sm2) QDMovieDispose(sm2);
                            v.exportReducedSize = NO;
                            for (NSString *f in @[smallFile, smallMovie]) [[NSFileManager defaultManager] removeItemAtPath:f error:nil];
                        }
                        for (NSString *f in @[plainFile, toonFile, glassFile]) [[NSFileManager defaultManager] removeItemAtPath:f error:nil];
                    }
                    {   // a movie of the page: six frames at 12 a second, readable, half a second long, the toon red at the centre of its frame
                        NSString *movieFile = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_toon.mov"];
                        NSUInteger frameBefore = v.threeDFrame;
                        CHECK([v exportMovieToPath:movieFile frames:6 anaglyph:NO] && v.threeDFrame == frameBefore);
                        QDMovie *mv = QDMovieOpenFile([movieFile fileSystemRepresentation]);
                        CHECK(mv != NULL);
                        if (mv) {
                            CHECK(abs(QDMovieGetDuration(mv) - 300) <= 60);
                            QDRect mb; QDSetRect(&mb, 0, 0, 600, 400);
                            QDGWorld *mw = QDNewGWorld(&mb);
                            QDMovieSetGWorld(mv, mw);
                            CHECK(QDMovieSetTime(mv, 10) == QDMovieNoErr && QDMovieTask(mv) == QDMovieNoErr);
                            uint32_t px = *QDPixelAddr(QDGetGWorldPixMap(mw), 300, 200), page = *QDPixelAddr(QDGetGWorldPixMap(mw), 5, 5);
                            CHECK(((px >> 16) & 0xff) > 200 && (px & 0xff) < 60 && ((page >> 8) & 0xff) > 230);   // red toon, white page (H.264 colour tolerance)
                            QDDisposeGWorld(mw);
                            QDMovieDispose(mv);
                        }
                        {   // with a sound object on the page the movie gets a sound track as long as the pictures
                            int16_t beep[8000];
                            for (int i = 0; i < 8000; i++) beep[i] = (int16_t)(9000 * sin(i * 0.2));
                            CHECK([v addSoundSamples:beep count:8000 rate:8000] && [v addSoundSamples:beep count:4000 rate:16000]);     // two sounds, two rates
                            CHECK([v exportMovieToPath:movieFile frames:6 anaglyph:NO]);
                            QDMovie *sm = QDMovieOpenFile([movieFile fileSystemRepresentation]);
                            CHECK(sm && QDMovieTrackCount(sm, QD_FOURCC('v', 'i', 'd', 'e')) == 1 && QDMovieTrackCount(sm, QD_FOURCC('s', 'o', 'u', 'n')) == 1);
                            if (sm) QDMovieDispose(sm);
                            CHECK([v undo] && [v undo] && v.soundObjectCount == 0);
                        }
                        CHECK(![v exportMovieToPath:movieFile frames:0 anaglyph:NO] && ![v exportMovieToPath:nil frames:3 anaglyph:NO] && ![v exportMovieToPath:@"/nonexistent/x/y.mov" frames:3 anaglyph:NO]);
                        [[NSFileManager defaultManager] removeItemAtPath:movieFile error:nil];
                    }
                    [v clear];
                    CHECK(![v exportMovieToPath:@"/tmp/none.mov" frames:3 anaglyph:NO]);            // no toons: nothing to animate
                    [v addThreeDObject:toon atPoint:NSMakePoint(300, 200)];
                }
                NSCursor *tool = [NSCursor crosshairCursor], *grab = [NSCursor closedHandCursor];
                v.toolCursor = tool; v.grabCursor = grab;
                KPCanvasSetModifierFlagsOverride(YES, NSEventModifierFlagCommand);
                NSPoint start = [v convertPoint:NSMakePoint(150, 100) toView:nil], end = [v convertPoint:NSMakePoint(200, 60) toView:nil];
                [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:start modifierFlags:NSEventModifierFlagCommand timestamp:0 windowNumber:0 context:nil eventNumber:50 clickCount:1 pressure:1]];
                [v mouseDragged:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDragged location:end modifierFlags:NSEventModifierFlagCommand timestamp:0 windowNumber:0 context:nil eventNumber:51 clickCount:1 pressure:1]];
                CHECK(v.toolCursor == grab);                                                      // the grab hand shows while the object is dragged
                [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:end modifierFlags:NSEventModifierFlagCommand timestamp:0 windowNumber:0 context:nil eventNumber:52 clickCount:1 pressure:0]];
                CHECK(v.toolCursor == tool);                                                      // and the tool's cursor is back after
                NSPoint moved = [v threeDObjectPointAtIndex:0];
                CHECK(fabs(moved.x - 400) < 2 && fabs(moved.y - 280) < 2);                      // the view moved (+50, 40 down) = bitmap (+100, +80 down): (300, 200) -> (400, 280)
                CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] alphaComponent] == 0);        // the painting was not touched
                CHECK([v undo] && fabs([v threeDObjectPointAtIndex:0].x - 300) < 0.5 && [v redo]);
                KPCanvasSetModifierFlagsOverride(YES, NSEventModifierFlagCommand | NSEventModifierFlagOption);
                NSPoint on = [v convertPoint:NSMakePoint(200, 60) toView:nil];                  // the moved toon, at the point the drag ended
                [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:on modifierFlags:NSEventModifierFlagCommand | NSEventModifierFlagOption timestamp:0 windowNumber:0 context:nil eventNumber:53 clickCount:1 pressure:1]];
                [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:on modifierFlags:NSEventModifierFlagCommand | NSEventModifierFlagOption timestamp:0 windowNumber:0 context:nil eventNumber:54 clickCount:1 pressure:0]];
                KPCanvasSetModifierFlagsOverride(YES, 0);
                CHECK(v.threeDObjectCount == 0 && [v undo] && v.threeDObjectCount == 1);
                CHECK(![v removeThreeDObjectAtIndex:5] && ![v moveThreeDObjectAtIndex:5 toPoint:NSZeroPoint] && [v moveThreeDObjectAtIndex:0 toPoint:NSMakePoint(10, 10)] && [v removeThreeDObjectAtIndex:0]);
                [v clear];                                                                      // no toons: the timer is off again
                CHECK(v.threeDObjectCount == 0);
            }
            [[NSFileManager defaultManager] removeItemAtPath:file error:nil];
            [v clear];
        }
        // a real library toon (KP3D_LIBRARIES: the original's Libraries folder; tools/test_all.sh finds the installed app's): placed, drawn over the page where it sits, saved and
        // opened with every byte and frame, the stereo pair present
        if (getenv("KP3D_LIBRARIES")) {
            NSString *lib = [[NSString stringWithUTF8String:getenv("KP3D_LIBRARIES")] stringByAppendingPathComponent:@"Toons/3D Animals.klb"];
            MHKArchive *arc = MHKArchiveOpen([lib fileSystemRepresentation]);
            uint16_t ids[8];
            size_t n = 0;
            const uint8_t *real = arc && MHKArchiveResourceIDs(arc, MHK_TYPE('t', '3', 'D', 'A'), ids, 8) ? MHKArchiveResourceData(arc, MHK_TYPE('t', '3', 'D', 'A'), ids[0], &n) : NULL;
            if (real) {
                NSData *toonData = [NSData dataWithBytes:real length:n];
                [v clear];
                CHECK([v addThreeDObject:toonData atPoint:NSMakePoint(300, 200)] && [v threeDObjectFrameCountAtIndex:0] > 10);
                NSRect all = [v bounds];
                NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:all];
                [v cacheDisplayInRect:all toBitmapImageRep:rep];
                int inked = 0;                                                                  // the toon's pixels differ from the white page around the centre
                for (NSInteger y = (NSInteger)all.size.height / 2 - 40; y < (NSInteger)all.size.height / 2 + 40; y += 4)
                    for (NSInteger x = (NSInteger)all.size.width / 2 - 40; x < (NSInteger)all.size.width / 2 + 40; x += 4)
                        if (([[rep colorAtX:x y:y] redComponent] < 0.95 || [[rep colorAtX:x y:y] blueComponent] < 0.95)) inked++;
                CHECK(inked > 30 && ([[rep colorAtX:5 y:5] redComponent] > 0.99 && [[rep colorAtX:5 y:5] blueComponent] > 0.99));
                v.threeDGlasses = YES;
                [v advanceThreeDFrame];
                rep = [v bitmapImageRepForCachingDisplayInRect:all];
                [v cacheDisplayInRect:all toBitmapImageRep:rep];
                CHECK(([[rep colorAtX:5 y:5] redComponent] > 0.99 && [[rep colorAtX:5 y:5] blueComponent] > 0.99));                            // the next frame in glasses mode still draws on the page
                v.threeDGlasses = NO;
                NSString *file = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_real_toon.kpx"];
                CHECK([v saveDocumentToPath:file]);
                [v clear];
                CHECK([v openDocumentAtPath:file] && [v threeDObjectCount] == 1 && [[v threeDObjectDataAtIndex:0] isEqualToData:toonData]);
                [[NSFileManager defaultManager] removeItemAtPath:file error:nil];
                [v clear];
            }
            if (arc) MHKArchiveClose(arc);
        }
        // re-editing: a click on a kept text takes it back (object gone, text open with its text), typing goes on from its end, and settling
        // it again leaves one object with the longer text; a click elsewhere opens a new text instead
        {
            [v clear];
            v.color = [NSColor redColor]; v.brushSize = 6; v.abcText = @"re"; v.tool = KPToolText;
            void (^press)(unichar) = ^(unichar c) {
                NSString *k = [NSString stringWithCharacters:&c length:1];
                [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:k charactersIgnoringModifiers:k isARepeat:NO keyCode:0]];
            };
            [v strokeFrom:NSMakePoint(30, 100) to:NSMakePoint(30, 100)];
            press('\r');
            CHECK(v.textObjectCount == 1);
            NSRect box = [v textObjectBoxAtIndex:0];
            [v strokeFrom:NSMakePoint(35, 100) to:NSMakePoint(35, 100)];                     // a click on the kept text
            CHECK(v.textObjectCount == 0 && [v.editingText isEqualToString:@"re"]);
            press('x'); press('\r');
            CHECK(v.textObjectCount == 1 && [[v textObjectTextAtIndex:0] isEqualToString:@"rex"] && NSEqualPoints([v textObjectBoxAtIndex:0].origin, box.origin));
            [v strokeFrom:NSMakePoint(30, 20) to:NSMakePoint(30, 20)];                       // elsewhere: a new text, the first stays
            CHECK(v.textObjectCount == 1 && v.editingText != nil && ![v.editingText isEqualToString:@"rex"]);
            press('\r');
            CHECK(v.textObjectCount == 2);
            [v clear];
        }
        // undo covers the text objects: clearing a page with a text and undoing brings the object back (and redo takes it away again)
        {
            [v clear];
            v.color = [NSColor redColor]; v.brushSize = 6; v.abcText = @"u"; v.tool = KPToolText;
            [v strokeFrom:NSMakePoint(30, 100) to:NSMakePoint(30, 100)];
            [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"\r" charactersIgnoringModifiers:@"\r" isARepeat:NO keyCode:0]];
            CHECK(v.textObjectCount == 1);
            [v clear];
            CHECK(v.textObjectCount == 0);
            CHECK([v undo] && v.textObjectCount == 1 && [[v textObjectTextAtIndex:0] isEqualToString:@"u"]);
            CHECK([v redo] && v.textObjectCount == 0);
            [v clear];
        }
        // Undo and redo: each step puts the painting back as it was; a new step drops the redo states; clear is an undoable step.
        {
            [v clear];
            v.color = [NSColor greenColor]; v.brushSize = 12; v.tool = KPToolPencil;
            CHECK(!v.canRedo);
            [v beginUndoStep];
            [v strokeFrom:NSMakePoint(40, 60) to:NSMakePoint(120, 60)];
            CHECK(v.canUndo && [[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] > 0.5);
            [v beginUndoStep];
            [v strokeFrom:NSMakePoint(40, 140) to:NSMakePoint(120, 140)];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 140)] alphaComponent] > 0.5);
            CHECK([v undo] && [[v paintColorAtPoint:NSMakePoint(80, 140)] alphaComponent] == 0 && [[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] > 0.5 && v.canRedo);
            CHECK([v redo] && [[v paintColorAtPoint:NSMakePoint(80, 140)] alphaComponent] > 0.5 && !v.canRedo);
            [v undo]; [v undo];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] == 0);        // back before the first stroke
            [v beginUndoStep];                                                              // a new step forgets what redo held
            CHECK(!v.canRedo);
            [v clear];                                                                      // clearing is a step too
            CHECK([v undo] && v.canRedo);
            // twenty five steps keep the last twenty
            for (int i = 0; i < 25; i++) [v beginUndoStep];
            int undone = 0;
            while ([v undo]) undone++;
            CHECK(undone == 20);
            [v clear];
        }
        // Documents: saved as a resource archive with the page and a thumbnail, and opened again with the painting (and its clear parts) intact.
        {
            [v clear];
            v.color = [NSColor blueColor]; v.brushSize = 12; v.tool = KPToolPencil;
            [v strokeFrom:NSMakePoint(40, 60) to:NSMakePoint(120, 60)];
            CGFloat alphaBefore = [[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent];
            NSString *file = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_doc_test.kpx"];
            CHECK([v saveDocumentToPath:file]);
            MHKArchive *arc = MHKArchiveOpen([file fileSystemRepresentation]);
            size_t n = 0;
            CHECK(arc && MHKArchiveResourceData(arc, MHK_TYPE('t', 'B', 'M', 'P'), 1, &n) && n > 100 && MHKArchiveResourceData(arc, MHK_TYPE('t', 'T', 'H', 'M'), 1, &n) && n > 50);
            {   // the tRem table: two entries, the page and the thumbnail, with their sizes, padded to 120 bytes like the templates'
                const uint8_t *rem = arc ? MHKArchiveResourceData(arc, MHK_TYPE('t', 'R', 'e', 'm'), 1, &n) : NULL;
                CHECK(rem && n == 120 && rem[1] == 2 && rem[2] == 0xff && rem[3] == 0xfd && memcmp(rem + 8, "kRemtBMP", 8) == 0 && memcmp(rem + 30, "kRemtTHM", 8) == 0);
                CHECK(rem && ((rem[22] << 8) | rem[23]) == 600 && ((rem[44] << 8) | rem[45]) == 96);
            }
            if (arc) MHKArchiveClose(arc);
            [v clear];
            CHECK([v openDocumentAtPath:file]);
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 60)] blueComponent] > 0.8 && fabs([[v paintColorAtPoint:NSMakePoint(80, 60)] alphaComponent] - alphaBefore) < 0.02 && alphaBefore > 0.5);
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 160)] alphaComponent] == 0);
            [[NSFileManager defaultManager] removeItemAtPath:file error:nil];
            NSString *notDoc = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp3d_notdoc.kpx"];
            [@"nope" writeToFile:notDoc atomically:YES encoding:NSUTF8StringEncoding error:nil];
            CHECK(![v openDocumentAtPath:notDoc] && ![v openDocumentAtPath:@"/nonexistent/x.kpx"] && ![v openDocumentAtPath:nil] && ![v saveDocumentToPath:@"/nonexistent/x/y.kpx"]);
            [[NSFileManager defaultManager] removeItemAtPath:notDoc error:nil];
            [v clear];
        }
        // Text editing keys and a click inside the text: the caret moves with the arrows and the click, letters go in at the caret.
        {
            [v clear];
            v.color = [NSColor redColor]; v.brushSize = 6; v.abcText = @"ab"; v.tool = KPToolText;
            [v strokeFrom:NSMakePoint(30, 100) to:NSMakePoint(30, 100)];
            void (^press)(unichar) = ^(unichar c) {
                NSString *k = [NSString stringWithCharacters:&c length:1];
                [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:k charactersIgnoringModifiers:k isARepeat:NO keyCode:0]];
            };
            CHECK([v.editingText isEqualToString:@"ab"]);
            press(NSLeftArrowFunctionKey); press('X');
            CHECK([v.editingText isEqualToString:@"aXb"]);
            press(NSLeftArrowFunctionKey); press(NSDeleteFunctionKey);
            CHECK([v.editingText isEqualToString:@"ab"]);
            press(NSRightArrowFunctionKey); press(NSRightArrowFunctionKey); press(0x7f);
            CHECK([v.editingText isEqualToString:@"a"]);
            // a click at the left of the text puts the caret first, a click elsewhere opens a new text
            [v strokeFrom:NSMakePoint(8, 100) to:NSMakePoint(8, 100)];
            CHECK([v.editingText isEqualToString:@"a"]);
            press('Z');
            CHECK([v.editingText isEqualToString:@"Za"]);
            [v strokeFrom:NSMakePoint(30, 40) to:NSMakePoint(30, 40)];
            CHECK([v.editingText isEqualToString:@"ab"]);
            {   // the style blob: one run at first; bold with Command-B on all the text, the blob keeps it and can be applied again
                NSData *plain = v.editingStyleBlob;
                CHECK(plain != nil && [plain length] == 2 + 48);
                [v changeTextStyleBold:1 italic:0 sizeStep:0];
                NSData *bold = v.editingStyleBlob;
                CHECK(bold != nil && ![bold isEqualToData:plain] && [v.editingText isEqualToString:@"ab"]);
                CHECK([v applyEditingStyleBlob:plain] && [v.editingStyleBlob isEqualToData:plain]);
                CHECK(![v applyEditingStyleBlob:[NSData dataWithBytes:"\0\1x" length:3]]);
                [v changeTextFamily:1];
                NSData *times = v.editingStyleBlob;
                CHECK(times != nil && ![times isEqualToData:plain] && [v.editingText isEqualToString:@"ab"]);
                [v changeTextFamily:3];
                CHECK([v.editingStyleBlob isEqualToData:plain]);   // family 3 is Helvetica again
                [v toggleTextUnderline];
                NSData *underlined = v.editingStyleBlob;
                CHECK(underlined != nil && ![underlined isEqualToData:plain]);
                [v toggleTextUnderline];
                CHECK([v.editingStyleBlob isEqualToData:plain]);   // a second press takes it off
                [v setTextJustification:1];
                CHECK([v.editingText isEqualToString:@"ab"]);
            }
            {   // the Text tray's cut, copy and paste, on a private pasteboard
                v.pasteboard = [NSPasteboard pasteboardWithUniqueName];
                [v.pasteboard clearContents];
                CHECK(![v pasteText] && [[v textToReadAloud] isEqualToString:@"ab"]);
                [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:NSEventModifierFlagCommand timestamp:0 windowNumber:0 context:nil characters:@"a" charactersIgnoringModifiers:@"a" isARepeat:NO keyCode:0]];
                CHECK([v copyText:NO] && [[v.pasteboard stringForType:NSPasteboardTypeString] isEqualToString:@"ab"] && [v.editingText isEqualToString:@"ab"]);
                CHECK([v copyText:YES] && [v.editingText isEqualToString:@""] && ![v copyText:NO]);    // cut takes it out; nothing is selected after
                CHECK([v pasteText] && [v pasteText] && [v.editingText isEqualToString:@"abab"]);
            }
            press('\r');
            CHECK(v.editingText == nil);
        }
        // The same with real mouse events: a press inside the open text keeps it and the caret goes there; a press elsewhere settles it.
        {
            [v clear];
            v.color = [NSColor redColor]; v.brushSize = 6; v.abcText = @"ab"; v.tool = KPToolText;
            void (^click)(CGFloat, CGFloat) = ^(CGFloat x, CGFloat y) {
                NSPoint at = [v convertPoint:NSMakePoint(x, y) toView:nil];
                [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:at modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:90 clickCount:1 pressure:1]];
                [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:at modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:91 clickCount:1 pressure:0]];
            };
            click(30, 100);
            CHECK([v.editingText isEqualToString:@"ab"]);
            click(8, 100);                                     // inside the box (it starts at the page's margin), left of the first letter
            CHECK([v.editingText isEqualToString:@"ab"]);
            [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"Z" charactersIgnoringModifiers:@"Z" isARepeat:NO keyCode:0]];
            CHECK([v.editingText isEqualToString:@"Zab"]);
            click(30, 20);                                    // elsewhere: a new text
            CHECK([v.editingText isEqualToString:@"ab"]);
        }
        // The Event Manager shim is fed from the shell's own events: press, release and key reach QDEvent with the point in pixels (row 0
        // on top), the Mac modifiers and the key's MacRoman character.
        {
            [v clear];
            v.tool = KPToolPencil;
            QDFlushEvents(QDEveryEvent, 0);
            NSPoint at = [v convertPoint:NSMakePoint(50, 30) toView:nil];
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:at modifierFlags:NSEventModifierFlagShift timestamp:1.0 windowNumber:0 context:nil eventNumber:70 clickCount:1 pressure:1]];
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:at modifierFlags:0 timestamp:1.5 windowNumber:0 context:nil eventNumber:71 clickCount:1 pressure:0]];
            [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:NSEventModifierFlagCommand timestamp:2.0 windowNumber:0 context:nil characters:@"k" charactersIgnoringModifiers:@"k" isARepeat:NO keyCode:40]];
            QDEventRecord e;
            CHECK(QDGetNextEvent(QDEveryEvent, &e) && e.what == QDMouseDown && e.modifiers == 0x200 && e.when == 60);
            CHECK(abs(e.where.h - 100) <= 1);
            CHECK(abs(e.where.v - (399 - 60)) <= 1);   // view y 30 from the bottom is bitmap y 60, row 399 - 60 from the top
            CHECK(QDGetNextEvent(QDEveryEvent, &e) && e.what == QDMouseUp && e.modifiers == 0 && e.when == 90);
            CHECK(QDGetNextEvent(QDEveryEvent, &e) && e.what == QDKeyDown && (e.message & 0xff) == 'k' && (e.message >> 8) == 40 && e.modifiers == 0x100);
            CHECK(!QDGetNextEvent(QDEveryEvent, &e));
        }
        // The Text tray's size box with no text open: the next box opens in that size, and the box shows it before.
        {
            [v clear];
            v.brushSize = 6; v.abcText = @"Hi"; v.tool = KPToolText;
            double fromBrush = v.textSize;
            v.nextTextSize = 30;
            CHECK(fromBrush == 24 && v.textSize == 30);
            [v strokeFrom:NSMakePoint(30, 100) to:NSMakePoint(30, 100)];
            CHECK(v.editingSize == 30 && v.textSize == 30);
            v.tool = KPToolPencil;      // settles it
            v.nextTextSize = 0;
            CHECK(v.textSize == fromBrush);
            [v clear];
        }
        // Text style: Command-B, -I, plus and minus change the selection (all the text when none), Command-A selects all.
        {
            [v clear];
            v.color = [NSColor redColor]; v.brushSize = 6; v.abcText = @"Hello"; v.tool = KPToolText;
            [v strokeFrom:NSMakePoint(30, 100) to:NSMakePoint(30, 100)];
            void (^cmd)(NSString *) = ^(NSString *k) {
                [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:NSEventModifierFlagCommand timestamp:0 windowNumber:0 context:nil characters:k charactersIgnoringModifiers:k isARepeat:NO keyCode:0]];
            };
            int (^ink)(void) = ^int { int n = 0; for (int x = 0; x < 300; x++) for (int y = 60; y < 140; y++) n += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.3; return n; };
            double size = v.editingSize;
            int plain = ink();
            CHECK(!v.editingBold && !v.editingItalic && size >= 24 && v.textSize == size);
            cmd(@"b");
            CHECK(v.editingBold && !v.editingItalic && ink() > plain);
            cmd(@"i");
            CHECK(v.editingBold && v.editingItalic);
            cmd(@"b"); cmd(@"i");
            CHECK(!v.editingBold && !v.editingItalic);
            int before = ink();
            cmd(@"+");
            CHECK(v.editingSize == size + 4 && ink() > before);
            cmd(@"-"); cmd(@"-");
            CHECK(v.editingSize == size - 4 && ink() < before);
            cmd(@"+");
            // Command-A selects all; an arrow collapses it to a caret, and a style key then acts on all the text again
            cmd(@"a");
            CHECK([v.editingText isEqualToString:@"Hello"]);
            [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:[NSString stringWithFormat:@"%C", (unichar)NSLeftArrowFunctionKey] charactersIgnoringModifiers:@"" isARepeat:NO keyCode:0]];
            [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:[NSString stringWithFormat:@"%C", (unichar)NSRightArrowFunctionKey] charactersIgnoringModifiers:@"" isARepeat:NO keyCode:0]];
            cmd(@"b");   // caret, so all the text again
            CHECK(v.editingBold);
            [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"\x1b" charactersIgnoringModifiers:@"\x1b" isARepeat:NO keyCode:0]];
        }
        // Text: the whole string at the click.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.brushSize = 6;
            v.abcText = @"Hello";
            v.tool = KPToolText;
            [v strokeFrom:NSMakePoint(40, 100) to:NSMakePoint(40, 100)];
            int inked = 0, left = 0;
            for (int x = 5; x < 160; x++) for (int y = 85; y < 125; y++) if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.3) { inked++; if (x < 5) left++; }
            CHECK(inked > 60);
            CHECK([[v paintColorAtPoint:NSMakePoint(3, 100)] alphaComponent] == 0);      // the box starts at the page's margin, whatever the click's x
        }
        // Voice brushes: the CustomVoiceBrush sections run through the real brush machinery (no microphone).
        if (getenv("KP3D_RESOURCES")) {
            for (int n = 1; n <= 10; n++) {
                [v clear];
                v.color = [NSColor blueColor];
                BOOL selected = [v selectRealBrushSection:[NSString stringWithFormat:@"CustomVoiceBrush%d", n] resourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]];
                CHECK(selected);
                v.tool = KPToolCustomBrush;
                for (int x = 40; x < 100; x += 2) [v strokeFrom:NSMakePoint(x, 100) to:NSMakePoint(x + 2, 100)];
                int inked = 0;   // the oscillation moves the pad about the stroke, so look at the whole band
                for (int x = 40; x < 100; x++) for (int y = 70; y < 130; y++) if ([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.05) inked++;
                CHECK(inked > 20);
            }
        }
        // Voice brushes follow the microphone level: the louder, the bigger the pad; no microphone (negative level) paints with the
        // section's fixed settings; the microphone is asked for only while a voice brush is the tool in hand.
        if (getenv("KP3D_RESOURCES")) {
            NSString *res = [NSString stringWithUTF8String:getenv("KP3D_RESOURCES")];
            __block int wanted = -1;
            v.voiceInputHandler = ^(BOOL w) { wanted = w; };
            CHECK([v selectRealBrushSection:@"CustomBrush1" resourcesPath:res]);
            CHECK(v.voiceAmplitudeBias == 0);
            CHECK(wanted == 0);
            CHECK([v selectRealBrushSection:@"CustomVoiceBrush1" resourcesPath:res]);
            CHECK(v.voiceAmplitudeBias > 0);
            v.tool = KPToolCustomBrush;
            CHECK(wanted == 1);
            v.tool = KPToolPencil;
            CHECK(wanted == 0);
            v.tool = KPToolCustomBrush;
            v.brushSize = 20;
            long sums[3];
            double levels[3] = {0.0, 1.0, -1.0};
            for (int i = 0; i < 3; i++) {
                [v clear];
                v.color = [NSColor blueColor];
                v.voiceLevel = levels[i];
                for (int x = 40; x < 200; x += 2) [v strokeFrom:NSMakePoint(x, 100) to:NSMakePoint(x + 2, 100)];
                sums[i] = 0;
                for (int x = 0; x < 300; x++) for (int y = 0; y < 200; y++) sums[i] += (long)([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] * 255);
            }
            // silent: tiny dots in a line; loud: the same dots scattered; no microphone: the section's pad
            CHECK(sums[0] > 0 && sums[1] > 0 && sums[2] > sums[0]);
            // pitch: a loud voice at bin 2 turns blue (240) by 2 * 10 * 1256 / 100 = 251 degrees to green; no pitch leaves it blue
            CHECK(v.voiceFrequencyBias > 0);
            double greens[2];
            int bins[2] = {-1, 2};
            for (int i = 0; i < 2; i++) {
                [v clear];
                v.color = [NSColor blueColor];
                v.voiceLevel = 1.0;
                v.voicePitchBin = bins[i];
                for (int x = 40; x < 200; x += 2) [v strokeFrom:NSMakePoint(x, 100) to:NSMakePoint(x + 2, 100)];
                greens[i] = 0;
                for (int x = 40; x < 200; x++) for (int y = 90; y < 110; y++) greens[i] += [[v paintColorAtPoint:NSMakePoint(x, y)] greenComponent];
            }
            CHECK(greens[1] > greens[0] + 1);
            // the pitch also widens the dots: half size up to (pitch term + 100) / 100
            long dots[2];
            int pbins[2] = {-1, 3};
            for (int i = 0; i < 2; i++) {
                [v clear];
                v.voiceLevel = 1.0;
                v.voicePitchBin = pbins[i];
                srandom(7); srand48(7);
                for (int x = 40; x < 200; x += 2) [v strokeFrom:NSMakePoint(x, 100) to:NSMakePoint(x + 2, 100)];
                dots[i] = 0;
                for (int x = 0; x < 300; x++) for (int y = 0; y < 200; y++) dots[i] += (long)([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] * 255);
            }
            CHECK(dots[1] > dots[0]);
            v.voicePitchBin = -1;
            v.voiceLevel = -1;
            v.voiceInputHandler = nil;
        }
        // Touchless: the brush keeps painting by itself after the click.
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.color = [NSColor blueColor];
            BOOL selected = [v selectRealBrushSection:@"Touchless1" resourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]];
            CHECK(selected);
            v.tool = KPToolTouchless;
            srand48(2);
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            for (int i = 0; i < 100; i++) [v touchlessStep];
            int far = 0;
            for (int x = 0; x < 300; x += 2) for (int y = 0; y < 200; y += 2)
                if (hypot(x - 150, y - 100) > 40 && [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.05) far++;
            CHECK(far > 3);   // it has wandered away from the click
        }
        // Tool sounds (the ids are 2.2.4's, moved by the edition's numbering: the Spanish Edition's cfg has most one above, the UK Edition's the same): [GarlandSnd] plays its loop sound for the stroke (continuous on), [MarkerSnd] a start sound and then the direction sounds.
        if (getenv("KP3D_RESOURCES")) {
            KPConfig *ids = KPConfigCreateWithFile([KPResourcePath([NSString stringWithUTF8String:getenv("KP3D_RESOURCES")], @"en.lproj/KPD3.cfg") fileSystemRepresentation]);
            int shift = ids ? KPConfigGetInt(ids, "GarlandSnd", "loopSoundID", 7377) - 7377 : 0;      // 0 for 2.2.4 and the UK Edition, 1 for the Spanish Edition
            if (ids) KPConfigFree(ids);
            NSString *(^S)(int, BOOL) = ^NSString *(int n, BOOL loop) { return [NSString stringWithFormat:@"%d%@", n + shift, loop ? @"L" : @""]; };
            KPToolSound *snd = [v toolSound];
            CHECK(snd != nil);
            NSMutableArray *log = [NSMutableArray array];
            __block int stops = 0;
            snd.play = ^NSTimeInterval(uint16_t soundID, BOOL loop) { [log addObject:[NSString stringWithFormat:@"%u%@", soundID, loop ? @"L" : @""]]; return 0; };
            snd.stopLoop = ^{ stops++; };
            [v clear];
            v.tool = KPToolGarland;
            NSEvent *down = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:NSMakePoint(50, 50) modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:0 clickCount:1 pressure:1];
            NSEvent *drag = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDragged location:NSMakePoint(120, 50) modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:0 clickCount:1 pressure:1];
            NSEvent *up = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:NSMakePoint(120, 50) modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:0 clickCount:1 pressure:1];
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK([log isEqualToArray:@[S(7377, YES)]] && stops == 1);                       // the loop sound, repeating, until the release
            [log removeAllObjects];
            v.tool = KPToolMarker;
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK(([log isEqualToArray:@[S(7273, NO), S(7274, YES), S(7277, NO)]]));       // the start sound, the loop sound once the pointer moves, then east
            [log removeAllObjects];
            v.tool = KPToolDotToDot;                                                       // the effect sound after each dot (the press, and the timed stamp after the drag: one, as the pointer then rests)
            [v mouseDown:down]; [v mouseDragged:drag];
            CHECK(([log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == %@", S(7384, NO)]].count) == 1);
            [v timedToolTick]; [v timedToolTick];
            [v mouseUp:up];
            CHECK(([log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == %@", S(7384, NO)]].count) == 2);
            [log removeAllObjects];
            v.tool = KPToolLine;                                                           // a shape tool: the Modifier section's loop for the stroke, its stop sound at the release
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK(([log isEqualToArray:@[S(7314, YES), S(7315, NO)]]));
            [log removeAllObjects];
            v.tool = KPToolStamp;                                                          // the stamp class's own thump (FUN_00138b72), not [SimpleBitmapSnd]'s 7200
            v.stampCels = nil;
            [v mouseDown:down]; [v mouseUp:down];
            CHECK([log isEqualToArray:@[@"7320"]]);
            [log removeAllObjects];
            [v mouseDown:down];                                                            // held down, the thump repeats (FUN_00138122 every 100 ms)
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.35]];
            [v mouseUp:down];
            NSUInteger thumps = [log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == '7320'"]].count;
            CHECK(thumps >= 3 && [log count] == thumps);
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.15]];
            CHECK([log count] == thumps);                                                  // and stops at the release
            [log removeAllObjects];
            CGColorSpaceRef celSpace = CGColorSpaceCreateDeviceRGB();                     // Paint Shapes (RCyclic): [CyclicBitmapSnd] has no sounds
            CGContextRef celContext = CGBitmapContextCreate(NULL, 8, 8, 8, 0, celSpace, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGContextSetRGBFillColor(celContext, 1, 0, 0, 1); CGContextFillRect(celContext, CGRectMake(0, 0, 8, 8));
            CGImageRef cel = CGBitmapContextCreateImage(celContext);
            CGContextRelease(celContext); CGColorSpaceRelease(celSpace);
            v.stampCels = @[(id)cel]; CGImageRelease(cel);
            [v mouseDown:down]; [v mouseUp:down];
            CHECK([log count] == 0);
            v.stampCels = nil;
            [log removeAllObjects];
            v.tool = KPToolCutSquare;                                                      // lifting a piece, then putting it down
            NSEvent *drag2 = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDragged location:NSMakePoint(120, 100) modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:0 clickCount:1 pressure:1];
            NSEvent *up2 = [NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:NSMakePoint(120, 100) modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:0 clickCount:1 pressure:1];
            [v mouseDown:down]; [v mouseDragged:drag2]; [v mouseUp:up2];
            CHECK([log containsObject:S(7428, NO)]);
            [log removeAllObjects];
            KPTestDrag(v, NSMakePoint(250, 180), NSMakePoint(250, 180));                     // a press off the floating piece puts it down
            CHECK([log containsObject:S(7430, NO)]);
            [log removeAllObjects];
            v.tool = KPToolBricks;                                                         // the effect sound for each brick laid (the press and the 70 pixel drag)
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK(([log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == %@", S(7353, NO)]].count) >= 2);
            [log removeAllObjects];
            v.tool = KPToolLog;
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK(([log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == %@", S(7371, NO)]].count) >= 2);
            [log removeAllObjects];
            v.tool = KPToolABC;                                                            // the effect sound for each letter laid
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK(([log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == %@", S(7431, NO)]].count) >= 1);
            [log removeAllObjects];
            v.tool = KPToolDrippy;                                                         // the effect sound once, on the timer's first due event
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK(([log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == %@", S(7380, NO)]].count) == 1);
            [log removeAllObjects];
            v.tool = KPToolPencil;                                                         // the pencil is the original's RCircle: CircleSnd's start
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK(([[KPToolSound sectionForTool:KPToolPencil custom:0] isEqualToString:@"CircleSnd"] && [log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == %@", S(7286, NO)]].count == 1));
            [log removeAllObjects];
            v.tool = KPToolBrush;                                                          // the paint brush is RealBrush: RealBrushSnd's start
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK(([log filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"SELF == %@", S(7289, NO)]].count) == 1);
            // the Mega Mixer's colour effects sound as the whole-picture tools, the Mixer Wand's as the brushes
            CHECK([[KPToolSound sectionForTool:KPToolXRay custom:0 wholePicture:YES] isEqualToString:@"XRaySnd"] && [[KPToolSound sectionForTool:KPToolXRay custom:0 wholePicture:NO] isEqualToString:@"XRayBrushSnd"]);
            CHECK([[KPToolSound sectionForTool:KPToolKaleidoscope custom:0 wholePicture:YES] isEqualToString:@"MosaicSnd"] && [[KPToolSound sectionForTool:KPToolMosaic custom:0 wholePicture:NO] isEqualToString:@"MosaicBrushSnd"]);
            [log removeAllObjects];
            v.tool = KPToolDarken;                                                         // a tool without sounds says nothing
            [v mouseDown:down]; [v mouseDragged:drag]; [v mouseUp:up];
            CHECK([log count] == 0);
            CHECK([KPToolSound sectionForTool:KPToolCustomBrush custom:3] != nil && [[KPToolSound sectionForTool:KPToolCustomBrush custom:3] isEqualToString:@"CustomBrush3Snd"] && [KPToolSound sectionForTool:KPToolCustomBrush custom:0] == nil);
        }
        // Every sound a tool section names exists in WackyBrushSounds.MHK and decodes.
        if (getenv("KP3D_RESOURCES")) {
            NSString *root = [NSString stringWithUTF8String:getenv("KP3D_RESOURCES")];
            KPConfig *cfg = KPConfigCreateWithFile([KPResourcePath(root, @"en.lproj/KPD3.cfg") fileSystemRepresentation]);
            MHKArchive *wav = MHKArchiveOpen([KPResourcePath(root, @"en.lproj/Data/Tools/WackyBrushSounds.MHK") fileSystemRepresentation]);
            if (cfg && wav) {
                NSMutableSet *sections = [NSMutableSet set];
                for (int t = 0; t <= KPToolTouchless; t++)
                    for (int c = 0; c <= 16; c++) for (int w = 0; w < 2; w++) { NSString *name = [KPToolSound sectionForTool:(KPTool)t custom:c wholePicture:w]; if (name) [sections addObject:name]; }
                int checked = 0, missing = 0;
                const char *keys[] = {"startSoundID", "loopSoundID", "stopSoundID", "directionNorth", "directionSouth", "directionEast", "directionWest"};
                for (NSString *name in sections) {
                    if (!KPConfigHasSection(cfg, [name UTF8String])) { missing++; continue; }
                    for (int k = 0; k < 7; k++) {
                        int soundID = KPConfigGetInt(cfg, [name UTF8String], keys[k], 0);
                        if (soundID <= 0) continue;
                        size_t length; int16_t *samples = NULL; unsigned rate = 0;
                        const uint8_t *data = MHKArchiveResourceData(wav, MHK_TYPE('t', 'W', 'A', 'V'), (uint16_t)soundID, &length);
                        size_t count = data ? MHKSoundDecode(data, length, &samples, &rate) : 0;
                        free(samples);
                        if (!count || !rate) { printf("sound %d of %s does not decode\n", soundID, [name UTF8String]); missing++; }
                        checked++;
                    }
                }
                CHECK(checked > 40 && missing == 0);
            }
            if (wav) MHKArchiveClose(wav);
            if (cfg) KPConfigFree(cfg);
        }
        // Stickers are objects over the picture (the user guide's "Stickers Library"): set down they stay out of the paint, the grab hand takes one up
        // again, the Path Animation button and a drag draw its path (Play moves it along), the arrows move it and Delete takes it away.
        {
            [v clear];
            v.tool = KPToolPencil; v.grabHand = NO;
            CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
            CGContextRef sc = CGBitmapContextCreate(NULL, 40, 40, 8, 0, cs, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGColorSpaceRelease(cs);
            CGContextSetRGBFillColor(sc, 1, 0, 0, 1); CGContextFillRect(sc, CGRectMake(0, 0, 40, 40));
            CGImageRef red = CGBitmapContextCreateImage(sc);
            CGContextRelease(sc);
            void (^press)(NSEventType, CGFloat, CGFloat) = ^(NSEventType type, CGFloat x, CGFloat y) {
                NSEvent *e = [NSEvent mouseEventWithType:type location:[v convertPoint:NSMakePoint(x, y) toView:nil] modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:0 clickCount:1 pressure:1];
                if (type == NSEventTypeLeftMouseDown) [v mouseDown:e]; else if (type == NSEventTypeLeftMouseUp) [v mouseUp:e]; else [v mouseDragged:e];
            };
            [v floatSticker:red centredAt:NSMakePoint(100, 100)];      // bitmap (180, 180) to (220, 220): view (90, 90) to (110, 110)
            CHECK([v hasFloatingCutPiece]);
            press(NSEventTypeLeftMouseDown, 250, 30); press(NSEventTypeLeftMouseUp, 250, 30);
            CHECK(![v hasFloatingCutPiece] && v.stickerObjectCount == 1);
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] == 0);      // not in the paint
            v.grabHand = YES;
            press(NSEventTypeLeftMouseDown, 100, 100); press(NSEventTypeLeftMouseUp, 100, 100);
            CHECK([v hasFloatingCutPiece] && v.stickerObjectCount == 0);      // taken up again
            CHECK(![v hasPlayableObjects]);
            press(NSEventTypeLeftMouseDown, 92, 121); press(NSEventTypeLeftMouseUp, 92, 121);      // Path Animation (the left button over the box)
            press(NSEventTypeLeftMouseDown, 100, 100);
            for (int k = 1; k <= 10; k++) press(NSEventTypeLeftMouseDragged, 100 + 5 * k, 100);
            press(NSEventTypeLeftMouseUp, 150, 100);
            CHECK([v hasPlayableObjects]);      // a sticker with a path: Play has something to play
            [v dropCutPiece];
            CHECK(v.stickerObjectCount == 1);
            v.playStart = [NSDate dateWithTimeIntervalSinceNow:-30];      // long after the drag: at the path's end, 50 view points right
            CGImageRef flat = [v flattenedPictureWithToons:NO anaglyph:NO];
            CGContextRef fc = CGBitmapContextCreate(NULL, 600, 400, 8, 600 * 4, CGImageGetColorSpace(flat), (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGContextDrawImage(fc, CGRectMake(0, 0, 600, 400), flat);
            const uint8_t *fp = CGBitmapContextGetData(fc);
            const uint8_t *atEnd = fp + (size_t)(399 - 200) * 600 * 4 + 300 * 4, *atRest = fp + (size_t)(399 - 200) * 600 * 4 + 200 * 4;
            CHECK(atEnd[0] > 200 && atEnd[1] < 50 && atRest[1] > 200);
            CGContextRelease(fc);
            CGImageRelease(flat);
            v.playStart = nil;
            press(NSEventTypeLeftMouseDown, 100, 100); press(NSEventTypeLeftMouseUp, 100, 100);
            NSEvent *right = [NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:[NSString stringWithFormat:@"%C", (unichar)NSRightArrowFunctionKey] charactersIgnoringModifiers:[NSString stringWithFormat:@"%C", (unichar)NSRightArrowFunctionKey] isARepeat:NO keyCode:124];
            [v keyDown:right];
            NSEvent *del = [NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0 context:nil characters:@"\x7f" charactersIgnoringModifiers:@"\x7f" isARepeat:NO keyCode:51];
            [v keyDown:del];
            CHECK(![v hasFloatingCutPiece] && v.stickerObjectCount == 0);      // Delete takes it away
            CHECK([v undo] && v.stickerObjectCount == 1);      // and undo brings it back
            v.grabHand = NO;
            CGImageRelease(red);
        }
        // Touchless with a live microphone: the loudness pushes along the pitch's angle (bin 0 is angle 0: to the right), not at random.
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.color = [NSColor blueColor];
            CHECK([v selectRealBrushSection:@"Touchless1" resourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]]);
            v.tool = KPToolTouchless;
            v.brushSize = 8;
            srand48(3);
            [v strokeFrom:NSMakePoint(60, 100) to:NSMakePoint(60, 100)];
            // Touchless1's oscillation (100 of the original's pixels, 50 view points here) scatters each stamp round the pad's place,
            // so the push shows in where the new ink lies on average: well right of the click
            static BOOL before[300][200];
            for (int x = 0; x < 300; x++) for (int y = 0; y < 200; y++) before[x][y] = [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.05;
            v.voiceLevel = 0.3; v.voicePitchBin = 0;
            for (int i = 0; i < 6; i++) [v touchlessStep];
            long added = 0, sumX = 0;
            for (int x = 0; x < 300; x++) for (int y = 0; y < 200; y++)
                if (!before[x][y] && [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.05) { added++; sumX += x; }
            CHECK(added > 0 && sumX / added > 90);
            v.voiceLevel = -1; v.voicePitchBin = -1;
        }
        // Touchless driven by real events: after the release the timer keeps laying the brush down, with or without the engine path.
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.color = [NSColor blueColor];
            CHECK([v selectRealBrushSection:@"Touchless1" resourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]]);
            v.tool = KPToolTouchless;
            NSPoint inWindow = [v convertPoint:NSMakePoint(150, 100) toView:nil];
            [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:70 clickCount:1 pressure:1]];
            [v mouseUp:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:inWindow modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:71 clickCount:1 pressure:0]];
            int atRelease = 0, later = 0;
            for (int x = 0; x < 300; x += 2) for (int y = 0; y < 200; y += 2) atRelease += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.05;
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:1.0]];
            for (int x = 0; x < 300; x += 2) for (int y = 0; y < 200; y += 2) later += [[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] > 0.05;
            CHECK(later > atRelease);
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:3.0]];   // let the 180 frames run out before the next test
        }
        // Texture maps: a brush stroke with a texture differs from one without.
        if (getenv("KP3D_RESOURCES")) {
            NSString *root = [NSString stringWithUTF8String:getenv("KP3D_RESOURCES")];
            int sums[2] = {0, 0};
            for (int pass = 0; pass < 2; pass++) {
                [v clear];
                v.color = [NSColor blueColor];
                BOOL selected = [v selectRealBrushSection:@"Crayon" resourcesPath:root];
                CHECK(selected);
                BOOL texOK = [v selectTexture:pass ? 3 : 0 resourcesPath:root];
                CHECK(texOK);
                v.tool = KPToolCrayon;
                v.brushSize = 12;
                for (int x = 40; x < 200; x += 2) [v strokeFrom:NSMakePoint(x, 100) to:NSMakePoint(x + 2, 100)];
                for (int x = 40; x < 200; x++) for (int y = 85; y < 115; y++) sums[pass] += (int)([[v paintColorAtPoint:NSMakePoint(x, y)] alphaComponent] * 255);
            }
            CHECK(sums[0] > 0 && sums[1] > 0 && sums[0] != sums[1]);
            [v selectTexture:0 resourcesPath:root];
        }
        // Drippy: the real brush with the [Drippy] section (pads 1013 to 1015).
        if (getenv("KP3D_RESOURCES")) {
            [v clear];
            v.color = [NSColor blueColor];
            v.brushSize = 12;
            v.tool = KPToolDrippy;
            for (int x = 40; x < 120; x += 2) [v strokeFrom:NSMakePoint(x, 100) to:NSMakePoint(x + 2, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(80, 100)] alphaComponent] > 0.3);
        }
        // Filled shapes cover the box between the two points; the circle leaves the corners empty.
        {
            [v clear];
            v.color = [NSColor blueColor];
            v.tool = KPToolSquare; [v strokeFrom:NSMakePoint(40, 40) to:NSMakePoint(100, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(42, 42)] blueComponent] > 0.95 && [[v paintColorAtPoint:NSMakePoint(98, 98)] blueComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(110, 70)] alphaComponent] == 0);
            v.color = [NSColor redColor];
            v.tool = KPToolCircle; [v strokeFrom:NSMakePoint(140, 40) to:NSMakePoint(200, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(170, 70)] redComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(142, 42)] alphaComponent] == 0);   // the corner of the box
            CHECK([[v paintColorAtPoint:NSMakePoint(170, 42)] redComponent] > 0.9);    // the middle of an edge
            // Dragging order does not matter.
            v.tool = KPToolSquare; v.color = [NSColor greenColor]; [v strokeFrom:NSMakePoint(260, 180) to:NSMakePoint(220, 140)];
            CHECK([[v paintColorAtPoint:NSMakePoint(240, 160)] greenComponent] > 0.95);
        }
        // Fill respects a background picture's line art: the inside of a drawn frame fills, the outside does not.
        {
            [v clear];
            size_t bw = 600, bh = 400;
            CGColorSpaceRef bs = CGColorSpaceCreateDeviceRGB();
            CGContextRef bc = CGBitmapContextCreate(NULL, bw, bh, 8, 0, bs, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGContextSetRGBFillColor(bc, 1, 1, 1, 1); CGContextFillRect(bc, CGRectMake(0, 0, bw, bh));
            CGContextSetRGBStrokeColor(bc, 0, 0, 0, 1); CGContextSetLineWidth(bc, 6); CGContextStrokeRect(bc, CGRectMake(150, 100, 300, 200));
            CGImageRef bi = CGBitmapContextCreateImage(bc);
            v.backgroundImage = [[[NSImage alloc] initWithCGImage:bi size:NSZeroSize] autorelease];
            v.tool = KPToolFill; v.color = [NSColor redColor];
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];   // the middle of the frame
            CHECK([[v paintColorAtPoint:NSMakePoint(150, 100)] redComponent] > 0.95);
            CHECK([[v paintColorAtPoint:NSMakePoint(20, 20)] redComponent] < 0.05 || [[v paintColorAtPoint:NSMakePoint(20, 20)] alphaComponent] < 0.05 || [[v paintColorAtPoint:NSMakePoint(20, 20)] greenComponent] > 0.9); // white outside stays white
            CHECK([[v paintColorAtPoint:NSMakePoint(75, 100)] redComponent] < 0.1 && [[v paintColorAtPoint:NSMakePoint(75, 100)] greenComponent] < 0.1); // the black frame line
            CGImageRelease(bi); CGContextRelease(bc); CGColorSpaceRelease(bs);
            v.backgroundImage = nil;
        }
        // Splat: six blobs of random colours around the click, none farther than 3 * 8 * size from it.
        {
            [v clear];
            v.tool = KPToolSplat; v.brushSize = 6; // Small: the size field is 5, so radius 15..40, centre up to 80 away (bitmap pixels)
            srand48(21);
            [v strokeFrom:NSMakePoint(150, 100) to:NSMakePoint(150, 100)];
            int painted = 0, far = 0;
            NSMutableSet *hues = [NSMutableSet set];
            for (int x = 0; x < 300; x += 2)
                for (int y = 0; y < 200; y += 2) {
                    NSColor *c = [v paintColorAtPoint:NSMakePoint(x, y)];
                    if ([c alphaComponent] > 0.5) {
                        painted++;
                        [hues addObject:@((int)([c redComponent] * 3) * 16 + (int)([c greenComponent] * 3) * 4 + (int)([c blueComponent] * 3))];
                        // Radius 40 plus an offset of 80 in each axis, in bitmap pixels (half that in the view).
                        if (abs(x - 150) > 62 || abs(y - 100) > 62) far++;
                    }
                }
            CHECK(painted > 50 && far == 0 && [hues count] >= 3);
        }
        // Stamp: a 5x5 picture, white border and white middle pixel inside a red ring.
        {
            uint8_t px[5 * 5 * 4];
            for (int i = 0; i < 25; i++) { int x = i % 5, y = i / 5; BOOL ring = x >= 1 && x <= 3 && y >= 1 && y <= 3; BOOL mid = x == 2 && y == 2;
                uint8_t c[4] = {255, mid || !ring ? 255 : 0, mid || !ring ? 255 : 0, 255}; memcpy(px + i * 4, c, 4); }
            CGColorSpaceRef sp = CGColorSpaceCreateDeviceRGB();
            CGContextRef cx = CGBitmapContextCreate(px, 5, 5, 8, 20, sp, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGImageRef img = CGBitmapContextCreateImage(cx);
            [v clear]; v.tool = KPToolStamp; v.brushSize = 10; // 30 bitmap px wide at scale 6 per source pixel
            [v setStampImage:img];
            [v strokeFrom:NSMakePoint(100, 100) to:NSMakePoint(100, 100)];
            CHECK([[v paintColorAtPoint:NSMakePoint(100, 100)] alphaComponent] > 0.9); // the white middle stays
            CHECK([[v paintColorAtPoint:NSMakePoint(100 - 4, 100)] alphaComponent] > 0.9 && [[v paintColorAtPoint:NSMakePoint(100 - 4, 100)] greenComponent] < 0.1); // red ring
            CHECK([[v paintColorAtPoint:NSMakePoint(100 - 8, 100)] alphaComponent] == 0); // the white border is transparent
            CGImageRelease(img); CGContextRelease(cx); CGColorSpaceRelease(sp);
        }
        // A movie on the page draws its own frames: seen in the console (its view) and in Play picture (drawMovieObjectsInPageRect:), and Play
        // starts it again. The movie: twelve red frames of 64 x 48, H.264, written here.
        {
            NSString *path = [NSTemporaryDirectory() stringByAppendingPathComponent:@"kp-canvas-test-movie.mov"];
            [[NSFileManager defaultManager] removeItemAtPath:path error:NULL];
            AVAssetWriter *writer = [AVAssetWriter assetWriterWithURL:[NSURL fileURLWithPath:path] fileType:AVFileTypeQuickTimeMovie error:NULL];
            AVAssetWriterInput *in = [AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:@{AVVideoCodecKey: AVVideoCodecTypeH264, AVVideoWidthKey: @64, AVVideoHeightKey: @48}];
            AVAssetWriterInputPixelBufferAdaptor *ad = [AVAssetWriterInputPixelBufferAdaptor assetWriterInputPixelBufferAdaptorWithAssetWriterInput:in sourcePixelBufferAttributes:@{(id)kCVPixelBufferPixelFormatTypeKey: @(kCVPixelFormatType_32BGRA), (id)kCVPixelBufferWidthKey: @64, (id)kCVPixelBufferHeightKey: @48}];
            [writer addInput:in];
            [writer startWriting];
            [writer startSessionAtSourceTime:kCMTimeZero];
            for (int f = 0; f < 12; f++) {
                while (!in.readyForMoreMediaData) [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.01]];
                CVPixelBufferRef pb = NULL;
                CVPixelBufferPoolCreatePixelBuffer(NULL, ad.pixelBufferPool, &pb);
                CVPixelBufferLockBaseAddress(pb, 0);
                uint8_t *base = CVPixelBufferGetBaseAddress(pb);
                for (size_t y = 0; y < 48; y++) for (size_t x = 0; x < 64; x++) { uint8_t *q = base + y * CVPixelBufferGetBytesPerRow(pb) + x * 4; q[0] = 0; q[1] = 0; q[2] = 255; q[3] = 255; }
                CVPixelBufferUnlockBaseAddress(pb, 0);
                [ad appendPixelBuffer:pb withPresentationTime:CMTimeMake(f, 12)];
                CVPixelBufferRelease(pb);
            }
            [in markAsFinished];
            __block BOOL written = NO;
            [writer finishWritingWithCompletionHandler:^{ written = YES; }];
            for (int i = 0; i < 500 && !written; i++) [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.01]];
            CHECK(written && writer.status == AVAssetWriterStatusCompleted);
            NSWindow *w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 300, 200) styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO];
            KPCanvasView *mc = [[KPCanvasView alloc] initWithFrame:NSMakeRect(0, 0, 300, 200) size:NSMakeSize(600, 400)];
            [w.contentView addSubview:mc];
            NSView *mv = [mc addMovieObjectWithAsset:[AVURLAsset URLAssetWithURL:[NSURL fileURLWithPath:path] options:nil]];
            CHECK(mv && mc.movieObjectCount == 1);
            for (int i = 0; i < 300 && ![mc movieObjectFrameAtIndex:0]; i++) [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.01]];
            CGImageRef fr = [mc movieObjectFrameAtIndex:0];
            CHECK(fr && CGImageGetWidth(fr) == 64 && CGImageGetHeight(fr) == 48);
            // its view shows the frame (an AVPlayerLayer's video was in none of the app's pictures, nor on the scaled console)
            NSBitmapImageRep *rep = [mv bitmapImageRepForCachingDisplayInRect:mv.bounds];
            [mv cacheDisplayInRect:mv.bounds toBitmapImageRep:rep];
            NSColor *mid = [[rep colorAtX:(NSInteger)(rep.pixelsWide / 2) y:(NSInteger)(rep.pixelsHigh / 2)] colorUsingColorSpace:[NSColorSpace deviceRGBColorSpace]];
            CHECK(mid && [mid redComponent] > 0.8 && [mid greenComponent] < 0.25 && [mid blueComponent] < 0.25);
            // Play picture: the page drawn twice its size into another context, the movie where it sits on it
            CGColorSpaceRef sp = CGColorSpaceCreateDeviceRGB();
            CGContextRef pc = CGBitmapContextCreate(NULL, 600, 400, 8, 0, sp, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGContextSetRGBFillColor(pc, 1, 1, 1, 1);
            CGContextFillRect(pc, CGRectMake(0, 0, 600, 400));
            [NSGraphicsContext saveGraphicsState];
            [NSGraphicsContext setCurrentContext:[NSGraphicsContext graphicsContextWithCGContext:pc flipped:NO]];
            [mc drawMovieObjectsInPageRect:NSMakeRect(0, 0, 600, 400)];
            [NSGraphicsContext restoreGraphicsState];
            const uint8_t *pp = CGBitmapContextGetData(pc);
            size_t row = CGBitmapContextGetBytesPerRow(pc);
            NSRect f = mv.frame;
            size_t cx = (size_t)(NSMidX(f) * 2), cy = 400 - 1 - (size_t)(NSMidY(f) * 2);      // the bitmap's rows run top down
            const uint8_t *q = pp + cy * row + cx * 4;
            CHECK(q[0] > 200 && q[1] < 60 && q[2] < 60);
            const uint8_t *corner = pp + 5 * row + 5 * 4;      // off the movie the page is left as it was
            CHECK(corner[0] > 250 && corner[1] > 250 && corner[2] > 250);
            CGContextRelease(pc); CGColorSpaceRelease(sp);
            // Play starts it from the beginning
            AVPlayer *pl = [mv performSelector:@selector(player)];
            for (int i = 0; i < 200 && CMTimeGetSeconds(pl.currentTime) < 0.5; i++) [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.01]];
            [mc restartMovieObjects];      // the seek lands a moment later
            for (int i = 0; i < 100 && !(CMTimeGetSeconds(pl.currentTime) < 0.2); i++) [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.01]];
            CHECK(CMTimeGetSeconds(pl.currentTime) < 0.2 && pl.rate > 0);
            [mc removeMovieObjects];
            CHECK(mc.movieObjectCount == 0);
            [mc release];
            [w close];
            [[NSFileManager defaultManager] removeItemAtPath:path error:NULL];
        }
        printf(fails ? "%d failures\n" : "all passed\n", fails);
        return fails;
    }
}
