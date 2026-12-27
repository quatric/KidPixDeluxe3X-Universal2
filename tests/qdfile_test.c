#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../src/QuickDraw/QDFile.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    const char *scratch = getenv("TMPDIR"); // the session's scratch folder when set, else /tmp
    char buf[1024];
    snprintf(buf, sizeof buf, "%s/qdfileXXXXXX", scratch && *scratch ? scratch : "/tmp");
    char *dir = mkdtemp(buf);
    if (!dir) {
        printf("qdfile_test: no temp folder\n");
        return 1;
    }
    int32_t d = QDFSRegisterDir(dir);
    CHECK(d >= 3 && QDFSRegisterDir(dir) == d && QDFSRegisterDir("/nonexistent/x") == 0);
    QDFSSpec s;
    CHECK(QDFSMakeFSSpec(0, d, "a.dat", &s) == QDFileFNFErr && s.parID == d &&
          strcmp(s.name, "a.dat") == 0); // missing: spec filled for creating
    CHECK(QDFSMakeFSSpec(0, 77, "a.dat", &s) == QDFileDirNFErr);
    { // the path bridge: the same spec as from the directory ID, fnfErr for a missing file, paramErr for a relative
      // path
        char full[1200], back[1600];
        QDFSSpec p;
        snprintf(full, sizeof full, "%s/a.dat", dir);
        CHECK(QDFSPathMakeSpec(full, &p) == QDFileFNFErr && strcmp(p.name, "a.dat") == 0);
        { // back to a path: the folder's real path (a temp folder may sit behind a link) and the name
            char real[1100], want[1300];
            CHECK(QDFSSpecPath(&p, back, sizeof back) == QDFileNoErr && realpath(dir, real));
            snprintf(want, sizeof want, "%s/a.dat", real);
            CHECK(strcmp(back, want) == 0);
        }
        CHECK(QDFSPathMakeSpec("a.dat", &p) == QDFileParamErr && QDFSPathMakeSpec(NULL, &p) == QDFileParamErr);
        CHECK(QDFSPathMakeSpec("/nonexistent/x/y", &p) == QDFileDirNFErr);
    }
    CHECK(QDFSpCreate(&s, 0x4b50444d, 0x54455854) == QDFileNoErr && QDFSMakeFSSpec(0, d, "a.dat", &s) == QDFileNoErr);
    CHECK(QDFSpCreate(&s, 0, 0) == QDFileDupFNErr);
    QDFInfo info;
    CHECK(QDFSpGetFInfo(&s, &info) == QDFileNoErr && info.fileCreator == 0x4b50444d && info.fileType == 0x54455854);
    info.fileType = 0x4f544852;
    CHECK(QDFSpSetFInfo(&s, &info) == QDFileNoErr);
    QDFInfo again;
    QDFSpGetFInfo(&s, &again);
    CHECK(again.fileType == 0x4f544852 && again.fileCreator == 0x4b50444d);
    // data fork: write, mark, read back, eofErr on a short read
    int16_t ref;
    CHECK(QDFSpOpenDF(&s, QDFsRdWrPerm, &ref) == QDFileNoErr && ref >= 1);
    int32_t n = 10;
    CHECK(QDFSWrite(ref, &n, "0123456789") == QDFileNoErr && n == 10);
    int32_t pos = -1, eof = -1;
    CHECK(QDGetFPos(ref, &pos) == QDFileNoErr && pos == 10 && QDGetEOF(ref, &eof) == QDFileNoErr && eof == 10);
    CHECK(QDSetFPos(ref, QDFsFromStart, 4) == QDFileNoErr);
    char got[16] = {0};
    n = 3;
    CHECK(QDFSRead(ref, &n, got) == QDFileNoErr && n == 3 && memcmp(got, "456", 3) == 0);
    CHECK(QDSetFPos(ref, QDFsFromMark, 1) == QDFileNoErr && QDGetFPos(ref, &pos) == QDFileNoErr && pos == 8);
    n = 5;
    memset(got, 0, sizeof got);
    CHECK(QDFSRead(ref, &n, got) == QDFileEOFErr && n == 2 && memcmp(got, "89", 2) == 0);
    CHECK(QDSetFPos(ref, QDFsFromLEOF, -2) == QDFileNoErr && QDGetFPos(ref, &pos) == QDFileNoErr && pos == 8);
    CHECK(QDSetFPos(ref, QDFsFromStart, 99) == QDFileEOFErr && QDGetFPos(ref, &pos) == QDFileNoErr &&
          pos == 10); // past the end: at the end
    CHECK(QDSetFPos(ref, QDFsFromStart, -1) == QDFileParamErr);
    CHECK(QDSetEOF(ref, 6) == QDFileNoErr && QDGetEOF(ref, &eof) == QDFileNoErr && eof == 6);
    CHECK(QDFSClose(ref) == QDFileNoErr && QDFSClose(ref) == QDFileRfNumErr);
    n = 1;
    CHECK(QDFSRead(ref, &n, got) == QDFileRfNumErr);
    // rename, delete, open errors
    CHECK(QDFSpRename(&s, "b.dat") == QDFileNoErr && QDFSMakeFSSpec(0, d, "a.dat", &s) == QDFileFNFErr);
    QDFSSpec b;
    CHECK(QDFSMakeFSSpec(0, d, "b.dat", &b) == QDFileNoErr);
    CHECK(QDFSpOpenDF(&s, QDFsRdPerm, &ref) == QDFileFNFErr);
    QDFSSpec c;
    QDFSMakeFSSpec(0, d, "c.dat", &c);
    QDFSpCreate(&c, 0, 0);
    CHECK(QDFSpRename(&b, "c.dat") == QDFileDupFNErr && QDFSpRename(&b, "x/y") == QDFileParamErr);
    CHECK(QDFSpDelete(&b) == QDFileNoErr && QDFSpDelete(&b) == QDFileFNFErr &&
          QDFSpGetFInfo(&b, &info) == QDFileFNFErr);
    // a name with a folder in it, and the directory's own spec
    char sub[1100];
    snprintf(sub, sizeof sub, "%s/sub", dir);
    mkdir(sub, 0755);
    QDFSSpec deep;
    CHECK(QDFSMakeFSSpec(0, d, "sub/f.dat", &deep) == QDFileFNFErr && deep.parID == QDFSRegisterDir(sub) &&
          strcmp(deep.name, "f.dat") == 0);
    QDFSSpec self;
    CHECK(QDFSMakeFSSpec(0, QDFSRegisterDir(sub), "", &self) == QDFileNoErr && self.parID == d &&
          strcmp(self.name, "sub") == 0);
    char path[1536];
    CHECK(QDFSSpecPath(&deep, path, sizeof path) == QDFileNoErr && strstr(path, "/sub/f.dat") != NULL);
    QDFSSpec root;
    CHECK(QDFSMakeFSSpec(0, QDFsRtDirID, "tmp", &root) == QDFileNoErr ||
          QDFSMakeFSSpec(0, QDFsRtDirID, "tmp", &root) == QDFileFNFErr);
    // clean up
    QDFSpDelete(&c);
    rmdir(sub);
    rmdir(dir);
    if (!fails) printf("qdfile_test: ok\n");
    return fails;
}
