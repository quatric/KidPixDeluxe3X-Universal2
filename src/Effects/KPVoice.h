// The engine's reading of the sound input (FUN_001021d6 over the 1024 point FFT of FUN_00100f84 at 22050 Hz): the level
// is the largest bin magnitude |X| / sqrt(1024) / 256 of 16-bit samples and the pitch bin that bin's index (21.53 Hz a
// bin).
#ifndef KPVOICE_H
#define KPVOICE_H
// `samples` are floats in -1...1 at `sampleRate`; the bins 1...maxBin are searched. *level gets the engine's integer
// level (a tone of 16-bit amplitude A gives about A / 16), *bin the bin of the peak, or -1 when the level is 0.
void KPVoiceAnalyze(const float *samples, unsigned count, double sampleRate, int maxBin, int *level, int *bin);
#endif
