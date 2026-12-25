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

/* The every-frame update of an effect that follows a player (Effect_SpawnPlayerFollowers starts it): it runs only
   while the current room's extended flag is set and the player stands in a room sound area of kind 0x43 or 0x44. It
   sits on one of three joints (0x15, 0xD or 0x11, by the effect's kind), lifted by a height for that character
   (D_006D5720), and then updates as the standard effect.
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
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the byte address of
       c->model->joint[bit]; indexing the array swaps two registers. */
    flmatGetTrans(&t[0], *(f32 **)((u8 *)c->model + (bit << 2) + 0x820));
    t[1] += D_006D5720[word];
    e->ofs[0] = t[0];
    e->ofs[1] = t[1];
    e->ofs[2] = t[2];
    Effect_UpdateStandard(e);
}
