/* FILE 1 ONLY | game > player > push and scripted > pair_turn_bone_by_timer_f1.c */
/* How one of two joined characters bends at the waist as their shared timer runs down (File 1). */

#include "common.h"
#include "gamedecl.h"
#include "effect.h"
#include "pair_turn_bone_by_timer_f1_decls.h"
#include "enums/actor_type.h"

/* In a paired action, bends node 13 of the character o as the pair's timer runs down. The timer (timer0)
   is first held to two seconds and counted down. When o is the first of the pair (unkB99 0) and its partner the
   second, or when o's partner is shorter (scale[1] under D_00239DE0) and o is not, o turns 360 - 15 / timer degrees
   about z; when o is the second, it leans 31 / timer degrees about y, unless its partner is an NPC of model 0x1D.
   File 2 has its own.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Pair_TurnBoneByTimer(DrawObjFull *o) {
    DrawObjFull *other;
    s16 ang[3];
    f32 lim;
    s16 t;

    other = Char_GetLinked(o);
    ang[0] = 0;
    ang[1] = 0;
    ang[2] = 0;
    if ((t = PAIR_TIMER(o)) != 0) {
        if (t > (gOptionsHalfRate[0] ? 60 : 120)) {
            PAIR_TIMER(o) = gOptionsHalfRate[0] ? 60 : 120;
        }
        PAIR_TIMER(o)--;
    }
    if ((u8)o->motionGroup == 0 && (u8)other->motionGroup == 1) {
        ang[2] = 0.5f + 65536.0f * (360.0f - 15.0f / (f32)(PAIR_TIMER(o) ? PAIR_TIMER(o) : 1)) / 360.0f;
        Model_SetPartRotation(o, 0xD, ang);
        return;
    }
    if ((u8)o->motionGroup == 1 && (u8)other->motionGroup == 0) {
        if (other->type == ACTOR_TYPE_NPC && other->npcModel == 0x1D) {
            return;
        }
        ang[1] = 0.5f + 65536.0f * (31.0f / (f32)(PAIR_TIMER(o) ? PAIR_TIMER(o) : 1)) / 360.0f;
        Model_SetPartRotation(o, 0xD, ang);
        return;
    }
    if (!(o->scale[1] < (lim = D_00239DE0)) && other->scale[1] < lim) {
        ang[2] = 0.5f + 65536.0f * (360.0f - 15.0f / (f32)(PAIR_TIMER(o) ? PAIR_TIMER(o) : 1)) / 360.0f;
        Model_SetPartRotation(o, 0xD, ang);
    }
}
