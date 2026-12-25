/* BOTH GAMES | game > enemies > regis licker > regis_licker_update.c */
/* The Regis Licker (enemy type 20): its frame, and two ways it goes down when it dies.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "enemy_knock.h"
#include "gamedecl.h"
#include "thing.h"
#include "regis_licker.h"
#include "capcom/objhead.h"
#include "actor_step.h"
#include "room_model_turn.h"
#include "neptune_shark.h"
#include "game_enemies_regis_licker_types.h"
#include "game_enemies_regis_licker_decls.h"
#include "game_enemies_scissortail_decls.h"



void Enemy_SendChangedMessage(Thing *t, s32 se);
void Actor_SetTrackRestartMarks(Thing *t);
s32 Actor_AdvanceMotionTracks(void *t, f32 speed);
s16 Enemy_GetTargetAngle(Thing *t, ActorHead *target);
void Char_RotatedDisplacement(Thing *t);
void Enemy_RunKnockbacks(Thing *t, u8 *a, u8 *b);

#ifdef VERSION_F1
/* Returns the yes/no marks of "set" that are also in "mask": RegisLicker_CollapseStep uses it to test a story event
   flag.

   Code note: testing through this helper reads the flag's number and its mark in the original's order, so the rebuilt
   code is the same (match: the AND through a helper loads the table word and the bit in the original's order).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline u32 MaskedBits(u32 set, u32 mask) {
    return set & mask;
}

/* Down, step 0: the Regis Licker collapses.

   What the player sees: it plays its dying animation (0x14) to the end, then lies dead (0x11).
   When the game runs it: once a frame while it is in action 4, step 0.
   In: t, the licker. Out: nothing. In Hellfire (scenario 2), room 0x23, lying dead also sets the event flag whose
   number is in the licker's params[0] (unless it is set already), so the room's script knows.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in regis_licker_actions_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void RegisLicker_CollapseStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0x14, 0.0f);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0x11, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x23) {
            u8 id = t->params[0];

            if (!MaskedBits(gWorldState.flagBanks[6][id >> 5], 1 << (id & 0x1F))) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#endif

/* Runs the Regis Licker for one frame.

   What the player sees: the licker rests, turns, lashes, holds a victim, flinches or dies, by its action.
   When the game runs it: once a frame while it is in the room.
   In: t, the licker. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 also clears enemy flag 0x2000 (set while a grab lasts) at the start.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_Update(Thing *t) {
    s32 r;
    void *target;

    /* Keep last frame's turn; start the frame's movement flags fresh (0x17: walls do not stop it (1), it keeps its
       floor
       (2), nothing can hit it (4), and 0x10, not known yet); it is not put on the floor (noFloor); enemy flag 0x100
       (File 2: 0x100 and 0x2000) off. */
    *(Angles4 *)t->prevRot = *(Angles4 *)t->rot;
    t->moveFlags = 0x17;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~VER(0x100, 0x2100);
    /* How far and which way its target is. */
    target = t->target;
    if (target != 0) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Enemy_GetTargetAngle(t, target);
    }
    /* Hit this frame: answer it; (online) tell the other players. */
    if (t->hitPending != 0) {
        r = RegisLicker_TakeHit(t);
        if (r != 0) {
            if (r == 1) {
                RegisLicker_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    /* A dead licker: players' aim (1) and partners (0x200) skip it, and 0x100 (not known yet); alive, all three off. */
    if (t->hp <= 0) {
        t->enemyFlags |= 0x301;
    } else {
        t->enemyFlags &= ~0x301;
    }
    t->unkC29 = t->posture; /* keep its posture in unkC29 too (what reads it is not known yet) */
    /* A target right under it gets the tongue at once; otherwise run the current action. */
    if (RegisLicker_TryCloseSnare(t) == 0) {
        D_006D6490[t->act[0]](t);
    }
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t); /* move by what the animation says */
    }
    Enemy_AddToHittableList(t); /* put it on this frame's list of things that can be hit */
    Enemy_RunKnockbacks(t, (u8 *)D_006D64E0, t->unkCD8); /* shake from blows */
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) tell the other players if the action changed */
#ifndef VERSION_F2
    /* Code note: this test does nothing (nothing follows it), but the original has it, so it stays (match: the compare
       stays with nothing left to skip). */
    if (is_session_submode_1_or_2() == 1) {
        return;
    }
#endif
}

/* Down, step 0 (the other way of dying): the Regis Licker falls from where it hangs.

   What the player sees: it loses its grip (animation 0x12), falls (0x13), and hits the floor (0x10).
   When the game runs it: once a frame while it is in this step.
   In: t, the licker. Out: nothing; after the last animation it goes to action 4, step 1 (lying dead).
   Name: worked out from what it does.

   Each game's table of down steps (jtbl_23A850 in File 1, jtbl_249788 in File 2) is still raw data, so which of the
   two step-0 functions (this one or RegisLicker_CollapseStep) each game puts there is not checked yet.

   How the games differ: File 1, in Hellfire (scenario 2), room 0x23, first sets event flag 0x12E (unless it is set:
   bank 6 of the flags, word 9, mark 0x4000).

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_FallToFloorStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0x12, 0.0f);
#ifndef VERSION_F2
        if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x23 && !(gWorldState.flagBanks[6][9] & 0x4000)) {
            EvFlag_PutAsOurs(0x12E, 1);
        }
#endif
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 0x13, 0.0f);
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = t->floorY; /* on the floor now */
        RegisLicker_StartMotion(t, 0x10, 0.0f);
        break;
    case 5:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            RegisLicker_SetAction(t, 4, 1);
        }
        break;
    }
}
