#include "RMadonna.h"

size_t RMadonnaSubOffset(int index)
{
    return RMadonnaSubBase + (size_t)index * RMadonnaSubStride;
}
int RMadonnaConstant(void)
{
    return 0xdc0;
}
void RMadonnaDoubleExtents(int16_t e[3])
{
    for (int i = 0; i < 3; i++)
        e[i] = (int16_t)(e[i] << 1);
}
