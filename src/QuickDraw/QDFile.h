// The File Manager shim (step 3 of docs/engine-port-plan.md) for the FSSpec era calls the engine imports and 64 bit
// macOS no longer has: FSMakeFSSpec, FSpCreate, FSpDelete, FSpRename, FSpGetFInfo and FSpSetFInfo, data fork access
// (FSpOpenDF, FSRead, FSWrite, FSClose, GetFPos, SetFPos, GetEOF, SetEOF). A directory is named by a directory ID: 2 is
// the root of the file system (fsRtDirID) and QDFSRegisterDir hands out IDs for other folders; the volume reference
// number is accepted and ignored. Errors are the Mac OS codes.
#ifndef QDFILE_H
#define QDFILE_H
#include <stdint.h>
#include <stddef.h>

enum {
    QDFileNoErr = 0,
    QDFileIOErr = -36,
    QDFileEOFErr = -39,
    QDFileFNFErr = -43,
    QDFileDupFNErr = -48,
    QDFileRfNumErr = -51,
    QDFilePermErr = -54,
    QDFileDirNFErr = -120,
    QDFileParamErr = -50
};
enum { QDFsRtDirID = 2 };
enum { QDFsRdPerm = 1, QDFsWrPerm = 2, QDFsRdWrPerm = 3 };
enum { QDFsAtMark = 0, QDFsFromStart = 1, QDFsFromLEOF = 2, QDFsFromMark = 3 };

typedef struct {
    int16_t vRefNum;
    int32_t parID;
    char name[64]; // the file's name (a Pascal string in the original; C here)
} QDFSSpec;

typedef struct {
    uint32_t fileType, fileCreator;
    uint16_t flags;
} QDFInfo;

// A folder's directory ID for the IDs QDFSMakeFSSpec takes; the same path always gets the same ID. 0 when the path is
// not a folder.
int32_t QDFSRegisterDir(const char *path);
// FSMakeFSSpec: fills `spec` for `fileName` inside directory `dirID` (an empty name names the directory itself, split
// into its parent and name). Returns noErr when it exists, fnfErr when only the file is missing (the spec is still
// filled in, for FSpCreate), dirNFErr when the directory is not known.
int16_t QDFSMakeFSSpec(int16_t vRefNum, int32_t dirID, const char *fileName, QDFSSpec *spec);
// The FSRef bridge: the engine's FSRef calls (FSPathMakeRef, FSRefMakePath, FSpMakeFSRef) are native on 64 bit macOS,
// so they need no shim; what is left is moving between a path and the FSSpec the older calls take. Same results as
// QDFSMakeFSSpec for an absolute path.
int16_t QDFSPathMakeSpec(const char *path, QDFSSpec *spec);
int16_t QDFSSpecPath(const QDFSSpec *spec, char *out, size_t size);         // the POSIX path of the spec
int16_t QDFSpCreate(const QDFSSpec *spec, uint32_t creator, uint32_t type); // dupFNErr when it exists
int16_t QDFSpDelete(const QDFSSpec *spec);
int16_t QDFSpRename(const QDFSSpec *spec, const char *newName); // dupFNErr when the new name exists
int16_t QDFSpGetFInfo(const QDFSSpec *spec, QDFInfo *info);     // the type and creator kept with the file (0 when none)
int16_t QDFSpSetFInfo(const QDFSSpec *spec, const QDFInfo *info);

int16_t QDFSpOpenDF(const QDFSSpec *spec, int8_t permission, int16_t *refNum); // the data fork
int16_t QDFSClose(int16_t refNum);
// FSRead and FSWrite: `*count` is the bytes wanted and becomes the bytes moved; reading less than asked gives eofErr
// (with the bytes read counted), as on the Mac.
int16_t QDFSRead(int16_t refNum, int32_t *count, void *buffer);
int16_t QDFSWrite(int16_t refNum, int32_t *count, const void *buffer);
int16_t QDGetFPos(int16_t refNum, int32_t *position);
int16_t QDSetFPos(int16_t refNum, int16_t mode, int32_t offset);
int16_t QDGetEOF(int16_t refNum, int32_t *logicalEOF);
int16_t QDSetEOF(int16_t refNum, int32_t logicalEOF);
#endif
