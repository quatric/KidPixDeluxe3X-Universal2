// Animation scripts ('tSCR') and sounds ('tWAV') of Kid Pix's Mohawk archives.
#ifndef MHKScript_h
#define MHKScript_h

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16_t cel; // cel number within the cel set, from 1
    int16_t x, y; // where the cel's hot spot goes, from the rectangle's top left
} MHKScriptCel;

enum { MHKScriptCommandCels = 0x10, MHKScriptCommandFrame = 1 };

typedef struct {
    uint8_t op;         // MHKScriptCommandCels, MHKScriptCommandFrame, or another op
    uint8_t wordCount;  // for other ops: the argument words that follow
    uint32_t firstItem; // index into cels (Cels) or args (other ops)
    uint32_t itemCount; // number of cels or argument words
} MHKScriptCommand;

typedef struct {
    uint16_t celSet;
    int16_t left, top, right, bottom;
    MHKScriptCommand *commands;
    uint32_t commandCount;
    MHKScriptCel *cels;
    uint16_t *args;
} MHKScript;

// Parses a 'tSCR' resource: u16 size, u16 cel set, u16 cel count, 4 more u16,
// u16 1, then left, top, right, bottom and one u16; then commands, each a u16
// (op << 8 | n). Op 0x10 places n cels (u16 0x8000 | cel, s16 x, s16 y), op 1
// ends a frame, op 0 ends the script and the others carry n bytes counting
// their own u16. Returns NULL if the data is too short.
MHKScript *MHKScriptCreate(const uint8_t *data, size_t length);
void MHKScriptFree(MHKScript *script);

// Decodes a 'tWAV' resource to signed 16-bit mono samples in host byte order.
// Returns the sample count (0 on failure); the caller frees *samples.
size_t MHKSoundDecode(const uint8_t *data, size_t length, int16_t **samples, unsigned *rate);

#ifdef __cplusplus
}
#endif

#endif
