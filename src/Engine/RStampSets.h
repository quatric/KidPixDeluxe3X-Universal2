// The stamp panel's sets (RStampPanel slot 24, `FUN_000e019e`): the stamps come in sets (one per Stamps/*.klb library),
// the panel shows one set at a time (the short at +0xb4) and remembers one selected stamp per set (the shorts from
// +0xb8). Message 0x1f42 changes the set, 'scht' (0x73636874) selects a stamp in the current set, and 0x4910 steps to
// the next stamp of the set; it does nothing at the last one. Nothing here draws or loads pictures.
#ifndef RSTAMPSETS_H
#define RSTAMPSETS_H

#define RSTAMP_MAX_SETS 64

typedef struct {
    int count;                      // the number of sets
    int size[RSTAMP_MAX_SETS];      // the stamps in each set
    int current;                    // the set shown (+0xb4)
    int selection[RSTAMP_MAX_SETS]; // the stamp remembered per set (+0xb8 + set * 2), -1 for none
} RStampSets;

void RStampSetsInit(RStampSets *s);
// Adds a set of `size` stamps; returns its index, or -1 when full.
int RStampSetsAdd(RStampSets *s, int size);
// Message 0x1f42: shows set `set`; returns the stamp remembered for it (-1 for none or when `set` is out of range,
// which changes nothing).
int RStampSetsShow(RStampSets *s, int set);
// 'scht': selects stamp `index` of the current set and returns it (-1 when out of range).
int RStampSetsSelect(RStampSets *s, int index);
// Message 0x4910: the next stamp of the current set; at the last one (or with nothing selected) it stays. Returns the
// selection.
int RStampSetsNext(RStampSets *s);
#endif
