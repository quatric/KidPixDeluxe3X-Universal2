#ifndef RLEAF221_H
#define RLEAF221_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-twenty-first batch: the XML parser delegate's end-element forwarding and the text edit set-text
 * refresh. */

typedef struct {
    RCall8 getHandler; /* FUN_001e04b2(analyzer): the object whose slot 0xc takes the element */
    RCall8 utf8;       /* [string UTF8String] */
    RCall8 makeString; /* std::string(cstr) into the guest word at the address in a */
    RCall8 callEnd;    /* handler->slot 0xc(handler, element, namespace, qualified) */
    RCall8 dispose;    /* the string rep dispose of the guest string at a */
} RParserEndOps;
/* FUN_001d12ab (KPParserDelegate parser:didEndElement:namespaceURI:qualifiedName:): the handler of the analyser gets
 * the three names as std::strings in the order element, namespace, qualified; a nil NSString becomes "". The strings
 * are built qualified first (scratch + 8), namespace (+4), element (+0) and disposed element first. */
void RParserEndElement(const RGuest70 *g, uint32_t analyzer, uint32_t elementName, uint32_t namespaceURI,
                       uint32_t qualifiedName, uint32_t scratch, const RParserEndOps *ops);

typedef struct {
    RCall8 strlen_;       /* strlen(text) */
    RCall8 makeTextRec;   /* FUN_0023aae8(rec, self, text, len) */
    RCall8 teHandleDeref; /* *(TEHandle): the TERec address */
    RCall8 windowPortOf;  /* GetWindowPort(FUN_0024c3b8(window)) */
    RCall8 recText;       /* FUN_002471ae(rec) */
    RCall8 recLength;     /* FUN_00247258(rec) */
    RCall8 teSetText;     /* TESetText(text, length, hTE) */
    RCall8 getRect;       /* slot 0x18 of the object, 8 byte result written to the guest address in b */
    RCall8 setWindowRect; /* slot 0x20 of the window object (window, rectAddr) */
    RCall8 refresh;       /* slot 0x70 of self (self, a, b) */
    RCall8 destroyRec;    /* FUN_0000a986(rec) */
} RSetTextOps;
/* FUN_0023af98: a null text does nothing. Otherwise the text record is built, the port word at TERec + 0x52 is saved
 * and set to the window's port, TESetText runs, the port word is restored, the object's rectangle (read twice, the
 * second one with its two words each rotated by 16 bits) goes to the window object's slot 0x20 and the refresh slot
 * 0x70, and the record is destroyed. self + 4 is the window object, self + 0x18 the TEHandle; rec and rectScratch are
 * guest scratch (rect 8 bytes). */
void RTextSetAndRefresh(const RGuest70 *g, uint32_t self, uint32_t text, uint32_t rec, uint32_t rectScratch,
                        const RSetTextOps *ops);
#endif
