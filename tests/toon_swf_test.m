// A 2D toon converted for the page: every library SWF becomes a t3DA with transparent frames the page's toon code reads.
// Run: tests/toon_swf_test.sh "<Toons folder>"
#import <Cocoa/Cocoa.h>
#include "../src/MHK/MHK.h"
#include "../src/App/KPToonView.h"
int main(int argc, char **argv)
{
    @autoreleasepool {
        NSArray *files = [[NSFileManager defaultManager] contentsOfDirectoryAtPath:@(argv[1]) error:nil];
        int bad = 0, total = 0;
        for (NSString *f in files) {
            if (![f hasSuffix:@".klb"]) continue;
            MHKArchive *a = MHKArchiveOpen([[@(argv[1]) stringByAppendingPathComponent:f] fileSystemRepresentation]);
            uint16_t ids[1024];
            uint32_t n = a ? MHKArchiveResourceIDs(a, MHK_TYPE('t', 'S', 'W', 'F'), ids, 1024) : 0;
            for (uint32_t i = 0; i < n; i++) {
                size_t len = 0;
                const uint8_t *d = MHKArchiveResourceData(a, MHK_TYPE('t', 'S', 'W', 'F'), ids[i], &len);
                NSData *t = KPToonDataFromSWF([NSData dataWithBytes:d length:len]);
                MHK3DA *toon = t ? MHK3DACreate([t bytes], [t length]) : NULL;
                size_t fc = toon ? MHK3DAFrameCount(toon) : 0, w = 0, h = 0;
                BOOL corner = NO, ink = NO;
                if (toon) {
                    MHK3DASize(toon, &w, &h);
                    for (size_t fr = 0; fr < fc && !ink; fr++) {
                        CGImageRef im = MHK3DACreateImage(toon, fr, 0);
                        uint8_t *px = calloc(w * h, 4);
                        CGColorSpaceRef sp = CGColorSpaceCreateDeviceRGB();
                        CGContextRef g = CGBitmapContextCreate(px, w, h, 8, w * 4, sp, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
                        CGContextDrawImage(g, CGRectMake(0, 0, w, h), im);
                        if (fr == 0) corner = px[3] == 0;
                        for (size_t k = 3; k < w * h * 4; k += 4) if (px[k] > 200) { ink = YES; break; }
                        CGContextRelease(g); CGColorSpaceRelease(sp); CGImageRelease(im); free(px);
                    }
                }
                total++;
                if (!toon || !fc || !corner || !ink) { bad++; printf("BAD %s #%u frames=%zu %zux%zu cornerClear=%d ink=%d\n", [f UTF8String], ids[i], fc, w, h, corner, ink); }
                else if (total <= 3 || (total % 40) == 0) printf("ok  %s #%u frames=%zu %zux%zu\n", [f UTF8String], ids[i], fc, w, h);
                MHK3DAFree(toon);
            }
            MHKArchiveClose(a);
        }
        printf("%d toons, %d bad\n", total, bad);
        return bad != 0;
    }
}
