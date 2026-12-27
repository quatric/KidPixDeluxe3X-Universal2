// The Resource Manager shim (step 3 of docs/engine-port-plan.md): the original loads its art, scripts and tables with
// OpenResFile, Get1Resource, GetResource and friends; here the "resource files" are Mohawk archives (the .MHK and .klb
// files) read by src/MHK. Semantics follow the Mac OS Resource Manager: the current resource file, Get1Resource looking
// only in it, GetResource in every open file newest first, indexed lookups from 1 in id order, and ResError holding
// noErr (0), resNotFound (-192) or resFNotFound (-193).
#ifndef QDRESOURCE_H
#define QDRESOURCE_H
#include <stddef.h>
#include <stdint.h>
#include "../MHK/MHK.h"

enum { QDNoErr = 0, QDResNotFound = -192, QDResFNotFound = -193, QDBadRefNum = -194 };
#define QD_RES_MAX_FILES        64
#define QD_RES_TYPE(a, b, c, d) MHK_TYPE(a, b, c, d)

typedef struct QDResource QDResource; // a resource handle: the data stays in the archive until the file is closed

// OpenResFile: opens the archive and makes it the current file; returns its reference number (1 or more), or -1
// (ResError resFNotFound) when the file is missing or is not an archive. The same path opened twice gives two
// references.
int16_t QDOpenResFile(const char *path);
// CloseResFile: closes the file and its resources' data; the current file becomes the newest one still open. Handles of
// its resources must not be used afterwards (QDReleaseResource them first).
void QDCloseResFile(int16_t refNum);
void QDUseResFile(int16_t refNum); // UseResFile (ResError badRefNum for an unknown one)
int16_t QDCurResFile(void);        // 0 when none is open
int16_t QDResError(void);          // the error of the last call that sets one

QDResource *QDGet1Resource(uint32_t type, int32_t id);       // the current file only
QDResource *QDGetResource(uint32_t type, int32_t id);        // every open file, newest first
int16_t QDCount1Resources(uint32_t type);                    // in the current file
QDResource *QDGet1IndResource(uint32_t type, int16_t index); // 1 based, in increasing id order
int16_t QDCount1Types(void);
uint32_t QDGet1IndType(int16_t index);                // 1 based; 0 when out of range
const uint8_t *QDResourceData(const QDResource *res); // LoadResource + deref
size_t QDResourceSize(const QDResource *res);         // GetResourceSizeOnDisk
void QDGetResInfo(const QDResource *res, int32_t *id, uint32_t *type, const char **name); // any out pointer may be NULL
int16_t QDHomeResFile(const QDResource *res);                                             // the file the resource is in
void QDReleaseResource(QDResource *res); // frees the handle (the data is the archive's)
#endif
