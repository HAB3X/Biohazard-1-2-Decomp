/* BOTH GAMES | game > enemies > scissortail > scissortail_set_action.c */
/* Scissortail (type 36): starting an action, placing it for drawing, starting its animations, reacting to its target
   and idling.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "game_enemies_scissortail_decls.h"
#include "enums/scenario.h"
#include "enums/act_scissortail.h"

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
#ifdef VERSION_F2
#ifdef VERSION_F2
void Scissortail_SetStepTimersF2();
#endif
#endif
void Scissortail_StartMotion(Thing *t, s32 motion);
void Scissortail_StartIdle(Thing *t);

/* Starts action act at step step from its first piece, keeping the old action and step in prevAct (at 0xBE8), with
   that step's timers (File 2 sets them with its own copy, Scissortail_SetStepTimersF2); online, message 7
   (tellOthers, at 0xC36) tells the other players. Its steps call it whenever they hand over to the next.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_SetAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
#ifdef VERSION_F2
    Scissortail_SetStepTimersF2(t);
#else
    Scissortail_SetStepTimers(t);
#endif
    t->tellOthers = 7;
}

#pragma push

/* Code note: one compiler setting is switched off for the next function so the rebuilt code is the same (match:
   common-subexpression removal off, so field addresses are not kept in saved registers). */
#pragma opt_common_subs off

/* Places and turns the scissortail for drawing each frame, so you see it where it is, turned the right way and flat on
   its wall. It builds its matrix (the table of 16 numbers the game draws a model with: its turn and its place) from
   its angles and, when it clings to a surface, its tilt (four numbers at 0xD18). It moves by this frame's two pushes:
   pushLocal (in its own directions, turned the way it faces) and pushWorld (in the room's directions), then clears
   both. Scissortail_Update, Scissortail_ClingToWall, Scissortail_FollowSurfaceEdge and
   Scissortail_AlignToSurfaceAndMove
   call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_BuildMatrixAndMove(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    if (t->posture) {
        flQuatCnv(&FIELD(t, f32, VER(0xD18, 0xD30)), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &t->pushLocal[0], m);
    t->pos[0] += v[0] + t->pushWorld[0];
    t->pos[1] += v[1] + t->pushWorld[1];
    t->pos[2] += v[2] + t->pushWorld[2];
    t->pushLocal[2] = 0.0f;
    t->pushLocal[1] = 0.0f;
    t->pushLocal[0] = 0.0f;
    t->pushWorld[2] = 0.0f;
    t->pushWorld[1] = 0.0f;
    t->pushWorld[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

#pragma pop

#ifdef VERSION_F2
#endif

/* Mot_ChangeBlend: Mot stands for motion.
   How many frames to mix the old animation into the new one (blend), so the change looks smooth;
   Scissortail_StartMotion
   asks it. Not on its very first action (prevAct[0] 0: just placed). Moving about: from its turning motions (0x10,
   0x11) or 0x15, 20 frames; from its surface-turn motions (10 to 15), none; else 10 frames, except to or from its
   coming-out motions (0x29 to 0x2E), which keep the blend given. Attacking: into the crouch before a leap (0x13), 20
   frames.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline f32 Mot_ChangeBlend(Thing *t, s32 motion, s32 cur, f32 blend) {
    if (t->prevAct[0] == 0) {
        return blend;
    }
    if (t->act[0] == 1) {
        if (cur == 0x15 || cur == 0x10 || cur == 0x11) {
            blend = 20.0f;
        } else if (cur == 10 || cur == 11 || cur == 12 || cur == 13 || cur == 14 || cur == 0xF) {
            blend = 0.0f;
        } else if (cur != 0x29 && motion != 0x29 && cur != 0x2A && motion != 0x2A && motion != 0x2C &&
                   motion != 0x2D && motion != 0x2E) {
            blend = 10.0f;
        }
    } else if (t->act[0] == SCISSORTAIL_ACT_RUN_ATTACK_ACTION) {
        if (motion == 0x13) {
            blend = 20.0f;
        }
    }
    return blend;
}

/* Starts one of the scissortail's animations (motion), mixed in over the frames Mot_ChangeBlend gives; an animation
   already playing just moves on a frame. Its steps call it each time they change animation. Two start part-way:
   its waiting motion 3, after motions 3 to 5, 0x1E, 0x1F or 0x12, starts at animation frame 68 (picking up where
   those leave off); motion 0x1A starts at the frame kept in unkC40 (then cleared; Scissortail_GetUpWhenTargeted puts
   156 there).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Scissortail_StartMotion(Thing *t, s32 motion) {
    f32 start;
    f32 blend;
    s32 cur = t->motion;

    blend = start = 0.0f;
    if (cur != motion) {
        blend = Mot_ChangeBlend(t, motion, cur, blend);
        if (motion == 3 && ((cur >= 3 && cur <= 5) || cur == 0x1E || cur == 0x1F || cur == 0x12)) {
            start = 68.0f;
        } else if (motion == 0x1A) {
            start = t->unkC40;
            t->unkC40 = 0.0f;
        }

#ifdef VERSION_F2 /* File 2's own version of the function */
        Enemy_StartMotionF2(t, motion, start, blend);
