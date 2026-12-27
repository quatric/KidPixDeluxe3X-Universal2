#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../src/Engine/RStrokeFit.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    RPt line[4] = {{0, 1}, {1, 3}, {2, 5}, {3, 7}};
    double m, b;
    CHECK(RStrokeLineFit(line, 4, &m, &b) == 1 && fabs(m - 2) < 1e-9 && fabs(b - 1) < 1e-9);
    RPt vert[2] = {{2, 0}, {2, 5}};
    CHECK(RStrokeLineFit(vert, 2, &m, &b) == 0);
    /* a straight run keeps one open segment: first point and the latest point */
    RStrokeFit f;
    RStrokeFitInit(&f, 0.5f);
    for (int i = 0; i < 6; i++)
        RStrokeFitAdd(&f, (float)i, (float)i * 2);
    CHECK(f.vertices.count == 2 && f.vertices.p[0].x == 0 && f.vertices.p[1].x == 5 && f.vertices.p[1].y == 10);
    CHECK(f.run.count == 6);
    /* repeating the last point changes nothing */
    RStrokeFitAdd(&f, 5, 10);
    CHECK(f.run.count == 6 && f.vertices.count == 2);
    /* a sharp turn cuts the run at the previous point */
    RStrokeFitAdd(&f, 6, 0);
    CHECK(f.vertices.count == 3);
    CHECK(f.vertices.p[1].x == 5 && f.vertices.p[1].y == 10 && f.vertices.p[2].x == 6 && f.vertices.p[2].y == 0);
    CHECK(f.run.count == 2 && f.run.p[0].x == 5 && f.run.p[1].x == 6);
    RStrokeFitFree(&f);
    printf("rstrokefit ok\n");
    return 0;
}
