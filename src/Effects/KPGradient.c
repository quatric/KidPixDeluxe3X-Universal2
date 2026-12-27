#include "KPGradient.h"

static int be16(const uint8_t *p)
{
    return p[0] << 8 | p[1];
}

int KPGradientRead(const uint8_t *data, size_t length, int index, KPGradient *out)
{
    size_t at = 0;
    for (int i = 0; at + 4 <= length; i++) {
        int type = be16(data + at), count = be16(data + at + 2);
        if (at + 4 + (size_t)count * 6 > length) return -1;
        if (i == index) {
            if (count > KPGRADIENT_MAX_STOPS) return -1;
            out->type = type;
            out->stops = count;
            for (int s = 0; s < count; s++) {
                const uint8_t *p = data + at + 4 + (size_t)s * 6;
                out->position[s] = be16(p);
                for (int k = 0; k < 4; k++)
                    out->color[s][k] = p[2 + k];
            }
            return 0;
        }
        at += 4 + (size_t)count * 6;
    }
    return -1;
}

int KPGradientWarp(const KPGradient *g, double f, double positions[KPGRADIENT_MAX_STOPS],
                   int sources[KPGRADIENT_MAX_STOPS])
{
    double up = (1.0 - f) + (1.0 - f);
    int n = 0;
    for (int i = 0; i < g->stops; i++) {
        double p = g->position[i];
        if (p <= 50.0)
            p = p * (f + f);
        else
            p = p * up + ((f + f) - up) * 50.0;
        sources[n] = i;
        if (p > 100.0) {
            positions[n++] = 100.0;
            break;
        }
        positions[n++] = p;
        if (p >= 100.0) break;
    }
    return n;
}
