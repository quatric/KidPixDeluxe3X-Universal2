// The key name parser of the engine (FUN_0023f5cc, 5.1 KB): reads names such as "keyA", "keyF12", "keyNUM3", "keySPACE"
// or "keySHIFT" at the start of a string. The binary is a chain of prefix comparisons (each compares as many bytes as
// the literal has), and the first entry that is a prefix of the text wins; the table keeps the binary's order. So
// "keyADD" is tried before "keyA", but "keyF1" is tried before "keyF10" to "keyF16", which therefore read as "keyF1"
// (the binary does the same). A key entry gives the key code (ASCII for digits and letters; 8 backspace, 9 tab, 13
// return, 27 escape, 32 space, 33 to 40 page up, page down, end, home and the arrows, 45 insert, 46 delete, 96 to 111
// the keypad, 112 to 127 F1 to F16); a modifier entry sets a bit in the second output byte (1 control, 2 command, 4
// shift, 8 option).
#ifndef RKEYNAMES_H
#define RKEYNAMES_H
typedef struct RKeyName {
    const char *name;
    int length;
    int isModifier;
    int value;
} RKeyName;
#define RKEYNAMES_COUNT 87
extern const RKeyName RKeyNames[RKEYNAMES_COUNT];

// Parses a key name at the start of text[0..length): on a match stores the key code in out[0] (or ORs the modifier bit
// into out[1]) and returns the matched length minus 1, as the binary does; with fewer than 4 characters it returns 0
// and with no match it returns 3 and stores nothing (the chain ends in the plain four character case).
int RKeyNameParse(const char *text, short length, unsigned char out[2]);
#endif
