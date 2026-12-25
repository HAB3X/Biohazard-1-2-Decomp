/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_event_flag_wait_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): waiting for its set and a scene flag before it arrives.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count frames, 30 a second in play; a count written as N * 60 / gFrameStep is N seconds in frames (gFrameStep
   is 2 at 30 frames a second). Distances are game units.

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

/* Answers whether one on/off switch (number bit, 0-31) of a 32-switch word is on. AlphaHunter_WaitForEventFlag uses
   it to test a story flag every frame it waits.
   Code note: a tiny helper the compiler copies into its caller; going through it keeps the original's order of the
   two values in the test, so the code rebuilds exactly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 IsBitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 5 (hidden), step 3, in File 2's list of hidden steps (AlphaHunter_RunHiddenActionF2). Standing in plain view
   (motion 0), it waits until its enemy set is let go, then until a story flag is on, then as many seconds as the set
   says, and chooses to idle or roam. The story flag is one of bank 6 of the game's on/off story flags (event flags),
   numbered by one of the hunter's parameters (0: none, no wait).
   Runs every frame it is in that step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_WaitForEventFlag(ActorM *a) {
    u8 bit;
    s32 sbit;

    /* Every frame: walls do not stop it and nothing can hit it (move switches 1 and 4), no hit for ever (0xFF), and
       players' aim and partners skip it (enemyFlags 1 and 0x200; its 8 is not known yet). */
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

/* Action 5 (hidden), step 4: the hunter drops into the room from above. It waits, hidden, for its enemy set to be let
   go and then its start delay (seconds the set gives), then shows and rises 16 game units a frame for ten times its
   sixth parameter in frames while playing motion 4. Then it leaps forward along its heading at 10 game units a frame
   (the place D_006DAF18 holds 0, 0, 10) and 16 up; each frame 3.2 game units a frame are taken off the rising speed
   (the word D_00239E3C), so it comes down. It lands on the floor, or back at the height it rose from when there is
   no floor within 2000 game units below, with motion 5, and then chooses to idle or roam.
   Runs every frame it is in that step.
   How the games differ: File 1's copy (hops.c) lands blending into the new motion; File 2's lands straight into it
   (no blend), and also marks the hunter hidden again each frame of the start delay (in both it stays hidden). The
   VERSION_F2 lines below mark that difference; in this File 2-only file they always build.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_RiseAndDropIn(Thing *t) {
    Vec3 step = D_006DAF18;
    f32 probe[3];
    f32 floorY;
    u8 kind;

    /* Every frame: walls do not stop it and nothing can hit it (move switches 1 and 4), no hit for ever (0xFF), and
       players' aim and partners skip it (enemyFlags 1 and 0x200; its 8 is not known yet). */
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
