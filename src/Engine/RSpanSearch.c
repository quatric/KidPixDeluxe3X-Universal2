#include "RSpanSearch.h"

static int overlaps(const RSpan *s, const int32_t r[2])
{
    return (r[0] <= s->start && s->start <= r[1]) || (r[0] <= s->end && s->end <= r[1]) ||
           (s->start <= r[0] && r[1] <= s->end);
}

int RSpanSearch(const RSpanRow *rows, int rowCount, const int32_t range[2], int from, int dir, int *outIndex,
                unsigned *outRow, int strict)
{
    (void)strict;
    if (dir == -1) {
        unsigned next = (unsigned)from + 1;
        if (next == (unsigned)rowCount) {
            *outRow = next;
            return 0;
        }
        if ((unsigned)rowCount <= next) return 0;
        const RSpanRow *row = &rows[next];
        *outRow = next;
        float best = 100000.0f;
        int found = 0;
        for (int i = 0; i < row->count; i++) {
            const RSpan *s = &row->spans[i];
            if (!overlaps(s, range)) continue;
            if ((float)s->start < best) {
                *outIndex = i;
                best = (float)s->start;
            }
            found = 1;
        }
        return found;
    }
    if (dir != 1 || from == 0) return 0;
    const RSpanRow *row = &rows[from - 1];
    *outRow = (unsigned)from - 1;
    float best = -1.0f;
    int found = 0;
    for (int i = row->count - 1; i >= 0; i--) {
        const RSpan *s = &row->spans[i];
        if (!overlaps(s, range)) continue;
        if (best < (float)s->end) {
            *outIndex = i;
            best = (float)s->end;
        }
        found = 1;
    }
    return found;
}

static int overlapsSpan(const RSpan *s, const RSpan *r)
{
    return (s->start <= r->start && r->start <= s->end) || (s->start <= r->end && r->end <= s->end) ||
           (r->start <= s->start && s->end <= r->end);
}

int RSpanNeighbour(const RSpanRow *rows, int self, int row, int refIdx, int refRow, int *outIndex, int *outRow,
                   int mode)
{
    const RSpanRow *r = &rows[row];
    const RSpan *ref = &rows[refRow].spans[refIdx];
    int found = 0;
    if (mode == 2) {
        int best = -1;
        for (int i = 0; i < r->count; i++) {
            const RSpan *s = &r->spans[i];
            if (!((s->flags >> 8) & 0xff)) continue;
            if (!overlapsSpan(s, ref)) continue;
            if (s->end < r->spans[self].start) {
                found = 1;
                if (best < s->end) {
                    *outRow = row;
                    *outIndex = i;
                    best = s->end;
                }
            }
        }
    } else if (mode == -2) {
        int best = 1000000;
        for (int i = 0; i < r->count; i++) {
            const RSpan *s = &r->spans[i];
            if (!(s->flags & 0xff) || !(r->spans[self].end < s->start)) continue;
            if (overlapsSpan(s, ref)) {
                found = 1;
                if (s->start < best) {
                    *outRow = row;
                    *outIndex = i;
                    best = s->start;
                }
            }
        }
    }
    return found;
}
