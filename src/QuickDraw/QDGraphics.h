// The graphics importer and exporter shim (QuickTime's GraphicsImport* and GraphicsExport* calls the engine imports,
// see `nm -u`) over ImageIO and Core Graphics, drawing into and reading from the QuickDraw shim's GWorlds. An importer
// takes the bytes or file of a PNG, JPEG, GIF, TIFF or BMP picture, reports its natural bounds and image description
// and draws it scaled into a destination rect of a GWorld (the picture composited over what is there); an exporter
// writes a GWorld as a PNG, JPEG, TIFF, BMP or GIF file.
#ifndef QDGRAPHICS_H
#define QDGRAPHICS_H
#include "QDGWorld.h"
#include "QDPicture.h"

enum { QDGraphicsNoErr = 0, QDGraphicsParamErr = -50, QDGraphicsIOErr = -36, QDGraphicsNoImage = -2014 };
// QuickTime's image type codes ('PNGf', 'jpeg', 'GIFf', 'TIFF', 'BMPf') and the exporter's file types ('PNGf', 'JPEG',
// 'TIFF', 'BMPf', 'GIFf').
#define QD_FOURCC(a, b, c, d) (((uint32_t)(a) << 24) | ((uint32_t)(b) << 16) | ((uint32_t)(c) << 8) | (uint32_t)(d))
enum { QDCodecMaxQuality = 0x3ff }; // the top of the 0...1023 quality scale (codecMaxQuality)

typedef struct QDGraphicsImporter QDGraphicsImporter;
typedef struct {
    int16_t width, height;
    int16_t depth;
    uint32_t codecType;
    bool hasAlpha;
} QDImageDescription;

// OpenADefaultComponent + GraphicsImportSetDataHandle / SetDataReference: NULL when the data is not a picture ImageIO
// knows.
QDGraphicsImporter *QDGraphicsImportOpenData(const void *bytes, size_t length);
QDGraphicsImporter *QDGraphicsImportOpenFile(const char *path);
void QDGraphicsImportClose(QDGraphicsImporter *imp);                                 // CloseComponent
int QDGraphicsImportGetNaturalBounds(const QDGraphicsImporter *imp, QDRect *bounds); // (0, 0, width, height)
int QDGraphicsImportGetImageDescription(const QDGraphicsImporter *imp, QDImageDescription *desc);
int QDGraphicsImportSetDestRect(QDGraphicsImporter *imp, const QDRect *rect); // the default is the natural bounds
// GraphicsImportSetMatrix, for the matrices the engine uses: a scale (a, d) and a translation (tx, ty) of the natural
// bounds, which set the destination rect (rounded to whole pixels). A matrix with rotation or skew (b or c not 0) or a
// scale of 0 or less is paramErr.
int QDGraphicsImportSetMatrix(QDGraphicsImporter *imp, double a, double b, double c, double d, double tx, double ty);
// GraphicsImportGetAsPicture: the picture at its natural size as a QDPicture whose one CopyBits holds the pixels
// (QDKillPicture it).
int QDGraphicsImportGetAsPicture(QDGraphicsImporter *imp, QDPicture **picture);
int QDGraphicsImportSetGWorld(QDGraphicsImporter *imp, QDGWorld *world);
// GraphicsImportDraw: draws the picture into the GWorld's pixel map, scaled to the destination rect (in the map's
// coordinates) and clipped to the map. paramErr without a GWorld.
int QDGraphicsImportDraw(QDGraphicsImporter *imp);

typedef struct QDGraphicsExporter QDGraphicsExporter;
QDGraphicsExporter *QDGraphicsExportNew(void);
void QDGraphicsExportClose(QDGraphicsExporter *exp);
int QDGraphicsExportSetInputGWorld(QDGraphicsExporter *exp, QDGWorld *world);
int QDGraphicsExportSetOutputFile(QDGraphicsExporter *exp, const char *path);
int QDGraphicsExportSetOutputType(QDGraphicsExporter *exp, uint32_t fileType); // default 'PNGf'
int QDGraphicsExportSetCompressionQuality(QDGraphicsExporter *exp,
                                          uint32_t quality); // 0 ... QDCodecMaxQuality, for JPEG
// GraphicsExportDoExport: writes the file; `writtenSize` (may be NULL) gets its size in bytes.
int QDGraphicsExportDoExport(QDGraphicsExporter *exp, size_t *writtenSize);
#endif
