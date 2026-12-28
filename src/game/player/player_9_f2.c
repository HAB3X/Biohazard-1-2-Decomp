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
/* match: (kept this way to rebuild the original exactly) declared with no inputs, because the original calls it
   without passing any (the monster from the call before is still in place). */
void Enemy_WakeHiddenEnemy(void);
void Enemy41_StartMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00701FE0(ActorF2 *a);
void Enemy41_StartMotionB(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_ResetShapesAndDecide(ActorF2 *a);
s32 Char_FindPosePlace(s32 id, ActorF2 *a, void *pos, void *yaw, s32 z);
s32 Enemy_IsWayToPointBlockedA(ActorF2 *a, f32 range);
s32 Enemy_IsWayToPointBlockedB(ActorF2 *a, f32 range);
void func_00707740(ActorF2 *a, s32 node, s32 slot);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Sound_StartFromBank(ActorF2 *a, s32 id, s32 kind);
void Enemy_GoAfterTarget(ActorF2 *a);
void Enemy_PickNextIdleStep(ActorF2 *a);

/* Action 1, step 1 of one family of File 2 monsters (its step list f2_D_00720130; which monster it is is not known yet:
   one that eats items off the floor and grows, see Enemy_EatNearestItem): the monster walks along the room's route
   points (its walking animation, 2 of its set), turning toward the next one. Runs every frame while the step lasts.
   Pieces: 0 starts walking and sets the route goal. 1 counts its wait (timer1) down, one a frame at 30 a second: when
   it runs out the monster picks its next action; when a player is near enough (Enemy_PickTarget, 250 game units) it
   goes after them; else it turns toward the goal, by at most its own turning speed a frame (unkBF6; 0x10000 is a full
   turn). In Underbelly (scenario 10) only, when the goal is 99 to 200 game units above or below it and the wall it
   touches is within a quarter turn ahead, it switches to step 2.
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

/* Action 1, steps 5 and 6 of the same monster family (f2_D_00720130): the monster walks (animation 2) toward the
   player it chases, along the room's route points, or straight at them in a room with none. Runs every frame while
   the step lasts.
   Pieces: 0 starts walking and sets the chase goal; the goal is picked one of two ways (Enemy_UpdateChaseGoal 0 or
   1), by whether it was already chasing (its kept action and step were action 1, step 5 or 6). 1 turns toward the
   goal each frame; when its wait (timer1, one a frame at 30 a second) runs out, or the player is nearer than 200 game
   units times the monster's size (its scale unkBC; 1 is normal size), it goes after them.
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

/* Action 1, step 9 of the same monster family: the monster stands over the nearest item on the floor and eats it
   (its eating animation, 0x19 of its set); the item then goes from the room (func_0058A460). Runs every frame while
   the step lasts.
   Pieces: 0 notes the nearest item, starts the animation and sets the eating time: (unk1EC + 300) / gFrameStep, in
   sixtieths of a second, so 5 seconds plus the monster's own extra time (unk1EC, also in sixtieths). Offline it gets
   heavy (weight 100) so it is hard to push, and it takes its eating shadow (D_0072094C). 1: when the time runs out
   the item is eaten and counted (its eaten count, unkBBB); a monster of variant 0 that has eaten more than its limit
   (unkBC4) goes to step 0xA, where it grows (func_00655F50); else it eats on for another 5 seconds. When the nearest
   item changes, piece 2. 2 waits out timer1, then goes after the player, or to step 8 to walk to
   the new item; its usual weight and shadow (the list D_00720940, by variant) come back.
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
                /* match: (kept this way to rebuild the original exactly) the eaten count is read again by its place
                   in the monster (the last byte of its flag word), not by name. */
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

/* Action 1, step 0xA of the same monster family: the monster grows (its growing animation, 0x1A of its set), after
   eating enough items (Enemy_EatNearestItem). Nothing can hit it meanwhile and it casts no shadow. Runs every frame
   while the step lasts.
   Pieces: 0 starts the animation. When the animation is at its very start (its first layer's frame is 0) it is
   shown in full colour and at its small starting size (the scale D_00239D14). Once per growth (unkBC5 notes it) it
   plays its growing sound (sound 5 of the shared monster sound bank 12) and starts a helper task that runs beside it
   (Task_SwellActorByKeys, not turned into words yet). 1: at the animation's end it gets its type's full size and its
   shadow back (Enemy_ChangeShape sets its look for that), counts as full (its eaten count past the limit) and goes
   after the player.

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

/* Action 1, steps 0xB and 0xC of the same monster family: a move along the room
   (animation 3 with sound 0xBF in step 0xB, animation 4 with sound 0xC0 in step 0xC; the numbers of its sound list),
   kept between two depths of the room (z, the room's front-to-back direction: no nearer than D_007201F8 and no
   farther than D_00720200). Runs every frame while the step lasts. At the animation's end it notes which of the
   room's marker lines (lines across the room floor that split it into strips, Boss_NearestMarkerLine) it is nearest,
   sets a wait of 3 seconds (unkD28 = 0xB4 / gFrameStep, in sixtieths of a second; what the wait holds back is not
   known yet) and goes after the player.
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

/* Action 1, step 0xD of the same monster family: the monster runs (its running animation, 5 of its set) across the
   room until it reaches a set line 11488 game units along the room's width (x), and never past it. Which room this is
   is not known yet: the line is fixed in the code. Within 50 game units of the line it goes after the player. Runs
   every frame while the step lasts.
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

/* Action 1, step 6 of the same family's other step list (D_00720170): the monster calls up the hidden ones of its
   kind, and they come out. Runs every frame while the step lasts.
   Pieces: 0 starts its animation 0x1F and wakes them (Enemy_PlaceFourOfKind63, not turned into words yet,
   then Enemy_WakeHiddenEnemy). 1 at animation frame 100 blends into animation 1 over 30 animation frames. 2 waits
   until no monster of kind 0x3F (63) is active (Enemy_CountActiveKind3F), then sets a wait of 6 seconds (unkD26 = 360
   / gFrameStep, in sixtieths of a second; what it holds back is not known yet) and goes after the player.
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

/* Action 5, step 0 of the same family (D_007201D0): the monster is gone (dead or not come yet) and waits, unseen, to
   come back. Walls do not stop it and nothing can hit it. Runs every frame while the step lasts.
   Pieces: 0 hides it, resets its size and eaten count, and marks its enemy set (the group the room placed it in)
   dead; a set that never comes back (its respawn setting 2) stops here (piece 0xFF). 1: only on the machine of the
   first player in its room (the machine that runs the room), and once the set's wait is over (its timer is 0xFF), it
   puts the monster at its come-back point from the room's list of such points (Epp_LookUpRespawnPoint), facing that
   point's way, and starts how that point brings it in: point state 1 goes to action 5, step 1, and state 4 to step 2
   (Enemy_Reappear), each told to the other machines (message 0x32, "hidden step changed"). No point, or another
   state: it stops waiting (piece 0xFF).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_HiddenWaitForRespawn(ActorF2 *a) {
    f32 size;
    u8 slot;
    RelocRecord *r;

    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    a->unkC9E = 1; /* set every frame while it is hidden (what it does is not known yet) */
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

/* Action 5, step 2 of the same family: the monster comes back into the room, walking in from its come-back point.
   Walls do not stop it and nothing can hit it until it is clear of the point. Runs every frame while the step lasts.
   Pieces: 0 shows it with full health and tells the others it is back (message 8), sets its normal look
   (Enemy_ChangeShape), clears its set's dead mark and whom it was after, starts walking (animation 2) and notes where
   it
   started. 1: once it has walked more than 200 game units it is back to normal: its hidden step is cleared (message
   0x32 to the others) and it picks its next action.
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

/* Action 1, step 2 of another File 2 monster family's step list (D_0074EC50; the crows, by the names their other steps
   were given): the bird stands looking about (its first lookout animation, 2 of its set). Runs every frame while the
   step lasts.
   Pieces: 0 starts the animation. 1: while its timer3 is running (what sets it is not shown here) it goes after its
   target at once; when the animation has played once through, it picks
   its next idle step; when a player is within 250 game units it goes to piece 2 with a random wait in frames
   (Enemy_RollWaitFrames). 2 counts the wait down (one a frame, 30 a second), then goes after the player if still near
   enough, else back to piece 1.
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

/* Action 1, step 3 of the crows' step list: the same lookout as Crow_IdleLookout, with its second lookout animation
   (3 of its set) instead of 2; how the two look different on screen is not known yet. Runs every frame while the
   step lasts.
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

/* Action 1, step 4 of the crows' step list: the same lookout as Crow_IdleLookout, with its third lookout animation (4
   of its set); how it looks different on screen is not known yet. Runs every frame while the step lasts.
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

/* Steps 1 and 2 of the crows' second step list (D_0074ECB0): the bird plays three animations in a row (0x18, 0x14 and
   0x16 of its set; what each shows is not known yet), then blends into animation 7 over 20 animation frames and goes
   to action 1, step 8. Runs every frame while the step lasts.
   Pieces (act[2]): 0 starts the first animation; 1 and 2 each play theirs and, on the frame it ends, start the next;
   3 plays the last and then moves on. Every piece ends with a break: each next animation starts only on the frame the
   one before ends.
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

/* Moves a monster as far as its animation carries it this frame (rootMove, the move built into the animation), turned
   the way it faces, stretched by its size (its width scale unkB4 sideways and its length scale unkBC forward; this
   frame's move flag 8 skips the stretch once) and multiplied by its move speed (moveScale). The monster steps of
   player_37_f2.c call it.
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

/* Steps 0 to 2 of a File 2 monster's step list D_0074FF70 (one of the two File 2 monsters that walk from room to room
   through doors; which one is not known yet): plays the animation with the same number as the step, then lets
   func_00701FE0 (not turned into C yet) choose what it does next. Runs every frame while the step lasts.
   Pieces (act[2]): 0xFF and 0 start the animation, blended in over 20 animation frames (0xFF also sets the online event
   code to send the other players' machines, tellOthers, the byte unkC54, to 0x3D); 1 counts its wait (timer1, one a
   frame) down, and when it runs out moves on if the animation ended this frame, else goes to piece 2; 2 moves on when
   the animation ends. Every piece ends with a break.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PlayActionMotion(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        Enemy41_StartMotion(a, a->act[1], 0, 0.0f, 20.0f);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        Enemy41_StartMotion(a, a->act[1], 0, 0.0f, 20.0f);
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

/* Step 0 of the same monster's door steps (step list D_0074FFB0): it finds the spot to stand at before going through
   door doorId (Char_FindPosePlace) and picks the next step: 1 when it is already within 40 game units of the spot
   (Enemy_IsWayToPointBlockedA checks), else 2 to walk there first; doors numbered 0x10 (16) and up use steps 4 and 5
   instead. It
   starts its walking animation (5 of its set, blended in over 10 animation frames) unless it is already playing
   animation 0x6E or 0x6F. Piece 0xFF first sets the online event code to send the others (tellOthers, the byte unkC54)
   to 0x47 and runs on into piece 0 (no break). Runs every frame until the spot is found.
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
                Enemy41_StartMotion(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Step 6 of the same monster's door steps (D_0074FFB0): it goes out through the door. Nothing can hit it and the
   players' aim skips it (enemyFlags 1). Runs every frame while the step lasts.
   Pieces: 0xFF sets the online event code to send the others (tellOthers, unkC54) to 0x3C and runs on into 0 (no
   break); 0 sets a wait of 3 seconds (timer1 = 0xB4 / gFrameStep, in sixtieths of a second) and starts its walking
   animation (5) unless animation 0x64 is playing; 1 when the wait runs out, it is hidden, goes to action 9 (away from
   the room), picks where it comes out (Npc_PickRouteSpot, by its room and the door) and sets the event code to send to
   0x48. Every frame it is also kept on its way through the door spot (Enemy41_GlideToDoor).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_LeaveByDoor(ActorF2 *a) {
    s16 left;

    /* for this frame: walls do not stop it, it keeps its height, it moves as far as its animation does */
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
            Enemy41_StartMotion(a, 5, 0, 0.0f, 10.0f);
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

/* Steps 0 to 2 of the step list D_00750150, the second File 2 monster that walks through doors (the one whose
   once-a-frame choice of what to do is Npc_UpdateBrainA): the same as Enemy_PlayActionMotion, with its own animation
   starter (Enemy41_StartMotionB) and its own choice of what to do next (Enemy_ResetShapesAndDecide). Every piece ends
   with a break. Runs every frame while the step lasts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PlayActionMotionB(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        Enemy41_StartMotionB(a, a->act[1], 0, 0.0f, 20.0f);
        a->unkC54 = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        Enemy41_StartMotionB(a, a->act[1], 0, 0.0f, 20.0f);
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

/* Step 0 of the second door-walking monster's door steps (step list D_00750190): the same as Enemy_FindDoorPlace (find
   the spot before door doorId, then step 1 or 2, or 4 or 5 for doors 16 and up), and it also clears one more byte
   (unkD66; what it holds is not known yet). Its own check (Enemy_IsWayToPointBlockedB) says whether it is
   within 40 game units of the spot. It starts its walking animation (3 of its set) unless animation 0x6E is playing.
   Runs every frame until the spot is found.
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
                Enemy41_StartMotionB(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Step 6 of the second door-walking monster's door steps (D_00750190): the same as Enemy_LeaveByDoor (it goes out
   through the door over 3 seconds, then is hidden and goes to action 9), with its walking animation 3, and the
   computer partners' aim skips it too (enemyFlags 0x200). It uses its own two door functions, not turned into C yet:
   func_00707740 picks where it comes out, and Enemy41_GlideToDoorB keeps it on its way through the door spot. Runs
   every frame while the step lasts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_LeaveByDoorB(ActorF2 *a) {
    s16 left;

    /* for this frame: walls do not stop it, it keeps its height, nothing can hit it, it moves as far as its animation
       does */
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
            Enemy41_StartMotionB(a, 3, 0, 0.0f, 10.0f);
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

/* Online: the "may it slide to the place another machine sent?" check of File 2's enemy type 41 (its entry in
   gEnemyPoseChecks, enemy_handlers_f2.c; caprado's notes call type 41 the tyrant, not proven). When func_00708D00 (not
   turned into C yet) allows it, it works out the move to the sent place (unkCBC) and the turn to the sent facing, and
   answers 1 when the place is under 500 game units away, else 0. It also notes how far: unkCE2 is 0 within 200 game
   units and 1 beyond, which the slide step reads (as the scissortail's Enemy_SlideToSavedPos does). Runs when such a
   monster's news arrives (common_update.c).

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
