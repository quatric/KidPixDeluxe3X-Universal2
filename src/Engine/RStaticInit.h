#ifndef RSTATICINIT_H
#define RSTATICINIT_H
#include <stdint.h>
#include <stddef.h>

/* Initial values of the engine's global tables. Each of the original's static initialisers is
   `if (phase == 1 && flag == 0xffff) { stores of constants }`; the stores are listed here per
   function. Addresses are the original virtual addresses of the data (0x37xxxx range). */
typedef struct {
    uint32_t address;
    uint8_t width;
    uint32_t value;
} RStaticWrite;
typedef struct {
    uint32_t function;
    int first;
    int count;
} RStaticInit;

extern const RStaticWrite RStaticWrites[];
extern const RStaticInit RStaticInits[];
extern const int RStaticInitCount, RStaticWriteCount;

/* Runs one initialiser into `image`, a byte array covering addresses from `base`. Does nothing
   unless phase == 1 and flag == 0xffff, like the original. Returns the number of stores, or -1 if
   the function is unknown or a store falls outside the image. */
int RStaticInitRun(uint32_t function, int phase, int flag, uint8_t *image, size_t imageSize, uint32_t base);
#endif
