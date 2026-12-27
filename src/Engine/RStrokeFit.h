#ifndef RSTROKEFIT_H
#define RSTROKEFIT_H
#include <stddef.h>

/* The straight-line detector used while a stroke is drawn (FUN_0016e65c): points are collected into
   a working run; a least-squares line is fitted through the run and as soon as one of its points is
   further than the tolerance from that line, the run is cut at the previous point and a new run
   starts. `vertices` holds the cut points that make up the simplified stroke. */
typedef struct {
    float x, y;
} RPt;
typedef struct {
    RPt *p;
    size_t count, capacity;
} RPtList;
typedef struct {
    RPtList vertices;
    RPtList run;
    float tolerance;
} RStrokeFit;

void RStrokeFitInit(RStrokeFit *f, float tolerance);
void RStrokeFitFree(RStrokeFit *f);
void RPtListPush(RPtList *l, RPt p);

/* Least squares line y = slope * x + intercept through the points. Returns 0 when the fit is
   degenerate (all x equal), like the original's division by zero would be. */
int RStrokeLineFit(const RPt *pts, size_t n, double *slope, double *intercept);

/* FUN_0016e65c */
void RStrokeFitAdd(RStrokeFit *f, float x, float y);
#endif
