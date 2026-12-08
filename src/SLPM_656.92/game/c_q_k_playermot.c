#include "common.h"
#include "object.h"

extern u8 *D_007604B8[5];
extern u8 *D_007604CC[5];
extern u8 *D_007604E0[5];
extern s8 D_007604F4[];
extern DrawObjFull D_00476DD0[];
extern u8 D_47BD33[];
void func_006927D0(u8 *p, s32 kind, s32 slot);

/* Stores a record's tables in the slots of a player and indexes the player's slot. */
void func_006927D0(u8 *p, s32 kind, s32 slot) {
    if (kind == 0) {
        D_007604CC[slot] = p + *(s32 *)(p + 0x10);
        D_007604B8[slot] = p + *(s32 *)(p + 0x14);
    } else {
        D_007604E0[slot] = p;
    }
    if (slot != 4) {
        D_007604F4[D_47BD33[slot * 0x1100]] = slot;
    }
}
