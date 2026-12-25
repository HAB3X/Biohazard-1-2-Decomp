/* BOTH GAMES | game > enemies > scissortail > scissortail_set_action.c */
/* Scissortail (type 36).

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

/* Starts action act at step step, keeping the old pair in unkBE8, with that step's timers, and tells the others (unkC36
   7).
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

/* Builds its matrix from its angles, and from the quaternion at 0xD18 when it clings to a surface, and moves it by this
   frame's pushes: 0xD8 in its own frame, 0xE4 in the world's. Both are used up. */
#pragma push

/* Written this way so it rebuilds the original exactly; the game plays the same. match: common-subexpression removal
   off, so field addresses are not kept in saved registers. */
#pragma opt_common_subs off

/* Builds the actor's matrix from its rotation (and posture quaternion), adds the local push turned by that matrix
   plus the world push to its position, then clears the pushes.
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

/* Mot_ChangeBlend: motion change blend.
   The frames to blend into motion over, from the motion being left (blend when none applies).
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

/* Starts motion with the blend and start frame that suit the change; the same motion just runs on.
   Name: from a community label, not checked against the game.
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Pieces 10 and 11: motion 6 to its end, then back to piece 0.
   Name: from a community label, not checked against the game.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_PlayMotion6(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 6);
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

#ifdef VERSION_F2
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_interaction_checks_f2.c. */
/* Picks what to do about its target. Without one it goes on as it was; when it knows the target too little (unkBF8
   under 250) it idles. Otherwise Scissortail_ChooseActionFromResponse picks; after that it runs (action 1 step 5)
   before an attack, turns (step 8) when the target is well off to the side, and ends the run with piece 10.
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

/* Idles: action 1 at step 0 or, when it was already idling, at random step 0, 1, 3 or (mostly) 2; coming from a run
   (step 5) it starts at piece 10. In room 0x12 of scenario 1 a probe point it has reached comes first.
   Name: from a community label, not checked against the game.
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

/* Starts a jump or fall: from its upward speed v (0xAC), the height h to fall and the gravity step, works out how many
   frames it takes (unkE).
   Name: from a community label, not checked against the game.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_StartJumpOrFall(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    t->forward[1] = v;
    t->unkD0 = step;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* NOT USED BY FILE 2: its own is in game/player/player_28_f2.c. */
/* Starts motion 8 (k 2, 6, 10 or 0x10), 9 (k 7 or 0xB) or 0 from its beginning.
   Name: from a community label, not checked against the game.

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
