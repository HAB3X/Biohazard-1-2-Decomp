/* FILE 2 ONLY | game > player > player_9_f2.c */
/* File 2's monster and character steps kept here until they are sorted: the walking, chasing, eating, growing and
   coming-back steps of one monster family (tables f2_D_00720130, D_00720170, D_007201D0), the idle lookouts of the
   crow family (D_0074EC50, D_0074ECB0), and the door steps of two File 2 characters that walk between rooms
   (D_0074FF70, D_0074FFB0, D_00750150, D_00750190). The player sees these monsters move about the room.
   A character or monster runs one action at a time (act[0]), a step of it (act[1]) and pieces of the step (act[2]).
   Frames: 30 a second; a count divided by gFrameStep (2 at 30 a second) is written in sixtieths of a second.
   Distances are in game units.

   Games: File 2 only.
   Versions: Japanese. */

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
void Enemy_ResetShapesAndDecide(ActorF2 *a);
s32 Char_FindPosePlace(s32 id, ActorF2 *a, void *pos, void *yaw, s32 z);
s32 Enemy_IsWayToPointBlockedA(ActorF2 *a, f32 range);
s32 Enemy_IsWayToPointBlockedB(ActorF2 *a, f32 range);
void func_00707740(ActorF2 *a, s32 node, s32 slot);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Sound_StartFromBank(ActorF2 *a, s32 id, s32 kind);
void Enemy_GoAfterTarget(ActorF2 *a);
void Enemy_PickNextIdleStep(ActorF2 *a);

/* Action 1, step 1 of one family of File 2 monsters (table f2_D_00720130; enemy_action_steps_f2.c says which family is
   not known yet): the monster walks along the room's route points (motion 2), turning toward the next goal. Runs once a
   frame while the step lasts.
   Pieces: 0 start walking and set the route goal; 1 each frame count timer1 down: when it runs out pick the next
   action; when a target is in reach (Enemy_PickTarget, 250 game units) go after it; else turn toward the goal (at most
   unkBF6 a frame; 0x10000 is a full turn). In scenario 10 only, when the goal is 99 to 200 game units above or below
   and the wall it touches is within a quarter turn ahead, it switches to step 2.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_FollowRoute(ActorF2 *a) {
    s16 left;
    f32 dy;
    s32 diff;

    switch (a->act[2]) {
    /* 0: start walking and set the route goal */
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
    /* 1: walk on until the time is up or a target comes in reach */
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

/* Action 1, steps 5 and 6 of the same monster family (f2_D_00720130): the monster walks (motion 2) toward the place it
   chases, along the route points, or straight at its target in a room with none. Runs once a frame while the step
   lasts.
   Pieces: 0 start walking and set the chase goal; 1 turn toward it each frame; when timer1 runs out or the target is
   nearer than 200 times the monster's size (unkBC), go after the target.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ChaseGoal(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    /* 0: start walking and set the chase goal */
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
    /* 1: turn toward the goal until the time is up or the target is near */
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0 || a->targetDist < 200.0f * a->scaleZ) {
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

/* Action 1, step 9 of the same monster family: the monster stands at the nearest item on the floor and eats it (motion
   0x19; func_0058A460 takes the item away). Runs once a frame while the step lasts.
   Pieces: 0 note the nearest item, start the animation, set timer0 to (unk1EC + 300) / gFrameStep frames (300 / 2 is
   150 frames, 5 seconds at 30 a second, plus unk1EC); offline it gets heavy (weight 100) so it is hard to push; 1 when
   timer0 runs out the item is eaten and counted (unkBBB); variant 0 that has eaten more than unkBC4 goes to step 0xA
   (it grows, func_00655F50), else another 5 seconds; when the nearest item changes, piece 2; 2 wait out timer1, then go
   after the target, or to step 8 (act[3] the new item), with its usual weight and shadow back.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_EatNearestItem(ActorF2 *a) {
    u8 pickup;
    s16 left;

    switch (a->act[2]) {
    /* 0: start eating the nearest item (5 seconds plus unk1EC) */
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
    /* 1: eat; when the time is up the item is gone */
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
    /* 2: the nearest item changed: wait, then go after it or the target */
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

/* Action 1, step 0xA of the same monster family: the monster grows (motion 0x1A), after eating enough items
   (Enemy_EatNearestItem). Nothing can hit it meanwhile and it casts no shadow. Runs once a frame while the step lasts.
   Pieces: 0 start the animation; on its first frame colour full (0xFF) and size D_00239D14; once only (unkBC5) a sound
   (bank 12, sound 5) and the callback task Task_SwellActorByKeys; 1 at the animation's end, its type's full size, the
   shadow back, and it goes after the target.

   Games: File 2 only.
   Versions: Japanese. */
void func_00655F50(ActorF2 *a) {
    f32 v;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (a->act[2]) {
    /* 0: start growing, from a small size on the first frame */
    case 0:
        a->act[2]++; /* on to the next piece */
        a->castsShadow = 0;
        Actor_ChangeMotion(a, 0x1A, 0.0f);
        if (a->motionTracks == 0.0f) {
            a->unkCE6 = 0xFF;
            a->unkCE5 = 0xFF;
            a->unkCE4 = 0xFF;
            a->scaleX = a->scaleY = a->scaleZ = D_00239D14;
        }
        if (a->unkBC5 == 0) {
            request_spatial_actor_sound_bank12(a, 5, 0);
            if (create_callback_task(a, Task_SwellActorByKeys) != NULL) {
                a->unkBC5 = 1;
            }
        }
        break;
    /* 1: at the animation's end, full size; go after the target */
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy_ChangeShape(a, 1);
            ((ActorAltF2 *)a)->unkBBB = a->unkBC4 + 1;
            v = Enemy_GetScale(a);
            a->scaleX = a->scaleY = a->scaleZ = v;
            a->castsShadow = 1;
            a->unkBC5 = 0;
            hand_actor_over_to_target(a);
        }
        break;
    }
}

