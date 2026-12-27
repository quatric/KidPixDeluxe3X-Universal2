#ifndef RSENDER_H
#define RSENDER_H
#include <stdint.h>

/* The 0x28-byte event record RSender (vtable 0x34bec8, also RPopup) fills before handing it to
   the dispatcher FUN_000d095a. Offsets are the decompiled stack layout. */
typedef struct {
    uint32_t kind;
    uint16_t what;
    uint16_t pad06;
    uint32_t target;     /* +0x08 */
    uint8_t flags[4];    /* +0x0c */
    uint32_t extra;      /* +0x10 */
    uint32_t source;     /* +0x14 sender id (param_1) */
    uint32_t reserved;   /* +0x18 */
    uint32_t value;      /* +0x1c param_3 */
    uint16_t code;       /* +0x20 param_4 */
    uint16_t pad22;      /* +0x22 */
    uint32_t targetCopy; /* +0x24 */
} RSenderEvent;

/* FUN_000d0e78 */
void RSenderBuild(RSenderEvent *e, uint32_t source, uint32_t target, uint32_t value, uint16_t code);
/* FUN_000d0e00: same with an extra word at +0x10 */
void RSenderBuildExtra(RSenderEvent *e, uint32_t source, uint32_t target, uint32_t value, uint16_t code,
                       uint32_t extra);
#endif
