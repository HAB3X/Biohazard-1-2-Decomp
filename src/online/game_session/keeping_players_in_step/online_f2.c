/* FILE 2 ONLY | online > game session > keeping players in step > online_f2.c */
/* Online, File 2 only: the licker's saved-pose check (Licker_CheckSavedPose, slot 0 of the per-type table), the
   reaction 0x2B step 0xB9 (Reaction2B_EnterStepB9) and the script command 0xE5, end if (Scr_EndIfF2). */

#include "common.h"
#include "actor_f2.h"
#include "thing.h"
#include "object.h"
#include "zonerec.h"
#include "vu0.h"
#include "enemy_update.h"
#include "shared_decls.h"
#include "player_movement.h"
#include "online_f2_decls.h"

s32 random_number(s32 n);


/* Tells whether a licker can glide to the pose another player sent: it has one in action 1 with step 0 to 10 and is
   more than 10 and less than 500 units away. It keeps the way there, the turn and whether it is more than 200 away.
   File 2 only. */
s32 Licker_CheckSavedPose(ActorF2 *o) {
    f32 d;
    s32 r = 0;

    if (FIELD(o, u8, 0xBBB) == 0) {
        if (FIELD(o, u8, 0xCE3) == 0) {
            if (o->unkCDA[0] == 1) {
                switch (o->unkCDA[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    Vec3_Sub(o->unkCC8, o->unkCBC, o->pos);
                    d = flvecCalcLength(o->unkCC8);
                    o->unkCD8 = o->unkCD6 - o->rot[1];
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        o->unkCE2 = 0;
                    } else {
                        o->unkCE2 = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* Reaction 0x2B: puts the character in step 0xB9 of action 1, saves where it starts, picks a random variant and
   sends its state to the other players.
   File 2 only. */
void Reaction2B_EnterStepB9(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xB9;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = (u16)random_number(1);
    Char_SendUpdate((DrawObjFull *)t, 1);
}

/* Scr_EndIfF2: room script command end if.
   Script command 0xE5, end if: closes one level of the script's if nesting by lowering the depth counter. File 1
   raises it instead, which its skip tests tolerate.
   File 2 only. */
s32 Scr_EndIfF2(void) {
    gScriptIfDepth[D_00491291[0]] -= 1;
    return 0;
}
