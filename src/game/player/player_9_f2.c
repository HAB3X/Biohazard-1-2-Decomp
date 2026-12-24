/* FILE 2 ONLY | game > player > player_9_f2.c */
/* Player. */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "ver.h"
#include "vu0.h"
#include "object.h"
#include "hit_shapes.h"
#include "enemy_f2_steps.h"
#include "enemy_set_routes.h"
#include "game_items_inventory_decls.h"
#include "caterpillar_init_f1.h"
#include "neptune_shark.h"
#include "game_player_f2_decls.h"
#include "player_9_f2_decls.h"

s32 Enemy_PickTarget(ActorF2 *a, s32 range);
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 bank, s32 id);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: declared without its
   argument, because the original calls it without setting one (a0 is left over). */
void Enemy_WakeHiddenEnemy(void);
void func_00701F10(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00701FE0(ActorF2 *a);
void func_00708360(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00708430(ActorF2 *a);
s32 Char_FindPosePlace(s32 id, ActorF2 *a, void *pos, void *yaw, s32 z);
u8 func_00702680(ActorF2 *a, f32 range);
u8 func_00708B20(ActorF2 *a, f32 range);
void func_00707740(ActorF2 *a, s32 node, s32 slot);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Sound_StartFromBank(ActorF2 *a, s32 id, s32 kind);
void Enemy_GoAfterTarget(ActorF2 *a);
void Enemy_PickNextIdleStep(ActorF2 *a);

/* Walk action handler: step 0 starts motion 2 and refreshes the route goal. Step 1 ends through Enemy_PickNextAction
   when its
   timer runs out or by handing over to a target it can pick, and otherwise turns toward the goal. In scenario 10 it
   goes to action 1 step 2 when the goal is 99 to 200 away in height and the point at 0x154 lies within a quarter turn
   ahead.
   File 2 only. */
void Enemy_FollowRoute(ActorF2 *a) {
    s16 left;
    f32 dy;
    s32 diff;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(a, 2, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 1) {
                Enemy_UpdateRouteGoal(a, 0, a->unkBB5);
            } else {
                Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            }
        }
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Enemy_PickNextAction(a);
        } else if (Enemy_PickTarget(a, 0xFA) != 0) {
            hand_actor_over_to_target(a);
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            a->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
            dy = flAbs(a->unkC60[1] - a->pos[1]);
            if (gOptionsScenario[0] == 0xA && dy < 200.0f && dy > 99.0f && (a->wallFlags & 1)) {
                diff = (s16)Geom_HeadingTo(a->pos, a->wallNormal) - a->rot[1];
                if ((s16)diff > -0x4000 && (s16)diff < 0x4000) {
                    Enemy_ChangeAction(a, 1, 2);
                }
            }
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
}

/* Chase action handler: step 0 starts motion 2 and sets the chase goal; step 1 turns toward it (or straight at the
   target when the room has no route points) and hands over to the target when the timer runs out or the target is
   within 200 times the actor's size (0xBC).
   File 2 only. */
void Enemy_ChaseGoal(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(a, 2, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (a->unkBFC != 1 || (a->unkBFD != 5 && a->unkBFD != 6)) {
                Enemy_UpdateChaseGoal(a, 0);
            } else {
                Enemy_UpdateChaseGoal(a, 1);
            }
        }
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0 || a->targetDist < 200.0f * a->unkBC) {
            hand_actor_over_to_target(a);
        } else {
            if (gNavNodeCount > 0) {
                a->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
                Enemy_UpdateChaseGoal(a, 1);
            } else {
                a->rot[1] += S16_ClampAbs(a->targetAngle, a->unkBF6);
            }
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
}

/* Action handler of an enemy at an item pickup: step 0 starts motion 0x19 at the nearest pickup with a timer of 300
   ticks. Step 1 runs func_0058A460 on the pickup when the timer ends and counts it at 0xBBB; past the limit at 0xBC4 a
   variant 0 enemy (byte 4) goes to action 1 step 0xA. When the nearest pickup changes, step 2 waits out its timer and
   goes after the new one or hands over to the target.
   File 2 only. */
void Enemy_EatNearestItem(ActorF2 *a) {
    u8 pickup;
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkC56 = ItemActor_FindNearestToPos(a->pos, a->unkD54);
        Actor_ChangeMotion(a, 0x19, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->timer0 = ((s16)a->unk1EC + 0x12C) / gFrameStep;
        if (is_session_offline() == 1) {
            a->weight = 0x64;
        }
        a->shadowDef = D_0072094C[0];
        break;
    case 1:
        pickup = ItemActor_FindNearestToPos(a->pos, a->unkD54);
        if (a->unkC56 != pickup) {
            a->act[2]++; /* on to the next piece */
            a->unkC56 = pickup;
        } else {
            left = a->timer0 - 1;
            a->timer0 = left;
            if (left < 0) {
                func_0058A460(pickup);
                ((ActorAltF2 *)a)->unkBBB++;
                /* Written this way so it rebuilds the original exactly; the game plays the same. match: read as a
                   byte of the flag word; the member unkBBB shares the address of the access above. */
                if (a->unk4 == 0 && ((u8 *)&a->unkBB8)[3] >= a->unkBC4 + 1) {
                    Enemy_ChangeAction(a, 1, 0xA);
                } else {
                    a->timer0 = 0x12C / gFrameStep;
                }
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            if (a->unkC56 == 0) {
                hand_actor_over_to_target(a);
            } else {
                Enemy_ChangeAction(a, 1, 8);
                a->act[3] = a->unkC56;
            }
            if (is_session_offline() == 1) {
                a->weight = Actor_GetPushWeight(a);
            }
            a->shadowDef = D_00720940[a->unk5];
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action handler of an enemy that grows: step 0 starts motion 0x1A, sets its colour to full and its size to D_00239D14
   when the motion is at frame 0, and starts a sound and one callback task. Step 1 plays the motion, then takes the full
   size from its type and hands over to the target.
   File 2 only. */
void func_00655F50(ActorF2 *a) {
    f32 v;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->castsShadow = 0;
        Actor_ChangeMotion(a, 0x1A, 0.0f);
        if (a->motionTracks == 0.0f) {
            a->unkCE6 = 0xFF;
            a->unkCE5 = 0xFF;
            a->unkCE4 = 0xFF;
            a->unkB4 = a->unkB8 = a->unkBC = D_00239D14;
        }
        if (a->unkBC5 == 0) {
            request_spatial_actor_sound_bank12(a, 5, 0);
            if (create_callback_task(a, func_0054D2E0) != NULL) {
                a->unkBC5 = 1;
            }
        }
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            func_0065A670(a, 1);
            ((ActorAltF2 *)a)->unkBBB = a->unkBC4 + 1;
            v = Enemy_GetScale(a);
            a->unkB4 = a->unkB8 = a->unkBC = v;
            a->castsShadow = 1;
            a->unkBC5 = 0;
            hand_actor_over_to_target(a);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 3 or 4 by the action's step and attaches a contact descriptor, step 1 plays it
   inside the z limits D_007201F8 and D_00720200 and, when it ends, notes which of the three z positions it is at, sets
   the timer at 0xD28 and hands the actor over to its target.
   File 2 only. */
void Boss_PlayMoveClamped(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->contactFlags &= 0xFE;
        if (a->act[1] == 0xB) {
            Actor_ChangeMotion(a, 3, 0.0f);
            Sound_StartFromBank(a, 0xBF, 1);
        } else {
            Actor_ChangeMotion(a, 4, 0.0f);
            Sound_StartFromBank(a, 0xC0, 1);
        }
        ((ActorAltF2 *)a)->unkBBB = a->act[3];
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            ((ActorAltF2 *)a)->unkBBB = Boss_NearestMarkerLine(a, 0);
            ((ActorAltF2 *)a)->unkD28 = 0xB4 / gFrameStep;
            hand_actor_over_to_target(a);
        } else {
            if (a->pos[2] < D_007201F8[0]) {
                a->pos[2] = D_007201F8[0];
            }
            if (!(a->pos[2] <= D_00720200[0])) {
                a->pos[2] = D_00720200[0];
            }
        }
        break;
    }
}

/* Action handler: step 0 starts motion 5, step 1 plays it at the speed from gEnemySpeeds, keeps the actor's x position
   at
   or below 11488 and hands the actor over to its target once it is within 50 of that line.
   File 2 only. */
void Enemy_ChargeToLimit(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(a, 5, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1: {
        f32 limit = 11488;

        if (limit - a->pos[0] < 50.0f) {
            hand_actor_over_to_target(a);
        } else if (!(a->pos[0] <= limit)) {
            a->pos[0] = limit;
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
    }
}

/* Action handler: step 0 starts motion 0x1F and calls func_00654000 and Enemy_WakeHiddenEnemy, step 1 starts motion 1
   at frame 100, and step 2 waits until Enemy_CountActiveKind3F counts no enemies, then sets the timer at 0xD26 and
   hands the actor over to its target.
   File 2 only. */
void Enemy_WakeUp(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(a, 0x1F, 0.0f);
        func_00654000(a);
        Enemy_WakeHiddenEnemy();
        break;
    case 1:
        if (!(a->motionTracks < 100.0f)) {
            a->act[2]++; /* on to the next piece */
            Actor_ChangeMotion(a, 1, 30.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else {
            Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 2:
        if (Enemy_CountActiveKind3F(a) == 0) {
            ((ActorAltF2 *)a)->unkD26 = 360 / gFrameStep;
            hand_actor_over_to_target(a);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action handler of a hidden enemy: step 0 hides and resets it and raises flag 1 of its set. Step 1 waits until the
   room is ours to run and the set's timer is off, then puts the enemy at its relocation record and starts the record's
   state (1 or 4); without a record it stops.
   File 2 only. */
void Enemy_HiddenWaitForRespawn(ActorF2 *a) {
    f32 size;
    u8 slot;
    RelocRecord *r;

    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 0; /* not drawn */
        func_0065A670(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        size = Enemy_GetScale(a);
        a->unkB4 = a->unkB8 = a->unkBC = size;
        if (gEnemySets[a->set].unk43[1] == 2) {
            a->act[2] = 0xFF;
        }
        gEnemySets[a->set].dead = 1;
        break;
    case 1:
        if (gGamePlayerNo[0] == get_first_room_owner(a->room) && gEnemySetTimer[a->set] == 0xFF) {
            r = (RelocRecord *)Epp_LookUpRespawnPoint(gOptionsRoom[0], gOptionsRoom[1],
                                                                                   a->unkBCD);
            if (r != NULL) {
                a->pos[0] = r->pos[0];
                a->pos[1] = r->pos[1];
                a->pos[2] = r->pos[2];
                a->rot[1] = r->yaw;
                switch (r->state) {
                case 1:
                    a->unkC48 = 2;
                    slot = a->set;
                    gEnemySets[slot].hiddenStep = 2;
                    Enemy_SendChangedMessage(a, 0x32, slot, 2);
                    Enemy_ChangeAction(a, 5, 1);
                    break;
                case 4:
                    a->unkC48 = 3;
                    slot = a->set;
                    gEnemySets[slot].hiddenStep = 3;
                    Enemy_SendChangedMessage(a, 0x32, slot, 3);
                    Enemy_ChangeAction(a, 5, 2);
                    break;
                default:
                    a->act[2] = 0xFF;
                    break;
                }
            } else {
                a->act[2] = 0xFF;
            }
        }
        break;
    }
}

/* Action handler of an enemy that comes out: step 0 shows it with full health, clears its set's flags, starts motion 2
   and remembers its position; step 1 clears the set's byte 0x2A and calls Enemy_PickNextAction once it has gone more
   than 200
   on the ground.
   File 2 only. */
void Enemy_Reappear(ActorF2 *a) {
    f32 dx;
    f32 dz;
    u8 slot;

    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        a->hp = a->maxHp;
        Enemy_SendChangedMessage(a, 8);
        func_0065A670(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        slot = a->set;
        gEnemySets[slot].dead = 0;
        Enemy_ForgetTargets(a, slot);
        Actor_ChangeMotion(a, 2, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        *(Vec3 *)a->unkD54 = *(Vec3 *)a->pos;
        break;
    case 1:
        dx = a->unkD54[0] - a->pos[0];
        dz = a->unkD54[2] - a->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) > 200.0f) {
            a->unkC48 = 0;
            slot = a->set;
            gEnemySets[slot].hiddenStep = 0;
            Enemy_SendChangedMessage(a, 0x32, slot);
            Enemy_PickNextAction(a);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[((ActorAltF2 *)a)->unkBB9].speed);
        break;
    }
}

/* Idle action handler: step 0 starts motion 2. Step 1 arms a reaction delay once it can pick a target, and hands over
   to Enemy_PickNextIdleStep when the animation has gone round. Step 2 waits out the delay and then calls
   Enemy_GoAfterTarget or goes
   back to step 1. The timer at 0x12 calls Enemy_GoAfterTarget at once.
   File 2 only. */
void Crow_IdleLookout(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SetMotion((Thing *)a, 2, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (a->timer3 != 0) {
            Enemy_GoAfterTarget(a);
            break;
        }
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2) {
            Enemy_PickNextIdleStep(a);
            break;
        }
        if (Enemy_PickTarget(a, 0xFA) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
        }
        break;
    case 2:
        if (a->timer3 != 0) {
            Enemy_GoAfterTarget(a);
        } else {
            left = a->timer0 - 1;
            a->timer0 = left;
            if (left < 0) {
                if (Enemy_PickTarget(a, 0xFA) != 0) {
                    Enemy_GoAfterTarget(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* The same steps as Crow_IdleLookout with motion 3.
   File 2 only. */
void Crow_IdleLookout3(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SetMotion((Thing *)a, 3, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (a->timer3 != 0) {
            Enemy_GoAfterTarget(a);
            break;
        }
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2) {
            Enemy_PickNextIdleStep(a);
            break;
        }
        if (Enemy_PickTarget(a, 0xFA) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
        }
        break;
    case 2:
        if (a->timer3 != 0) {
            Enemy_GoAfterTarget(a);
        } else {
            left = a->timer0 - 1;
            a->timer0 = left;
            if (left < 0) {
                if (Enemy_PickTarget(a, 0xFA) != 0) {
                    Enemy_GoAfterTarget(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* The same steps as Crow_IdleLookout with motion 4.
   File 2 only. */
void Crow_IdleLookout4(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SetMotion((Thing *)a, 4, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (a->timer3 != 0) {
            Enemy_GoAfterTarget(a);
            break;
        }
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2) {
            Enemy_PickNextIdleStep(a);
            break;
        }
        if (Enemy_PickTarget(a, 0xFA) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
        }
        break;
    case 2:
        if (a->timer3 != 0) {
            Enemy_GoAfterTarget(a);
        } else {
            left = a->timer0 - 1;
            a->timer0 = left;
            if (left < 0) {
                if (Enemy_PickTarget(a, 0xFA) != 0) {
                    Enemy_GoAfterTarget(a);
                } else {
                    a->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action handler with four steps that play motions 0x18, 0x14 and 0x16 in turn and finish with motion 7.
   File 2 only. */
void Crow_ThreePartMotion(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SetMotion((Thing *)a, 0x18, 0.0f);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Enemy_SetMotion((Thing *)a, 0x14, 0.0f);
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Enemy_SetMotion((Thing *)a, 0x16, 0.0f);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy_SetMotion((Thing *)a, 7, 20.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            Enemy_EnterActionStep(a, 1, 8);
        }
        break;
    }
}

/* Moves the actor by its speed at 0x4E4 turned to its heading, scaled by its size (unless flag 8 at 0x546 skips that
   once) and multiplied by the factor at 0xF0.
   File 2 only. */
void Actor_ApplyRootMotion(ActorF2 *a) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    Mtx_SetAngles(0, a->rot[1], 0, (Mat44 *)m);
    if (!(a->moveFlags & 8)) {
        flmatMakeScale(s, a->unkB4, 1.0f, a->unkBC);
        flmatMul2(m, s);
    }
    a->moveFlags &= ~8;
    flvecApplyMat33(v, a->rootMove, m);
    v[0] *= a->moveScale;
    v[1] *= a->moveScale;
    v[2] *= a->moveScale;
    a->pos[0] += v[0];
    a->pos[1] += v[1];
    a->pos[2] += v[2];
}

/* Action handler: step 0 starts the motion numbered like the action's step, step 1 counts down the timer at 0xE while
   it plays, step 2 waits for the animation to end and then calls func_00701FE0.
   File 2 only. */
void Enemy_PlayActionMotion(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00701F10(a, a->act[1], 0, 0.0f, 20.0f);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        func_00701F10(a, a->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_24B2CC = Actor_AdvanceMotionTracks(a, 1.0f);
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            if (D_24B2CC != 0) {
                func_00701FE0(a);
            } else {
                a->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0) {
            func_00701FE0(a);
        }
        break;
    }
}

/* Action handler: step 0 finds the pose for the door (0xAD0) and picks the next step: 1 when the actor is within 40 of
   it and 2 when not, plus 3 for the numbers from 0x10 on. It then starts motion 5 unless motion 0x6E or 0x6F already
   plays.
   File 2 only. */
void Enemy_FindDoorPlace(ActorF2 *a) {
    u8 base;

    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x47;
    case 0:
        a->unkD6E = 0;
        if (Char_FindPosePlace(a->doorId, a, a->unkD20, &a->standHeading,
                0) != 0) {
            if (a->doorId >= 0x10) {
                base = 3;
            } else {
                base = 0;
            }
            if (func_00702680(a, 40.0f) == 0) {
                a->act[1] = base + 2;
            } else {
                a->act[1] = base + 1;
            }
            a->act[2] = 0;
            a->act[3] = 0;
            if (a->unk1F2 == 0x6E || a->unk1F2 == 0x6F) {
                Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
            } else {
                func_00701F10(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Action handler: step 0 sets the timer at 0xE to 180 ticks over gFrameStep and starts motion 5, step 1 plays it and,
   when the timer ends, hides the actor, goes to action 9 and calls Npc_PickRouteSpot with its room and door. Every step
   also calls func_00701600 with the spot at 0xD20.
   File 2 only. */
void Enemy_LeaveByDoor(ActorF2 *a) {
    s16 left;

    a->moveFlags = 0xB;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 1;
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x3C;
    case 0:
        a->act[2] = 1;
        a->timer1 = 0xB4 / gFrameStep;
        if (a->unk1F2 != 0x64) {
            func_00701F10(a, 5, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[((ActorAltF2 *)a)->unkBB9].speed);
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            a->act[0] = 9;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->visible = 0; /* not drawn */
            a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            Npc_PickRouteSpot(a, ((ActorAltF2 *)a)->unk1E2, a->doorId);
            a->unkC54 = 0x48;
        }
        break;
    }
    func_00701600(a, a->unkD20, ((ActorAltF2 *)a)->unkAC8);
}

/* The same steps as Enemy_PlayActionMotion for the enemy kind that uses func_00708360 and func_00708430.
   File 2 only. */
void Enemy_PlayActionMotionB(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00708360(a, a->act[1], 0, 0.0f, 20.0f);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        func_00708360(a, a->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        D_24B2F4 = Actor_AdvanceMotionTracks(a, 1.0f);
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            if (D_24B2F4 != 0) {
                func_00708430(a);
            } else {
                a->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0) {
            func_00708430(a);
        }
        break;
    }
}

/* The same steps as Enemy_FindDoorPlace for another enemy kind; it also clears the counter at 0xD66 and starts motion 3
   unless motion 0x6E already plays.
   File 2 only. */
void Enemy_FindDoorPlaceB(ActorF2 *a) {
    u8 base;

    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x47;
    case 0:
        a->unkD6E = 0;
        a->unkD66 = 0;
        if (Char_FindPosePlace(a->doorId, a, a->unkD20, &a->standHeading,
                0) != 0) {
            if (a->doorId >= 0x10) {
                base = 3;
            } else {
                base = 0;
            }
            if (func_00708B20(a, 40.0f) == 0) {
                a->act[1] = base + 2;
            } else {
                a->act[1] = base + 1;
            }
            a->act[2] = 0;
            a->act[3] = 0;
            if (a->unk1F2 == 0x6E) {
                /* move the animation on by one frame */
                Actor_AdvanceMotionTracks(a, gEnemySpeeds[((ActorAltF2 *)a)->unkBB9].speed);
            } else {
                func_00708360(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* The same steps as Enemy_LeaveByDoor for the enemy kind that uses func_00708360, func_00707740 and func_00707800.
   File 2 only. */
void Enemy_LeaveByDoorB(ActorF2 *a) {
    s16 left;

    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x3C;
    case 0:
        a->act[2] = 1;
        a->timer1 = 0xB4 / gFrameStep;
        if (a->unk1F2 != 0x64) {
            func_00708360(a, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[((ActorAltF2 *)a)->unkBB9].speed);
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            a->act[0] = 9;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->visible = 0; /* not drawn */
            a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            func_00707740(a, ((ActorAltF2 *)a)->unk1E2, a->doorId);
            a->unkC54 = 0x48;
        }
        break;
    }
    func_00707800(a, a->unkD20, ((ActorAltF2 *)a)->unkAC8);
}

/* The same measurement as Enemy_CheckNearSavedPoint, allowed by func_00708D00.
   File 2 only. */
s32 func_00708C60(ActorF2 *a) {
    f32 len;

    if (func_00708D00() != 0) {
        Vec3_Sub(a->unkCC8, a->unkCBC, a->pos);
        len = flvecCalcLength(a->unkCC8);
        a->unkCD8 = a->unkCD6 - a->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            a->unkCE2 = 0;
        } else {
            a->unkCE2 = 1;
        }
        return 1;
    }
    return 0;
}
