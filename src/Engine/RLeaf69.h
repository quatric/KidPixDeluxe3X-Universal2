#ifndef RLEAF69_H
#define RLEAF69_H
#include <stdint.h>
#include <stddef.h>

/* Sixty-ninth batch: hand-ported event-record builder with its sender table, field initialisers and small setters;
 * callees are passed in and guest fields use memcpy at the original offsets. */

/* The zeroed 0x28 byte event record behind FUN_000e3df4, FUN_000e3e84, FUN_000e3f14, FUN_000e3fa4 and FUN_000cd130:
 * word 0 is 0, the short at +4 is 0xffff, the words at +8 and +0x24 carry code and every other field is 0. */
void RBuildCodeRecord(uint8_t rec[0x28], uint32_t code);
/* Sender rows: address, code, owner field offset (0 = the object itself) and vtable slot the record goes through
 * (FUN_000e3df4 f3, FUN_000e3e84 f2, FUN_000e3f14 f1, FUN_000e3fa4 f0 at slot 0x70; FUN_000cd130 dfa through the field
 * at +0x4c slot 0x38). */
typedef struct {
    uint32_t address, code, field, slot;
} RCodeSender2;
extern const RCodeSender2 kRCodeSenders2[];
extern const unsigned kRCodeSender2Count;
/* FUN_0002c470: the code 0x5b1, minus one when flag is 0. */
uint32_t RCodeFromFlag(int16_t flag);
/* FUN_00040a6c: the short at +0x58 becomes whether the low short of the word at +0x54 is non-zero, the short at +0x56
 * is cleared and call() runs. */
void RFlagFromWordCall(uint8_t *obj, void (*call)(void));
/* FUN_00081f4a: the pt shorts go to the shorts at +0x6c and +0x6e, then call() runs. */
void RStorePointCall(uint8_t *obj, const int16_t pt[2], void (*call)(void));
/* FUN_0008b368: the two words at pt go to +0x1ac and +0x1b0, then call(word +0x198, +0x1ac as the pair, short at
 * +0x50). */
void RStorePairCall(uint8_t *obj, const uint32_t pt[2],
                    void (*call)(const uint8_t *obj, uint32_t w, const uint8_t *pair, int16_t s));
/* FUN_00136818: pt is packed (low short v, high short h): call(v, h, extra) runs, then the shorts at +0x20 and +0x22
 * take v and h. */
void RStorePackedCall(uint8_t *obj, uint32_t pt, uint32_t extra, void (*call)(int v, int h, uint32_t extra));
/* FUN_0019b50e: record {a, b, 64-bit c at +8, words at +0x10, +0x14, +0x18, +0x20, +0x24 zeroed}, then init(rec +
 * 0x28). */
void RInitRecordAbc(uint8_t *rec, uint32_t a, uint32_t b, uint64_t c, void (*init)(uint8_t *f));
/* FUN_001844e2: stores make(obj, 0x59e, a) at +0x7c. */
void RStoreMadeWord(uint8_t *obj, uint32_t a, uint32_t (*make)(uint8_t *obj, int code, uint32_t a));
/* FUN_00072162: the word at table + idx * 4 where table is the word at +0x50, read through rd. */
uint32_t RTableWord(const uint8_t *obj, uint32_t idx, uint32_t (*rd)(uint32_t addr));
/* FUN_001835b6: stores v byte swapped as a short at dst + 0x28. */
void RStoreSwapped16(uint8_t *dst, uint16_t v);
#endif
