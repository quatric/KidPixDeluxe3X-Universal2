#include "RCommandTable.h"

const RCommandEvent RCommandEvents[RCOMMAND_COUNT] = {
    {101, 0x0},    {102, 0x19cc}, {103, 0x19f5}, {104, 0x19d5}, {105, 0x19d7}, {106, 0x19e6}, {107, 0x6b},
    {108, 0x555},  {109, 0x15c8}, {110, 0x19da}, {116, 0x19f8}, {117, 0x19e7}, {120, 0x19d9}, {132, 0x19d8},
    {134, 0x19d5}, {202, 0x19de}, {203, 0x19df}, {204, 0x19e0}, {211, 0x1a00}, {212, 0x19f2}, {213, 0x15cf},
    {215, 0x53c},  {216, 0x19ea}, {217, 0x559},  {219, 0x107},  {220, 0x19fe}, {222, 0x5af},  {224, 0x19e8},
    {227, 0x19fd}, {229, 0x5a9},  {230, 0x5ac},  {234, 0x10e},  {238, 0x0},    {239, 0x1a01}, {241, 0x19fb},
    {242, 0x1a03}, {247, 0x1a0a}, {249, 0x1a0b}, {251, 0x12d},  {252, 0x1a0d}, {253, 0x15e1},
};

int RCommandEventFor(int command)
{
    int lo = 0, hi = RCOMMAND_COUNT - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (RCommandEvents[mid].command == command) return RCommandEvents[mid].event;
        if (RCommandEvents[mid].command < command)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return -1;
}
