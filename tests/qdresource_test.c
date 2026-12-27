#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/QuickDraw/QDResource.h"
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
    // no file is open, nothing is found
    CHECK(QDCurResFile() == 0 && QDGet1Resource(QD_RES_TYPE('t', 'B', 'M', 'P'), 1) == NULL &&
          QDResError() == QDResNotFound);
    CHECK(QDOpenResFile("/nonexistent/file.MHK") == -1 && QDResError() == QDResFNotFound && QDCurResFile() == 0);
    QDUseResFile(5);
    CHECK(QDResError() == QDBadRefNum);
    QDCloseResFile(5);
    CHECK(QDResError() == QDBadRefNum);
    const char *root = getenv("KP3D_ORIG"); // the original's Resources folder
    if (!root) {
        printf("qdresource_test: skipped the archive checks (no KP3D_ORIG)\n");
        return fails;
    }
    char tp[1024], easel[1024];
    snprintf(tp, sizeof tp, "%s/Data/Tools/Tp.MHK", root);
    snprintf(easel, sizeof easel, "%s/Data/Easel.MHK", root);
    int16_t a = QDOpenResFile(tp);
    if (a < 0) {
        printf("qdresource_test: skipped (%s not found)\n", tp);
        return fails;
    }
    CHECK(a >= 1 && QDCurResFile() == a && QDResError() == QDNoErr);
    // a tSCR of the panel art: 18289 is the 42 byte script of the toons panel's bar
    QDResource *r = QDGet1Resource(QD_RES_TYPE('t', 'S', 'C', 'R'), 18289);
    CHECK(r && QDResourceSize(r) == 42 && QDResourceData(r)[1] == 0x3e && QDHomeResFile(r) == a);
    int32_t id = 0;
    uint32_t type = 0;
    const char *name = NULL;
    QDGetResInfo(r, &id, &type, &name);
    CHECK(id == 18289 && type == QD_RES_TYPE('t', 'S', 'C', 'R') && name != NULL);
    QDReleaseResource(r);
    CHECK(QDGet1Resource(QD_RES_TYPE('t', 'S', 'C', 'R'), 1) == NULL && QDResError() == QDResNotFound);
    CHECK(QDCount1Resources(QD_RES_TYPE('t', 'S', 'C', 'R')) == 380 &&
          QDCount1Resources(QD_RES_TYPE('M', 'B', 'T', 'N')) == 21);
    CHECK(QDCount1Types() >= 3 && QDGet1IndType(0) == 0 && QDGet1IndType(1) != 0 &&
          QDGet1IndType((int16_t)(QDCount1Types() + 1)) == 0);
    // indexed lookups run in id order: MBTN ids 678, 926, 9383, ... 18902
    QDResource *first = QDGet1IndResource(QD_RES_TYPE('M', 'B', 'T', 'N'), 1),
               *last = QDGet1IndResource(QD_RES_TYPE('M', 'B', 'T', 'N'), 21);
    CHECK(first && last);
    QDGetResInfo(first, &id, NULL, NULL);
    CHECK(id == 678);
    QDGetResInfo(last, &id, NULL, NULL);
    CHECK(id == 18902);
    QDReleaseResource(first);
    QDReleaseResource(last);
    CHECK(QDGet1IndResource(QD_RES_TYPE('M', 'B', 'T', 'N'), 22) == NULL &&
          QDGet1IndResource(QD_RES_TYPE('M', 'B', 'T', 'N'), 0) == NULL);
    // a second file: GetResource looks in both (newest first), Get1Resource only in the current one
    int16_t b = QDOpenResFile(easel);
    if (b > 0) {
        CHECK(b != a && QDCurResFile() == b);
        QDResource *m = QDGet1Resource(QD_RES_TYPE('M', 'B', 'T', 'N'), 75);
        CHECK(m && QDResourceSize(m) == 864 && QDHomeResFile(m) == b); // 27 buttons of 32 bytes
        QDReleaseResource(m);
        QDUseResFile(a);
        CHECK(QDGet1Resource(QD_RES_TYPE('M', 'B', 'T', 'N'), 75) == NULL && QDResError() == QDResNotFound);
        QDResource *any = QDGetResource(QD_RES_TYPE('M', 'B', 'T', 'N'), 75);
        CHECK(any && QDHomeResFile(any) == b); // found in the other file
        QDReleaseResource(any);
        QDResource *own = QDGetResource(QD_RES_TYPE('t', 'S', 'C', 'R'), 18289);
        CHECK(own && QDHomeResFile(own) == a);
        QDReleaseResource(own);
        QDCloseResFile(b);
        CHECK(QDCurResFile() == a && QDGetResource(QD_RES_TYPE('M', 'B', 'T', 'N'), 75) == NULL);
    }
    QDCloseResFile(a);
    CHECK(QDCurResFile() == 0 && QDGet1Resource(QD_RES_TYPE('t', 'S', 'C', 'R'), 18289) == NULL);
    if (!fails) printf("qdresource_test: ok\n");
    return fails;
}
