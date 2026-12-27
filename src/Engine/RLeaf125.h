#ifndef RLEAF125_H
#define RLEAF125_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-twenty-fifth batch: Objective-C helpers with the message send passed in as RMsg113; ivar offsets come
 * from analysis/objc-KidPix3D.json. */

typedef float (*RFloat2_125)(uint32_t a, uint32_t b);

/* FUN_001c49cd (KPArchiveCompositeChunkConstructor endConstruction:): word +4 = group chunk, +8 = identifier, +12 =
 * type, +16 = prefix, +20 = prefix length. With a chunk and a callback: result = end(chunk, type, identifier), else 1.
 * Then the chunk and the identifier are released and the four words cleared. Returns the byte result. */
uint32_t REndConstruction(const RGuest70 *g, uint32_t self, RCall8 end, RMsg113 msg);
/* FUN_001cdcd3 (KPResourceChunksGroup initWithType:startIdentifier:): obj = superInit(self); with obj set and dict =
 * create() set: word obj + 12 = dict, words +4 and +8 = identifier and category of the type, short +16 = start; returns
 * obj. Otherwise release(obj) and returns 0. */
uint32_t RInitChunksGroup(const RGuest70 *g, uint32_t self, uint32_t identifier, uint32_t category, uint16_t start,
                          RCall8 superInit, RCall8 create, RCall8 release);
/* FUN_001df4c1 (KPXMLBufferWriter): no writer (word +8) returns 0; endDoc(writer) and flush(writer) each not -1 add to
 * the word +12 and the data of the buffer (word +4: content word, length word +4) is msg(dataClass,
 * dataWithBytes:length:); otherwise the exception from msg(writerClass, exceptionFromLastError) goes to thrower. */
uint32_t REndXmlDocument(const RGuest70 *g, uint32_t self, uint32_t dataClass, uint32_t writerClass, RCall8 endDoc,
                         RCall8 flush, RCall8 thrower, RMsg113 msg);
/* FUN_00200da0 (AUInputDeviceFile signalVolumeForChannel:): the volume of the word +8 data for a channel below
 * channelCount, else 0. */
float RChannelVolume(const RGuest70 *g, uint32_t self, uint32_t channel, RFloat2_125 volume, RMsg113 msg);
#endif
