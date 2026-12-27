#ifndef RIMA_H
#define RIMA_H
#include <stdint.h>
#include <stddef.h>

/* 4-bit IMA ADPCM, FUN_00217833 (table build), FUN_002176fe (decode). The step table is the 89
   entry table at 0x296b20 and the index adjustment is the 16-entry table at 0x296be0. */
enum { RImaSteps = 89 };
extern const int16_t RImaStepTable[RImaSteps];
extern const int16_t RImaIndexAdjust[16];

/* FUN_00217833: diff[step * 16 + nibble] for every step and nibble (the original keeps one
   heap table shared by every decoder and counts users in DAT_0037ad40). */
void RImaBuildDiffTable(int32_t diff[RImaSteps * 16]);

typedef struct {
    int16_t predictor;
    uint16_t index;
} RImaState;

/* FUN_002176fe: decodes `count` samples. With `oneNibblePerByte` (param_5 == 1) each byte
   supplies one nibble (high when *highFirst is 0xF0, else low), which is how interleaved
   channels are laid out. Otherwise two nibbles per byte are used, high nibble first when
   *highFirst is 0xF0, and *highFirst carries the position between calls. Samples go to
   dst, advancing dstStrideBytes after each. Returns the number of source bytes consumed. */
size_t RImaDecode(int16_t *dst, int dstStrideBytes, const uint8_t *src, int count, int oneNibblePerByte,
                  uint8_t *highFirst, RImaState *state, const int32_t diff[RImaSteps * 16]);
#endif
