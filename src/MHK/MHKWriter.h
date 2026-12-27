// Writer for Mohawk (MHWK/RSRC) archives, the container of the original's saved documents (see
// docs/engine-port-plan.md, "Document format"): resources of any four-character type and 16 bit id in a file the reader
// (MHK.h) opens again. Resources are stored as given; names and compaction are not written.
#ifndef MHKWriter_h
#define MHKWriter_h
#include <stddef.h>
#include <stdint.h>
#include "MHK.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MHKWriter MHKWriter;

MHKWriter *MHKWriterNew(void);
void MHKWriterFree(MHKWriter *writer);
// Adds a resource (the data is copied). Adding the same type and id again replaces it. Returns 0, or -1 for a type of
// 0, no data pointer with a length, or a resource over 128 MB.
int MHKWriterAdd(MHKWriter *writer, uint32_t type, uint16_t resourceID, const void *data, size_t length);
// The archive as bytes (malloc'd, free it), or NULL when it would not fit the format (a directory over 64 KB, about
// 4400 resources) or has no resources.
uint8_t *MHKWriterBuild(const MHKWriter *writer, size_t *length);
// A 'tWAV' resource for mono 16 bit samples: a "Data" chunk (tag, u32 size, then u16 rate, u32 sample count, u8 bits
// 16, u8 channels 1, u16 encoding 0 = PCM, padded to the decoder's 28 byte header) and the samples big endian: what
// `MHKSoundDecode` reads back. malloc'd, free it; NULL for no samples, a rate of 0 or over 65535, or more than 2^28
// samples.
uint8_t *MHKSoundEncode(const int16_t *samples, size_t count, unsigned rate, size_t *length);
// Builds and writes to a file; 0 on success, -1 otherwise.
int MHKWriterSave(const MHKWriter *writer, const char *path);

#ifdef __cplusplus
}
#endif
#endif
