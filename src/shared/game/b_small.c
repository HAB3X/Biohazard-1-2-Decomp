/* GAME.BIN: small functions of the room objects, the actors and the item message window: a few stores, one test or
   one call. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"

/* One of the room's extra object slots (D_00395720[32]; roomsets.c has its members). */
typedef struct {
    u8 unk0[0x3C];
} RoomExtraSlot;

extern RoomExtraSlot D_00395720[32];
extern s32 D_0023BE0C;
extern u8 D_00489810[];
extern s32 D_00720AA0[];
extern s32 D_00720AB8[];

void RoomObj_UpdatePos(RoomExtraSlot *s);

/* Copies a list of 32-byte records into the room table and stores their count. */
void func_00652B30(s32 *p) {
    D_0023BE0C = p[0];
    flMemcpy(D_00489810, p + 1, D_0023BE0C << 5);
}

/* Updates a room grid object's position record. */
void publish_room_grid_object_center(u8 slot) {
    RoomObj_UpdatePos(&D_00395720[slot & 0x1F]);
}

/* Hides the actor and clears its counters and flag bytes. */
void initialize_actor_6d75d0_variant_three(u8 *o) {
    FIELD(o, u8, 0x1) = 0;
    FIELD(o, u8, VER(0x553, 0x54F)) = 0;
    FIELD(o, u8, VER(0xBAC, 0xBC4)) = 0;
    FIELD(o, u8, VER(0xBAF, 0xBC7)) = 0;
    FIELD(o, u8, VER(0xBAE, 0xBC6)) = 0;
    FIELD(o, u8, VER(0xBAD, 0xBC5)) = 0;
    FIELD(o, s16, VER(0x544, 0x540)) = 0;
}

/* Sets the item message cache control word, or zero when the cache is not allocated. */
void set_item_message_cache_control_word_when_allocated_candidate(s32 v) {
    if (D_00720AB8[0] == 0) {
        v = 0;
    }
    D_00720AA0[0] = v;
}

/* Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command. */
void patch_guest_dma(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}
