/* FILE 1 ONLY | game > enemies > thanatos > thanatos_f1.c */
/* Thanatos Tyrant (type 43).

   t->act[0] is its action, t->act[1] the step of that action and t->act[2] the piece, where in the step it is (0xFF:
   start, and tell the others). The functions of its actions are in D_00707AB0, in order: Thanatos_SetUp (setting up),
   Thanatos_Roam (walking its route), Thanatos_Attack, Thanatos_Hurt (hurt), Thanatos_SlideToSavedSpot (sliding to a
   saved place), Thanatos_Wait (waiting), Thanatos_Chase, Thanatos_RunTargetAction, Thanatos_GoToNextRoom (heading for
   the next room), Thanatos_ComeIntoRoom (coming into a room) and Thanatos_Hidden (hidden).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "thanatos.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_thanatos_decls.h"
#include "game_rooms_decls.h"
#include "enemy_splash.h"
#include "hit_shapes_decls.h"
#include "enums/act_thanatos.h"
#include "thanatos_f1_decls.h"
#include "game_enemies_thanatos_types.h"

/* The next point of its route. */

/* The door it is heading for, and where to stand for it. */
typedef struct {
    u8 pad0[0xABC];
    Vec3 saved;             /* 0xABC */
    s32 savedYaw;           /* 0xAC8 */
    s32 padACC;
    u8 link;                /* 0xAD0: the door's switch */
} LinkView;

extern u8 gFrameStep;
extern void *gThanatosTarget;

s32 Enemy_PickTarget(Thing *t, s32 range);
u32 func_006C21E0(Thing *t);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
u8 flGetHierarchySI(f32 *pos, s32 idx);
void Nav_GetNodePos(f32 *out, s32 i);
void Thanatos_ChooseNext(Thing *t);
s16 Enemy_TurnTowardPos(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);
void Enemy_ForgetTargets(Thing *t);
s32 Char_StartDoorOrPose(s32 mode, s32 id, Thing *t);
void Camera_AskForKind5View(f32 a, s32 b, s32 c, s16 d);
s32 Enemy_IsRunByThisMachine(Thing *t);

