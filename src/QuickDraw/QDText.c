#include "QDText.h"
#include <CoreText/CoreText.h>
#include <CoreGraphics/CoreGraphics.h>
#include <math.h>
#include <string.h>

static char gFont[128] = "Helvetica";
static double gSize = 12;

void QDTextFont(const char *name)
{
    strncpy(gFont, name, sizeof gFont - 1);
    gFont[sizeof gFont - 1] = 0;
}
void QDTextSize(double points)
{
    gSize = points;
}
static int gFace = 0;
void QDTextFace(int face)
{
    gFace = face & 7;
}
int QDTextGetFace(void)
{
    return gFace;
}

const char *QDTextGetFont(void)
{
    return gFont;
}
double QDTextGetSize(void)
{
    return gSize;
}

static CTFontRef makeFont(void)
{
    CFStringRef name = CFStringCreateWithCString(NULL, gFont, kCFStringEncodingUTF8);
    CTFontRef font = CTFontCreateWithName(name, gSize, NULL);
    CFRelease(name);
    CTFontSymbolicTraits traits = (gFace & 1 ? kCTFontTraitBold : 0) | (gFace & 2 ? kCTFontTraitItalic : 0);
    if (traits) { // a font with no such variant stays as it is
        CTFontRef styled = CTFontCreateCopyWithSymbolicTraits(font, gSize, NULL, traits, traits);
        if (styled) {
            CFRelease(font);
            font = styled;
        }
    }
    return font;
}

static CFAttributedStringRef attributed(const char *s, CTFontRef font, CGColorRef color)
{
    CFStringRef str = CFStringCreateWithCString(NULL, s, kCFStringEncodingMacRoman);
    CFMutableAttributedStringRef a = CFAttributedStringCreateMutable(NULL, 0);
    CFAttributedStringReplaceString(a, CFRangeMake(0, 0), str);
    CFRange all = CFRangeMake(0, CFAttributedStringGetLength(a));
    CFAttributedStringSetAttribute(a, all, kCTFontAttributeName, font);
    if (color) CFAttributedStringSetAttribute(a, all, kCTForegroundColorAttributeName, color);
    CFRelease(str);
    return a;
}

int16_t QDStringWidth(const char *s)
{
    CTFontRef font = makeFont();
    CFAttributedStringRef a = attributed(s, font, NULL);
    CTLineRef line = CTLineCreateWithAttributedString(a);
    double w = CTLineGetTypographicBounds(line, NULL, NULL, NULL);
    CFRelease(line);
    CFRelease(a);
    CFRelease(font);
    return (int16_t)lround(w);
}

int16_t QDFontAscent(void)
{
    CTFontRef f = makeFont();
    int16_t v = (int16_t)lround(CTFontGetAscent(f));
    CFRelease(f);
    return v;
}
int16_t QDFontDescent(void)
{
    CTFontRef f = makeFont();
    int16_t v = (int16_t)lround(CTFontGetDescent(f));
    CFRelease(f);
    return v;
}

void QDDrawString(QDGrafPort *port, const char *s)
{
    QDPixMap *pm = port->pixMap;
    int w = pm->bounds.right - pm->bounds.left, h = pm->bounds.bottom - pm->bounds.top;
    // Render the text white-on-clear into a scratch bitmap, then lay it onto the map as coverage so the clip
    // region and pen colour are honoured and the pen mode applies per pixel.
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef ctx = CGBitmapContextCreate(NULL, w, h, 8, (size_t)w * 4, space,
                                             kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little);
    CGColorSpaceRelease(space);
    if (!ctx) return;
    CGColorRef white = CGColorCreateGenericRGB(1, 1, 1, 1);
    CTFontRef font = makeFont();
    CFAttributedStringRef a = attributed(s, font, white);
    CTLineRef line = CTLineCreateWithAttributedString(a);
    // Core Graphics has the origin at the bottom left; QuickDraw's at the top left.
    CGContextTranslateCTM(ctx, 0, h);
    CGContextScaleCTM(ctx, 1, -1);
    CGContextSetTextMatrix(ctx, CGAffineTransformMakeScale(1, -1));
    CGContextSetTextPosition(ctx, port->penLoc.h - pm->bounds.left, port->penLoc.v - pm->bounds.top);
    CTLineDraw(line, ctx);
    const uint8_t *cover = CGBitmapContextGetData(ctx);
    size_t rowBytes = CGBitmapContextGetBytesPerRow(ctx);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            uint8_t alpha = cover[y * rowBytes + x * 4 + 3];
            if (alpha < 128) continue;
            int16_t px = (int16_t)(pm->bounds.left + x), py = (int16_t)(pm->bounds.top + y);
            if (port->clip && !QDPtInRgn((QDPoint){py, px}, port->clip)) continue;
            uint32_t *d = QDPixelAddr(pm, px, py);
            switch (port->penMode & 3) {
            case QDSrcCopy:
                *d = port->foreColor;
                break;
            case QDSrcOr:
                *d |= port->foreColor;
                break;
            case QDSrcXor:
                *d ^= port->foreColor;
                break;
            default:
                *d &= ~port->foreColor;
                break;
            }
        }
    double width = CTLineGetTypographicBounds(line, NULL, NULL, NULL);
    port->penLoc.h += (int16_t)lround(width);
    CFRelease(line);
    CFRelease(a);
    CFRelease(font);
    CGColorRelease(white);
    CGContextRelease(ctx);
}
