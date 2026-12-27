#ifndef RSOUNDFILE_H
#define RSOUNDFILE_H
#include <stdint.h>
#include <stddef.h>

/* Sound file chunk helpers of the engine (WAV and AIFF validators). The engine keeps two
   globals for the last file looked at: 0x37a7f0 (channel count) and 0x37a7f2 (set when the
   sample size is not 16 bits). */
typedef struct {
    int16_t channels;
    int16_t notSixteenBit;
} RSoundFileGlobals;

/* FUN_001555b3: finds a four-character chunk id, scanning from offset 12 while offset < length - 3.
   Returns the offset, or 0 when absent. */
uint32_t RSoundFindChunk(const uint8_t *buf, uint32_t length, uint32_t fourcc);

/* FUN_00155af5: validates a WAV file. Returns 0 ok, 9 no 'fmt ' chunk, 0xb unsupported format
   tag (only 1 and 2 are accepted), 10 no 'data' chunk, 4 when the data chunk is larger than the
   rest of the file. Sizes are read with the original's byte order (the bytes are taken as
   big-endian even though RIFF stores them little-endian). */
int RWavValidate(const uint8_t *buf, uint32_t length, RSoundFileGlobals *g);

/* FUN_00156055: validates an AIFF file. Returns 0 ok, 2 no 'COMM', 3 no 'SSND', 4 data
   shorter than frames * channels * bytes per sample. */
int RAiffValidate(const uint8_t *buf, uint32_t length, RSoundFileGlobals *g);

/* FUN_0015618d: size needed to decode a file: for 'FORM' files frames * channels / 2 + 0x100, for
   'RIFF' files from the 'fmt ', 'fact' or 'data' chunk. Returns the status (0, 2 or 9, 10) and
   stores the size in *outSize. */
int RSoundDecodedSize(const uint8_t *buf, uint32_t length, int enabled, uint32_t *outSize, RSoundFileGlobals *g);
#endif