/* Written this way so it rebuilds the original exactly; the game plays the same. match: the divisor is read first.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s16 Identity_S16(s16 v) {
    return v;
}

/* Action 0, setting up: runs the function of its current step.
   Runs every frame it is in action 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_SetUp(Thing *t) {
    D_0023B298[t->act[1]](t);
}

/* Action 10: hides it and takes it out of play.
   Runs every frame it is in action 10.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Hidden(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
}

/* Action 1, walking its route: runs the function of its current step.
   Runs every frame it is in action 1.
   Steps (jtbl_00707AE0): 0 Thanatos_WanderStep, 1 Thanatos_TurnAndWaitStep, 2 func_006BFE80, 3 func_006BFE80, 4
   func_006C0220.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Roam(Thing *t) {
    jtbl_00707AE0[t->act[1]](t);
}

/* Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within 100.
   Goes for a target as soon as it has one; now and then stops to wait (action 5), and starts step 4 when
   Thanatos_ShouldLeaveForTarget
   says so. Pieces 2 and 3 turn it half round when the first node is behind it.
   Runs every frame it is in action 1 (Thanatos_Roam), step 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_WanderStep(Thing *t) {
    GoalView *g = (GoalView *)t;
    f32 speed;
    s8 from;

    t->parts[33] |= 1;
    if (t->unkD65 == 0 && Enemy_PickTarget(t, 0xFA)) {
        Thanatos_PickSpottedAction(t);
        if (t->act[0] == THANATOS_ACT_ROAM) {
            if (t->act[1] == 0) {
                speed = (f32)func_006C21E0(t);
                if (speed) {
                    t->act[1] = 1;
                    t->parts[33] = 0;
                    /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                    or_primary_motion_track_flags_82(t);
                    Thanatos_SetMotion(t, 4, 0, speed, 10.0f);
                    return;
                }
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = flGetHierarchySI(t->pos, Thanatos_GetRoomFloorBand(t->room, t->pos));
        Nav_GetNodePos(&g->goal.x, t->nextNode);
        if (t->nextNode == 0xFF) {
            Thanatos_ChooseNext(t);
            return;
        }
        if ((u16)t->layers[0].motion != 0xC8) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        if (Enemy_IsInView(&t->actor, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            Thanatos_SetMotion(t, 7, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(t);
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        if ((u16)t->layers[0].motion != 0x6E) {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 1:
        gThanatosDx = g->goal.x - t->pos[0];
        gThanatosDz = g->goal.z - t->pos[2];
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (gThanatosDistance <= 100.0f) {
            gThanatosRandom = random_number(1) & 0xF;
            if (gThanatosRandom > 0xD) {
                t->act[0] = THANATOS_ACT_WAIT;
                t->act[1] = gThanatosRandom & 1;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
                return;
            }
            from = t->node;
            t->node = t->nextNode;
            t->nextNode = Nav_RandomNeighbour(&g->goal.x, t->pos, from, 0);
            if (t->nextNode == 0xFF) {
                Thanatos_ChooseNext(t);
                return;
            }
            t->tellOthers = 0x44;
            t->act[2] = 1;
            t->timer1 = D_0023B2F8[random_number(1) & 3];
            t->timer1 = t->timer1 / gFrameStep;
        }
        if (t->targetHidden != 0) {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed2, 0xE38, 0);
        } else {
            t->rot[1] += Enemy_TurnTowardPos(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (Thanatos_ShouldLeaveForTarget(t) != 0) {
            t->act[0] = THANATOS_ACT_ROAM;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 4 / gFrameStep;
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    if (--t->timer1 <= 0) {
        Thanatos_ChooseNext(t);
    }
}

/* Whether attack kind (1 to 3) still reaches its target: returns kind, or 0 when the target is further than 300, 150 or
   200. An enemy that doesn't know the target well (under 250) always gets kind back.
   Called by Thanatos_ChaseRunStep (still assembly).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 filter_kind_by_distance(Thing *t, s32 kind) {
    if (t->interest[0][t->targetIndex] < 250) {
        return kind;
    }
    switch ((u8)kind) {
    case 1:
        if (t->targetDist <= 300.0f) {
            return 1;
        }
        break;
    case 2:
        if (t->targetDist <= 150.0f) {
            return 2;
        }
        break;
    case 3:
        if (t->targetDist <= 200.0f) {
            return 3;
        }
        break;
    }
    return 0;
}

/* Action 8, heading for the next room: runs the function of its current step.
   Runs every frame it is in action 8.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_GoToNextRoom(Thing *t) {
    D_0023B2A0[t->act[1]](t);
}

/* Action 9, coming into a room: takes it out of play and runs the function of its current step.
   Runs every frame it is in action 9.
   Steps (jtbl_00707B38): 0 Thanatos_StepDoorBreakthrough, 1 Thanatos_BurstIntoRoom, 2 Thanatos_PauseAfterEntryStep.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ComeIntoRoom(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    jtbl_00707B38[t->act[1]](t);
}

/* Puts it where it comes into the room: in rooms 0x51, 0x53, 0x56 and 0x5B at a fixed place and heading, returning 1 in
   0x53 and 0x5B while event flag 0x3E or 0x6C is not set yet, else 0; in any other room at door id, returning 2.
   Called by Thanatos_StepDoorBreakthrough and Thanatos_StepDoorBreakthroughF2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_PlaceAtRoomEntry(Thing *t, u8 id) {
    switch (t->room) {
    case 0x51:
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 9168.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x53:
        if (gWorldState.flagBanks[6][1] & 0x40000000) {
            t->pos[0] = 6945.0f;
            t->pos[1] = 0.0f;
            t->pos[2] = 8954.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 8918.0f;
        t->rot[1] = 0;
        return 1;
    case 0x56:
        t->pos[0] = 8429.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 8156.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x5B:
        if (gWorldState.flagBanks[6][3] & 0x1000) {
            t->pos[0] = 8429.0f;
            t->pos[1] = 400.0f;
            t->pos[2] = 8043.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 8428.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 7985.0f;
        t->rot[1] = 0;
        return 1;
    default:
        Char_StartDoorOrPose(2, (u8)(id - 0x10), t);
        return 2;
    }
}

/* Action 9, step 1: comes into room 0x53 or 91. From frame 26 of the motion it sets the room's event flag (0x3E or
   0x6C) and shakes the camera; after the motion and two seconds more it picks its next action, having forgotten
   everyone.
   Runs every frame it is in action 9 (Thanatos_ComeIntoRoom), step 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_BurstIntoRoom(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 26.0f)) {
            t->act[2]++; /* on to the next piece */
            switch (t->room) {
            case 0x53:
                EvFlag_PutAsOurs(0x3E, 1);
                Camera_AskForKind5View(2.0f, 0, 0, 30 / gFrameStep);
                break;
            case 0x5B:
                EvFlag_PutAsOurs(0x6C, 1);
                Camera_AskForKind5View(2.0f, 0, 0, 30 / gFrameStep);
                break;
            }
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 120 / gFrameStep;
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            Thanatos_ChooseNext(t);
            Enemy_ForgetTargets(t);
        }
        break;
    }
}

