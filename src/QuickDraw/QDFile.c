#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/xattr.h>
#include <unistd.h>
#include "QDFile.h"

#define MAX_DIRS   256
#define MAX_FILES  64
#define FINFO_ATTR "com.kp3d.finfo"

static char *dirs[MAX_DIRS]; // directory ID 3 + index
static int dirCount;
static int fds[MAX_FILES + 1]; // reference numbers 1 ...

static int16_t fromErrno(void)
{
    switch (errno) {
    case ENOENT:
        return QDFileFNFErr;
    case EEXIST:
        return QDFileDupFNErr;
    case EACCES:
    case EPERM:
    case EROFS:
        return QDFilePermErr;
    case ENOTDIR:
        return QDFileDirNFErr;
    case EBADF:
        return QDFileRfNumErr;
    default:
        return QDFileIOErr;
    }
}

int32_t QDFSRegisterDir(const char *path)
{
    struct stat st;
    if (!path || stat(path, &st) != 0 || !S_ISDIR(st.st_mode)) return 0;
    char real[1024];
    if (!realpath(path, real)) return 0;
    for (int i = 0; i < dirCount; i++)
        if (strcmp(dirs[i], real) == 0) return 3 + i;
    if (dirCount >= MAX_DIRS) return 0;
    dirs[dirCount] = strdup(real);
    return 3 + dirCount++;
}

static const char *dirPath(int32_t id)
{
    if (id == QDFsRtDirID) return "/";
    if (id >= 3 && id - 3 < dirCount) return dirs[id - 3];
    return NULL;
}

int16_t QDFSMakeFSSpec(int16_t vRefNum, int32_t dirID, const char *fileName, QDFSSpec *spec)
{
    (void)vRefNum;
    const char *base = dirPath(dirID);
    if (!base || !fileName || !spec) return base ? QDFileParamErr : QDFileDirNFErr;
    char path[1536];
    snprintf(path, sizeof path, "%s%s%s", base, strcmp(base, "/") == 0 || !*fileName ? "" : "/", fileName);
    memset(spec, 0, sizeof *spec);
    spec->vRefNum = vRefNum;
    if (!*fileName) { // the directory itself: its parent and its name
        int32_t parent = 0;
        char *slash = strrchr(path, '/');
        if (slash && slash != path) {
            *slash = 0;
            parent = QDFSRegisterDir(path);
            strncpy(spec->name, slash + 1, 63);
        } else
            parent = QDFsRtDirID;
        spec->parID = parent ? parent : QDFsRtDirID;
        return QDFileNoErr;
    }
    // a name may hold more path (a/b): the spec is for the last part inside its folder
    char *slash = strrchr(path, '/');
    char *leaf = slash + 1;
    if (strlen(leaf) > 63) return QDFileParamErr;
    char folder[1536];
    snprintf(folder, sizeof folder, "%.*s", slash == path ? 1 : (int)(slash - path), path);
    int32_t parent = strcmp(folder, "/") == 0 ? QDFsRtDirID : QDFSRegisterDir(folder);
    if (!parent) return QDFileDirNFErr;
    spec->parID = parent;
    strncpy(spec->name, leaf, 63);
    struct stat st;
    return stat(path, &st) == 0 ? QDFileNoErr : QDFileFNFErr;
}

int16_t QDFSPathMakeSpec(const char *path, QDFSSpec *spec)
{
    if (!path || path[0] != '/' || !spec) return QDFileParamErr;
    return QDFSMakeFSSpec(0, QDFsRtDirID, path + 1, spec);
}

int16_t QDFSSpecPath(const QDFSSpec *spec, char *out, size_t size)
{
    const char *base = dirPath(spec->parID);
    if (!base) return QDFileDirNFErr;
    snprintf(out, size, "%s%s%s", base, strcmp(base, "/") == 0 ? "" : "/", spec->name);
    return QDFileNoErr;
}

int16_t QDFSpCreate(const QDFSSpec *spec, uint32_t creator, uint32_t type)
{
    char path[1536];
    int16_t e = QDFSSpecPath(spec, path, sizeof path);
    if (e) return e;
    int fd = open(path, O_CREAT | O_EXCL | O_WRONLY, 0644);
    if (fd < 0) return fromErrno();
    close(fd);
    QDFInfo info = {type, creator, 0};
    return creator || type ? QDFSpSetFInfo(spec, &info) : QDFileNoErr;
}

int16_t QDFSpDelete(const QDFSSpec *spec)
{
    char path[1536];
    int16_t e = QDFSSpecPath(spec, path, sizeof path);
    return e ? e : (unlink(path) == 0 ? QDFileNoErr : fromErrno());
}

int16_t QDFSpRename(const QDFSSpec *spec, const char *newName)
{
    char from[1536], to[1536];
    int16_t e = QDFSSpecPath(spec, from, sizeof from);
    if (e) return e;
    QDFSSpec target = *spec;
    if (!newName || strlen(newName) > 63 || strchr(newName, '/')) return QDFileParamErr;
    strncpy(target.name, newName, 63);
    QDFSSpecPath(&target, to, sizeof to);
    struct stat st;
    if (stat(from, &st) != 0) return QDFileFNFErr;
    if (stat(to, &st) == 0) return QDFileDupFNErr;
    return rename(from, to) == 0 ? QDFileNoErr : fromErrno();
}

