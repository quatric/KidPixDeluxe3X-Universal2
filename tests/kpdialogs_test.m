// The original's dialogs of en.lproj/Data/*.MHK come up as views of their own picture's size with their buttons.
#import "../src/App/KPEaselView.h"
static int fails;
#define CHECK(c, m) do { if (!(c)) { printf("FAIL %s\n", m); fails++; } } while (0)
int main(void)
{
    @autoreleasepool {
        [NSApplication sharedApplication];
        const char *res = getenv("KP3D_RESOURCES");
        if (!res) { puts("kpdialogs: skipped (no KP3D_RESOURCES)"); return 0; }
        NSString *root = [NSString stringWithUTF8String:res];
        setenv("KP3D_NOSOUND", "1", 1);
        NSArray *names = @[@"EnterName", @"EnterSnd", @"SlideShow", @"TimerSettings", @"TransSound", @"RDlgLogin", @"RFlattenDlg", @"RPickBgColorDlg", @"RPronounceDlg", @"RABCTextDlg", @"StampEd", @"PickerUndo"];
        for (NSString *n in names) {
            KPEaselView *v = [KPEaselView dialogViewWithResourcesPath:root name:n];
            char m[100]; snprintf(m, sizeof m, "%s loads", [n UTF8String]);
            CHECK(v != nil && v.frame.size.width > 50 && v.frame.size.height > 50, m);
            if (v) printf("%s %.0fx%.0f buttons %lu\n", [n UTF8String], v.frame.size.width, v.frame.size.height, (unsigned long)v.buttonCount);
            if (v && getenv("KP3D_DIALOG_PNG")) {
                NSBitmapImageRep *rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
                [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
                [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithFormat:@"%s/dialog_%@.png", getenv("KP3D_DIALOG_PNG"), n] atomically:YES];
            }
        }
        KPEaselView *e = [KPEaselView dialogViewWithResourcesPath:root name:@"EnterName"];
        CHECK([e rectForMessage:1396].size.width == 83 && [e rectForMessage:1396].origin.x > [e rectForMessage:1395].origin.x, "OK (1396) sits right of Cancel (1395) inside the dialog");
        {   // one title: Kid Pix Deluxe 3X's EnterName also holds "Give your SlideShow a name" (7210, from 53, 40), which starts left of the page's
            // title (7211, from 84, 43): no green lettering there
            NSBitmapImageRep *rep = [e bitmapImageRepForCachingDisplayInRect:e.bounds];
            [e cacheDisplayInRect:e.bounds toBitmapImageRep:rep];
            double k = rep.pixelsWide / e.bounds.size.width;
            int green = 0;
            for (int y = 42; y < 64; y++) for (int x = 54; x < 80; x++) {
                NSColor *c = [[rep colorAtX:(NSInteger)(x * k) y:(NSInteger)(y * k)] colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
                green += c.greenComponent > 0.6 && c.redComponent < 0.5;
            }
            CHECK(green == 0, "EnterName shows the page's title only, not the slide show's over it");
        }
        __block int got = 0;
        e.messageHandler = ^(int msg) { got = msg; };
        [e pressMessage:1396];
        CHECK(got == 1396, "a press sends the message");
        // the controls the app lays over each dialog sit inside its picture and clear of every button
        struct { const char *name; NSRect r[4]; int count; } overlays[] = {
            {"TimerSettings", {{187, 83, 33, 22}}, 1},
            {"TransSound", {{173, 81, 165, 28}, {173, 199, 165, 28}}, 2},
            {"EnterName", {{92, 79, 254, 24}}, 1},
            {"RPickBgColorDlg", {{65, 27, 39, 31}, {64, 65, 306, 73}}, 2},
            {"RPronounceDlg", {{70, 66, 207, 24}, {70, 129, 207, 24}}, 2},
            {"RDlgLogin", {{70, 77, 207, 24}, {69, 144, 198, 200}}, 2},
            {"SlideShow", {{89, 96, 22, 22}, {239, 96, 22, 22}}, 2},
            {"StampEd", {{108, 45, 254, 254}, {423, 38, 30, 30}, {398, 98, 55, 9}, {384, 111, 84, 186}}, 4}};      // Kid Pix Deluxe 3X's boxes
        for (size_t k = 0; k < sizeof overlays / sizeof overlays[0]; k++) {
            KPEaselView *d = [KPEaselView dialogViewWithResourcesPath:root name:[NSString stringWithUTF8String:overlays[k].name]];
            for (int j = 0; j < overlays[k].count && d; j++) {
                NSRect r = overlays[k].r[j];
                char m[120];
                snprintf(m, sizeof m, "%s overlay %d is inside the picture", overlays[k].name, j);
                CHECK(NSContainsRect(d.bounds, r), m);
                for (NSNumber *msg in [d buttonMessages]) {
                    NSRect b = [d rectForMessage:[msg intValue]];
                    snprintf(m, sizeof m, "%s overlay %d clear of button %d", overlays[k].name, j, [msg intValue]);
                    // 3X's Stamp Editor buttons' images start 15 pixels above their pills, so a few transparent rows of them reach the canvas and palette
                    BOOL stampEdEdge = !strcmp(overlays[k].name, "StampEd") && NSIntersectionRect(b, r).size.height <= 5;
                    CHECK(NSIsEmptyRect(b) || !NSIntersectsRect(b, r) || stampEdEdge || (!strcmp(overlays[k].name, "TimerSettings") && [msg intValue] == 1407) || (!strcmp(overlays[k].name, "SlideShow") && ([msg intValue] == 1415 || [msg intValue] == 1416)), m);   // the field sits in the "After" row's own hot area
                }
            }
        }
        CHECK([KPEaselView dialogViewWithResourcesPath:root name:@"NoSuchDialog"] == nil, "no archive, no dialog");
    }
    puts(fails ? "kpdialogs FAILED" : "kpdialogs: all passed");
    return fails != 0;
}
