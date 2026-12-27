#include <ImageIO/ImageIO.h>
#include <CoreGraphics/CoreGraphics.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "QDGraphics.h"

struct QDGraphicsImporter {
    CGImageRef image;
    uint32_t codecType;
    bool hasAlpha;
    QDRect dest;
    QDGWorld *world;
};

struct QDGraphicsExporter {
    QDGWorld *world;
    char path[1024];
    uint32_t type;
    uint32_t quality;
};

static uint32_t codecOf(CGImageSourceRef src)
{
    CFStringRef uti = CGImageSourceGetType(src);
    if (!uti) return 0;
    if (CFEqual(uti, CFSTR("public.png"))) return QD_FOURCC('P', 'N', 'G', 'f');
    if (CFEqual(uti, CFSTR("public.jpeg"))) return QD_FOURCC('j', 'p', 'e', 'g');
    if (CFEqual(uti, CFSTR("com.compuserve.gif"))) return QD_FOURCC('G', 'I', 'F', 'f');
    if (CFEqual(uti, CFSTR("public.tiff"))) return QD_FOURCC('T', 'I', 'F', 'F');
    if (CFEqual(uti, CFSTR("com.microsoft.bmp"))) return QD_FOURCC('B', 'M', 'P', 'f');
    return 0;
}

static QDGraphicsImporter *fromSource(CGImageSourceRef src)
{
    if (!src) return NULL;
    CGImageRef image = CGImageSourceGetCount(src) ? CGImageSourceCreateImageAtIndex(src, 0, NULL) : NULL;
    if (!image) {
        CFRelease(src);
        return NULL;
    }
    QDGraphicsImporter *imp = calloc(1, sizeof *imp);
    imp->image = image;
    imp->codecType = codecOf(src);
    CGImageAlphaInfo a = CGImageGetAlphaInfo(image);
    imp->hasAlpha = !(a == kCGImageAlphaNone || a == kCGImageAlphaNoneSkipFirst || a == kCGImageAlphaNoneSkipLast);
    QDSetRect(&imp->dest, 0, 0, (int16_t)CGImageGetWidth(image), (int16_t)CGImageGetHeight(image));
    CFRelease(src);
    return imp;
}

QDGraphicsImporter *QDGraphicsImportOpenData(const void *bytes, size_t length)
{
    if (!bytes || !length) return NULL;
    CFDataRef data = CFDataCreate(NULL, bytes, (CFIndex)length);
    CGImageSourceRef src = CGImageSourceCreateWithData(data, NULL);
    CFRelease(data);
    return fromSource(src);
}

QDGraphicsImporter *QDGraphicsImportOpenFile(const char *path)
{
    if (!path) return NULL;
    CFURLRef url = CFURLCreateFromFileSystemRepresentation(NULL, (const UInt8 *)path, (CFIndex)strlen(path), false);
    CGImageSourceRef src = CGImageSourceCreateWithURL(url, NULL);
    CFRelease(url);
    return fromSource(src);
}

void QDGraphicsImportClose(QDGraphicsImporter *imp)
{
    if (!imp) return;
    CGImageRelease(imp->image);
    free(imp);
}

int QDGraphicsImportGetNaturalBounds(const QDGraphicsImporter *imp, QDRect *bounds)
{
    if (!imp || !bounds) return QDGraphicsParamErr;
    QDSetRect(bounds, 0, 0, (int16_t)CGImageGetWidth(imp->image), (int16_t)CGImageGetHeight(imp->image));
    return QDGraphicsNoErr;
}

int QDGraphicsImportGetImageDescription(const QDGraphicsImporter *imp, QDImageDescription *desc)
{
    if (!imp || !desc) return QDGraphicsParamErr;
    desc->width = (int16_t)CGImageGetWidth(imp->image);
    desc->height = (int16_t)CGImageGetHeight(imp->image);
    desc->depth = imp->hasAlpha ? 32 : 24;
    desc->codecType = imp->codecType;
    desc->hasAlpha = imp->hasAlpha;
    return QDGraphicsNoErr;
}

int QDGraphicsImportSetDestRect(QDGraphicsImporter *imp, const QDRect *rect)
{
    if (!imp || !rect || rect->right <= rect->left || rect->bottom <= rect->top) return QDGraphicsParamErr;
    imp->dest = *rect;
    return QDGraphicsNoErr;
}

int QDGraphicsImportSetGWorld(QDGraphicsImporter *imp, QDGWorld *world)
{
    if (!imp) return QDGraphicsParamErr;
    imp->world = world;
    return QDGraphicsNoErr;
}

int QDGraphicsImportSetMatrix(QDGraphicsImporter *imp, double a, double b, double c, double d, double tx, double ty)
{
    if (!imp || b != 0 || c != 0 || a <= 0 || d <= 0) return QDGraphicsParamErr;
    QDRect r;
    int w = (int)CGImageGetWidth(imp->image), h = (int)CGImageGetHeight(imp->image);
    QDSetRect(&r, (int16_t)(tx + 0.5), (int16_t)(ty + 0.5), (int16_t)(tx + w * a + 0.5), (int16_t)(ty + h * d + 0.5));
    return QDGraphicsImportSetDestRect(imp, &r);
}

static CGContextRef contextFor(QDPixMap *pm)
{
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    int w = pm->bounds.right - pm->bounds.left, h = pm->bounds.bottom - pm->bounds.top;
    CGContextRef c = CGBitmapContextCreate(pm->pixels, (size_t)w, (size_t)h, 8, pm->rowWords * 4, space,
                                           kCGImageAlphaNoneSkipFirst | kCGBitmapByteOrder32Little);
    CGColorSpaceRelease(space);
    return c;
}