/* Between frames 240 and 770 of the motion D_0070950A[0], turns it a quarter turn and clears the turn of bone 1.
   It takes the five arguments its caller passes (Thanatos_SetMotion) and reads only t.
   Called by Thanatos_SetMotion.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void turn_yaw_quarter_in_frame_window(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (D_0070950A[0] == (u16)t->layers[0].motion) {
        if (!(t->layers[0].frame < 240.0f) && t->layers[0].frame <= 770.0f) {
            t->rot[1] += 0x4000;
            flmatInit33(((FlBone **)t->model->blockTable)[1]->local[0]);
            return;
        }
    }
}

/* Online, tells the others about this frame's event (unkC36).
   Called by Thanatos_Update.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void forward_actor_6f18a0_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        Enemy_SendChangedMessage(t, t->tellOthers);
    }
}

/* When another player's console runs this enemy, makes it wait (action 5) for a random time and returns 1; else returns
   0.
   Called by Thanatos_ChooseNext, Thanatos_PickAttack, Thanatos_PickCalmAction and Thanatos_PickSpottedAction.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Thanatos_WaitIfNotRoomOwner(Thing *t) {
    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        t->act[0] = THANATOS_ACT_WAIT;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Whether bit 0x40 of byte 0x143 is set.
   Called by Thanatos_TakeHit.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_006C4DA0(Thing *t) {
    return (t->hitFlags & 0x40) != 0;
}

/* Whether the saved action (0xCC2) is 1, 5 or 6.
   File 1 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: both arms test the same
   actions, as the original has two copies.
   Called by test_actor_6f18a0_cached_target_range.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 test_actor_6f18a0_target_class_is_one(Thing *t) {
    u8 act = t->slideAct[0];

    if (act == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    } else {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    }
    return 0;
}

/* Action 4: slides to a saved place over 20 frames (position and heading in equal parts), walking when it is near and
   in motion 4 when it is far, then goes back to the saved action, step and timers.
   Runs every frame it is in action 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_SlideToSavedSpot(Thing *t) {
    u8 step;
    s16 n;

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->slideTime = 20;
        t->slideStep[0] /= (f32)t->slideTime;
        t->slideStep[1] /= (f32)t->slideTime;
        t->slideStep[2] /= (f32)t->slideTime;
        t->slideTurn /= Identity_S16(t->slideTime);
        if (((SavedTargetThing *)t)->farBand != 0) {
            Thanatos_SetMotion(t, 4, 0, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else {
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        n = t->slideTime - 1;
        t->slideTime = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}


f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void Actor_MoveByMotionStep(Thing *t);
void Char_RotatedDisplacement(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 se, s32 unused);
void forward_actor_6f18a0_one(Thing *t);
s32 Enemy_IsSetInOtherRoom(Thing *t);

/* The Thanatos's update, once a frame. A Thanatos with a def entry runs Thanatos_UpdateScripted instead. Otherwise it
   saves where it was, clears the frame's flags and motion move, measures how far its target is, watches for the players
   (not in actions 3, 4 and 10), answers a pending hit (not in actions 0 and 4) and runs the function of its action
   (D_00707AB0). Then it moves by its motion (by its motion's step when D_0023BFE0 is set), roars every 30 frames (not
   in action 10), and hides when its set's room is not ours.
   File 1 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the action tests are
   switches, with the cases in the original's compare order.
   Where it sits: row 22 of D_006D7110.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Update(Thing *t) {
    if (t->def != 0) {
        Thanatos_UpdateScripted(t);
        return;
    }
    gThanatosTarget = t->target;
    count_frames_in_same_cell(t);
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ThanatosRot4 *)t->prevRot = *(ThanatosRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    t->noHitTimer = 0;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    D_0023BFE0 = 0;
    t->rootMove[0] = t->rootMove[1] = t->rootMove[2] = 0.0f;
    if ((gThanatosTarget = t->target) != NULL) {
        t->targetDist = Enemy_GetPlayerDistance(t, ((Thing *)gThanatosTarget)->kind);
    }
    switch (t->act[0]) {
    case THANATOS_ACT_HIDDEN:
    case THANATOS_ACT_SLIDE_TO_SAVED_SPOT:
    case THANATOS_ACT_HURT:
        break;
    default:
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
        break;
    }
    switch (t->act[0]) {
    case THANATOS_ACT_SLIDE_TO_SAVED_SPOT:
    case THANATOS_ACT_SET_UP:
        break;
    default:
        if (t->hitPending != 0) {
            Thanatos_TakeHit(t);
        }
        break;
    }
    switch (t->act[0]) {
    case THANATOS_ACT_HURT:
        break;
    default:
        Enemy_DecayKnockDown(t);
        break;
    }
    Thanatos_CountTargetApartFrames(t, t->targetIndex);
    if (t->act[0] != THANATOS_ACT_SET_UP) {
        Enemy_SendScenarioMessageOnce(t, 0);
    }
    Enemy_DecayKnockDown(t);
    D_00707AB0[t->act[0]](t);
    Thanatos_ShowModelParts(t);
    if (t->skipRootMotion == 0) {
        if (D_0023BFE0 != 0) {
            Actor_MoveByMotionStep(t);
        } else {
            Char_RotatedDisplacement(t);
        }
    } else {
        memset(t->vel, 0, 12);
    }
    if (t->act[0] != THANATOS_ACT_HIDDEN) {
        if (--t->unk_D4A <= 0) {
            t->unk_D4A = 30;
            request_spatial_actor_sound_bank12(t, 6, 0);
        }
    }
    Thanatos_TurnHeadToTarget(t, 0);
    Enemy_AddToHittableList(t);
    forward_actor_6f18a0_one(t);
    if (t->act[0] != THANATOS_ACT_SET_UP && t->act[0] != THANATOS_ACT_HIDDEN && Enemy_IsSetInOtherRoom(t)) {
        Thanatos_Hide(t);
    }
}

