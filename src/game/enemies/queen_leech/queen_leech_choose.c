// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > queen leech > queen_leech_choose.c */
/* The Queen Leech (enemy type 19): starting an animation, choosing its next step, and the swaying of its side joints.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "queen_leech.h"
#include "character.h"
#include "gamma_hunter_f1.h"
#include "enemy_targeting_f1.h"
#include "game_enemies_queen_leech_decls.h"
#include "enums/act_queen_leech.h"

/* One row of the table of enemy speeds: how fast this kind of enemy plays its animations. */
typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;

extern s16 gQueenLeechLoop;          /* (a shared loop counter) */
extern void *gQueenLeechTarget;
extern Vec4f **D_006F4CCC[];
extern ActorSpeed gEnemySpeeds[];
extern u8 gQueenLeechRandom;           /* the row of D_006FB920 last picked */

void start_motion_on_unmarked_tracks(Thing *t, s16 motion, u32 blend, f32 start);
void QueenLeech_ChooseStep(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/queen_leech/queen_leech_helpers_f2.c. */
/* Starts one of the Queen Leech's animations, from the frame given.

   When the game runs it: whenever one of its steps changes animation.
   In: t, the Queen Leech; motion, the animation's row in its table; blend, over how many frames to fade into it;
   start, the frame to start at. Out: nothing. It starts the animation on every animation layer not marked to be left
   alone (start_motion_on_unmarked_tracks). The empty loop at the top is the original's and does nothing.

   This file builds into both games, but File 2 leaves this one function out (the NOT USED note above).
   Name: worked out from what it does.

   How the games differ: File 2's copy (queen_leech_helpers_f2.c) plays the animation on if it is the one playing.

   Games: File 1 only.
   Versions: Japanese. */
void QueenLeech_StartMotion(Thing *t, s32 motion, u32 blend, f32 start) {
    for (gQueenLeechLoop = 0; gQueenLeechLoop < t->anims->per; gQueenLeechLoop++) {
    }
    start_motion_on_unmarked_tracks(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Ends a step: picks the nearest player as the target and chooses the next step.

   When the game runs it: when a waiting, attacking or hurt step is over.
   In: t, the Queen Leech; mode, 1 to also move the animation on by one frame. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_ChooseNext(Thing *t, s32 mode) {
    u8 r;

    t->randomAttack = 0; /* no attack picked at random is under way */
    /* The nearest player becomes the target. (Only an answer of 0 or "none" changes the target number: the switch has
       no case for players 1 to 3, as in the original.) */
    r = QueenLeech_FindNearestPlayer(t);
    switch (r) {
    case 0:
        t->targetIndex = r;
        break;
    case 0xFF:
        t->targetIndex = 0;
        break;
    }
    t->target = &((Character *)gPlayers)[t->targetIndex];
    gQueenLeechTarget = t->target;
    QueenLeech_ChooseStep(t); /* choose the next step */
    /* Stop touching anyone (mark 1 of parts[33]), and put back its shadow (D_0023AFF8), the shapes attacks can hit, and
       its body sphere (the ball round its body that hits and walls test: four numbers kept in
       postureQuat, sphere and prevSphere). */
    t->parts[33] |= 1;
    t->shadowDef = D_0023AFF8[0];
    t->hitShape = VER(D_0023B000, D_24A000)[0];
    t->postureQuat = **D_006F4CCC[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    if ((u8)mode == 1) {
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
    }
}

/* Picks an attack at random for a player who came near.

   When the game runs it: from its waiting steps, when it notices a target within 1100 units.
   In: t, the Queen Leech. Out: nothing; one of the 16 action-and-step pairs in D_006FB920 is started, at piece 0xFF
   (just started). On a machine that does not run the Queen Leech, it is put to rest instead. A Queen Leech whose unk4
   is 1 (set from its room's set-up; what it marks is not known yet) always takes the wind-up strike.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_PickRandomAction(Thing *t) {
    if (QueenLeech_YieldToRoomOwner(t) == 0) {
        gQueenLeechRandom = random_number(1) & 0xF;
        t->act[0] = D_006FB920[gQueenLeechRandom][0];
        t->act[1] = D_006FB920[gQueenLeechRandom][1];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->randomAttack = 1; /* an attack picked at random is under way */
        if (t->unk4 == 1) {
            t->act[0] = QUEEN_LEECH_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 0;
        }
    }
}

/* Starts the swaying of the Queen Leech's 16 side joints.

   What the player sees: the joints do not all start together: each pair starts 12 ticks (a fifth of a second) after
   the pair before, so a wave runs down the body.
   When the game runs it: once, when the Queen Leech is set up.
   In: t, the Queen Leech (not read). Out: nothing; the 16 entries of gQueenLeechSwings are set.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_InitJointSwings(Enemy *t) {
    u8 rate = gFrameStep;
    s8 delay = 2;
    s16 i;
    s16 scale = rate;

    for (i = 0; i < 16; i++) {
        JointSwing *j = &gQueenLeechSwings[i];

        /* Each joint: its bone, its starting angle (0x666, about 9 degrees) and its speed (0x18A, about 2 degrees a
           tick), for the game's frame rate. Its slowing down (acceleration) starts at 0; the original multiplies the 0
           by the frame rate too. */
        j->phase = 0;
        j->bone = D_006FB960[i];
        j->angles.v[0] = 0;
        j->angles.v[1] = 0;
        j->angles.v[2] = 0x666;
        j->speed.v[2] = 0x18A;
        j->speed.v[2] *= scale;
        j->acceleration.v[2] = 0;
        j->acceleration.v[2] *= scale;
    }
    /* Each pair waits a little longer than the pair before it. */
    for (i = 0; i < 16; i += 2) {
        JointSwing *j = &gQueenLeechSwings[i];

        j[0].delay = delay / rate;
        j[1].delay = delay / rate;
        delay += 12;
    }
}

