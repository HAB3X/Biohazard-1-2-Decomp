/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_choose_and_aim.c */
/* The alpha hunter, MA-124 (enemy type 22): choosing its next step, changing its motion, and aiming and turning at its
   target.

   When the game runs them: the hunter's steps call these as they run, every frame or when they change. Timers count
   frames, 30 a second in play (gFrameStep is 2 at 30 frames a second). Distances are game units; angles are 65536 to
   a full turn.

   The aim: each hunter keeps an aiming record in its own record (gHunterWork, which AlphaHunter_Update points at the
   hunter it runs). Its parts here are written by place: unk40 is "aiming
   on", unk44 the frames left in the present swing of the upper body, unk46 the turn for this frame, and unk4C the
   angles (three reached so far, three wanted).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
#include "actor_steps_f2.h"
#include "regis_licker.h"
#include "game_enemies_alpha_hunter_file_types.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_alpha_hunter.h"


extern WorkC *gHunterWork;
s32 AlphaHunter_TryStartAttack(Thing *t);
void AlphaHunter_StepAimJoints(Thing *t, s16 *v);
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
    f32 blend);

/* Starts action 1 at step 1 (roam) or, one time in four, step 0 (idle), and tells the other players; the player sees
   the hunter wander off or stand still. Steps call it when they end with no target to go for (a flinch, a hop, the
   idle loop, an appearance). In File 2 an enemy that another machine runs always idles.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_StartIdleOrRoam(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
#ifdef VERSION_F2
    if (!Enemy_IsRunByThisMachine(t)) {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2;
        t->act[1] = 0;
        AlphaHunter_SetStepTimers(t);
        return;
    }
#endif
    if (random_number(1) & 3) {
        t->nextStep = 1;
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_choose_action_f2.c. */
/* With a target: idles or roams when its interest in the target (a score it keeps for each player and NPC from what
   it sees) is under 250; else it tries to start an attack (AlphaHunter_TryStartAttack), and with none goes for the
   target (action 1, step 3). Steps call it when they end (a flinch, a hop, a swing).
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in alpha_hunter_choose_action_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ChooseNextAction(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        AlphaHunter_StartIdleOrRoam(t);
        return;
    }
    if (AlphaHunter_TryStartAttack(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 3;
        AlphaHunter_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Starts a new motion for the hunter, easing from the old one into it so the player sees a smooth change between
   moves; when it is already in that motion, the motion just runs on one frame. The easing (blend) lasts 10 ×
   gFrameStep (20 in normal play). In action 0 (being set up) there is no easing: blend 0, it snaps straight in. In
   action 1 (moving, which includes idling: its step 0) the blend is 5 × gFrameStep. Most of File 1's steps call it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ChangeMotion(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)gFrameStep;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            blend = 5.0f * (f32)(u32)gFrameStep;
        }
        Enemy_StartMotion(t, motion, 0.0f, blend);
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Moves the hunter to action act at step, starting at its first piece. It keeps the action and step it was in (for
   the steps that check where it came from), gives it fresh step timers, and sets what to tell the other players'
   machines (online): message 0x20 when the new action is 10 (reset), else 1. Steps call it whenever they hand over.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_ChangeAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    AlphaHunter_SetStepTimers(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Starts a new motion for the hunter with no easing: it snaps straight into the new pose instead of blending from the
   old one; when it is already in that motion, the motion just runs on one frame. Steps call it after a half-turn and
   when they need an instant change.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion) {
    if (t->motion != motion) {
        Enemy_StartMotion(t, motion, 0.0f, 0.0f);
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Clears the hunter's aiming record: aiming off, and all its angles and turns 0, so the upper body stops
   turning toward a target. The chase, the approach, the set-up and the attack start call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_ClearAim(void) {
    gHunterWork->unk4C[0] = gHunterWork->unk4C[1] = gHunterWork->unk4C[2] = gHunterWork->unk4C[3] =
        gHunterWork->unk4C[4] = gHunterWork->unk4C[5] = gHunterWork->unk46[0] = gHunterWork->unk46[1] =
            gHunterWork->unk46[2] = gHunterWork->unk40 = 0;
}

/* Aims the hunter's upper body at its target: what the player sees is its body turning to face them. With aim on and a
   target near (under 2000 game units) and ahead (within 0x6000, about 135 degrees, either side), the wanted angles
   are a lean of 0x1200 (about 25 degrees) and a turn toward the target; else the lean alone, facing straight ahead.
   When aiming was off it starts: the first swing takes 8 frames (the aiming record's frames left). Then
   AlphaHunter_StepAimJoints turns the body a share of the way. The moving steps call it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_AimBodyAtTarget(Thing *t, s32 aim) {
    s16 v[4];
    void *p = t->target;
    s32 ok;

    if (aim != 0) {
        if (p == NULL || !(t->targetDist < 2000.0f) || t->targetAngle > 0x5FFF || t->targetAngle < -0x5FFF) {
            gHunterWork->unk40 = 0;
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        ok = 0;
    }
    if (ok) {
        gHunterWork->unk4C[3] = 0x1200;
        gHunterWork->unk4C[0] = 0x1200;
        gHunterWork->unk4C[4] = t->targetAngle;
        gHunterWork->unk4C[5] = 0;
    } else {
        gHunterWork->unk4C[3] = 0x1200;
        gHunterWork->unk4C[0] = 0x1200;
        gHunterWork->unk4C[4] = 0;
        gHunterWork->unk4C[5] = 0;
        gHunterWork->unk40 = 0;
    }
    if (gHunterWork->unk40 == 0) {
        gHunterWork->unk44 = 8;
        gHunterWork->unk40 = 1;
    }
    v[0] = gHunterWork->unk4C[3];
    v[1] = gHunterWork->unk4C[4];
    v[2] = gHunterWork->unk4C[5];
    AlphaHunter_StepAimJoints(t, v);
}

/* Turns the hunter toward the point `to` by at most step a frame (angles: 65536 a full turn). The chase, the approach,
   backing away and running after the target call it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_TurnTowardPoint(Thing *t, f32 *to, s16 step) {
    s16 d = Geom_HeadingTo(t->pos, to) - t->rot[1];

    if (d <= step && d >= -step) {
        t->rot[1] += d;
    } else if (d > 0) {
        t->rot[1] += step;
    } else {
        t->rot[1] -= step;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Goes for its target: action 1, step 3 (the chase), with fresh step timers, and tells the other players' machines.
   Steps call it when they notice a target (idling, roaming, recovering).
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in alpha_hunter_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_StartChase(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->act[0] = 1;
    t->act[1] = 3;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts the hurt action (action 3) for a strong hit. AlphaHunter_TakeHit calls it when a hit lands.
     - in the air (noFloor: it is not on the floor): step 7, hop away then knocked down; posture 1
     - else by the hit's strength: 0 step 5, knocked down, posture 1; 1 step 6, fall after a strong hit; 2 step 2,
       fall then get up
   For steps 6 and 2 the posture is 2, or 1 when the hit landed in the one special place the game marks (hitWhere not
   0; which body part that is is not known yet).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_StartStrongHurt(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->noFloor != 0) {
        t->act[1] = 7;
        t->posture = 1;
    } else {
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 5;
            t->posture = 1;
            break;
        case 1:
            t->act[1] = 6;
            if (t->hitWhere == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            break;
        case 2:
            t->act[1] = 2;
            if (t->hitWhere == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            break;
        }
    }
}

/* Answers whether the hunter is falling or down from a hit: the hurt action (action 3) at step 2 (fall then get up),
   4 (fall), 5 (knocked down), 6 (fall after a strong hit) or 7 (hop then knocked down). AlphaHunter_TakeHit asks when
   a hit lands.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 AlphaHunter_IsInStrongHurt(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 6) {
        return 1;
    }
    return t->act[1] == 7;
}

/* Answers whether the hunter is lying down: the down action (action 4) at step 0 or 2. It lies there when it has no
   health left, and also for a while after a strong hit that did not kill it (AlphaHunter_FallAfterStrongHit). So the
   name says more than the test: a lying hunter answers 1 even with health left. AlphaHunter_TakeHit asks when a hit
   lands.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 AlphaHunter_IsDead(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    return t->act[1] == 2;
}

/* Answers whether the hunter is nearly back on its feet: in the down action (action 4), past frame 56 of its getting-up
   motion 0x10 (step 1, from pose 2) or frame 50 of motion 0x11 (step 3, from pose 1). AlphaHunter_TakeHit asks when
   a hit lands.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 AlphaHunter_IsGettingUpLate(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 1) {
        if (t->motion == 0x10 && !(t->layers[0].frame < 56.0f)) {
            return 1;
        }
    } else if (t->act[1] == 3) {
        if (t->motion == 0x11 && !(t->layers[0].frame < 50.0f)) {
            return 1;
        }
    }
    return 0;
}
