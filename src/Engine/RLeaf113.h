#ifndef RLEAF113_H
#define RLEAF113_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirteenth batch: Objective-C helpers with the message send passed in as RMsg113 (receiver, selector
 * name, two arguments), a lazy document parse, a pascal-string initialiser and a registry lookup. Ivar offsets come
 * from analysis/objc-KidPix3D.json. */
typedef uint32_t (*RMsg113)(uint32_t recv, const char *sel, uint32_t a, uint32_t b);

/* FUN_001c7050 (KPDirectoryResourceContainer enumerateChunks:): enumerate == 0: fallback(); else msg(cls,
 * "enumerateChunksAtURL:processor:", word self + 4, enumerate). */
uint32_t REnumerateChunks(const RGuest70 *g, uint32_t self, uint32_t enumerate, uint32_t cls, RCall8 fallback,
                          RMsg113 msg);
/* FUN_001b1d6a (RFrameCollectionView adjustSizeToFit:): rows = msg(self, "numberOfRows"); the height is 0 without rows,
 * else the frame's y (rect[1]) plus its height (rect[3]); the width passes through. */
float RFitHeight(uint32_t self, uint32_t rows, const float rect[4]);
/* FUN_001b930d (RSlideShowButtonCell drawImage:withFrame:inView:): the image drawn: word self + 68 when the cell is
 * disabled and that image is set, else the given one. */
uint32_t RImageToDraw(const RGuest70 *g, uint32_t self, uint32_t image, RMsg113 msg);
/* FUN_001a24a9, FUN_001a24fd (RVideoRecordingWindowController): popup = word self + popOff; enabled = bit 8 of word
 * self + 184 clear and msg(word self + listOff, "captureDeviceCount") != 0; msg(popup, "setEnabled:", enabled). Audio:
 * 112 and 116, video: 104 and 108. */
void RUpdateDevicePopUp(const RGuest70 *g, uint32_t self, uint32_t popOff, uint32_t listOff, RMsg113 msg);
/* FUN_001cb99e (KPRegistryParserDelegate initWithResource:builder:): r = superInit(self); r set: word r + 0x20 =
 * msg(resource, "retain"), word r + 4 = builder; returns r. */
uint32_t RInitRegistryDelegate(const RGuest70 *g, uint32_t self, uint32_t resource, uint32_t builder, RCall8 superInit,
                               RMsg113 msg);
/* FUN_0021de8d: was = byte g1 != 0; byte g1 = (on != 0); byte flagAddr = 1; was != (on != 0): post(). Returns 0. */
uint32_t RSetSpatialEnable(const RGuest70 *g, int16_t on, uint32_t g1, uint32_t flagAddr, RCall8 post);
/* FUN_001a7ab2 (RYouTubePublishWindowController controlTextDidChange:): obj = msg(note, "object"); the user name or
 * password field: 1 (validateSignInButton); the title or description field: 2 (validateNextButton); the tags field: bit
 * 2 of word self + 152 cleared, 2; none: 0. */
int RPickValidation(const RGuest70 *g, uint32_t self, uint32_t note, RMsg113 msg);
/* FUN_001dfcf2 (KPLightboardRegistryParser document): document = word self + 40: 0: parser = word self + 32 null: 0; ok
 * = msg(parser, "parse"); not ok: document (word self + 40) null: 0, else slot 4 of it; returns word self + 40. */
uint32_t RLazyDocument(const RGuest70 *g, uint32_t self, RMsg113 msg, RVcall75 vc);
/* FUN_001e5718 (initWithPascalString:): s set: n = byte s; a malloc'd n + 1 bytes: the n bytes from s + 2 (as the
 * original reads them) and a zero; NULL otherwise. */
char *RPascalToCString(const uint8_t *s);
/* FUN_00245ed2: the rectangle at buf zeroed; word self + 4 set: getBounds(word self + 4, buf). */
void RControlBounds(const RGuest70 *g, uint32_t self, uint32_t buf, RCall8 getBounds);
/* FUN_00092ecc: it = find(word root, key); it != root + 4: word (word it + 0x14 + 8); else 0. */
uint32_t RFindRegistered(const RGuest70 *g, uint32_t rootAddr, uint32_t key, RCall8 find);
#endif
