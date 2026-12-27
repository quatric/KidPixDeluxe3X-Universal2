#ifndef RSPANSEARCH_H
#define RSPANSEARCH_H
#include <stdint.h>

/* One 12-byte span record of a row: [start, end] plus a flag byte. */
typedef struct {
    int32_t start, end;
    int32_t flags;
} RSpan;
typedef struct {
    const RSpan *spans;
    int count;
} RSpanRow;

/* FUN_0016bee6: look in the row after (dir -1) or before (dir 1) row `from`
   for the span overlapping range[0..1] with the smallest start (forward) or
   the largest end (backward).  *outIndex gets the span index, *outRow the
   row index.  Returns 1 when an overlapping span was found.  The `strict`
   flag (param_7) selects between two branches that behave identically in
   the original. */
int RSpanSearch(const RSpanRow *rows, int rowCount, const int32_t range[2], int from, int dir, int *outIndex,
                unsigned *outRow, int strict);

/* FUN_0016baba: in row `row`, pick the span that overlaps the reference span
   rows[refRow].spans[refIdx] and lies wholly before (mode 2, flag byte 1 set,
   largest end) or after (mode -2, flag byte 0 set, smallest start) span
   `self` of the same row.  Writes outIndex and outRow, and returns 1 on a hit. */
int RSpanNeighbour(const RSpanRow *rows, int self, int row, int refIdx, int refRow, int *outIndex, int *outRow,
                   int mode);
#endif
