#include "RKeyNames.h"
#include <string.h>

const RKeyName RKeyNames[RKEYNAMES_COUNT] = {
    {"key0", 4, 0, 48},          {"key1", 4, 0, 49},         {"key2", 4, 0, 50},       {"key3", 4, 0, 51},
    {"key4", 4, 0, 52},          {"key5", 4, 0, 53},         {"key6", 4, 0, 54},       {"key7", 4, 0, 55},
    {"key8", 4, 0, 56},          {"key9", 4, 0, 57},         {"keyADD", 6, 0, 107},    {"keyA", 4, 0, 65},
    {"keyBACKSPACE", 12, 0, 8},  {"keyB", 4, 0, 66},         {"keyCOMMAND", 10, 1, 2}, {"keyCONTROL", 10, 1, 1},
    {"keyC", 4, 0, 67},          {"keyDECIMAL", 10, 0, 110}, {"keyDELETE", 9, 0, 46},  {"keyDIVIDE", 9, 0, 111},
    {"keyDOWN", 7, 0, 40},       {"keyD", 4, 0, 68},         {"keyEND", 6, 0, 35},     {"keyENTER", 8, 0, 13},
    {"keyESCAPE", 9, 0, 27},     {"keyE", 4, 0, 69},         {"keyF1", 5, 0, 112},     {"keyF2", 5, 0, 113},
    {"keyF3", 5, 0, 114},        {"keyF4", 5, 0, 115},       {"keyF5", 5, 0, 116},     {"keyF6", 5, 0, 117},
    {"keyF7", 5, 0, 118},        {"keyF8", 5, 0, 119},       {"keyF9", 5, 0, 120},     {"keyF10", 6, 0, 121},
    {"keyF11", 6, 0, 122},       {"keyF12", 6, 0, 123},      {"keyF13", 6, 0, 124},    {"keyF14", 6, 0, 125},
    {"keyF15", 6, 0, 126},       {"keyF16", 6, 0, 127},      {"keyF", 4, 0, 70},       {"keyG", 4, 0, 71},
    {"keyHOME", 7, 0, 36},       {"keyH", 4, 0, 72},         {"keyINSERT", 9, 0, 45},  {"keyI", 4, 0, 73},
    {"keyJ", 4, 0, 74},          {"keyK", 4, 0, 75},         {"keyLEFT", 7, 0, 37},    {"keyL", 4, 0, 76},
    {"keyMULTIPLY", 11, 0, 106}, {"keyM", 4, 0, 77},         {"keyNUM0", 7, 0, 96},    {"keyNUM1", 7, 0, 97},
    {"keyNUM2", 7, 0, 98},       {"keyNUM3", 7, 0, 99},      {"keyNUM4", 7, 0, 100},   {"keyNUM5", 7, 0, 101},
    {"keyNUM6", 7, 0, 102},      {"keyNUM7", 7, 0, 103},     {"keyNUM8", 7, 0, 104},   {"keyNUM9", 7, 0, 105},
    {"keyN", 4, 0, 78},          {"keyOPTION", 9, 1, 8},     {"keyO", 4, 0, 79},       {"keyPAGEDOWN", 11, 0, 34},
    {"keyPAGEUP", 9, 0, 33},     {"keyP", 4, 0, 80},         {"keyQ", 4, 0, 81},       {"keyRETURN", 9, 0, 13},
    {"keyRIGHT", 8, 0, 39},      {"keyR", 4, 0, 82},         {"keySHIFT", 8, 1, 4},    {"keySPACE", 8, 0, 32},
    {"keySUBTRACT", 11, 0, 109}, {"keyS", 4, 0, 83},         {"keyTAB", 6, 0, 9},      {"keyT", 4, 0, 84},
    {"keyUP", 5, 0, 38},         {"keyU", 4, 0, 85},         {"keyV", 4, 0, 86},       {"keyW", 4, 0, 87},
    {"keyX", 4, 0, 88},          {"keyY", 4, 0, 89},         {"keyZ", 4, 0, 90},
};

int RKeyNameParse(const char *text, short length, unsigned char out[2])
{
    if (length < 4) return 0;
    for (int i = 0; i < RKEYNAMES_COUNT; i++) {
        const RKeyName *k = &RKeyNames[i];
        if (k->length > length) continue; // the binary reads past the text here; the port does not
        if (memcmp(text, k->name, (size_t)k->length) != 0) continue;
        if (k->isModifier)
            out[1] = (unsigned char)(out[1] | k->value);
        else
            out[0] = (unsigned char)k->value;
        return k->length - 1;
    }
    return 3;
}
