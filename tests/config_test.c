#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Effects/KPConfig.h"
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
    const char *text = "; comment\n[Airbrush]\nbrushID = 1001\nspacing = 0\ndensityBias = 4\n\n"
                       "[CustomBrush6]\nbrushID = 1022\nshadowBias\t= 3\ndensitybias = 0\n// spacing = 9\n\n"
                       "[Easel]\nFile_0 = \"Data/Easel.MHK\"\nsize = 7 // trailing\n";
    KPConfig *c = KPConfigCreateWithText(text);
    CHECK(KPConfigGetInt(c, "Airbrush", "brushID", -1) == 1001 && KPConfigGetInt(c, "airbrush", "BRUSHID", -1) == 1001);
    CHECK(KPConfigGetInt(c, "Airbrush", "spacing", -1) == 0 && KPConfigGetInt(c, "Airbrush", "spatter", 42) == 42);
    CHECK(KPConfigGetInt(c, "CustomBrush6", "shadowBias", -1) == 3);  // a tab before the equals sign
    CHECK(KPConfigGetInt(c, "CustomBrush6", "densityBias", -1) == 0); // matched case-insensitively
    CHECK(KPConfigGetInt(c, "CustomBrush6", "spacing", 5) == 5);      // commented out
    const char *v;
    CHECK(KPConfigGetString(c, "Easel", "File_0", &v) && !strcmp(v, "\"Data/Easel.MHK\""));
    CHECK(KPConfigGetInt(c, "Easel", "File_0", 3) == 3); // not a number
    CHECK(KPConfigGetInt(c, "Easel", "size", 0) == 7);   // the trailing comment is cut
    CHECK(KPConfigHasSection(c, "easel") && !KPConfigHasSection(c, "Nope"));
    KPConfigFree(c);
    // the real file, when given
    const char *path = getenv("KP3D_CFG");
    if (path) {
        KPConfig *real = KPConfigCreateWithFile(path);
        CHECK(real != NULL);
        if (real) {
            CHECK(KPConfigGetInt(real, "Airbrush", "densityBias", -1) == 4 &&
                  KPConfigGetInt(real, "Airbrush", "spatter", -1) == 1);
            CHECK(KPConfigGetInt(real, "RealBrush", "dryOutRate", -1) == 100);
            CHECK(KPConfigGetInt(real, "CustomBrush12", "brushID", -1) == 1055 &&
                  KPConfigGetInt(real, "CustomBrush12", "densityBias", -1) == 5);
            CHECK(KPConfigGetInt(real, "CustomBrush7", "densityBias", -1) == 0); // written "densitybias" in the file
            CHECK(KPConfigHasSection(real, "BrushPads") && KPConfigHasSection(real, "CustomVoiceBrush10"));
            KPConfigFree(real);
        }
    }
    CHECK(KPConfigCreateWithFile("/nonexistent/file") == NULL);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
