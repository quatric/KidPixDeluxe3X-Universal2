// The tools that record the pointer's path (the polygon fill and the free cut: RPoly's vertex list, FUN_00141cc8, at
// most 1000 points with a bounding rectangle) as a subclass of RToolBase: the press stores the first vertex, every move
// appends one, and the release hands the path to `commit` (a trail tool, such as the stamp or the letters, uses `step`
// per vertex instead), which is where a concrete tool paints. Painting stays with the host.
#ifndef RPATHTOOL_H
#define RPATHTOOL_H
#include "RToolBase.h"
#include "RToolMgr.h"

#define RPATH_MAX 1000

typedef struct RPathTool {
    RToolBase base; // first
    int count;
    int x[RPATH_MAX], y[RPATH_MAX];
    int left, top, right, bottom;                          // bounding rectangle of the vertices
    void (*commit)(struct RPathTool *tool, void *context); // called at the release with the path complete
    void (*step)(struct RPathTool *tool,
                 void *context); // optional: called after each vertex is added (the press included)
    void *context;
    RTool rtool;
} RPathTool;

void RPathToolInit(RPathTool *tool, void (*commit)(RPathTool *tool, void *context), void *context);
#endif
