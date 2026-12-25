/* FILE 1 ONLY | game > enemies > zombie > zombie_hidden_waits_f1.c */
/* Zombie (type 1), File 1 only: action 5, where the zombie waits hidden (the hide-then functions,
   Zombie_WaitForRelease),
   reappears (Zombie_Reappear, Zombie_ShrinkAndRelocate), fades out (Zombie_FadeOutBody), or drops in
   (Zombie_DropOnFlag, Zombie_DropToFloor) once its enemy set releases it.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "player_movement.h"
#include "giant_spider_f1_decls.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_zombie.h"

/* Tells whether event flag id is set.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 EvFlag_IsSet(s32 id) {
    u8 flag = id;
    u32 word = gWorldState.flagBanks[6][flag >> 5];

    return (word & (1U << (flag & 0x1F))) != 0;
}

f32 Angle_Sin16(s16 a);

extern f32 gEnemySpeedsColumn1[];
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
void Enemy_EndAction(Thing *t);

/* The wait at 0xC and the goal at 0xC44, which thing.h has as bytes. */
typedef struct {
    u8 pad0[0xC];
    s16 wait;
    u8 padE[0xC44 - 0xE];
    f32 goal[3];
} ChaseView;
extern Row60W D_0071A040[];
extern Row60W D_0071A044[];
extern Row60W D_0071A048[];
void Enemy_ResetColour(Thing *t);
extern Row60 D_0071A054[];
extern Row60 D_0071A073[];
extern Row60S D_0071A06E[];

/* Moves the zombie five units toward a point on the ground plane, unless it is already close enough.
   Called by Zombie_GoToTargetNodeLoop, Zombie_GoToTargetNodeProbe and Zombie_GoToTargetNodeTurn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_StepTowardPoint(Thing *t, f32 *goal, f32 threshold) {
    f32 dx;
    f32 dz;
    s16 angle;

    dx = goal[0] - t->pos[0];
    dz = goal[2] - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) < threshold)) {
        angle = Geom_HeadingTo(t->pos, goal);
        t->pos[0] += 5.0f * Angle_Sin16(angle);
        t->pos[2] += 5.0f * Angle_Cos16(angle);
    }
}

/* Chases its goal, turning toward it, then picks the next step of action 1 from whether it has a target and which
   way the slope runs; when its wait ends it picks what to do next.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseGoalThenChooseStep(Thing *t) {
    ChaseView *v = (ChaseView *)t;

    Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn1[t->speedRow * 3]); /* move the animation on by one frame */
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, v->goal, t->turnSpeed / 4);
    if (v->wait <= 0) {
        if (Zombie_CanChaseTarget(t) != 0 &&
            Zombie_ChooseActionByTargetHeight(t) != 0) {
            return;
        }
    } else {
        if (--v->wait <= 0) {
            v->wait = 0;
        }
    }
    if (!(t->enemyFlags & 0x800)) {
        Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
    } else if (t->unkD45 == 1) {
        Enemy_EnterAction(t, 1, 7); /* to Zombie_ChaseSlopePlus */
    } else if (t->unkD45 == -1) {
        Enemy_EnterAction(t, 1, 8); /* to Zombie_ChaseSlopeMinus */
    } else {
        if (--t->timer1 <= 0) {
            Enemy_EndAction(t);
        }
    }
}

/* The zombie shrinks out of sight, reappears at one of four places at full health and starts its first action.
   Runs every frame it is in action 4 (Zombie_Downed), step 7.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ShrinkAndRelocate(Thing *t) {
    f32 scale;
    CrowdPlace *place;

    gEnemySets[t->set].dead &= 0xF7;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, 0x32, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        break;
    case 1:
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, 0x33, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        break;
    case 5:
        t->scale[1] -= D_00239E78;
        if (t->scale[1] <= D_00239CCC) {
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            t->hp = t->maxHp;
            scale = Enemy_GetScale(t);
            t->scale[2] = scale;
            t->scale[1] = scale;
            t->scale[0] = scale;
            place = D_006E3F30[0] + (random_number(1) & 3);
            *(Vec3 *)t->pos = *(Vec3 *)place->pos;
            t->timer0 = 2;
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 6:
        if (--t->timer0 < 0) {
            t->visible = 1; /* drawn */
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* Action 4, step 8 (gZombieDownSteps), reappearing: waits at the stored place of its enemy set; when the room's owner
   allows it and its slot is free, it refills its health, shows itself and goes back to walking (action 1 step 24,
   Zombie_StandAtPlacement).
   Runs every frame it is in action 4 (Zombie_Downed), step 8.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Reappear(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0, 0);
        t->pos[0] = D_0071A040[t->set].v;
        t->pos[1] = D_0071A044[t->set].v;
        t->pos[2] = D_0071A048[t->set].v;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySets[t->set].dead = 0;
                t->hp = t->maxHp;
                t->visible = 1; /* drawn */
                t->knockDown = 0;
                Enemy_EnterAction(t, 1, 0x18);
            }
        }
        break;
    case 5:
        t->act[2] = 1;
        t->visible = 0; /* not drawn */
        break;
    }
}