int16_t QDFSpGetFInfo(const QDFSSpec *spec, QDFInfo *info)
{
    char path[1536];
    int16_t e = QDFSSpecPath(spec, path, sizeof path);
    if (e) return e;
    struct stat st;
    if (stat(path, &st) != 0) return QDFileFNFErr;
    memset(info, 0, sizeof *info);
    uint32_t raw[3];
    if (getxattr(path, FINFO_ATTR, raw, sizeof raw, 0, 0) == (ssize_t)sizeof raw) {
        info->fileType = raw[0];
        info->fileCreator = raw[1];
        info->flags = (uint16_t)raw[2];
    }
    return QDFileNoErr;
}

int16_t QDFSpSetFInfo(const QDFSSpec *spec, const QDFInfo *info)
{
    char path[1536];
    int16_t e = QDFSSpecPath(spec, path, sizeof path);
    if (e) return e;
    struct stat st;
    if (stat(path, &st) != 0) return QDFileFNFErr;
    uint32_t raw[3] = {info->fileType, info->fileCreator, info->flags};
    return setxattr(path, FINFO_ATTR, raw, sizeof raw, 0, 0) == 0 ? QDFileNoErr : fromErrno();
}

static int fdOf(int16_t ref)
{
    return ref >= 1 && ref <= MAX_FILES && fds[ref] > 0 ? fds[ref] : -1;
}

int16_t QDFSpOpenDF(const QDFSSpec *spec, int8_t permission, int16_t *refNum)
{
    char path[1536];
    int16_t e = QDFSSpecPath(spec, path, sizeof path);
    if (e) return e;
    int flags = permission == QDFsRdPerm ? O_RDONLY : permission == QDFsWrPerm ? O_WRONLY : O_RDWR;
    int16_t ref = 1;
    while (ref <= MAX_FILES && fds[ref])
        ref++;
    if (ref > MAX_FILES) return QDFileIOErr;
    int fd = open(path, flags);
    if (fd < 0) return fromErrno();
    fds[ref] = fd;
    *refNum = ref;
    return QDFileNoErr;
}

int16_t QDFSClose(int16_t ref)
{
    int fd = fdOf(ref);
    if (fd < 0) return QDFileRfNumErr;
    close(fd);
    fds[ref] = 0;
    return QDFileNoErr;
}

int16_t QDFSRead(int16_t ref, int32_t *count, void *buffer)
{
    int fd = fdOf(ref);
    if (fd < 0) return QDFileRfNumErr;
    int32_t want = *count, got = 0;
    while (got < want) {
        ssize_t n = read(fd, (char *)buffer + got, (size_t)(want - got));
        if (n < 0) {
            *count = got;
            return fromErrno();
        }
        if (n == 0) break;
        got += (int32_t)n;
    }
    *count = got;
    return got < want ? QDFileEOFErr : QDFileNoErr;
}

int16_t QDFSWrite(int16_t ref, int32_t *count, const void *buffer)
{
    int fd = fdOf(ref);
    if (fd < 0) return QDFileRfNumErr;
    int32_t put = 0;
    while (put < *count) {
        ssize_t n = write(fd, (const char *)buffer + put, (size_t)(*count - put));
        if (n <= 0) {
            *count = put;
            return fromErrno();
        }
        put += (int32_t)n;
    }
    return QDFileNoErr;
}

int16_t QDGetFPos(int16_t ref, int32_t *position)
{
    int fd = fdOf(ref);
    if (fd < 0) return QDFileRfNumErr;
    off_t p = lseek(fd, 0, SEEK_CUR);
    if (p < 0) return fromErrno();
    *position = (int32_t)p;
    return QDFileNoErr;
}

int16_t QDSetFPos(int16_t ref, int16_t mode, int32_t offset)
{
    int fd = fdOf(ref);
    if (fd < 0) return QDFileRfNumErr;
    int whence = mode == QDFsFromStart ? SEEK_SET : mode == QDFsFromLEOF ? SEEK_END : SEEK_CUR;
    if (mode == QDFsAtMark)
        offset = 0;
    else if (mode != QDFsFromStart && mode != QDFsFromLEOF && mode != QDFsFromMark)
        return QDFileParamErr;
    if (mode == QDFsFromStart && offset < 0) return QDFileParamErr;
    struct stat st;
    fstat(fd, &st);
    off_t target = mode == QDFsFromStart  ? offset
                   : mode == QDFsFromLEOF ? st.st_size + offset
                                          : lseek(fd, 0, SEEK_CUR) + offset;
    if (target < 0) return QDFileParamErr;
    if (target > st.st_size) {
        lseek(fd, st.st_size, SEEK_SET);
        return QDFileEOFErr;
    } // beyond the end: positioned at it, as on the Mac
    return lseek(fd, offset, whence) < 0 ? fromErrno() : QDFileNoErr;
}

int16_t QDGetEOF(int16_t ref, int32_t *eof)
{
    int fd = fdOf(ref);
    struct stat st;
    if (fd < 0) return QDFileRfNumErr;
    if (fstat(fd, &st) != 0) return fromErrno();
    *eof = (int32_t)st.st_size;
    return QDFileNoErr;
}

int16_t QDSetEOF(int16_t ref, int32_t eof)
{
    int fd = fdOf(ref);
    if (fd < 0) return QDFileRfNumErr;
    return ftruncate(fd, eof) == 0 ? QDFileNoErr : fromErrno();
}
