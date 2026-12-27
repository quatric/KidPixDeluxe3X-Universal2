#include "RStrokeFit.h"
#include "RLeaf.h"
#include <stdlib.h>

void RStrokeFitInit(RStrokeFit *f, float tol)
{
    f->vertices = (RPtList){0, 0, 0};
    f->run = (RPtList){0, 0, 0};
    f->tolerance = tol;
}
void RStrokeFitFree(RStrokeFit *f)
{
    free(f->vertices.p);
    free(f->run.p);
    RStrokeFitInit(f, f->tolerance);
}

void RPtListPush(RPtList *l, RPt p)
{
    if (l->count == l->capacity) {
        size_t cap = l->capacity ? l->capacity * 2 : 8;
        l->p = realloc(l->p, cap * sizeof(RPt));
        l->capacity = cap;
    }
    l->p[l->count++] = p;
}

int RStrokeLineFit(const RPt *pts, size_t n, double *slope, double *intercept)
{
    double sx = 0, sy = 0, sxy = 0, sxx = 0;
    for (size_t i = 0; i < n; i++)
        sx += (double)pts[i].x;
    for (size_t i = 0; i < n; i++)
        sy += (double)pts[i].y;
    for (size_t i = 0; i < n; i++)
        sxy += (double)(pts[i].x * pts[i].y);
    for (size_t i = 0; i < n; i++)
        sxx += (double)(pts[i].x * pts[i].x);
    double dn = (double)n;
    double d = dn * sxx - sx * sx;
    if (d == 0) return 0;
    *intercept = (sxx * sy - sx * sxy) / d;
    *slope = (dn * sxy - sx * sy) / d;
    return 1;
}


void RStrokeFitAdd(RStrokeFit *f, float x, float y)
{
    RPt cur = {x, y};
    if (f->vertices.count < 2) RPtListPush(&f->vertices, cur);
    if (f->run.count < 2) {
        RPtListPush(&f->run, cur);
        return;
    }
    RPt last = f->run.p[f->run.count - 1];
    if (!(last.x != cur.x || last.y != cur.y)) return; /* a repeated point changes nothing */
    RPtListPush(&f->run, cur);
    f->vertices.p[f->vertices.count - 1] = cur;
    double m = 0, b = 0;
    RStrokeLineFit(f->run.p, f->run.count, &m, &b);
    for (size_t i = 0; i < f->run.count; i++) {
        float d = (float)RLineDistance(b, m, f->run.p[i].x, f->run.p[i].y);
        if (f->tolerance < d) {
            RPt secondLast = f->run.p[f->run.count - 2];
            RPt lastPt = f->run.p[f->run.count - 1];
            f->vertices.p[f->vertices.count - 1] = secondLast;
            RPtListPush(&f->vertices, cur);
            f->run.count = 0;
            RPtListPush(&f->run, secondLast);
            RPtListPush(&f->run, lastPt);
            return;
        }
    }
}
