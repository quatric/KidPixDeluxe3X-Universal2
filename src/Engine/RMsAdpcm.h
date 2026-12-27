#ifndef RMSADPCM_H
#define RMSADPCM_H
#include <stdint.h>
#include <stddef.h>

/* Microsoft ADPCM block decoder, FUN_00155630. Tables are the ones in the binary:
   coefficient 2 at 0x294f74, coefficient 1 at 0x294f90 (seven entries each) and the delta
   adaptation table at 0x294fc0. Samples are written big endian (the engine keeps its audio in
   Mac byte order). Header fields are read as the original does, including the delta, which the
   original byte-swaps twice and so effectively takes in little-endian order. */
extern const int32_t RMsAdpcmCoef2[7];
extern const int32_t RMsAdpcmCoef1[7];
extern const int32_t RMsAdpcmAdapt[16];

/* `inputBytes` is the input length; it is replaced by the number of output bytes. `blockBytes`
   is the block size (param_5), `samplesPerBlock` (param_6) counts frames per block, `channels`
   is 1 or anything else for stereo. dst receives uint16 values in big endian byte order. */
void RMsAdpcmDecode(const uint8_t *src, uint32_t *inputBytes, uint8_t *dst, int channels, uint32_t blockBytes,
                    uint32_t samplesPerBlock);
#endif
