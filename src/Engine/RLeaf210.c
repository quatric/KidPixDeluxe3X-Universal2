#include "RLeaf210.h"

uint32_t RListKeyDown(const RGuest70 *g, uint32_t self, uint32_t param2, uint32_t slot, RVcall75 vc, RCall8 prepare,
                      RCall8 forward)
{
    uint8_t key = (uint8_t)param2;
    switch (key) {
    case 0x08:
    case 0x25:
    case 0x27:
    case 0x2e:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x4f:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69: {
        uint32_t list = g->rd32(self + 0x870);
        if (list == 0) return 1;
        int16_t s = (int16_t)vc(self, 0x38, 0x426a, 0, 0, 0, 0);
        if (s < 1) return 1;
        if ((int16_t)g->rd32(self + 0x90) <= s) return 1;
        int16_t kind = (int16_t)g->rd16((uint32_t)((int32_t)s * 0xb8) + 0x84 + g->rd32(self + 0x8c));
        if (kind != 1 && kind != 3) return 1;
        prepare(list, 0, 0, 0, 0, 0, 0, 0);
        forward(list, param2, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    case 0x0d:
        g->wr32(slot, 0x574);
        vc(self, 0x20, slot, 0, 0, 0, 0);
        return 1;
    case 0x1b:
        g->wr32(slot, 0x573);
        vc(self, 0x20, slot, 0, 0, 0, 0);
        return 1;
    default:
        return 1;
    }
}
