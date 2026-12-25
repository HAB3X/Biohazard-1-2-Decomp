/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_event_flag_wait_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): waiting for its set and a scene flag before it arrives.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "actorm.h"
#include "enemy.h"
#include "severed_arms.h"
#include "actor_step.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "alpha_hunter_event_flag_wait_f2_decls.h"


void AlphaHunter_StartIdleOrRoam(ActorM *a);
void Enemy_SendChangedMessage(ActorM *a, s32 flag);
s8 Actor_AdvanceMotionTracks(void *a, f32 speed);

/* Whether flag `bit` of a word is set. Written this way so it rebuilds the original exactly; the game plays the
   same. match: passing the table word through a parameter keeps the operand order. File 2 only.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 IsBitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 10, step 3. Waits until its set starts, then until the scene flag in its parameters is set (0: none), then as
   many seconds as the set says, and chooses to idle or roam.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_WaitForEventFlag(ActorM *a) {
    u8 bit;
    s32 sbit;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        AlphaHunter_ChangeMotionNoBlendF2(a, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[a->unkBB0].released != 0) {
            a->unkE = (s16)gEnemySets[a->unkBB0].startDelay * 60 / gFrameStep;
            sbit = a->unkBC9;
            if (sbit == 0 || IsBitSet(gWorldState.flagBanks[6][(u8)sbit >> 5], (u8)sbit & 0x1F)) {
                a->act[2] = 3;
            } else {
                a->act[2]++; /* on to the next piece */
            }
            a->unkC48 = 0;
            Enemy_SendChangedMessage(a, 0x32);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        bit = a->unkBC9;
        if (IsBitSet(gWorldState.flagBanks[6][bit >> 5], bit & 0x1F)) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->unkE <= 0) {
            AlphaHunter_StartIdleOrRoam(a);
        }
        break;
    }
}

/* Waits for its enemy set to trigger and its start delay to expire, rises upward while playing
   motion 4, leaps forward along its facing direction, and lands with motion 5.
   File 2 also hides it while it waits out the delay, and lands with no blend (straight into the new pose).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RiseAndDropIn(Thing *t) {
    Vec3 step = D_006DAF18;
    f32 probe[3];
    f32 floorY;
    u8 kind;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->enemyFlags |= 0x209;
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].unk2E != 0) {
            t->act[2]++; /* on to the next piece */
            t->unkE = (s16)gEnemySets[t->set].unk41 * 60 / gFrameStep;
            t->unkC2B = 0;
            Enemy_SendChangedMessage((ActorM *)t, 0x32);
        }
        break;
    case 1:
#ifdef VERSION_F2
        t->visible = 0; /* not drawn */
#endif
        if (--t->unkE <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->unkE = t->params[5] * 10;
            AlphaHunter_ChangeMotionNoBlendF2(t, 4);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->pos[1] += 16.0f;
        if (--t->unkE <= 0) {
            t->act[2]++; /* on to the next piece */
            flvecRotY(&step, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)&t->unkCC = step;
            t->unkD0 = 16.0f;
            gHunterWork->startY = t->pos[1];
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        probe[0] = 0.0f;
        probe[1] = -2000.0f;
        probe[2] = 0.0f;
        Vec3_Add(probe, probe, t->pos);
        if (Coll_IsLineBlocked(t->pos, probe, 0xFF, 0x81) == 1) {
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->act[2]++; /* on to the next piece */
                t->noFloor = 0;
                t->pos[1] = floorY;
                AlphaHunter_ChangeMotionNoBlendF2(t, 5);
            }
        } else if (!(gHunterWork->startY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            AlphaHunter_ChangeMotionNoBlendF2(t, 5);
        }
        break;
    case 4:
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_StartIdleOrRoam((ActorM *)t);
        }
        break;
    }
}
