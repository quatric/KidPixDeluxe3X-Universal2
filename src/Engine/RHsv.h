#ifndef RHSV_H
#define RHSV_H
#include <stdint.h>

/* The engine's integer colour space conversions (used by the colour pickers and tools).
   Hue is 0..359 degrees, saturation and value 0..255. */

/* FUN_00122adb: HSV to RGB. Returns 0, or -1 (and writes nothing) when the hue is outside
   0..359 so that its sector is not 0..5. */
int RHsvToRgb(int16_t hue, int16_t saturation, int16_t value, uint8_t *r, uint8_t *g, uint8_t *b);

/* FUN_00122c82: RGB to HSV; the hue is 0 for grays. */
void RRgbToHsv(uint8_t r, uint8_t g, uint8_t b, int16_t *hue, int16_t *saturation, uint16_t *value);

/* FUN_0012677e (11 tool classes): the rainbow pen. After more than ten strokes the current colour
   is turned into HSV, its hue is advanced by two degrees (mod 360) at full saturation and value,
   and the counter restarts. Returns the colour to draw with. */
typedef struct {
    uint8_t r, g, b;
    uint32_t counter;
} RRainbowPen;
void RRainbowStep(RRainbowPen *pen, uint8_t *r, uint8_t *g, uint8_t *b);
#endif
