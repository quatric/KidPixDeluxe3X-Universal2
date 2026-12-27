#include "KPVoice.h"
#include <math.h>

void KPVoiceAnalyze(const float *samples, unsigned count, double sampleRate, int maxBin, int *level, int *bin)
{
    double best = 0;
    int peakBin = -1;
    for (int k = 1; k <= maxBin && count; k++) {
        double w = 2 * M_PI * k * (22050.0 / 1024) / sampleRate, re = 0, im = 0;
        for (unsigned i = 0; i < count; i++) {
            re += samples[i] * cos(w * i);
            im += samples[i] * sin(w * i);
        }
        double mag = sqrt(re * re + im * im);
        if (mag > best) {
            best = mag;
            peakBin = k;
        }
    }
    // a tone of amplitude A (16-bit units) has |X| = A n / 2 over n samples; the engine's window has n = 1024
    double amplitude16 = count ? 2 * best / count * 32768 : 0;
    int peak = (int)floor(amplitude16 / 16);
    *level = peak;
    *bin = peak < 1 ? -1 : peakBin;
}
