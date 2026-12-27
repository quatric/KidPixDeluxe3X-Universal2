#include <math.h>
#include <stdio.h>
#include "../src/Effects/KPVoice.h"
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
    enum { N = 2048 };
    static float s[N];
    int level, bin;
    // a tone on bin 10 (215.3 Hz) at 44100 Hz with amplitude 0.25 (8192 in 16-bit units): the level is 8192 / 16 = 512
    for (int i = 0; i < N; i++)
        s[i] = (float)(0.25 * sin(2 * M_PI * 10 * (22050.0 / 1024) * i / 44100));
    KPVoiceAnalyze(s, N, 44100, 96, &level, &bin);
    CHECK(bin == 10 && level > 480 && level <= 512);
    // the same at 48000 Hz and louder
    for (int i = 0; i < N; i++)
        s[i] = (float)(0.5 * sin(2 * M_PI * 30 * (22050.0 / 1024) * i / 48000));
    KPVoiceAnalyze(s, N, 48000, 96, &level, &bin);
    CHECK(bin == 30 && level > 950 && level <= 1024);
    // silence gives level 0 and no bin
    for (int i = 0; i < N; i++)
        s[i] = 0;
    KPVoiceAnalyze(s, N, 44100, 96, &level, &bin);
    CHECK(level == 0 && bin == -1);
    KPVoiceAnalyze(s, 0, 44100, 96, &level, &bin);
    CHECK(level == 0 && bin == -1);
    printf(fails ? "kpvoice: %d failures\n" : "kpvoice: ok\n", fails);
    return fails != 0;
}