/* Action 1, steps 0xB and 0xC of the same monster family: a move along the room (motion 3 with sound 0xBF in step 0xB,
   motion 4 with sound 0xC0 in step 0xC), held between z D_007201F8 and D_00720200. Runs once a frame while the step
   lasts. At the animation's end it notes which marker line it is nearest (Boss_NearestMarkerLine), sets unkD28 to 0xB4
   / gFrameStep (90 frames, 3 seconds) and goes after the target.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Boss_PlayMoveClamped(ActorF2 *a) {
    switch (a->act[2]) {
    /* 0: start the move and its sound */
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
    /* 1: play it, held between the two z limits */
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

/* Action 1, step 0xD of the same monster family: the monster runs (motion 5) toward x 11488 game units and stops there.
   Runs once a frame while the step lasts; within 50 game units of that line it goes after its target.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ChargeToLimit(ActorF2 *a) {
    switch (a->act[2]) {
    /* 0: start running */
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(a, 5, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    /* 1: run up to x 11488 */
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

/* Action 1 step 6 of the same family's other step table (D_00720170): the monster wakes the hidden ones of its kind.
   Runs once a frame while the step lasts.
   Pieces: 0 motion 0x1F, Enemy_PlaceFourOfKind63 and Enemy_WakeHiddenEnemy; 1 at animation frame 100, motion 1
   (blended over 30 animation frames); 2 when Enemy_CountActiveKind3F counts none, unkD26 360 / gFrameStep (180 frames,
   6 seconds), then it goes after its target.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WakeUp(ActorF2 *a) {
    switch (a->act[2]) {
    /* 0: wake the hidden ones */
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotion(a, 0x1F, 0.0f);
        Enemy_PlaceFourOfKind63(a);
        Enemy_WakeHiddenEnemy();
        break;
    /* 1: at animation frame 100, the next animation */
    case 1:
        if (!(a->motionTracks < 100.0f)) {
            a->act[2]++; /* on to the next piece */
            Actor_ChangeMotion(a, 1, 30.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else {
            Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        }
        break;
    /* 2: wait until none of kind 0x3F is active */
    case 2:
        if (Enemy_CountActiveKind3F(a) == 0) {
            ((ActorAltF2 *)a)->unkD26 = 360 / gFrameStep;
            hand_actor_over_to_target(a);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 5, step 0 of the same family (D_007201D0): the monster is gone (dead or not yet come) and waits, unseen, to
   come back. Walls do not stop it and nothing can hit it. Runs once a frame while the step lasts.
   Pieces: 0 hide it, reset its size and eaten count, mark its enemy set dead; a set that never comes back (respawn 2)
   stops here (0xFF); 1 on the machine that runs the room (its first owner), once the set's timer is off (0xFF), put it
   at its come-back point from the room's spawn list (Epp_LookUpRespawnPoint) and start that point's way: state 1 goes
   to action 5 step 1, state 4 to step 2 (each told to the other machines, message 0x32); no point, or another state:
   stop.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_HiddenWaitForRespawn(ActorF2 *a) {
    f32 size;
    u8 slot;
    RelocRecord *r;

    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    a->unkC9E = 1;
    switch (a->act[2]) {
    /* 0: hide it and mark its set dead */
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 0; /* not drawn */
        Enemy_ChangeShape(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        size = Enemy_GetScale(a);
        a->scaleX = a->scaleY = a->scaleZ = size;
        if (gEnemySets[a->set].respawn == 2) {
            a->act[2] = 0xFF;
        }
        gEnemySets[a->set].dead = 1;
        break;
    /* 1: wait for the come-back point and start coming back */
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

/* Action 5, step 2 of the same family: the monster comes back into the room. Walls do not stop it and nothing can hit
   it until it is clear. Runs once a frame while the step lasts.
   Pieces: 0 show it with full health, tell the others (message 8), clear its set's dead mark and targets, start walking
   (motion 2) and note where it started; 1 once it has walked more than 200 game units, clear its hidden step (message
   0x32 to the others) and pick its next action.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_Reappear(ActorF2 *a) {
    f32 dx;
    f32 dz;
    u8 slot;

    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    switch (a->act[2]) {
    /* 0: show it again with full health and start walking */
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        a->hp = a->maxHp;
        Enemy_SendChangedMessage(a, 8);
        Enemy_ChangeShape(a, 0);
        ((ActorAltF2 *)a)->unkBBB = 0;
        slot = a->set;
        gEnemySets[slot].dead = 0;
        Enemy_ForgetTargets(a, slot);
        Actor_ChangeMotion(a, 2, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        *(Vec3 *)a->unkD54 = *(Vec3 *)a->pos;
        break;
    /* 1: once 200 game units from where it came out, back to normal */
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

/* Action 1, step 2 of another File 2 monster family's step table (D_0074EC50; by the name, the crows): the monster
   stands looking about (motion 2). Runs once a frame while the step lasts.
   Pieces: 0 start the animation; 1 when timer3 is set go after the target at once; when the animation has come round,
   pick the next idle step; when a target is in reach, piece 2 with a random wait (Enemy_RollWaitFrames); 2 count the
   wait down, then go after the target if still in reach, else back to piece 1.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Crow_IdleLookout(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    /* 0: start the animation */
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SetMotion((Thing *)a, 2, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    /* 1: look about until a target is in reach */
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
    /* 2: a short random wait, then go after it */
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

/* Action 1, step 3 of the same table: as Crow_IdleLookout, with motion 3.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Crow_IdleLookout3(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    /* 0: start the animation */
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SetMotion((Thing *)a, 3, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    /* 1: look about until a target is in reach */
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
    /* 2: a short random wait, then go after it */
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

/* Action 1, step 4 of the same table: as Crow_IdleLookout, with motion 4.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Crow_IdleLookout4(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    /* 0: start the animation */
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SetMotion((Thing *)a, 4, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    /* 1: look about until a target is in reach */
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
    /* 2: a short random wait, then go after it */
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

/* Steps 1 and 2 of the same family's table D_0074ECB0: three animations in a row (0x18, 0x14, 0x16), then motion 7
   (blended over 20 animation frames) and action 1, step 8. Runs once a frame while the step lasts. Each piece runs on
   into the next in the same frame (no break), so one animation's end starts the next at once.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Moves a monster by its animation's own movement this frame (rootMove), turned to its heading, stretched by its size
   (unkB4 across, unkBC ahead; moveFlags bit 8 skips that once) and times moveScale. player_37_f2.c's steps call it.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_ApplyRootMotion(ActorF2 *a) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    Mtx_SetAngles(0, a->rot[1], 0, (Mat44 *)m);
    if (!(a->moveFlags & 8)) {
        flmatMakeScale(s, a->scaleX, 1.0f, a->scaleZ);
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

/* Steps 0 to 2 of a File 2 character's step table D_0074FF70: plays the animation numbered like the step, then hands on
   (func_00701FE0). Runs once a frame while the step lasts.
   Pieces: 0xFF (as 0, also noting unkC54 0x3D) and 0 start it (blended over 20 animation frames); 1 count timer1 down;
   when it runs out and the animation has ended, hand on; 2 hand on when the animation ends. Each piece runs on into the
   next in the same frame.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Step 0 of table D_0074FFB0 (the same character's door steps): it finds where to stand for door doorId (the pose
   place, Char_FindPosePlace) and picks the next step: 1 when already within 40 game units of it, else 2; doors from
   0x10 on use steps 4 and 5 instead. It starts motion 5 (blended over 10 animation frames) unless animation 0x6E or
   0x6F is playing. Piece 0xFF notes unkC54 0x47 first.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
            if ((u8)Enemy_IsWayToPointBlockedA(a, 40.0f) == 0) {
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

/* Step 6 of table D_0074FFB0: the character goes out through the door. Nothing can hit it and the players' aim skips it
   (enemyFlags 1). Runs once a frame while the step lasts.
   Pieces: 0xFF notes unkC54 0x3C; 0 timer1 0xB4 / gFrameStep (90 frames, 3 seconds) and motion 5 unless animation 0x64
   is playing; 1 when the timer runs out, it is hidden, goes to action 9 and picks where it comes out
   (Npc_PickRouteSpot, by its room and the door). Every frame it is kept at the door spot (Enemy41_GlideToDoor).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_LeaveByDoor(ActorF2 *a) {
    s16 left;

    a->moveFlags = 0xB;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 1;
    switch (a->act[2]) {
    /* 0xFF and 0: start going out (3 seconds) */
    case 0xFF:
        a->unkC54 = 0x3C;
    case 0:
        a->act[2] = 1;
        a->timer1 = 0xB4 / gFrameStep;
        if (a->unk1F2 != 0x64) {
            func_00701F10(a, 5, 0, 0.0f, 10.0f);
        }
        break;
    /* 1: when the time is up, gone from the room */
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
    Enemy41_GlideToDoor(a, a->unkD20, ((ActorAltF2 *)a)->unkAC8);
}

/* Steps 0 to 2 of table D_00750150, another File 2 character's (the one whose brain is Npc_UpdateBrainA): as
   Enemy_PlayActionMotion, with its own motion functions (func_00708360, Enemy_ResetShapesAndDecide).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
                Enemy_ResetShapesAndDecide(a);
            } else {
                a->act[2]++; /* on to the next piece */
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0) {
            Enemy_ResetShapesAndDecide(a);
        }
        break;
    }
}

/* Step 0 of table D_00750190, the door steps of the same character as Enemy_PlayActionMotionB: as Enemy_FindDoorPlace,
   and it also clears unkD66; it starts motion 3 unless animation 0x6E is playing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
            if ((u8)Enemy_IsWayToPointBlockedB(a, 40.0f) == 0) {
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

/* Step 6 of table D_00750190: as Enemy_LeaveByDoor for the same character (motion 3; the partners' aim skips it too,
   0x200), with its own door functions (func_00707740, Enemy41_GlideToDoorB).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_LeaveByDoorB(ActorF2 *a) {
    s16 left;

    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    /* 0xFF and 0: start going out (3 seconds) */
    case 0xFF:
        a->unkC54 = 0x3C;
    case 0:
        a->act[2] = 1;
        a->timer1 = 0xB4 / gFrameStep;
        if (a->unk1F2 != 0x64) {
            func_00708360(a, 3, 0, 0.0f, 10.0f);
        }
        break;
    /* 1: when the time is up, gone from the room */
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
    Enemy41_GlideToDoorB(a, a->unkD20, ((ActorAltF2 *)a)->unkAC8);
}

/* Test 41 of File 2's enemy tests (enemy_handlers_f2.c): when func_00708D00 allows it, answers 1 when the saved point
   (unkCBC) is under 500 game units away (unkCE2 0 when within 200, else 1), else 0. It also notes the way to it
   (unkCC8) and the turn to its saved heading (unkCD8). The same measure as Enemy_CheckNearSavedPoint.

   Games: File 2 only.
   Versions: Japanese. */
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