/* Moves one side joint on by one frame of its sway.

   When the game runs it: once a frame for each odd-numbered joint, from QueenLeech_Update.
   In: t, the Queen Leech (not read); index, which of the 16 joints. Out: nothing; the joint's angle changes.

   The joint's phases:
        0  wait for its turn to start
        1  swing out at full speed up to angle 0x71C (10 degrees)
        2  swing on, slowing, up to 0x18E2 (35 degrees); then turn back
        3  swing back down to 0x9F4 (14 degrees)
        4  swing back to 0x666 (9 degrees); then start again at phase 1
        5  wait, then phase 1 (nothing in the decompiled code sets phase 5)
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_StepJointSwing(Enemy *t, u8 index) {
    switch (gQueenLeechSwings[index].phase) {
    case 0:
        if (--gQueenLeechSwings[index].delay > 0) {
            break;
        }
        gQueenLeechSwings[index].phase = 1;
        /* Phase 0 then runs straight on into phase 1. */
    case 1:
        gQueenLeechSwings[index].angles.v[2] += gQueenLeechSwings[index].speed.v[2];
        if (gQueenLeechSwings[index].angles.v[2] > 0x71C) {
            gQueenLeechSwings[index].phase++;
            /* Slow the swing: 20 angle units (0x10000 a full turn) a 60th of a second, times gFrameStep. */
            gQueenLeechSwings[index].acceleration.v[2] = -20;
            gQueenLeechSwings[index].acceleration.v[2] *= gFrameStep;
        }
        break;
    case 2:
        gQueenLeechSwings[index].angles.v[2] += gQueenLeechSwings[index].speed.v[2];
        gQueenLeechSwings[index].speed.v[2] += gQueenLeechSwings[index].acceleration.v[2];
        if (gQueenLeechSwings[index].angles.v[2] > 0x18E2) {
            gQueenLeechSwings[index].phase++;
            /* Turn back. The original turns the slowing round too and then sets it to 0 at once. */
            gQueenLeechSwings[index].speed.v[2] = -gQueenLeechSwings[index].speed.v[2];
            gQueenLeechSwings[index].acceleration.v[2] = -gQueenLeechSwings[index].acceleration.v[2];
            gQueenLeechSwings[index].acceleration.v[2] = 0;
        }
        break;
    case 3:
        gQueenLeechSwings[index].angles.v[2] += gQueenLeechSwings[index].speed.v[2];
        gQueenLeechSwings[index].speed.v[2] += gQueenLeechSwings[index].acceleration.v[2];
        if (gQueenLeechSwings[index].angles.v[2] < 0x9F4) {
            gQueenLeechSwings[index].phase++;
        }
        break;
    case 4:
        gQueenLeechSwings[index].angles.v[2] += gQueenLeechSwings[index].speed.v[2];
        if (gQueenLeechSwings[index].angles.v[2] < 0x666) {
            gQueenLeechSwings[index].phase = 1;
            gQueenLeechSwings[index].speed.v[2] = 0x18A;
            gQueenLeechSwings[index].speed.v[2] *= gFrameStep;
        }
        break;
    case 5:
        if (--gQueenLeechSwings[index].delay <= 0) {
            gQueenLeechSwings[index].phase = 1;
        }
        break;
    }
}
