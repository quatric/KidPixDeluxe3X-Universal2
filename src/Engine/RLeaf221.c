#include "RLeaf221.h"

void RParserEndElement(const RGuest70 *g, uint32_t analyzer, uint32_t elementName, uint32_t namespaceURI,
                       uint32_t qualifiedName, uint32_t scratch, const RParserEndOps *ops)
{
    uint32_t handler = ops->getHandler(analyzer, 0, 0, 0, 0, 0, 0, 0);
    uint32_t q = scratch + 8, n = scratch + 4, e = scratch;
    ops->makeString(q, qualifiedName != 0 ? ops->utf8(qualifiedName, 0, 0, 0, 0, 0, 0, 0) : 0, 0, 0, 0, 0, 0, 0);
    ops->makeString(n, namespaceURI != 0 ? ops->utf8(namespaceURI, 0, 0, 0, 0, 0, 0, 0) : 0, 0, 0, 0, 0, 0, 0);
    ops->makeString(e, elementName != 0 ? ops->utf8(elementName, 0, 0, 0, 0, 0, 0, 0) : 0, 0, 0, 0, 0, 0, 0);
    ops->callEnd(handler, e, n, q, 0, 0, 0, 0);
    ops->dispose(e, 0, 0, 0, 0, 0, 0, 0);
    ops->dispose(n, 0, 0, 0, 0, 0, 0, 0);
    ops->dispose(q, 0, 0, 0, 0, 0, 0, 0);
    (void)g;
}

static uint32_t rot16(uint32_t v)
{
    return (v >> 16) | (v << 16);
}

void RTextSetAndRefresh(const RGuest70 *g, uint32_t self, uint32_t text, uint32_t rec, uint32_t rectScratch,
                        const RSetTextOps *ops)
{
    if (text == 0) return;
    uint32_t len = ops->strlen_(text, 0, 0, 0, 0, 0, 0, 0);
    ops->makeTextRec(rec, self, text, len, 0, 0, 0, 0);
    uint32_t te = ops->teHandleDeref(g->rd32(self + 0x18), 0, 0, 0, 0, 0, 0, 0);
    uint32_t old = g->rd32(te + 0x52);
    g->wr32(te + 0x52, ops->windowPortOf(g->rd32(self + 4), 0, 0, 0, 0, 0, 0, 0));
    uint32_t length = ops->recLength(rec, 0, 0, 0, 0, 0, 0, 0);
    uint32_t txt = ops->recText(rec, 0, 0, 0, 0, 0, 0, 0);
    ops->teSetText(txt, length, g->rd32(self + 0x18), 0, 0, 0, 0, 0);
    g->wr32(te + 0x52, old);
    ops->getRect(self, rectScratch, 0, 0, 0, 0, 0, 0);
    ops->setWindowRect(g->rd32(self + 4), rectScratch, 0, 0, 0, 0, 0, 0);
    ops->getRect(self, rectScratch, 0, 0, 0, 0, 0, 0);
    ops->refresh(self, rot16(g->rd32(rectScratch)), rot16(g->rd32(rectScratch + 4)), 0, 0, 0, 0, 0);
    ops->destroyRec(rec, 0, 0, 0, 0, 0, 0, 0);
}