#else
        Enemy_StartMotion(t, motion, start, blend);
#endif
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Pieces 10 and 11 of its moving-about steps: you see the scissortail get ready (motion 6, played to its end); then
   the step starts at piece 0. Steps that start straight after a hold facing the target (step 5) begin here.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Scissortail_PlayMotion6(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 6);
        break;
    case 11:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

#ifdef VERSION_F2
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_interaction_checks_f2.c. */
/* Picks what to do about its target; its steps call it when they end or someone comes near. You see it start a chase,
   an attack, a turn or an idle. Without a target it goes on as it was; with too little interest in the target (under
   250; interest builds while it senses someone, 4000 is strong) it idles. Otherwise
   Scissortail_ChooseActionFromResponse picks, and then: a slash (attack step 0) not straight after holding facing the
   target becomes that hold first (action 1, step 5, from piece 5: one waiting motion, then react again); a hold with
   the target more than 0x800 (about 11 degrees) to the side turns to face it first (step 8, the hold waiting in
   act[3]); any other move straight after a hold starts at piece 10 (Scissortail_PlayMotion6). Online, message 7
   tells the others.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in player_interaction_checks_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_ReactToTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        Scissortail_StartIdle(t);
        return;
    }
    if ((s8)Scissortail_ChooseActionFromResponse(t) < 0) {
        return;
    }
    if (t->act[0] == SCISSORTAIL_ACT_RUN_ATTACK_ACTION && t->act[1] == 0 &&
        !(t->prevAct[0] == 1 && t->prevAct[1] == 5)) {
        t->act[0] = 1;
        t->act[1] = 5;
        t->act[2] = 5;
    } else if (t->act[0] == 1 && t->act[1] == 5) {
        if (t->targetAngle < -0x800 || t->targetAngle > 0x800) {
            t->act[0] = 1;
            t->act[3] = t->act[1];
            t->act[1] = 8;
            t->act[2] = 0;
        }
    } else if (t->prevAct[0] == 1 && t->prevAct[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[2] = 10;
    }
    Scissortail_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Starts one of the scissortail's idle steps (action 1): step 0 or, when it was already idling (steps 0 to 3), at
   random out of 16: step 0 once, step 1 once, step 3 once, and step 2 (walk its route) the other 13. Coming from a
   hold facing its target (step 5) it starts at piece 10. In the Outbreak scenario (1), room 0x12, a probe point it
   has reached comes first (Scissortail_StartProbeStep: points by the room's gates).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_StartIdle(Thing *t) {
    if (gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 0x12 && (s8)Scissortail_StartProbeStep(t)) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] >= 0 && t->act[1] < 4) {
        switch (random_number(1) & 0xF) {
        case 0:
            t->nextStep = 0;
            break;
        case 1:
            t->nextStep = 1;
            break;
        case 2:
            t->nextStep = 3;
            break;
        default:
            t->nextStep = 2;
            break;
        }
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    if (t->prevAct[0] == 1 && t->prevAct[1] == 5) {
        t->act[2] = 10;
    }
    Scissortail_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Starts a jump or fall: it keeps its upward speed v (forward[1], at 0xAC) and the pull of gravity for one frame
   (unkD0: gFrameStep game units a frame), and works out how many frames the fall of height h takes (timer1, at 0xE),
   by the usual falling-distance sum. Its hurt and coming-back steps call it as it is knocked off or drops.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Scissortail_StartJumpOrFall(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    t->forward[1] = v;
    t->unkD0 = step;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* NOT USED BY FILE 2: its own is in game/player/player_28_f2.c. */
/* After a surface turn (Scissortail_StepSurfaceTurn), starts again the animation of the step it was in (k, an action
   1 step): its walking motion (8) for the route walk and walking steps (2, 6, 10 and 16), its running motion (9) for
   the running steps (7 and 11), else its standing motion (0).
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 has its own, in player_28_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_StartMotion8Or9(Thing *t, s8 k) {
    switch (k) {
    case 2:
    case 6:
    case 10:
    case 0x10:
        Scissortail_StartMotion(t, 8);
        break;
    case 7:
    case 0xB:
        Scissortail_StartMotion(t, 9);
        break;
    default:
        Scissortail_StartMotion(t, 0);
        break;
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
