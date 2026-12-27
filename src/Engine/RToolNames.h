#ifndef RTOOLNAMES_H
#define RTOOLNAMES_H
enum { RToolCount = 141 };
const char *
RToolName(unsigned index); // NULL out of range or for entry 140 (a null pointer in the original); entry 138 is ""
int RToolIndex(const char *name); // -1 if unknown
#endif
