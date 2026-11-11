#import <Cocoa/Cocoa.h>
#import "../src/App/KPEaselView.h"
#import "../src/App/KPSlideListView.h"

static int fails;
#define CHECK(c, m) do { if (!(c)) { fails++; puts("FAIL " m); } } while (0)

int main(void)
{
    @autoreleasepool {
        [NSApplication sharedApplication];
        const char *res = getenv("KP3D_RESOURCES");
        if (!res) { puts("kpeasel: skipped (no KP3D_RESOURCES)"); return 0; }
        setenv("KP3D_NOSOUND", "1", 1);
        KPEaselView *v = [KPEaselView easelViewWithResourcesPath:[NSString stringWithUTF8String:res]];
        CHECK(v != nil, "easel archive opens");
        CHECK(v.buttonCount == 22, "the buttons of MBTN 75 load (3X has no 300 to 303 or 1463)");
        NSRect d = v.drawingRect;
        CHECK(d.size.width > 700 && d.size.width < 740 && d.size.height > 530 && d.size.height < 560, "drawing area is about 720 x 542");
        CHECK(NSEqualRects([v rectForMessage:224], NSMakeRect(28, 9, 109, 78)) , "Backgrounds oval where the script puts it");
        __block int got = 0;
        v.messageHandler = ^(int m) { got = m; };
        [v pressMessage:222];
        CHECK(got == 222, "a press reaches the handler");
        // drawing renders without trouble
        NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
        [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
        NSColor *c = [rep colorAtX:500 y:300];
        CHECK([c redComponent] > 0.95 && [c greenComponent] > 0.95 && [c blueComponent] > 0.95, "the drawing area is white");
        NSColor *edge = [rep colorAtX:500 y:40];
        CHECK([edge alphaComponent] > 0.9, "the console art covers the window");
        {   // a console button's hover animation starts over at its end (its record's word 11), a tray tool's holds its last frame
            KPEaselView *hv = [KPEaselView easelViewWithResourcesPath:[NSString stringWithUTF8String:res]];
            int n = [hv hoverFrameCountForMessage:222];
            CHECK(n == 4, "the first console button has a four frame hover");
            [hv hoverMessage:222];
            for (int i = 0; i < n; i++) [hv performSelector:@selector(animTick)];
            CHECK([hv hoverFrameForMessage:222] == 0, "after its last frame it is back at its first");
            [hv hoverMessage:0];
        }
        // the slide show console of Picker.MHK
        KPEaselView *ss = [KPEaselView slideShowViewWithResourcesPath:[NSString stringWithUTF8String:res]];
        CHECK(ss != nil && ss.buttonCount == 8, "Picker.MHK's buttons load (3X's eight)");
        CHECK([[ss buttonMessages] containsObject:@1374] && [[ss buttonMessages] containsObject:@1363], "slide show messages");
        // 3X's trash: its pressed script (5006) and rest script (5005) share their rectangle at (757, 574)
        CHECK([ss rectForMessage:1363].origin.y == 574 && [ss rectForMessage:1363].origin.x == 757, "the trash's lifted lid has its own place");
        // a still button with a long pressed script plays it through on a press: the trash's lid (5006, 10 frames in 3X) and the New can (5026, 8)
        CHECK([ss pressAnimationFramesForMessage:1363] == 10 && [ss pressAnimationFramesForMessage:1365] == 8, "the trash and New play their press");
        CHECK([ss pressAnimationFramesForMessage:1370] == 0, "the play button holds its pressed art");
        for (NSNumber *m in @[@1373, @1372, @1371, @1370, @5567, @1365])      // 3X has no Export (300), switches (1530, 1531) or soundtrack (1521, 1522)
            CHECK([[ss buttonMessages] containsObject:m] && !NSEqualRects([ss rectForMessage:m.intValue], NSZeroRect), "the slide show console's button table (Save, Print, Export, transitions, soundtrack...)");
        __block int sgot = 0;
        ss.messageHandler = ^(int m) { sgot = m; };
        [ss pressMessage:1374];
        CHECK(sgot == 1374 && [[ss lastSoundName] isEqualToString:@"5005"] == NO, "a slide show press reaches the handler");
        NSBitmapImageRep *srep = [ss bitmapImageRepForCachingDisplayInRect:ss.bounds];
        [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:srep];
        CHECK([[srep colorAtX:500 y:300] blueComponent] > [[srep colorAtX:500 y:300] redComponent], "the blue screen of the slide show console");
        [ss playArchiveSound:5003];
        CHECK(getenv("KP3D_NOSOUND") || [[ss lastSoundName] isEqualToString:@"5003"], "the console plays its archive's sounds for the slides area and the tube");
        {   // the dome (FUN_0007bc12): the girl, boy and dog stand still until the pointer comes over one, which plays once and stops
            for (int k = 0; k < 3; k++) CHECK(![ss domeFigurePlaying:k] && !NSIsEmptyRect([ss domeFigureRect:k]), "the dome's figures are at rest");
            NSRect girl = [ss domeFigureRect:0];
            [ss pointDomeAt:NSMakePoint(NSMidX(girl), NSMidY(girl))];
            CHECK([ss domeFigurePlaying:0] && ![ss domeFigurePlaying:1], "the pointer over the girl plays her");
            for (int i = 0; i < 100 && [ss domeFigurePlaying:0]; i++) [ss performSelector:@selector(kidTick)];
            CHECK(![ss domeFigurePlaying:0], "she plays her 60 frames once and stops");
            // the slide show's undo guy is PickerUndo.MHK's (5300 at rest, at -21, 391 in 3X), not the dog
            NSRect guy = [ss undoGuyRect];
            CHECK(guy.origin.x == -21 && guy.origin.y == 391 && guy.size.width > 0, "the slide show's undo guy is PickerUndo 5300, at its script's place");
            [ss performSelector:@selector(playUndoGuy)];      // what the release on Undo (302) or Redo (303) does
            CHECK([ss undoGuyPlaying], "an undo plays one of his moves");
        }
        if ([[ss buttonMessages] containsObject:@1530]) {   // the Edit Transitions switch's ON light at rest (not in 3X): dim (5032's last frame) or lit (5031's)
            [ss setMessage:1530 restScript:5032];
            [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:srep];
            CGFloat dim = [[srep colorAtX:327 y:623] greenComponent];
            [ss setMessage:1530 restScript:5031];
            [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:srep];
            CGFloat lit = [[srep colorAtX:327 y:623] greenComponent];
            CHECK(lit > dim + 0.2, "the ON light lights with the switch on");
            [ss setMessage:1530 restScript:5032];
        }
        {   // Advance to Next Slide's radio buttons: one chosen at a time, shown in its chosen art
            KPEaselView *timer = [KPEaselView dialogViewWithResourcesPath:[NSString stringWithUTF8String:res] name:@"TimerSettings"];
            NSArray *ways = @[@1407, @1408, @1409, @1411, @1470];
            CHECK(timer && !NSIsEmptyRect([timer rectForMessage:1470]), "the timer dialog has its five ways to advance");
            NSRect clickRect = [timer rectForMessage:1408];
            NSBitmapImageRep *trep = [timer bitmapImageRepForCachingDisplayInRect:timer.bounds];
            [timer chooseMessage:1407 among:ways];
            [timer cacheDisplayInRect:timer.bounds toBitmapImageRep:trep];
            NSData *before = [[trep TIFFRepresentation] copy];
            [timer chooseMessage:1408 among:ways];
            CHECK([timer isMessageChosen:1408] && ![timer isMessageChosen:1407], "choosing a way unchooses the others");
            [timer cacheDisplayInRect:timer.bounds toBitmapImageRep:trep];
            CHECK(!NSIsEmptyRect(clickRect) && ![before isEqualToData:[trep TIFFRepresentation]], "the chosen way's art changes");
            [before release];
        }
        // the console's slides area: twelve holders four to a row, the chosen one with its Load Picture icon, rows past the third by the arrows
        KPSlideShow *show = [[[KPSlideShow alloc] init] autorelease];
        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        CGContextRef pc = CGBitmapContextCreate(NULL, 160, 120, 8, 0, cs, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
        CGContextSetRGBFillColor(pc, 1, 0, 0, 1);
        CGContextFillRect(pc, CGRectMake(0, 0, 160, 120));
        CGImageRef red = CGBitmapContextCreateImage(pc);
        for (int i = 0; i < 14; i++) [show addPage:red seconds:3];
        KPLightboardView *board = [[[KPLightboardView alloc] initWithConsole:ss slideShow:show] autorelease];
        [ss addSubview:board];
        CHECK(board.rowCount == 4 && board.firstRow == 0, "14 slides and an empty holder take four rows");
        CHECK([board holderAtPoint:NSMakePoint(210, 280)] == 0 && [board holderAtPoint:NSMakePoint(570, 540)] == 11 && [board holderAtPoint:NSMakePoint(140, 200)] == -1, "holders at their places in the art");
        [board chooseHolder:13];
        CHECK(board.firstRow == 1 && board.selectedIndex == 13, "choosing a slide on the fourth row shows that row");
        [board chooseHolder:20];
        CHECK(board.selectedIndex == -1 && board.chosenEmpty == 14, "past the last slide the first empty holder is chosen");
        CHECK(!NSIsEmptyRect([board loadPictureRect]), "the chosen holder shows the Load Picture icon");
        board.firstRow = 9;
        CHECK(board.firstRow == 1, "the rows stop at the last");
        board.firstRow = 0;
        CHECK([board dropIndexForPoint:NSMakePoint(150, 280)] == 0 && [board dropIndexForPoint:NSMakePoint(240, 280)] == 1 && [board dropIndexForPoint:NSMakePoint(600, 560)] == 12, "a dragged slide drops between holders");
        board.selectedIndex = 0;
        NSBitmapImageRep *brep = [ss bitmapImageRepForCachingDisplayInRect:ss.bounds];
        [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:brep];
        NSColor *well = [brep colorAtX:211 y:269];
        CHECK([well redComponent] > 0.9 && [well greenComponent] < 0.2, "a slide's picture fills its holder's well");
        board.firstRow = 1;      // slot 10 is now the 15th holder, empty
        [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:brep];
        CHECK(!([[brep colorAtX:451 y:525] redComponent] > 0.9 && [[brep colorAtX:451 y:525] greenComponent] < 0.2), "an empty holder has no picture");
        CHECK([[brep colorAtX:211 y:525] redComponent] > 0.9, "the rows move up a row");
        // Edit Transitions mode: each slide's transition arrow, page advance bar and audio speaker, none on empty holders
        board.firstRow = 0;
        CHECK(NSIsEmptyRect([board optionRect:KPSlideOptionAdvance forSlide:0]), "no option buttons with the switch off");
        NSColor *barOff = [brep colorAtX:190 y:331];
        [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:brep];
        barOff = [brep colorAtX:190 y:331];
        board.editingTransitions = YES;
        NSRect bar = [board optionRect:KPSlideOptionAdvance forSlide:0], speaker = [board optionRect:KPSlideOptionAudio forSlide:0], arrow = [board optionRect:KPSlideOptionTransition forSlide:0];
        CHECK(NSPointInRect(NSMakePoint(190, 331), bar) && NSPointInRect(NSMakePoint(250, 331), speaker) && NSPointInRect(NSMakePoint(160, 270), arrow), "a slide's three option buttons where the art puts them");
        CHECK(!NSIsEmptyRect([board optionRect:KPSlideOptionAudio forSlide:11]) && NSIsEmptyRect([board optionRect:KPSlideOptionAudio forSlide:14]), "every slide shown has them, an empty holder not");
        CHECK(NSIsEmptyRect([board loadPictureRect]), "no Load Picture icon among the option buttons");
        [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:brep];
        NSColor *barOn = [brep colorAtX:190 y:331], *speakerOn = [brep colorAtX:250 y:331];
        CHECK([barOn redComponent] > 0.8 && [barOn greenComponent] > 0.6 && [barOn blueComponent] < 0.4 && !([barOff blueComponent] < 0.4 && [barOff redComponent] > 0.8), "the yellow page advance bar comes up with the mode");
        CHECK([speakerOn blueComponent] > [speakerOn redComponent] + 0.2, "and the blue audio speaker");
        {   // a slide's own transition shows its picture in the arrow's box; a slide on the show's transition keeps the plain box
            CGContextRef ic = CGBitmapContextCreate(NULL, 29, 26, 8, 0, cs, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
            CGContextSetRGBFillColor(ic, 0, 0, 1, 1);
            CGContextFillRect(ic, CGRectMake(0, 0, 29, 26));
            __block CGImageRef blue = CGBitmapContextCreateImage(ic);
            board.transitionIcon = ^CGImageRef(NSInteger kind) { return kind == 3 ? blue : NULL; };
            [show setTransition:3 atIndex:1];
            [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:brep];
            NSColor *own = [brep colorAtX:273 y:290], *plain = [brep colorAtX:150 y:290];
            CHECK([own blueComponent] > 0.8 && [own redComponent] < 0.2, "slide 2's own transition in its arrow's box");
            CHECK(!([plain blueComponent] > 0.8 && [plain redComponent] < 0.2), "slide 1's box plain");
            [show setTransition:KPSlideShowsTransition atIndex:1];
            board.transitionIcon = nil;
            CGImageRelease(blue);
            CGContextRelease(ic);
        }
        board.editingTransitions = NO;
        CHECK(NSIsEmptyRect([board optionRect:KPSlideOptionAudio forSlide:0]), "the switch off takes them away");
        // the Saved Slide Shows tube: four shows at a time between its arrows, the open one green
        KPSavedShowsTube *tube = [[[KPSavedShowsTube alloc] initWithConsole:ss] autorelease];
        [ss addSubview:tube];
        NSMutableArray *saved = [NSMutableArray array];
        for (int i = 0; i < 6; i++) [saved addObject:[NSString stringWithFormat:@"/tmp/Show %d.ksd", i]];
        tube.paths = saved;
        CHECK(NSEqualPoints([tube rectForItem:0].origin, NSMakePoint(287, 653)) && [tube rectForItem:0].size.width >= 91 && [tube rectForItem:3].origin.x == 593 && NSIsEmptyRect([tube rectForItem:4]), "four shows at a time in the tube's slots");
        CHECK([tube itemAtPoint:NSMakePoint(440, 690)] == 1 && [tube itemAtPoint:NSMakePoint(240, 690)] == -1, "a show under the pointer");
        CHECK(NSPointInRect(NSMakePoint(205, 690), [tube arrowRect:YES]) && NSPointInRect(NSMakePoint(780, 690), [tube arrowRect:NO]), "the arrows at the tube's ends");
        tube.firstItem = 9;
        CHECK(tube.firstItem == 2 && [tube itemAtPoint:NSMakePoint(330, 690)] == 2, "the tube stops at the last four");
        tube.firstItem = 0;
        tube.currentPath = saved[5];
        CHECK(tube.firstItem == 2, "the open show is brought into the tube");
        [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:brep];
        NSColor *open = [brep colorAtX:601 y:690], *rest = [brep colorAtX:300 y:700];
        CHECK([open redComponent] > [open greenComponent] + 0.3, "the open show's cartridge is red (3X)");
        CHECK([rest greenComponent] > [rest redComponent] + 0.2, "the others green");
        [tube roll:1];
        CHECK(tube.rolling, "the tube rolls when it moves a show");
        [ss cacheDisplayInRect:ss.bounds toBitmapImageRep:brep];      // drawn mid-roll without the shows' names
        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.8]];
        CHECK(!tube.rolling, "and stops after its frames");
        tube.paths = @[];
        CHECK(tube.firstItem == 0 && [tube itemAtPoint:NSMakePoint(330, 690)] == -1, "an empty tube");
        CGImageRelease(red);
        CGContextRelease(pc);
        CGColorSpaceRelease(cs);
        // the tool trays of Tp.MHK
        CHECK([v showTrayTable:926 backdrop:18045] == 5, "MBTN 926 (grab tray) has 3X's 5 buttons");
        CHECK(v.trayTable == 926 && [[v trayMessages] containsObject:@22350], "tray messages");
        __block int tray = 0;
        v.trayHandler = ^(int m) { tray = m; };
        [v pressTrayMessage:22351];
        CHECK(tray == 22351 && got == 222, "a tray press reaches the tray handler only");
        CHECK([v rectForMessage:22350].origin.x == 448, "Copy's art (65 pixels left of its script's rectangle) is kept: it sits above Paste, not under Make Sticker");
        CHECK([v showTrayTable:9383 backdrop:18039] == 19, "MBTN 9383 (text tray) has 19 buttons");
        {   // a field's words over its button, gone with the next tray
            NSRect field = NSMakeRect(171, 659, 100, 30);      // 3X's font field
            int (^darkIn)(void) = ^int {
                NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
                [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
                int dark = 0;
                for (int y = (int)NSMinY(field) + 4; y < (int)NSMaxY(field) - 4; y++)
                    for (int x = (int)NSMinX(field) + 4; x < (int)NSMaxX(field) - 4; x++) dark += [[rep colorAtX:x y:y] brightnessComponent] < 0.4;
                return dark;
            };
            int before = darkIn();
            [v setLabel:[[[NSAttributedString alloc] initWithString:@"WWWW" attributes:@{NSFontAttributeName: [NSFont boldSystemFontOfSize:16], NSForegroundColorAttributeName: [NSColor blackColor]}] autorelease] inRect:field forMessage:210];
            int with = darkIn();
            [v showTrayTable:9383 backdrop:18039];
            CHECK(before < 5 && with > 40 && darkIn() < 5, "the font field shows its label, and a new tray clears it");
        }
        {   // the option row: rows of 7 - slot cells, the chosen one's row shown, a press chooses, a new tray clears it
            [v showTrayTables:@[@18000, @18001, @18200] backdrop:0];
            NSMutableArray *images = [NSMutableArray array];
            CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
            for (int k = 0; k < 12; k++) {
                CGContextRef c = CGBitmapContextCreate(NULL, 20, 20, 8, 0, cs, kCGImageAlphaPremultipliedLast);
                CGContextSetRGBFillColor(c, 1, 0, 0, 1);
                CGContextFillRect(c, CGRectMake(0, 0, 20, 20));
                CGImageRef img = CGBitmapContextCreateImage(c);
                [images addObject:(id)img];
                CGImageRelease(img);
                CGContextRelease(c);
            }
            CGColorSpaceRelease(cs);
            __block NSInteger picked = -1;
            v.optionHandler = ^(NSInteger i) { picked = i; };
            [v setOptions:images firstSlot:2 chosen:7];
            CHECK(v.optionCount == 12 && v.optionChosen == 7 && v.optionRow == 1, "five a row from slot 2: the chosen seventh is on the second row");
            CHECK(NSEqualRects([v rectForOption:7], NSMakeRect(434 + 63 * 4, 668, 56, 56)) && NSIsEmptyRect([v rectForOption:0]), "only the shown row's cells have a place, on 3X's red frames (y 668)");
            v.optionRow = 5;
            CHECK(v.optionRow == 2, "the row stops at the last");
            NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
            [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
            NSColor *cell = [rep colorAtX:434 + 63 * 2 + 28 y:688], *empty = [rep colorAtX:434 + 63 * 4 + 28 y:688];
            CHECK(cell.redComponent > 0.9 && cell.greenComponent < 0.2 && !(empty.redComponent > 0.9 && empty.greenComponent < 0.2), "the last row's two pictures are drawn, the cells after them stay empty");
            [v pressOption:1];
            CHECK(picked == 1 && v.optionChosen == 1 && v.optionRow == 0, "a press chooses and calls the handler, its row comes up");
            NSMutableArray *names = [NSMutableArray array];
            for (int k = 0; k < 12; k++) [names addObject:[NSString stringWithFormat:@"Item %d", k]];
            v.optionNames = names;
            CHECK([v.optionName isEqualToString:@"Item 1"], "the name field shows the chosen one's name");
            NSBitmapImageRep *named = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
            [v cacheDisplayInRect:v.bounds toBitmapImageRep:named];
            NSColor *field = [named colorAtX:600 y:745];
            CHECK(field.brightnessComponent < 0.35, "the name field's dark art is drawn under the row");
            [v setOptions:images firstSlot:0 chosen:-1];
            CHECK(v.optionNames == nil && v.optionName == nil, "a new row clears the names");
            NSMutableArray *gaps = [[images mutableCopy] autorelease];
            gaps[0] = [NSNull null];
            [v setOptions:gaps firstSlot:0 chosen:0];
            [v cacheDisplayInRect:v.bounds toBitmapImageRep:named];      // an item with no picture leaves its cell empty
            [v showTrayTable:18300 backdrop:0];
            CHECK(v.optionCount == 0, "a new tray clears the row");
        }
        {   // a size's chosen state: its pressed art (the lit green dot) while chosen, one size at a time
            [v showTrayTables:@[@18400, @18200] backdrop:0];
            NSRect dot = [v rectForMessage:18200];      // the small dot's art (its rectangle reaches over the middle dot's)
            NSBitmapImageRep *(^shot)(void) = ^NSBitmapImageRep * {
                NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
                [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
                return rep;
            };
            NSBitmapImageRep *none = shot();
            [v chooseTrayButton:0 ofTable:18200];
            NSBitmapImageRep *small = shot();
            [v chooseTrayButton:1 ofTable:18200];
            NSBitmapImageRep *middle = shot();
            int lit = 0, back = 0;
            for (int y = (int)NSMinY(dot); y < (int)NSMaxY(dot); y++)
                for (int x = (int)NSMinX(dot); x < (int)NSMaxX(dot); x++) {
                    NSColor *a = [none colorAtX:x y:y], *b = [small colorAtX:x y:y], *c = [middle colorAtX:x y:y];
                    if (b.greenComponent - MAX(b.redComponent, b.blueComponent) < a.greenComponent - MAX(a.redComponent, a.blueComponent) + 0.2) continue;
                    lit++;      // greener with the small size chosen: is it as before once the middle one is?
                    back += fabs(c.greenComponent - a.greenComponent) < 0.02 && fabs(c.redComponent - a.redComponent) < 0.02;
                }
            CHECK(lit > 10 && back == lit, "the chosen size lights up, and only one at a time");
        }
        {   // the pointer over a button plays its record's s[10] script: the oval's bulge (Easel.MHK 1005, 4 frames, silent), the pencil's wiggle (Tp.MHK
            // 18062, 6 frames, with tWAV 18006 at its first frame); a tray press plays its pressed script's sound from 18000 (the pencil's 18061: 18005)
            CHECK([v hoverFrameCountForMessage:222] == 4, "a console oval has its 4-frame hover animation");
            {   // the firehose's hover script has a rectangle of its own (the hose), not its rest script's (the page its spray covers): it wiggles in place
                NSRect hose = [v rectForMessage:266], corner = NSMakeRect(NSMinX(hose), NSMinY(hose), 70, 120);      // 3X: left of the hover script's (908, 328)
                NSBitmapImageRep *a = [v bitmapImageRepForCachingDisplayInRect:corner];
                [v cacheDisplayInRect:corner toBitmapImageRep:a];
                [v hoverMessage:266];
                [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.3]];
                NSBitmapImageRep *b = [v bitmapImageRepForCachingDisplayInRect:corner];
                [v cacheDisplayInRect:corner toBitmapImageRep:b];
                [v hoverMessage:0];
                CHECK([v hoverFrameCountForMessage:266] > 1 && [[a TIFFRepresentation] isEqualToData:[b TIFFRepresentation]], "the firehose's hover stays on the hose, off the page");
            }
            [v showTrayTables:@[@18400, @18200] backdrop:0];
            CHECK([v hoverFrameCountForMessage:18400] == 6, "the pencil has its 6-frame hover animation");
            NSBitmapImageRep *rest = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
            [v cacheDisplayInRect:v.bounds toBitmapImageRep:rest];
            [v hoverMessage:18400];
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.3]];
            NSBitmapImageRep *over = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
            [v cacheDisplayInRect:v.bounds toBitmapImageRep:over];
            NSRect pencil = [v rectForMessage:18400];
            int changed = 0;
            for (int y = (int)NSMinY(pencil); y < (int)NSMaxY(pencil); y++)
                for (int x = (int)NSMinX(pencil); x < (int)NSMaxX(pencil); x++) {
                    NSColor *a = [rest colorAtX:x y:y], *b = [over colorAtX:x y:y];
                    changed += fabs(a.redComponent - b.redComponent) + fabs(a.greenComponent - b.greenComponent) > 0.1;
                }
            CHECK(changed > 20, "the pencil moves while the pointer is over it");
            CHECK(getenv("KP3D_NOSOUND") || [[v lastVoiceName] isEqualToString:@"18006"], "its hover sound plays");
            [v hoverMessage:0];
            [v pressMessage:18400];
            CHECK(getenv("KP3D_NOSOUND") || [[v lastSoundName] isEqualToString:@"18005"], "a tray press plays the pressed script's sound");
            [v replayTrayTurn];
            [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:1.6]];
            NSString *turn = [v lastVoiceName];
            CHECK((getenv("KP3D_NOSOUND") || [(@[@"18004", @"18007", @"18010", @"18013"]) containsObject:turn]), "the tools turning over play their rest scripts' sounds");
        }
        CHECK([v showTrayTable:9384 backdrop:0] == 6 && [[v trayMessages] isEqualToArray:(@[@200, @201, @202, @218, @216, @217])], "MBTN 9384 (the Backgrounds tray): BACK, PROJ, MAPS tabs, Import from Photos, Remove Background, Trash Can");
        { NSUInteger sound = [v showTrayTable:678 backdrop:0]; NSArray *m = [v trayMessages];
          CHECK(sound == 9, "MBTN 678 (the Sounds tray) loads");
          CHECK(v.trayGroup == 1 && [m isEqualToArray:(@[@200, @208, @211, @213])], "it opens on the sounds: the recorder's open button, Delete, Remove, Import, and no tabs");
          v.trayGroup = 2; m = [v trayMessages];
          CHECK([m isEqualToArray:(@[@201, @202, @203, @200, @207])], "the open recorder: Record, Stop, Play, Close, Save");
          v.trayGroup = 3;
          CHECK([[v trayMessages] count] == 0, "no MOVIES panel in 3X");
          [v showTrayTable:9384 backdrop:0];
          CHECK(v.trayGroup == 0 && [[v trayMessages] count] == 6, "another tray shows all its buttons"); }
        CHECK([v showTrayTable:0 backdrop:0] == 0 && v.trayTable == 0 && [[v trayMessages] count] == 0, "the tray clears");
        CHECK(v.buttonCount == 22, "the console buttons stay");
    }
    {
        KPEaselView *v = [KPEaselView easelViewWithResourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]];
        __block int hits = 0;
        v.pictureHandler = ^(NSPoint p) { hits++; };
        NSWindow *w = [[[NSWindow alloc] initWithContentRect:v.frame styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO] autorelease];
        w.contentView = v;
        NSPoint wheel = NSMakePoint(90, 700);      // the colour wheel: no button there, so the picture's handler gets the press
        NSPoint inWindow = [v convertPoint:wheel toView:nil];
        [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:inWindow modifierFlags:0 timestamp:0 windowNumber:w.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1]];
        CHECK(hits == 1, "a press on the colour wheel reaches the picture handler");
        // the Paper Texture Canister: its strip unrolls, a press on a swatch picks that texture and rolls it back
        __block int texture = -1;
        [v toggleTexturePicker:9 chosen:^(int i) { texture = i; }];
        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.6]];
        CHECK(v.texturePickerOpen, "the canister's strip unrolls");
        NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
        [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
        if (getenv("KP3D_STRIP_PNG")) [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithUTF8String:getenv("KP3D_STRIP_PNG")] atomically:YES];
        NSColor *red = [rep colorAtX:468 + 1 y:556 + 33];      // texture 9 is the third cell of the second page: the cell before it is plain, its own frame red
        NSColor *chosen = [rep colorAtX:533 + 1 y:556 + 33];
        CHECK([chosen redComponent] > 0.7 && [chosen greenComponent] < 0.2 && !([red redComponent] > 0.7 && [red greenComponent] < 0.2), "the current texture's cell has the red frame");
        NSPoint cell = [v convertPoint:NSMakePoint(599 + 33, 556 + 33) toView:nil];      // the fourth cell of the page: texture 10
        [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:cell modifierFlags:0 timestamp:0 windowNumber:w.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1]];
        CHECK(texture == 10, "a press on a swatch picks its texture");
        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.6]];
        CHECK(!v.texturePickerOpen, "and the strip rolls back");
        [v toggleTexturePicker:0 chosen:^(int i) { texture = i; }];
        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.6]];
        [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:[v convertPoint:NSMakePoint(880, 612) toView:nil] modifierFlags:0 timestamp:0 windowNumber:w.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1]];
        [v chooseTextureSwatch:-1];
        CHECK(v.texturePickerOpen && texture == 10, "the down arrow turns the page and picks nothing");
        [v mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:inWindow modifierFlags:0 timestamp:0 windowNumber:w.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1]];
        CHECK(hits == 2, "a press off the strip rolls it back and reaches what is under it");
    }
    {   // with the page over the console (as in the app), the strip unrolls over the page: its own view lies above, takes the presses on it and
        // shows the red frame there; and the Flipbook can shows its counter
        KPEaselView *v = [KPEaselView easelViewWithResourcesPath:[NSString stringWithUTF8String:getenv("KP3D_RESOURCES")]];
        NSView *box = [[[NSView alloc] initWithFrame:v.frame] autorelease];
        NSWindow *w = [[[NSWindow alloc] initWithContentRect:v.frame styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO] autorelease];
        w.contentView = box;
        [box addSubview:v];
        NSRect pageRect = v.drawingRect;
        NSBox *page = [[[NSBox alloc] initWithFrame:NSMakeRect(pageRect.origin.x, 768 - NSMaxY(pageRect), pageRect.size.width, pageRect.size.height)] autorelease];
        page.boxType = NSBoxCustom; page.fillColor = [NSColor whiteColor]; page.borderWidth = 0;
        [box addSubview:page];
        __block int texture = -1;
        [v toggleTexturePicker:9 chosen:^(int i) { texture = i; }];
        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.6]];
        NSPoint swatch = NSMakePoint(534 + 33, 768 - (556 + 33));      // the chosen cell, inside the page's rectangle
        CHECK(NSPointInRect(swatch, page.frame) && [[box hitTest:swatch] class] != [NSBox class] && [box hitTest:swatch] != v, "the strip's own view is over the page");
        NSBitmapImageRep *rep = [box bitmapImageRepForCachingDisplayInRect:box.bounds];
        [box cacheDisplayInRect:box.bounds toBitmapImageRep:rep];
        NSColor *chosen = [rep colorAtX:533 + 1 y:556 + 33];
        CHECK([chosen redComponent] > 0.7 && [chosen greenComponent] < 0.2, "the strip is drawn over the page");
        [[box hitTest:NSMakePoint(599 + 33, 768 - (556 + 33))] mouseDown:[NSEvent mouseEventWithType:NSEventTypeLeftMouseDown location:NSMakePoint(599 + 33, 768 - (556 + 33)) modifierFlags:0 timestamp:0 windowNumber:w.windowNumber context:nil eventNumber:0 clickCount:1 pressure:1]];
        CHECK(texture == 10, "a press on a swatch over the page picks its texture");
        [[NSRunLoop currentRunLoop] runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.6]];
        CHECK(!v.texturePickerOpen && [[box subviews] count] == 2, "the strip rolls back and its view goes");
        NSRect can = [v rectForMessage:301];
        CHECK(NSIsEmptyRect(can), "3X has no Flipbook can");
        if (!NSIsEmptyRect(can)) {
        NSRect band = NSMakeRect(can.origin.x + 28, can.origin.y + 70, 38, 26);
        NSBitmapImageRep *(^shot)(void) = ^{ NSBitmapImageRep *r = [v bitmapImageRepForCachingDisplayInRect:band]; [v cacheDisplayInRect:band toBitmapImageRep:r]; return r; };
        NSData *bare = [shot() TIFFRepresentation];
        v.flipbookCounter = @"0 of 3";
        NSData *three = [shot() TIFFRepresentation];
        v.flipbookCounter = @"2 of 3";
        CHECK(![bare isEqualToData:three] && ![three isEqualToData:[shot() TIFFRepresentation]], "the Flipbook can shows its counter");
        }
        __block int wheelOpens = 0;
        v.wheelHoverHandler = ^{ wheelOpens++; };
        NSEvent *(^moveTo)(NSPoint) = ^(NSPoint p) { return [NSEvent mouseEventWithType:NSEventTypeMouseMoved location:[v convertPoint:p toView:nil] modifierFlags:0 timestamp:0 windowNumber:w.windowNumber context:nil eventNumber:0 clickCount:0 pressure:0]; };
        [v mouseMoved:moveTo(NSMakePoint(90, 700))];
        [v mouseMoved:moveTo(NSMakePoint(92, 702))];
        [v mouseMoved:moveTo(NSMakePoint(500, 300))];
        [v mouseMoved:moveTo(NSMakePoint(90, 700))];
        CHECK(wheelOpens == 2, "the pointer coming over the colour wheel opens the picker, once each time");
        v.pageName = @"My Page";
        NSRect plate = NSMakeRect(390, 18, 268, 32);
        NSBitmapImageRep *named = [v bitmapImageRepForCachingDisplayInRect:plate]; [v cacheDisplayInRect:plate toBitmapImageRep:named];
        v.pageName = nil;
        NSBitmapImageRep *unnamed = [v bitmapImageRepForCachingDisplayInRect:plate]; [v cacheDisplayInRect:plate toBitmapImageRep:unnamed];
        CHECK([[named TIFFRepresentation] isEqualToData:[unnamed TIFFRepresentation]], "3X's console has no name plate: the page's name is not drawn at the top");
    }
    puts(fails ? "kpeasel FAILED" : "kpeasel: all passed");
    return fails != 0;
}
