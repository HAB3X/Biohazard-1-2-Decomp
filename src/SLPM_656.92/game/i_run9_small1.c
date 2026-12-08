#include "common.h"
#include "ver.h"
#include "actorf2.h"

/* Like func_006C21E0 but keyed on the whole low byte of the motion 0xC8 frame. */
s32 func_006D2B30(ActorF2 *a) {
    if (a->unkBEC <= 300.0f) {
        return 0;
    }
    if (a->unk1F2 == 0xC8) {
        switch ((u8)(u32)a->unk1E4) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}

/* Maps the frame of motion 0xC8 (low byte, bits 0x7E) to 0x18, 0x1A, 0x28 or 0x2A; 1 for another motion, 0 when the
   target is within 300 units. */
s32 func_006C21E0(ActorF2 *a) {
    if (a->unkBEC <= 300.0f) {
        return 0;
    }
    if (a->unk1F2 == 0xC8) {
        switch ((u8)((u8)(u32)a->unk1E4 & 0x7E)) {
        case 0x1A:
            return 0x2A;
        case 0x30:
            return 0x18;
        case 0x3E:
            return 0x1A;
        case 0x6C:
            return 0x28;
        case 0x8C:
            return 0x18;
        default:
            return 0;
        }
    }
    return 1;
}