int QDGraphicsImportDraw(QDGraphicsImporter *imp)
{
    if (!imp || !imp->world) return QDGraphicsParamErr;
    QDPixMap *pm = QDGetGWorldPixMap(imp->world);
    CGContextRef c = contextFor(pm);
    if (!c) return QDGraphicsIOErr;
    int h = pm->bounds.bottom - pm->bounds.top;
    // QuickDraw's rect has row 0 on top; Core Graphics' user space starts at the bottom of the map
    CGRect r = CGRectMake(imp->dest.left - pm->bounds.left, h - (imp->dest.bottom - pm->bounds.top),
                          imp->dest.right - imp->dest.left, imp->dest.bottom - imp->dest.top);
    CGContextSetInterpolationQuality(c, kCGInterpolationHigh);
    CGContextDrawImage(c, r, imp->image);
    CGContextRelease(c);
    return QDGraphicsNoErr;
}

int QDGraphicsImportGetAsPicture(QDGraphicsImporter *imp, QDPicture **picture)
{
    if (!imp || !picture) return QDGraphicsParamErr;
    QDRect natural;
    QDGraphicsImportGetNaturalBounds(imp, &natural);
    QDGWorld *world = QDNewGWorld(&natural);
    if (!world) return QDGraphicsIOErr;
    QDGWorld *saved = imp->world;
    QDRect savedDest = imp->dest;
    imp->world = world;
    imp->dest = natural;
    QDGraphicsImportDraw(imp);
    imp->world = saved;
    imp->dest = savedDest;
    QDPicture *pic = QDOpenPicture(&natural);
    QDPicCopyBits(pic, QDGetGWorldPixMap(world), &natural, &natural, QDSrcCopy);
    QDClosePicture(pic);
    QDDisposeGWorld(world);
    *picture = pic;
    return QDGraphicsNoErr;
}

QDGraphicsExporter *QDGraphicsExportNew(void)
{
    QDGraphicsExporter *e = calloc(1, sizeof *e);
    e->type = QD_FOURCC('P', 'N', 'G', 'f');
    e->quality = QDCodecMaxQuality * 3 / 4;
    return e;
}

void QDGraphicsExportClose(QDGraphicsExporter *e)
{
    free(e);
}

int QDGraphicsExportSetInputGWorld(QDGraphicsExporter *e, QDGWorld *world)
{
    if (!e || !world) return QDGraphicsParamErr;
    e->world = world;
    return QDGraphicsNoErr;
}

int QDGraphicsExportSetOutputFile(QDGraphicsExporter *e, const char *path)
{
    if (!e || !path || strlen(path) >= sizeof e->path) return QDGraphicsParamErr;
    strcpy(e->path, path);
    return QDGraphicsNoErr;
}

int QDGraphicsExportSetOutputType(QDGraphicsExporter *e, uint32_t type)
{
    if (!e) return QDGraphicsParamErr;
    if (type != QD_FOURCC('P', 'N', 'G', 'f') && type != QD_FOURCC('J', 'P', 'E', 'G') &&
        type != QD_FOURCC('T', 'I', 'F', 'F') && type != QD_FOURCC('B', 'M', 'P', 'f') &&
        type != QD_FOURCC('G', 'I', 'F', 'f'))
        return QDGraphicsParamErr;
    e->type = type;
    return QDGraphicsNoErr;
}

int QDGraphicsExportSetCompressionQuality(QDGraphicsExporter *e, uint32_t quality)
{
    if (!e) return QDGraphicsParamErr;
    e->quality = quality > QDCodecMaxQuality ? QDCodecMaxQuality : quality;
    return QDGraphicsNoErr;
}

int QDGraphicsExportDoExport(QDGraphicsExporter *e, size_t *writtenSize)
{
    if (!e || !e->world || !e->path[0]) return QDGraphicsParamErr;
    QDPixMap *pm = QDGetGWorldPixMap(e->world);
    CGContextRef c = contextFor(pm);
    if (!c) return QDGraphicsIOErr;
    CGImageRef image = CGBitmapContextCreateImage(c);
    CGContextRelease(c);
    if (!image) return QDGraphicsIOErr;
    CFStringRef uti = e->type == QD_FOURCC('J', 'P', 'E', 'G')   ? CFSTR("public.jpeg")
                      : e->type == QD_FOURCC('T', 'I', 'F', 'F') ? CFSTR("public.tiff")
                      : e->type == QD_FOURCC('B', 'M', 'P', 'f') ? CFSTR("com.microsoft.bmp")
                      : e->type == QD_FOURCC('G', 'I', 'F', 'f') ? CFSTR("com.compuserve.gif")
                                                                 : CFSTR("public.png");
    CFURLRef url =
        CFURLCreateFromFileSystemRepresentation(NULL, (const UInt8 *)e->path, (CFIndex)strlen(e->path), false);
    CGImageDestinationRef dest = CGImageDestinationCreateWithURL(url, uti, 1, NULL);
    CFRelease(url);
    int err = QDGraphicsIOErr;
    if (dest) {
        float q = (float)e->quality / (float)QDCodecMaxQuality;
        CFNumberRef quality = CFNumberCreate(NULL, kCFNumberFloatType, &q);
        const void *keys[1] = {kCGImageDestinationLossyCompressionQuality}, *values[1] = {quality};
        CFDictionaryRef options =
            CFDictionaryCreate(NULL, keys, values, 1, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
        CGImageDestinationAddImage(dest, image, options);
        if (CGImageDestinationFinalize(dest)) {
            err = QDGraphicsNoErr;
            struct stat st;
            if (writtenSize) *writtenSize = stat(e->path, &st) == 0 ? (size_t)st.st_size : 0;
        }
        CFRelease(options);
        CFRelease(quality);
        CFRelease(dest);
    }
    CGImageRelease(image);
    return err;
}
