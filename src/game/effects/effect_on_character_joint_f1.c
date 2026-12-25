/* FILE 1 ONLY | game > effects > effect_on_character_joint_f1.c */
/* Effects (File 1): an effect that follows a player's joint while they stand in certain room sound areas.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "effect.h"
#include "object.h"
#include "vu0.h"
#include "effect_pool.h"
#include "enemy_ai.h"
#include "game_scripts_decls.h"
#include "game_effects_decls.h"

u16 RoomSound_FindAtPoint(f32 *p);
void Effect_UpdateStandard(Obj250L *e);

/* The every-frame update of an effect that follows a player. Effect_SpawnPlayerFollowers starts three of them on a
   player in scenario 24 (0x18); what they look like is not known yet. It runs only when two things hold: a room
   script has switched on the current room's bit in the script flag list (gExtendedFlags; scripts set its bits with
   their command 0xA4), and the player stands in a room sound area (a part of the room with its own sounds) whose kind
   is 0x43 or 0x44. It sits on one of three joints of the character's skeleton, numbers 21, 13 or 17 (0x15, 0xD, 0x11;
   which body parts these are is not known yet), picked by the effect's own number 0-2. It is lifted by a height from a
   table of two heights for each character (D_006D5720), and then updates as the standard effect.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateOnCharacterJoint(Obj250L *e) {
    f32 t[4];
    u32 *p;
    u32 word;
    s32 bit;
    DrawObjFull *c;

    c = e->target;
    word = (u32)gOptionsRoom[0] >> 5;
    bit = gOptionsRoom[0] % 32;

    p = &gExtendedFlags[word];
    if (!(*p & (1 << bit))) {
        return;
    }
    if ((u32)((RoomSound_FindAtPoint(c->pos) >> 8) - 0x43) >= 2) {
        return;
    }
    switch (e->unk5) {
    case 0:
        bit = 0x15;
        word = c->character * 2;
        break;
    case 1:
        bit = 0xD;
        word = c->character * 2 + 1;
        break;
    case 2:
        bit = 0x11;
        word = c->character * 2 + 1;
        break;
    }
    /* Read the joint's place. Code note: the joint is reached by working out its place in memory by hand, as the
       original does; written as a plain list lookup, two values swap places in the processor and it no longer
       rebuilds exactly. */
    flmatGetTrans(&t[0], *(f32 **)((u8 *)c->model + (bit << 2) + 0x820));
    t[1] += D_006D5720[word];
    e->ofs[0] = t[0];
    e->ofs[1] = t[1];
    e->ofs[2] = t[2];
    Effect_UpdateStandard(e);
}
