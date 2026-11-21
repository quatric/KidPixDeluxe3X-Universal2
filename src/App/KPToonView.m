#import "KPToonView.h"

#import <ImageIO/ImageIO.h>

static void KPPutBE32(NSMutableData *d, uint32_t v) { uint8_t b[4] = {(uint8_t)(v >> 24), (uint8_t)(v >> 16), (uint8_t)(v >> 8), (uint8_t)v}; [d appendBytes:b length:4]; }

NSData *KPToonDataFromSWF(NSData *swfData)
{
    MHKSWF *swf = swfData ? MHKSWFCreate([swfData bytes], [swfData length]) : NULL;
    if (!swf) return nil;
    size_t count = MHKSWFFrameCount(swf);
    double sw, sh, rate = MHKSWFFrameRate(swf);
    MHKSWFSize(swf, &sw, &sh);
    size_t w = (size_t)ceil(sw), h = (size_t)ceil(sh);
    if (!count || w < 1 || h < 1 || w > 4096 || h > 4096) { MHKSWFFree(swf); return nil; }
    size_t out = count;
    if (rate > 0) out = MAX((size_t)1, (size_t)llround((double)count * 12.0 / rate));
    out = MIN(out, (size_t)240);
    NSMutableArray<NSData *> *pngs = [NSMutableArray arrayWithCapacity:out];
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    for (size_t i = 0; i < out; i++) {
        size_t frame = MIN(count - 1, i * count / out);
        CGContextRef g = CGBitmapContextCreate(NULL, w, h, 8, 0, space, (CGBitmapInfo)kCGImageAlphaPremultipliedLast);
        if (!g) { pngs = nil; break; }
        MHKSWFDrawFrame(swf, frame, g, 1);      // the context starts clear: the stage's background stays transparent
        CGImageRef image = CGBitmapContextCreateImage(g);
        CGContextRelease(g);
        NSMutableData *png = [NSMutableData data];
        CGImageDestinationRef dest = image ? CGImageDestinationCreateWithData((CFMutableDataRef)png, CFSTR("public.png"), 1, NULL) : NULL;
        if (dest) { CGImageDestinationAddImage(dest, image, NULL); CGImageDestinationFinalize(dest); CFRelease(dest); }
        if (image) CGImageRelease(image);
        if (![png length]) { pngs = nil; break; }
        [pngs addObject:png];
    }
    CGColorSpaceRelease(space);
    MHKSWFFree(swf);
    if (!pngs) return nil;
    // t3DA: u32 0, box w, box h, frame count, flags, u16 picture w, h, u32 flags, frame offsets; each frame a 52 byte header, then the PNG after its length.
    NSMutableData *d = [NSMutableData data];
    KPPutBE32(d, 0); KPPutBE32(d, (uint32_t)w); KPPutBE32(d, (uint32_t)h); KPPutBE32(d, (uint32_t)out); KPPutBE32(d, 0);
    uint8_t wh[4] = {(uint8_t)(w >> 8), (uint8_t)w, (uint8_t)(h >> 8), (uint8_t)h};
    [d appendBytes:wh length:4];
    KPPutBE32(d, 0);
    size_t table = [d length];
    d.length = table + out * 4;
    for (size_t i = 0; i < out; i++) {
        uint32_t at = (uint32_t)[d length];
        uint8_t be[4] = {(uint8_t)(at >> 24), (uint8_t)(at >> 16), (uint8_t)(at >> 8), (uint8_t)at};
        [d replaceBytesInRange:NSMakeRange(table + i * 4, 4) withBytes:be];
        d.length += 52;
        KPPutBE32(d, (uint32_t)[pngs[i] length]);
        [d appendData:pngs[i]];
    }
    return d;
}

@implementation KPToonView {
    MHKSWF *_swf;
    MHK3DA *_toon;
    size_t _frame;
    NSTimer *_timer;
    double _rate;
}

- (void)reset
{
    [self stop];
    MHKSWFFree(_swf);
    MHK3DAFree(_toon);
    _swf = NULL;
    _toon = NULL;
    _frame = 0;
}

- (void)startTimer
{
    _timer = [[NSTimer scheduledTimerWithTimeInterval:1.0 / MAX(_rate, 1.0) target:self selector:@selector(advance) userInfo:nil repeats:YES] retain];
    [self setNeedsDisplay:YES];
}

- (void)playSWF:(MHKSWF *)swf
{
    [self reset];
    _swf = swf;
    _rate = swf ? MHKSWFFrameRate(swf) : 0;
    if (swf)
        [self startTimer];
}

- (void)play3D:(MHK3DA *)toon framesPerSecond:(double)rate
{
    [self reset];
    _toon = toon;
    _rate = rate;
    if (toon)
        [self startTimer];
}

- (size_t)currentFrame { return _frame; }
- (size_t)frameCount { return _swf ? MHKSWFFrameCount(_swf) : _toon ? MHK3DAFrameCount(_toon) : 0; }

- (void)advance
{
    size_t count = [self frameCount];
    if (!count)
        return;
    _frame = (_frame + 1) % count;
    [self setNeedsDisplay:YES];
}

- (void)stop
{
    [_timer invalidate];
    [_timer release];
    _timer = nil;
}

- (void)drawRect:(NSRect)dirty
{
    CGContextRef context = [[NSGraphicsContext currentContext] CGContext];
    if (_swf) {
        double w, h, r, g, b;
        MHKSWFSize(_swf, &w, &h);
        MHKSWFBackground(_swf, &r, &g, &b);
        CGContextSetRGBFillColor(context, r, g, b, 1);
        CGContextFillRect(context, NSRectToCGRect([self bounds]));
        double scale = MIN([self bounds].size.width / w, [self bounds].size.height / h);
        CGContextSaveGState(context);
        CGContextTranslateCTM(context, ([self bounds].size.width - w * scale) / 2, ([self bounds].size.height - h * scale) / 2);
        MHKSWFDrawFrame(_swf, _frame, context, scale);
        CGContextRestoreGState(context);
    } else if (_toon) {
        CGContextSetRGBFillColor(context, 1, 1, 1, 1);
        CGContextFillRect(context, NSRectToCGRect([self bounds]));
        CGImageRef image = MHK3DACreateImage(_toon, _frame, 0);
        if (image) {
            double w = CGImageGetWidth(image), h = CGImageGetHeight(image);
            double scale = MIN([self bounds].size.width / w, [self bounds].size.height / h);
            CGContextDrawImage(context, CGRectMake(([self bounds].size.width - w * scale) / 2, ([self bounds].size.height - h * scale) / 2, w * scale, h * scale), image);
            CGImageRelease(image);
        }
    }
}

- (void)dealloc
{
    [self reset];
    [super dealloc];
}

@end
