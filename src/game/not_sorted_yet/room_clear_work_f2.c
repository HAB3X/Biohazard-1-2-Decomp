// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > not sorted yet > room_clear_work_f2.c */
/* File 2's reset of the room work area (online/lobby/menus/obj_pools.c has File 1's): File 2's area is 0x810 (2064)
   bytes longer, starting 0x4730 bytes in. The area's parts are not all named yet, so the record below keeps number
   names (unk) for them.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "game_not_sorted_yet_types.h"
#include "room_clear_work_f2_decls.h"
#include "world_state.h"

/* A 0x40-byte record copied as a block. */

/* The room work area (D_00470090): model slot bindings, style overrides, the 0x80 model records and the 16 interaction
   records. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[0x1C - 3];
    u8 unk1C;
    u8 unk1D[0x880 - 0x1D];
    s32 unk880;
    s32 unk884;
    s32 unk888;
    u8 unk88C[0x894 - 0x88C];
    s32 unk894;
    u8 unk898[0x920 - 0x898];
    s32 unk920[0x80];
    Blk40 unkB20[0x80];
    u8 unk2B20[0x2C70 - 0x2B20];
    s32 unk2C70[4];
    s32 unk2C80[0x80];
    u8 unk2E80[0x4F40 - 0x2E80];
    u8 unk4F40[0x10][0x60];
    Blk40 unk5540[0x80];
    u8 unk7540[5];
    u8 unk7545[8];
    u8 unk754D[3];
} RoomWork;

extern RoomWork D_00470090;

/* Resets the room work area (D_00470090) when the player goes into a room, so nothing from the last room stays: the
   bindings of room models to moving poses and their looks (-1: none), the model records (copied back from the room's
   saved starting set, not cleared), the 16 interaction records, the effect tints and effect flags, the game byte
   gGame.unk3A (its use is not known yet) and any forced camera. It also sets three bytes at the start of the area to 1,
   1 and 4 (their use is not known yet). The room change, a message scene's load and the reload of a room call it
   (GamePhase_ChangeRoom, Msg_LoadResources, Room_Reload and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Room_ClearWork(void) {
    RoomWork *work;
    s32 i;

    D_00470090.unk1C = 0;
    D_00470090.unk0 = 1;
    D_00470090.unk1 = 1;
    work = &D_00470090;
    D_00470090.unk2 = 4;
    for (i = 0; i < 8; i++) {
        work->unk7545[i] = 0;
    }
    work->unk894 = -1;
    work->unk888 = 0;
    work->unk884 = 0;
    work->unk880 = 0;
    for (i = 0; i < 4; i++) {
        work->unk2C70[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        work->unk2C80[i] = 0;
        work->unkB20[i] = work->unk5540[i];
        work->unk920[i] = -1;
    }
    for (i = 0; i < 16; i++) {
        memset(D_00470090.unk4F40[i], 0, 0x60);
    }
    gWorldState.effectTint[0] = 0;
    gWorldState.effectTint[1] = 0;
    gWorldState.effectTint[2] = 0;
    gWorldState.effectTint[3] = 0;
    gWorldState.effectFlags = 0;
    gGame.unk3A = 0;
    Camera_ClearForcedCamera();
}
