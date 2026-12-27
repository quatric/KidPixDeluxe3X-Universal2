#ifndef RLEAF186_H
#define RLEAF186_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"
#include "RLeaf118.h"

/* Hundred-and-eighty-sixth batch: the two progress dialog procedures (sound import and iMovie export). */

/* FUN_00025383 (import: mode 0 creates, 1 updates, 2 disposes) and FUN_0002549b (export: mode 0 creates when none
 * exists, 1 updates when flag is 1, 4 disposes, 5 reads the dialog word +0x50 into *out): the dialog pointer lives in
 * the word at gDlg. Create: obj = op(1, 0x5c), op(2, obj, 0x80, 1, 0) constructs it, str = op(3, which) the localized
 * title, op(4, obj, str) sets it, slot 0x54 shows it and op(5, str) releases (the title is released after the show in
 * the export form, before it in the import form). Update: pct = fromX(value) * 100 >> 16, op(6, dlg, pct); the result
 * is the byte at dialog + 0x54 (the cancel flag). Dispose: slot 4 then the word is cleared. Anything else returns 0. */
int RImportProgressProc(const RGuest70 *g, uint32_t gDlg, int16_t mode, double value, RVcall75 vcall, RCall8 op,
                        RFixed118 fromX);
int RExportProgressProc(const RGuest70 *g, uint32_t gDlg, int32_t flag, int32_t mode, double value, uint32_t out,
                        RVcall75 vcall, RCall8 op, RFixed118 fromX);
#endif
