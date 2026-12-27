#include "RLeaf186.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

static void create(const RGuest70 *g, uint32_t gDlg, uint32_t which, int releaseFirst, RVcall75 vcall, RCall8 op)
{
    uint32_t obj = op(1, 0x5c, 0, 0, 0, 0, 0, 0);
    op(2, obj, 0x80, 1, 0, 0, 0, 0);
    g->wr32(gDlg, obj);
    uint32_t str = op(3, which, 0, 0, 0, 0, 0, 0);
    op(4, g->rd32(gDlg), str, 0, 0, 0, 0, 0);
    if (releaseFirst) op(5, str, 0, 0, 0, 0, 0, 0);
    vcall(g->rd32(gDlg), 0x54, 0, 0, 0, 0, 0);
    if (!releaseFirst) op(5, str, 0, 0, 0, 0, 0, 0);
}

static int update(const RGuest70 *g, uint32_t dlg, double value, RCall8 op, RFixed118 fromX)
{
    int32_t fix = (int32_t)fromX(value);
    op(6, dlg, (uint32_t)(fix * 100 >> 16), 0, 0, 0, 0, 0);
    return rb(g, dlg + 0x54) != 0;
}

int RImportProgressProc(const RGuest70 *g, uint32_t gDlg, int16_t mode, double value, RVcall75 vcall, RCall8 op,
                        RFixed118 fromX)
{
    uint32_t dlg = g->rd32(gDlg);
    if (mode == 1) {
        if (dlg != 0) return update(g, dlg, value, op, fromX);
    } else if (mode == 2) {
        if (dlg != 0) vcall(dlg, 4, 0, 0, 0, 0, 0);
        g->wr32(gDlg, 0);
    } else if (mode == 0) {
        create(g, gDlg, 0, 1, vcall, op);
    }
    return 0;
}

int RExportProgressProc(const RGuest70 *g, uint32_t gDlg, int32_t flag, int32_t mode, double value, uint32_t out,
                        RVcall75 vcall, RCall8 op, RFixed118 fromX)
{
    uint32_t dlg = g->rd32(gDlg);
    if (mode == 1) {
        if (dlg != 0 && flag == 1) return update(g, dlg, value, op, fromX);
    } else if (mode < 2) {
        if (mode == 0 && dlg == 0) create(g, gDlg, 1, 0, vcall, op);
    } else if (mode == 4) {
        if (dlg != 0) vcall(dlg, 4, 0, 0, 0, 0, 0);
        g->wr32(gDlg, 0);
    } else if (mode == 5 && dlg != 0 && out != 0) {
        g->wr32(out, g->rd32(dlg + 0x50));
    }
    return 0;
}
