#ifndef RLEAF28_H
#define RLEAF28_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-eighth batch: try-and-revert setters, defaulted forwards, table walks and small predicates; callees are passed
 * in. */

/* FUN_00214400: when v differs from the short at +0x14 stores it and runs check(obj); a non-zero result restores the
 * old short and returns 0, otherwise 1. */
int RTrySetShort(uint8_t *obj, int16_t v, int (*check)(uint8_t *obj));
/* FUN_00209198: the byte at +0x20 selects call() over the word at +0x1c. */
uint32_t RSelectedOrWord(const uint8_t *obj, uint32_t (*call)(void));
/* FUN_0020f598: forwards (a, b, c, d, 0) to call, taking c from the word at +0x44 when it is zero. */
void RDefaultThirdArg(const uint8_t *obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                      void (*call)(const uint8_t *obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, int z));
/* FUN_00224e60: true when *p is set and the word behind it at +4 is non-zero. */
int RHandleHasWord(const uint32_t *const *p);
/* FUN_00204566: with a non-zero flag runs alt(); otherwise frees a buffer {data, len, cap} when cap and data are set
 * and clears all three. */
typedef struct {
    void *data;
    uint32_t len;
    uint32_t cap;
} RBufRec;
void RFreeBufUnlessAlt(RBufRec *b, int flag, void (*alt)(void));
/* FUN_00244f95: true when check(h) is non-zero and the first word of resolve(h) is 'RGN ' or 'rgnR'. */
int RIsRegionTag(uint32_t h, short (*check)(uint32_t h), const uint32_t *(*resolve)(uint32_t h));
/* FUN_002481d8: counts the selected cells: starting at cell {0, 0} repeats sel(1, cell) (which advances the cell) and
 * increments cell[0]. */
int RCountSelected(char (*sel)(int one, int16_t cell[2]));
/* FUN_0021bac4: walks the short count at +8 of the packed table (entries from +10: word value, byte length at +4, text
   from +5, padded to even): for the first entry with minLen <= length and cmp(name, text, length) == 0 stores its value
   in *out and returns 0; returns 0x29d5 when none. */
int RFindPackedEntry(const uint8_t *table, const uint8_t *name, unsigned minLen, uint32_t *out,
                     int (*cmp)(const uint8_t *name, const uint8_t *text, unsigned len));
/* FUN_001fad2e: runs call() when the byte at +0xf9 is set. */
void RIfByteSet(const uint8_t *obj, void (*call)(void));
/* FUN_00245c96: runs call() when the word at +4 is set. */
void RIfWordSet(const uint8_t *obj, void (*call)(void));
#endif