/* Action 4, step 9 (gZombieDownSteps), fading out: starts its lying motion, counts 20 frames, then lowers its colour by
   8 a frame until it is gone and hides it.
   Runs every frame it is in action 4 (Zombie_Downed), step 9.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_FadeOutBody(Thing *t) {
    u8 c;

    t->moveFlags = 4;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 8;
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            Enemy_ResetColour(t);
        } else {
            t->color[0] -= 8;
        }
        c = t->color[0];
        t->color[2] = c;
        t->color[1] = c;
        t->color[3] = c;
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
        t->visible = 0; /* not drawn */
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0; /* not drawn */
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    }
}

/* Action 5, hidden wait: copies the values of its enemy set, stays hidden until the set is ready, waits the set's
   seconds, then saves its state and starts action 7, step 6 (the door).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenEnterByDoor(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = gEnemySets[t->set].startDelay % 8;
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 7, 6); /* to Zombie_ComeInLinkedDoor */
        }
        break;
    }
}

/* The zombie waits hidden at its set's place until the set releases it, then plays the motion of the door it stands
   at, or starts its first action.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitForRelease(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        Char_StartDoorOrPose(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        Zombie_SetMotionBlend(t, 0x57, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 > 0) {
            return;
        }
        t->act[2]++; /* on to the next piece */
        t->doorPending = 0;
        t->doorAction = 0;
        Char_StartDoorOrPose(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) {
            return;
        }
        switch (t->doorAction) {
        case 1:
        case 3:
        case 5:
            Zombie_SetMotionBlend(t, 0x5B, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            return;
        case 2:
        case 4:
        case 6:
            Zombie_SetMotionBlend(t, 0x5C, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            return;
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->noHitTimer = 0;
            Enemy_SaveOldActionAndEnd(t);
        }
        return;
    }
}


/* The zombie holds the first frame of its motion until its enemy set is released, then plays it out and turns round.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 8.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HoldUntilReleased(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    /* File 1 sets them up again before looking at the step. */
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 4;
        Zombie_SetMotionBlend(t, 0x3B, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] += -0x8000;
            Zombie_SetMotion(t, 0, 0);
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* Action 5, hidden wait: waits for its enemy set and the set's seconds, then plays two motions in view of the
   players and goes to action 4 step 12 (Zombie_GetUpBlend).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 10.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenFallIn(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        t->enemyFlags &= ~8;
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x56, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x24, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* The zombie plays its two leaving motions, waits for its set to release it, sets the event flag its parameters
   name and goes on to its next action.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 11.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SetFlagAndLeave(Thing *t) {
    s32 id;
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotionBlend(t, 0x57, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x58, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, (u32)t->params[7] / 10.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 3:
        t->enemyFlags &= ~8;
        Actor_AdvanceMotionTracks(t, (u32)t->params[7] / 10.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            id = t->params[5];
            if (id != 0) {
                flag = id;
                if (!EvFlag_IsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        /* fall through */
    case 5:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    }
}


/* Action 5, hidden wait: stays hidden until its enemy set is released, shows itself and waits the set's seconds,
   then plays motion 8 for params[5] x 10 frames and ends the action (Enemy_EndAction picks what its kind does next).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 14.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_AppearAfterDelay(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        Zombie_SetMotionBlend(t, 1, 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[5] * 0xA;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EndAction(t);
        }
        break;
    }
}

/* Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then plays its
   walking motion four cycles and goes to action 4 step 12 (Zombie_GetUpBlend).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 18.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenWalkIn(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 4;
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0xA, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                Enemy_EnterAction(t, 4, 0xC);
            }
        }
        break;
    }
}

/* Action 5, hidden wait: keeps it hidden until its enemy set is ready and the set's seconds pass, then shows it and
   picks its first step for its kind.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 19.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenShowAndChoose(Thing *t) {
    s16 secs;

    t->visible = 0; /* not drawn */
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->visible = 1; /* drawn */
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then plays its get-
   up motion and the one after it and goes to action 4 step 12 (Zombie_GetUpBlend).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 20.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenGetUp(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x36, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x68, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* The zombie waits hidden for its set's delay, plays four motions in turn, sets the event flag its parameters name
   and goes on to its next action.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 21.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RunMotionChain(Thing *t) {
    u8 flag;
    u32 word;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        t->unkC37 = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x36, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 8, 0);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x57, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 0x58, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            flag = t->params[5];
            word = gWorldState.flagBanks[6][flag >> 5];
            if (!(word & (1U << (flag & 0x1F)))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Zombie_SetMotionBlend(t, 0x68, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
            Enemy_ClearAndSendEvent(t, 0);
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    }
}


/* Action 5, hidden wait: stays hidden until its enemy set is ready, waits the set's seconds, shows it walking for a
   number of tenths of a second its parameters name, then saves its state and picks its first step for its kind.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 25.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenWalkForAWhile(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->posture = 0;
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->timer1 = t->params[5] * 0xA;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* The zombie waits hidden until its set releases it, then walks to the route point its parameters name with one of
   four motions and hides again; a flag already set skips the walk.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 27.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkToRoutePoint(Thing *t) {
    f32 dx;
    f32 dz;
    RouteMotions motions = D_0023AE18;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2] = 2;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Nav_GetNodePos((f32 *)t->goalPos, t->params[6]);
            Zombie_SetMotionBlend(t, motions.id[t->params[7] & 3], 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Enemy_TurnTowardPoint(t, (f32 *)t->goalPos, t->turnSpeed);
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        dx = ((f32 *)t->goalPos)[0] - t->pos[0];
        dz = ((f32 *)t->goalPos)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->visible = 0; /* not drawn */
        break;
    }
}


/* The zombie waits hidden until its set releases it, then appears and waits for an event flag, which starts its
   fall; a flag already set skips all of it.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 28.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_DropOnFlag(Thing *t) {
    Vec3 step = D_006E5680;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 4;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x58, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 2.5f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 54.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[6] * 60 / gFrameStep;
            t->accel[1] = -8.0f;
        }
        break;
    case 3:
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= (f32)-10000) {
            t->pos[1] = (f32)-10000;
        }
        t->accel[1] -= gPushLimitShare;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        flvecRotY(&step.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += step.x;
        t->pos[2] += step.z;
        if (t->motionTracks[0].frame < 90.0f) {
            Actor_AdvanceMotionTracks(t, D_00239E74); /* move the animation on by one frame */
        }
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
        }
        break;
    case 4:
        t->visible = 0; /* not drawn */
        break;
    }
}


/* The zombie waits hidden for an event flag and a delay, then drops to the floor and plays its landing motions; a
   flag already set skips all of it.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 32.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_DropToFloor(Thing *t) {
    f32 floor;
    u8 kind;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 7;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x24, 0);
        }
        break;
    case 3:
        t->noFloor = 1; /* it is not put on the floor */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 40.0f)) {
            t->act[2]++; /* on to the next piece */
            t->accel[1] = -12.0f;
        }
        break;
    case 4:
        t->noFloor = 1; /* it is not put on the floor */
        if (t->motionTracks[0].frame < 50.0f) {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= floor) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = floor;
        }
        t->accel[1] -= 4.5f;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        break;
    case 5:
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x33, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 6:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 7:
        t->visible = 0; /* not drawn */
        break;
    }
}


/* Action 5, hidden wait: stays hidden until its enemy set is ready, waits the set's seconds, then starts its swipe
   (action 2 step 11, Zombie_Swipe).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 35.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenAttackIn(Thing *t) {
    s16 secs;

    t->moveFlags = 0xD;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
    case 1:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->visible = 1; /* drawn */
            t->act[0] = ZOMBIE_ACT_RUN_GRAB;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
