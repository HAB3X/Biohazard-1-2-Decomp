/* FILE 2 ONLY | game > enemies > zombie > zombie_chase_f2.c */
/* The zombie (enemy type 1), File 2: its chases, its three grabs, going through doors, its entrances, and choosing
   its next step.

   File 2's record keeps many of the zombie's fields under older numbered names, by their place in the record (File 2
   places): unkC5C its motion speed, unkBFC and unkBFD its old action and step (prevAct), unkBB9 its speed row, unkC60
   its goal (goalPos), unkBF6 its turn speed, unkC9E skipRootMotion, unkCB0 enemyFlags, unkB36 grabAnswer, unkD5D
   the slope under it (1 up, -1 down). f2_func_00687AD0 is File 2's check for a target it can act on (still in
   machine code).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "crowd_place.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "object.h"
#include "item.h"
#include "zone.h"
#include "vu0.h"
#include "options.h"
#include "npc_door_f1.h"
#include "thanatos.h"
#include "game_enemies_zombie_types.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "enums/act_zombie.h"

/* The halfword at 0x3E of an enemy set (the 0x60 byte rows of gEnemySets). */

extern EnemySet gEnemySets[];
extern u8 gFrameStep;
extern HalfRow D_0071A06E[];
extern s16 D_00726CF0[];
extern SpeedRow gEnemySpeedsColumn1[];
extern s8 gZombieChaseMotions[];
extern Vec3 D_006E5568;
extern s16 D_00726D80[];
extern f32 D_249280;
s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void Enemy_UpdateChaseGoal();
s32 f2_func_00687AD0(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);
void Zombie_SetWait();
void Enemy_SetEventCode(ActorF2 *a, s32 n);
void Enemy_EnterAction(ActorF2 *a, s32 act,
                                                                                                  s32 step);
void Zombie_SetMotionBlend();
void Zombie_SetMotionFromFrame(ActorF2 *a, s32 motion, s8 mode, f32 frame);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
void Enemy_TurnTowardPoint(ActorF2 *a, f32 *pos, s16 step);
void Actor_StartFollowEffect(ActorF2 *a, s32 n);
void Enemy_ClearAndSendEvent();
void Zombie_SetMotion();
void reset_four_target_bytes_to_ff(ActorF2 *a);
s32 Char_StartDoorOrPose(s32 mode, s32 id, ActorF2 *a);
void create_three_model_works();
void Enemy_SaveOldActionAndEnd(ActorF2 *a);
s32 Zombie_IsDeadToRespawnB(ActorF2 *a);
void Zombie_TiltBodyToFloor();

/* Hands back the number it is given. Zombie_ChooseReachStep passes the zombie's own place in memory through it as it
   finds its interest in its target. Code note: this makes the rebuilt program add the parts in the original's order;
   the game plays the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 IdS32(s32 v) {
    return v;
}
extern u16 D_007268C0[];
void Enemy_UpdateRouteGoal();
s32 Coll_DoorLockAhead(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit,
                                                                  Vec3 *normal);

typedef struct {
    u16 id[3];
} IdList;
extern f32 D_249310;
extern f32 D_249308;
extern IdList D_249E00;
extern IdList D_249E08;
s32 Enemy_TurnYawLimited(Actor *a, s16 turn, s16 step);
s32 pick_random_available_motion(ActorF2 *a, IdList *list);
extern f32 D_249238;
void Actor_RotateVector(ActorF2 *t, f32 *v, f32 *out);
void Zone_Trigger(f32 radius, f32 *pos, ActorF2 *o, s32 kind);
extern f32 D_007267C8[];
extern Vec3 D_00726B98;
extern Vec3 D_00726AA0;
extern Vec3 D_00726B08;
extern SpeedRow gEnemySpeedsColumn2[];
extern Vec3 D_00726AD0;
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 bank, s32 id);
void move_actor_by_rotated_offset(Actor *a, f32 range, f32 *target, f32 *offset);
void Sound_StartFromBank(ActorF2 *a, s32 id, s32 kind);
void Enemy_StartReactionTimerAtStep(ActorF2 *a, s32 step);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub();
void Enemy_StartAction1ByOnline(ActorF2 *a);
void Zombie_ShowBiteEffect(ActorF2 *a);
s32 Enemy_TakeCachedTarget(ActorF2 *a);
void Zombie_MoveThroughDoor();
s32 Enemy_GetTargetAngle(ActorF2 *t, ActorF2 *target);

extern f32 D_24918C;
void Enemy_ForgetTargets();
f32 Enemy_GetScale(ActorF2 *a);

/* First piece of a chase: sets the motion speed from D_249280 and picks the motion from gZombieChaseMotions. Motion 2
   starts at once; any other is stored and follows motion 3. After action 1 step 4 (Zombie_Chase) it goes straight on
   with piece 2 and the motion it has.
   Runs every frame it is in action 1 (Zombie_Move), step 4 (Zombie_Chase), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseStart(ActorF2 *a) {
    s8 motion;

    a->unkC5C = D_249280;
    if (a->unkBFC == 1 && a->unkBFD == 4) {
        a->act[2] = 2;
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, a->unkC5C * gEnemySpeedsColumn1[((ActorAltF2 *)a)->unkBB9].speed);
        a->unkCB9 = 0;
        Enemy_UpdateChaseGoal(a, 1);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
        return;
    }
    motion = gZombieChaseMotions[a->unkBC4 * 8 + a->timer0];
    a->unkD7A = motion;
    if (motion == 2) {
        a->act[2] = 2;
        Zombie_SetMotionBlend(a, a->unkD7A, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->unkC55 = 0;
    } else {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, 3, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->unkC55 = 1;
    }
    Enemy_UpdateChaseGoal(a, 0);
}

/* Chase piece: plays its motion at the chase speed, keeps its goal and turns toward it. It picks the next action when
   the target is within 100 game units and half its view (sightAngle, 0xCA8), or when enemy mark 0x800 (it has a
   target) is gone; otherwise the
   stored motion follows when this one ends.
   Runs every frame it is in action 1 (Zombie_Move), step 4 (Zombie_Chase), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseSetOff(ActorF2 *a) {
    s8 ended;
    s16 limit;

    ended = Actor_AdvanceMotionTracks(a, a->unkC5C * gEnemySpeedsColumn1[((ActorAltF2 *)a)->unkBB9].speed);
    Enemy_UpdateChaseGoal(a, 1);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0) {
        limit = (u32)a->unkCA8 >> 1;
        if (a->targetAngle >= -limit && a->targetAngle <= limit && a->targetDist < 100.0f) {
            Enemy_EndAction(a);
            return;
        }
        if (!(a->enemyFlags & 0x800)) {
            Enemy_EndAction(a);
            return;
        }
        if (ended == 1) {
            a->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(a, a->unkD7A, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
    }
}

/* Chase step after Zombie_ChaseSetOff: the same, but when it no longer has a target (enemy mark 0x800 off) it goes to
   action 1 step 5 (Zombie_Rush),
   or step 0 when the stored motion is 2, and it also picks the next action when the timer has counted enough ends of
   the motion.
   Runs every frame it is in action 1 (Zombie_Move), step 4 (Zombie_Chase), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseLoop(ActorF2 *a) {
    s8 ended;
    s16 limit;
    s16 left;

    ended = Actor_AdvanceMotionTracks(a, a->unkC5C * gEnemySpeedsColumn1[((ActorAltF2 *)a)->unkBB9].speed);
    Enemy_UpdateChaseGoal(a, 1);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0) {
        limit = (u32)a->unkCA8 >> 1;
        if (a->targetAngle >= -limit && a->targetAngle <= limit && a->targetDist < 100.0f) {
            Enemy_EndAction(a);
            return;
        }
        if (!(a->enemyFlags & 0x800)) {
            if (a->unkD7A != 2) {
                Enemy_EnterAction(a, 1, 5); /* to Zombie_Rush */
                return;
            }
            Enemy_EnterAction(a, 1, 0); /* to Zombie_Idle */
            return;
        }
        if (ended == 1) {
            left = a->timer1 - 1;
            a->timer1 = left;
            if (left <= 0) {
                Enemy_EndAction(a);
            }
        }
    }
}

/* First piece of a walk: picks its motion from D_007268C0 by the timer at 0xC and byte 0xBC5, or keeps the stored one
   after action 1 step 10 (Zombie_Patrol). Motion 2 starts at once; any other is stored and follows motion 3. Then it
   picks a route goal.
   Runs every frame it is in action 1 (Zombie_Move), step 10 (Zombie_Patrol), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PatrolStart(ActorF2 *a) {
    s16 motion;

    if (a->unkBFC == 1 && a->unkBFD == 0xA) {
        a->act[2] = 2;
        Zombie_SetMotionBlend(a, a->unkD7A, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    } else {
        motion = D_007268C0[a->timer0 + a->unkBC5 * 8];
        a->unkD7A = motion;
        if (motion == 2) {
            a->act[2] = 2;
            Zombie_SetMotionBlend(a, a->unkD7A, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            a->unkC55 = 0;
        } else {
            a->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(a, 3, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            a->unkC55 = 1;
        }
    }
    Enemy_UpdateRouteGoal(a, 0, a->unkBB5);
}

/* Turns the actor toward the heading it keeps in timer2, three times as fast and with a faster animation once the
   mark at 0xC55 is set; when the turn is done it goes to the next piece, the first time starting motion 3 and setting
   the mark.
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseAroundTurn(ActorF2 *a) {
    s16 step;

    a->unkC9E = 1;
    if (a->unkC55 != 0) {
        Actor_AdvanceMotionTracks(a, D_249308); /* move the animation on by one frame */
        step = a->unkBF6 * 3;
    } else {
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        step = a->unkBF6;
    }
    if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], step) != 0) {
        a->act[2]++; /* on to the next piece */
        if (a->unkC55 == 0) {
            Zombie_SetMotionBlend(a, 3, 0);
        }
        a->unkC55 = 1;
    }
}

/* Chase piece: plays its motion at the chase speed and counts the timer at each end of it, starting the stored motion
   after motion 3. It moves to the next piece when the target is within 100 game units and half its view (sightAngle,
   0xCA8), when
   the timer is spent, when its goal (goalPos) is within 50 game units, or when enemy mark 0x800 (it has a target) is
   gone.
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseAroundWalk(ActorF2 *a) {
    f32 dist;
    f32 dx;
    f32 dz;
    s16 limit;

    if (f2_func_00687AD0(a) == 0) {
        if ((s8)Actor_AdvanceMotionTracks(a,
                                                      a->unkC5C * gEnemySpeedsColumn1[((
                                                              ActorAltF2 *)a)->unkBB9].speed) == 1) {
            a->timer1 = a->timer1 - 1;
            if (a->motion == 3) {
                Zombie_SetMotionBlend(a, a->timer0, 0);
                Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            }
        }
        if (a->unkC57 != 0) {
            dx = a->unkC60[0] - a->pos[0];
            dz = a->unkC60[2] - a->pos[2];
            dist = Math_SafeSqrt(dx * dx + dz * dz);
        } else {
            dist = 51.0f;
        }
        limit = (u32)a->unkCA8 >> 1;
        if ((a->targetAngle >= -limit && a->targetAngle <= limit && a->targetDist < 100.0f) || a->timer1 <= 0
            || dist <= 50.0f) {
            a->act[2]++; /* on to the next piece */
        } else if (!(a->enemyFlags & 0x800)) {
            a->act[2]++; /* on to the next piece */
        }
    }
}

/* Slows the animation by D_249310 a frame down to 1.0; hands over to the category control handler when
   the animation has ended often enough (timer at 0xE) or the slope under it (0xD5D) is set.
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseAroundSlowDown(ActorF2 *a) {
    f32 speed;

    speed = a->unkC5C - D_249310;
    a->unkC5C = speed;
    if (speed <= 1.0f) {
        a->unkC5C = 1.0f;
    }
    if (f2_func_00687AD0(a) == 0) {
        if ((s8)Actor_AdvanceMotionTracks(a, a->unkC5C) == 2) {
            if (--a->timer1 <= 0) {
                Enemy_EndAction(a);
            }
        } else if (((ActorAltF2 *)a)->unkD5D != 0) {
            Enemy_EndAction(a);
        }
    }
}

/* Walks the enemy toward its goal (goalPos): goes to action 1 step 18 (Zombie_ApproachObstacle) when the door ahead
   (probed 100 game units out at height 110) is locked (Coll_DoorLockAhead answer 1), and picks the next
   action when it is within 50 game units of the
   goal.
   Runs every frame it is in piece 1 of this step (entry 1 of File 2's table of the
   step's pieces, D_00249D80).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkToBarrierOrPoint(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 probe;

    Actor_AdvanceMotionTracks(a, D_249238); /* move the animation on by one frame */
    if (f2_func_00687AD0(a) == 0) {
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
        probe.x = 0.0f;
        probe.y = 110.0f;
        probe.z = 100.0f;
        if (Coll_DoorLockAhead(a, &probe, a->rot[1], &hit, &normal) == 1) {
            Enemy_EnterAction(a, 1, 0x12);
            return;
        }
        if (Enemy_IsPointWithinRange(a->unkC60, a->pos, 50.0f) != 0) {
            Enemy_EndAction(a);
        }
    }
}

/* Piece at a door: while the door ahead (probed 150 game units out at height 110) is locked (Coll_DoorLockAhead answer
   1) it keeps the enemy
   within 40 game units of its goal (goalPos) and lets f2_func_00687AD0 look for a target after each pass of the
   motion. Once the
   door is in another state it starts motion 0x34 on the next piece.
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitAtLockedDoor(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) != 2 || f2_func_00687AD0(a) == 0) {
        off.x = 0.0f;
        off.y = 110.0f;
        off.z = 150.0f;
        if (Coll_DoorLockAhead(a, &off, a->rot[1], &hit, &normal) != 1) {
            a->act[2]++; /* on to the next piece */
            a->contactFlags |= 1;
            Zombie_SetMotionBlend(a, 0x34, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            return;
        }
        move_actor_by_rotated_offset(&a->actor, 40.0f, a->unkC60, D_007267C8);
    }
}

/* First piece of a straight chase: like Zombie_ChaseStart at speed 1.5, except that after action 1 step 19
   (Zombie_ChaseNearHome) it goes on with piece 2 and takes the target's own position as its goal.
   Runs every frame it is in action 1 (Zombie_Move), step 19 (Zombie_ChaseNearHome), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseDirectStart(ActorF2 *a) {
    s8 motion;

    a->unkC5C = 1.5f;
    if (a->unkBFC == 1 && a->unkBFD == 0x13) {
        a->act[2] = 2;
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, a->unkC5C * gEnemySpeedsColumn1[((ActorAltF2 *)a)->unkBB9].speed);
        *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorF2 *)a->target)->pos;
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
        return;
    }
    motion = gZombieChaseMotions[a->unkBC4 * 8 + a->timer0];
    a->unkD7A = motion;
    if (motion == 2) {
        a->act[2] = 2;
        Zombie_SetMotionBlend(a, a->unkD7A, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->unkC55 = 0;
    } else {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, 3, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->unkC55 = 1;
    }
    Enemy_UpdateChaseGoal(a, 0);
}

/* Piece of an enemy shaken off: from timer2 on it loses 500 health once (down to 1 at the least) with a
   visual effect. When the motion ends it enters action 4 step 1 (Zombie_GetUpPoseA) after grab answer 5 (grabAnswer),
   otherwise it picks the next action.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 0 (Enemy_RunStepWhileTargetInMotionB0), piece 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ShakenOffStep(ActorF2 *a) {
    a->moveFlags &= 0xFFDF;
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        if (a->unkB36 == 5) {
            Enemy_EnterAction(a, 4, 1); /* to Zombie_GetUpPoseA */
            return;
        }
        Enemy_StartAction1ByOnline(a);
        a->enemyFlags &= ~0x2000;
        return;
    }
    /* motionTracks is read here as the frame of its main motion (the field at 0x1E4) */
    if (a->timer2 != 0 && !(a->motionTracks < (f32)a->timer2)) {
        a->timer2 = 0;
        a->hp -= 0x1F4;
        if (a->hp <= 0) {
            a->hp = 1;
        }
        Zombie_ShowBiteEffect(a);
    }
}

/* The second grab, piece 1: the zombie waits for the player to be held (the held pose, motionKind 0xB0), then starts
   its grab motion, works out the move to its own place beside the player (from D_00726AA0; made over five frames by
   the next piece) and marks the player's grab byte (unkB36) with 0x62. When timer2 runs out first it picks its next
   action. The same as Zombie_FirstGrabConnect, with its own place.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_SecondGrab), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrabConnect(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    a->unkC9E = 1;
    if (target->motionKind == 0xB0) {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, 0x1D, 0);
        off = D_00726AA0;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        Vec3_Add(&off.x, (f32 *)target->pos, &off.x);
        Vec3_Sub((Vec3 *)((ActorAltF2 *)a)->accel, &off, (Vec3 *)a->pos);
        a->timer0 = 5;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->timer2 <= 0) {
        Enemy_StartAction1ByOnline(a);
        a->enemyFlags &= ~0x2000;
    }
}

/* The second grab, piece 2: the zombie makes the move Zombie_SecondGrabConnect worked out, a fifth of it a frame,
   then starts its holding motion (0x1F) when its grab motion ends; grab answer 6 sends it to piece 6 with motion 0x20
   instead. The same as Zombie_FirstGrabPullIn.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_SecondGrab), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrabPullIn(ActorF2 *a) {
    s16 left;

    left = a->timer0;
    if (left > 0) {
        a->timer0 = left - 1;
        a->pos[0] += ((ActorAltF2 *)a)->accel[0] / 5.0f;
        a->pos[2] += ((ActorAltF2 *)a)->accel[2] / 5.0f;
    }
    a->unkC9E = 1;
    if (a->unkB36 == 6) {
        a->act[2] = 6;
        Zombie_SetMotionBlend(a, 0x20, 0);
        return;
    }
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        a->act[2]++; /* on to the next piece */
        a->timer1 = 4;
        a->timer2 = 0;
        Zombie_SetMotionBlend(a, 0x1F, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
}

/* Grab piece: keeps the enemy at its place beside the target and follows the target's answer (grabAnswer): 5 enters
   action 3 step 5 (Zombie_ThrownOff), 3 starts motion 0x28 turned toward the target, 4 and 6 go to piece 6 with motion
   0x20. Otherwise motions 0x1E and 0x1F take turns until timer1 runs out; then it answers the target with
   0x63 and goes to piece 6.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_SecondGrab), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrabHold(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726AA0;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->timer2 = 0x8A;
        a->timer1 = 0;
    } else if (a->unkB36 == 3) {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, 0x28, 0);
        a->rot[1] = a->rot[1] + (s16)Enemy_GetTargetAngle(a, target);
    } else if (a->unkB36 == 4 || a->unkB36 == 6) {
        a->act[2] = 6;
        Zombie_SetMotionBlend(a, 0x20, 0);
    } else if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            a->act[2] = 6;
            target->unkB36 = 0x63;
            Zombie_SetMotionBlend(a, 0x20, 0);
        } else if (a->timer1 & 1) {
            Zombie_SetMotionBlend(a, 0x1E, 0);
        } else {
            Zombie_SetMotionBlend(a, 0x1F, 0);
        }
    }
}

/* The second grab, piece 5: the zombie keeps hold of the player. By the grab answer (unkB36, set as the player
   struggles; what each stands for has not been checked): 4, 5 and 6 each end the hold (a wait of 0x64, 100 frames,
   over 3 seconds, for one of them). Without an answer its holding motions take turns until its count (timer1) runs
   out; then it marks the player's grab byte with 2 and lets go. The same as Zombie_GrabHold.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_SecondGrab), piece 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrabHoldB(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726AD0;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->timer2 = 0x64;
        a->timer1 = 1;
    } else if (a->unkB36 == 4) {
        a->act[2] = 6;
        Zombie_SetMotionBlend(a, 0x2B, 0);
        return;
    } else if (a->unkB36 == 6) {
        a->act[2] = 6;
        Zombie_SetMotionBlend(a, 0x2E, 0);
    } else if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2) {
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            a->act[2] = 7;
            target->unkB36 = 2;
            Zombie_SetMotionBlend(a, 0x2D, 0);
            return;
        }
        if (a->timer1 & 1) {
            Zombie_SetMotionBlend(a, 0x29, 0);
        } else {
            Zombie_SetMotionBlend(a, 0x2A, 0);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
}

/* The second grab, piece 6: the zombie is shaken off. Once its motion reaches frame timer2, the zombie itself loses
   500 health (0x1F4; never below 1) and the bite effect shows (Zombie_ShowBiteEffect); then it lets go. The same as
   Zombie_ShakenOffStep.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1 (Zombie_SecondGrab), piece 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrabRelease(ActorF2 *a) {
    a->moveFlags &= 0xFFDF;
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        if (a->unkB36 == 5) {
            Enemy_EnterAction(a, 4, 1); /* to Zombie_GetUpPoseA */
            return;
        }
        Enemy_StartAction1ByOnline(a);
        a->enemyFlags &= ~0x2000;
        return;
    }
    /* motionTracks is read here as the frame of its main motion (the field at 0x1E4) */
    if (a->timer2 != 0 && !(a->motionTracks < (f32)a->timer2)) {
        a->timer2 = 0;
        a->hp -= 0x1F4;
        if (a->hp <= 0) {
            a->hp = 1;
        }
        Zombie_ShowBiteEffect(a);
    }
}

/* Grab piece: waits for the target to reach the held pose (motionKind 0xB0), then starts motion 0x24 beside the target
   and answers it with 0x62. When timer2 runs out first, it enters action 1 step 25 (Zombie_LieWait).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2 (Zombie_ThirdGrab), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThirdGrabConnect(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    off = D_00726B08;
    if (target->motionKind == 0xB0) {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, 0x24, 0);
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        a->pos[0] = target->pos[0] + off.x;
        a->pos[2] = target->pos[2] + off.z;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->timer2 <= 0) {
        Enemy_EnterAction(a, 1, 0x19);
        a->enemyFlags &= ~0x2000;
    }
}

/* Attack piece: grab answer 1 (grabAnswer) that Enemy_TakeCachedTarget accepts starts the grab, with a sound and state
   2
   step 0 or 1 by the side the target is on (0xB37). Without an answer it enters action 1 step 6 (Zombie_Pause) when the
   motion ends and goes to the next piece once it has turned to the heading it keeps in timer2.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnGrabReach(ActorF2 *a) {
    if (a->unkB36 == 1) {
        if (Enemy_TakeCachedTarget(a) != 0) {
            request_spatial_actor_sound_bank12(a, 0xE, 0);
            a->unkC9E = 1;
            a->enemyFlags |= 0x2000;
            if (a->unkB37 == 0) {
                Enemy_EnterAction(a, 2, 0); /* to Enemy_RunStepWhileTargetInMotionB0 */
            } else {
                Enemy_EnterAction(a, 2, 1); /* to Zombie_SecondGrab */
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        return;
    }
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        Enemy_EnterAction(a, 1, 6); /* to Zombie_Pause */
        return;
    }
    if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0x800) != 0) {
        a->act[2]++; /* on to the next piece */
    }
}

/* The same attack step at the speed from gEnemySpeedsColumn2, without the turn; it picks the next action when the
   motion ends.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnGrabFinish(ActorF2 *a) {
    if (a->unkB36 == 1) {
        if (Enemy_TakeCachedTarget(a) != 0) {
            request_spatial_actor_sound_bank12(a, 0xE, 0);
            a->unkC9E = 1;
            a->enemyFlags |= 0x2000;
            if (a->unkB37 == 0) {
                Enemy_EnterAction(a, 2, 0); /* to Enemy_RunStepWhileTargetInMotionB0 */
            } else {
                Enemy_EnterAction(a, 2, 1); /* to Zombie_SecondGrab */
            }
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks(a, gEnemySpeedsColumn2[((ActorAltF2 *)a)->unkBB9].speed);
        return;
    }
    if ((s8)Actor_AdvanceMotionTracks(a, gEnemySpeedsColumn2[((ActorAltF2 *)a)->unkBB9].speed) > 0) {
        Enemy_StartAction1ByOnline(a);
    }
}

/* Waits for the target to reach the held pose (motionKind 0xB0), then starts motion 0x3B at an offset from the place of
   its
   enemy set and answers the target with 0x62. When timer2 runs out first, it enters action 2 step 7
   (func_0067B130).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 8 (Zombie_PlacedGrab), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlacedGrabWait(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    if (target->motionKind == 0xB0) {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, 0x3B, 0);
        off = D_006E5568;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        a->pos[0] = off.x + (f32)gEnemySets[a->set].pos[0];
        a->pos[2] = off.z + (f32)gEnemySets[a->set].pos[2];
        target->unkB36 = 0x62;
        return;
    }
    if (--a->timer2 <= 0) {
        Enemy_EnterAction(a, 2, 7); /* to func_0067B130 */
        a->enemyFlags &= ~0x2000;
    }
}

/* Moves the zombie 4 game units back a frame (D_00726B98, turned to its heading) while its motion plays; when the
   motion ends, its reaction timer starts at step 8 (Enemy_StartReactionTimerAtStep), its enemy set is marked dead
   (dead = 1) and it enters action 4 step 8 (Zombie_Reappear, which brings it back later).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 8 (Zombie_PlacedGrab), piece 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_CollapseWithShift(ActorF2 *a) {
    Vec3 off;
    u8 row;

    a->unkC9E = 0;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    off = D_00726B98;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] += off.x;
    a->pos[2] += off.z;
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        Enemy_StartReactionTimerAtStep(a, 8);
        row = a->set;
        gEnemySets[row].dead = 1;
        Enemy_EnterAction(a, 4, 8); /* to Zombie_Reappear */
        a->enemyFlags &= ~0x2000;
    }
}

/* action step of a fall: clears flag 8 of the enemy's set. Step 0 starts motion 0x11 from frame 16; step 1 plays it
   and goes to action 4 step 11 (Zombie_RunWaitStepB) when Zombie_IsDeadToRespawnB says so and step 2 otherwise, and
   runs Zombie_TiltBodyToFloor after frame 100 when the slope under it (the byte at 0xD5D) is set. Without health it
   also sets flags 0x201 at 0xCB0 and byte
   0x32.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FallAction(ActorF2 *a) {
    u8 slot;

    if (a->hp <= 0) {
        a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    slot = a->set;
    gEnemySets[slot].dead &= 0xF7;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionFromFrame(a, 0x11, 0, 16.0f);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            if (Zombie_IsDeadToRespawnB(a) != 0) {
                Enemy_EnterAction(a, 4, 0xB);
            } else {
                Enemy_EnterAction(a, 4, 2); /* to Zombie_LieThenGetUp */
            }
        /* motionTracks is read here as the frame of its main motion (the field at 0x1E4) */
        } else if (((ActorAltF2 *)a)->unkD5D != 0 && !(a->motionTracks <= 100.0f)) {
            Zombie_TiltBodyToFloor(a, 1, 0);
        }
        break;
    }
}

/* The same steps as Zombie_FallAction (the zombie falls down after a hit), but its fall motion 0x11 starts from its
   first frame.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FallActionFromStart(ActorF2 *a) {
    u8 slot;

    if (a->hp <= 0) {
        a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    slot = a->set;
    gEnemySets[slot].dead &= 0xF7;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, 0x11, 0);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            if (Zombie_IsDeadToRespawnB(a) != 0) {
                Enemy_EnterAction(a, 4, 0xB);
            } else {
                Enemy_EnterAction(a, 4, 2); /* to Zombie_LieThenGetUp */
            }
        /* motionTracks is read here as the frame of its main motion (the field at 0x1E4) */
        } else if (((ActorAltF2 *)a)->unkD5D != 0 && !(a->motionTracks <= 100.0f)) {
            Zombie_TiltBodyToFloor(a, 1, 0);
        }
        break;
    }
}

/* action step: steps 0 and 1 start motion 0x12 or 19 and go to step 5; step 5 shrinks the actor's height scale
   and, once it reaches the limit, hides the actor, restores its full health and its kind's scale and moves it to a
   random one of four spots; step 6 counts down, then shows the actor, starts the attached effect and enters action
   1.
   Runs every frame it is in action 4 (Zombie_Downed), step 7.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RespawnAtRandomSpot(ActorF2 *a) {
    f32 base;
    CrowdPlace *spot;

    gEnemySets[a->set].dead &= 0xF7;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    case 0:
        a->act[2] = 5;
        Zombie_SetMotionBlend(a, 0x12, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_ForgetTargets(a);
        break;
    case 1:
        a->act[2] = 5;
        Zombie_SetMotionBlend(a, 0x13, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_ForgetTargets(a);
        break;
    case 5:
        a->scaleY = a->scaleY - D_249310;
        if (a->scaleY <= D_24918C) {
            a->act[2]++; /* on to the next piece */
            a->visible = 0; /* not drawn */
            a->hp = a->maxHp;
            base = Enemy_GetScale(a);
            a->scaleZ = base;
            a->scaleY = base;
            a->scaleX = base;
            spot = D_00725C00[0] + (random_number(1) & 3);
            *(Vec3 *)a->pos = *(Vec3 *)spot->pos;
            a->timer0 = 2;
        }
        Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 6:
        if (--a->timer0 < 0) {
            a->visible = 1; /* drawn */
            Actor_StartFollowEffect(a, 3);
            ((ActorAltF2 *)a)->unkBBB = 0;
            Enemy_EnterAction(a, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* action step of an enemy that appears later: step 0 keeps it hidden until its enemy set is released, then sets
   a timer of as many seconds as the set's the set's start delay says and tells the other players; step 1 counts it
   down and
   shows the enemy with the attached effect and motion 6; step 2 goes to action 4 step 12 (Zombie_GetUpBlendF2) after
   four passes of the motion.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 18.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_AppearLaterAction(ActorF2 *a) {
    s16 left;
    u8 who;
    s16 delay;

    a->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->noFloor = 1; /* it is not put on the floor */
    switch (a->act[2]) {
    case 0:
        a->visible = 0; /* not drawn */
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            who = a->set;
            delay = gEnemySets[who].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            a->act[2]++; /* on to the next piece */
            a->timer1 = 4;
            a->visible = 1; /* drawn */
            Actor_StartFollowEffect(a, 3);
            Zombie_SetMotionBlend(a, 6, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            left = a->timer1 - 1;
            a->timer1 = left;
            if (left <= 0) {
                Enemy_EnterAction(a, 4, 0xC);
            }
        }
        break;
    }
}

/* action step of an enemy that appears later: step 0 keeps it hidden until its enemy set is released, then sets
   a timer of as many seconds as the set's the set's start delay says and tells the other players; step 1 counts it
   down, then
   shows the enemy and picks its first action.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 19.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenAppear(ActorF2 *a) {
    s16 left;
    s16 secs;
    u8 slot;

    a->visible = 0; /* not drawn */
    a->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
    switch (a->act[2]) {
    case 0:
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            slot = a->set;
            secs = gEnemySets[slot].startDelay;
            a->timer1 = secs * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(a, 0);
        }
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            a->visible = 1; /* drawn */
            Actor_StartFollowEffect(a, 3);
            Enemy_SaveOldActionAndEnd(a);
        }
        break;
    }
}

/* Piece of an enemy that looks for a door: probes a 50 unit sphere 70 game units ahead. When something is there
   (0xAB8), kind 7 moves to the next piece with motion 3 and a timer of 120 sixtieths (2 seconds); any other kind picks
   the next action.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 1 (Zombie_OpenDoor), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_OpenDoorWait(ActorF2 *a) {
    Vec3 mark;
    Vec3 forward;

    mark.x = 0.0f;
    mark.y = 0.0f;
    mark.z = 70.0f;
    Actor_RotateVector(a, &mark.x, &forward.x);
    mark.x = a->pos[0] + forward.x;
    mark.y = a->pos[1] + forward.y;
    mark.z = a->pos[2] + forward.z;
    Zone_Trigger(50.0f, &mark.x, a, 8);
    if (a->doorPending != 0) {
        switch (a->doorAction) {
        case 7:
            a->act[2]++; /* on to the next piece */
            a->act[3] = 0;
            Zombie_SetMotionBlend(a, 3, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            a->timer1 = 0x78 / gFrameStep;
            a->unkD92 = 1;
            a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            break;
        default:
            Enemy_EndAction(a);
            break;
        }
    }
}

/* Piece of leaving through a door: waits out the timer, then looks up the other side of the door it uses (doorId,
   0xAD0) and goes
   there through Zombie_MoveThroughDoor. Without an other side it enters action 7 step 2 (Zombie_DoorDelay), and with a
   zero bank it picks another action.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 1 (Zombie_OpenDoor), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_OpenDoorLeave(ActorF2 *a) {
    u8 bank;
    u8 node;
    u8 unused;

    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    if (--a->timer1 <= 0) {
        if (read_zone_link_endpoint(a->doorId + 0x10, &bank, &node,
                                                                           &unused) == 0) {
            Enemy_EnterAction(a, 7, 2); /* to Zombie_DoorDelay */
            return;
        }
        if (bank == 0) {
            Enemy_EndAction(a);
            return;
        }
        Zombie_MoveThroughDoor(a, node, (void *)(u8)(a->doorId + 0x10));
    }
}

/* Entrance piece: the zombie comes in through a door. It sets its wait (timer1) from the table D_00726CF0 by its
   enemy set's wait number (the halfword at 0x3E), starts motion 0x1B from frame 22, switches its contact on (the
   lowest mark of contactFlags off: it can touch and be touched), plays sound 0x93, and sets the door moving
   (Switch_SetUpFromZone, by the set's door byte). unkD92 is set to 1 (what it is for is not known yet).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor), piece 11.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EntranceStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->castsShadow = 1;
    a->unkD92 = 1;
    a->timer1 = D_00726CF0[D_0071A06E[a->set].val];
    Zombie_SetMotionFromFrame(a, 0x1B, 0, 22.0f);
    a->contactFlags &= 0xFE;
    Sound_StartFromBank(a, 0x93, 1);
    Switch_SetUpFromZone(a, gEnemySets[a->set].unk23[1]);
}

/* Entrance step of an enemy coming out of a door: shows it with the attached effect (and the growing model when its set
   has flag 8), puts it at its door spot and heading (standPos and standHeading) and starts motion 3 with a timer
   from D_00726CF0.
   Runs every frame it is in piece 0 of this step (entry 0 of File 2's table of the
   step's pieces, D_00249DE8).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_AppearAtDoorStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->visible = 1; /* drawn */
    Actor_StartFollowEffect(a, 3);
    if (gEnemySets[a->set].dead & 8) {
        create_three_model_works(a, 3);
    }
    Char_StartDoorOrPose(2, (u8)(gEnemySets[a->set].unk23[1] - 0x10),
                                                                         a);
    a->rot[1] = a->standHeading;
    *(Vec3 *)a->pos = *(Vec3 *)a->standPos;
    a->unkD94 = 0;
    Zombie_SetMotionBlend(a, 3, 0);
    Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    a->timer1 = D_00726CF0[D_0071A06E[a->set].val];
}

/* Entrance action step: step 0 shows the enemy with the attached effect and motion 3, sets its set's halfword at
   0x3E to its enemy set's start delay (0 to 7) and takes the timer from D_00726D80 by it; step 1 plays the motion
   and picks the
   first action when the timer runs out.
   Runs every frame it is in action 10 (Zombie_ReturnToRoom), step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EntranceWait(ActorF2 *a) {
    s16 left;
    s32 row;

    a->moveFlags = 0xD; /* for this frame: walls do not stop it, nothing can hit it, its move is not scaled */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        Actor_StartFollowEffect(a, 3);
        Zombie_SetMotion(a, 3, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        row = a->set * 0x60;
        *(s16 *)((u8 *)D_0071A06E + row) = gEnemySetsStartDelay[row] % 8;
        a->timer1 = D_00726D80[D_0071A06E[a->set].val];
        reset_four_target_bytes_to_ff(a);
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Enemy_SaveOldActionAndEnd(a);
        }
        break;
    }
}

/* Entrance action step: step 0 shows the enemy with the attached effect and starts motion 0x14; motions 3 and 0x37
   follow, and after them it goes to action 4 step 12 (Zombie_GetUpBlendF2).
   Runs every frame it is in action 10 (Zombie_ReturnToRoom), step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EntranceGetUp(ActorF2 *a) {
    a->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        Actor_StartFollowEffect(a, 3);
        Enemy_ClearAndSendEvent(a, 1);
        Zombie_SetMotion(a, 0x14, 0);
        a->unkC55 = 0;
        reset_four_target_bytes_to_ff(a);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(a, 3, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(a, 0x37, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy_EnterAction(a, 4, 0xC);
        }
        break;
    }
}

/* Entrance action step: step 0 shows the enemy with the attached effect and motion 6; step 1 goes to state 4 step
   0xC after four passes of the motion.
   Runs every frame it is in action 10 (Zombie_ReturnToRoom), step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReturnSlowWalk(ActorF2 *a) {
    s16 left;

    a->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8; /* the 8 enemy mark on (not known yet) */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        Actor_StartFollowEffect(a, 3);
        Enemy_ClearAndSendEvent(a, 1);
        a->timer1 = 4;
        Zombie_SetMotion(a, 6, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        reset_four_target_bytes_to_ff(a);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
            left = a->timer1 - 1;
            a->timer1 = left;
            if (left <= 0) {
                Enemy_EnterAction(a, 4, 0xC);
            }
        }
        break;
    }
}

/* Chooses the zombie's next step: it looks for a locked door 120 game units ahead at a height of 110
   (Coll_DoorLockAhead answer 1) and then walks up to it (action 1, step 18, Zombie_ApproachObstacle); otherwise it
   idles (step 0) or patrols (step 10, Zombie_Patrol) at random. Zombie_ChooseStepByProbe is a second, identical copy
   that the original keeps; this one sits in rows 0, 1, 2 and 5 of File 2's gZombieChoosersAfterMove.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseIdleOrPatrol(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    off.y = 110.0f;
    off.x = 0.0f;
    off.z = 120.0f;
    if (Coll_DoorLockAhead(a, &off, a->rot[1], &hit, &normal) == 1) {
        Enemy_EnterAction(a, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0xA;
    }
    a->act[0] = ZOMBIE_ACT_MOVE;
    /* The new step is nextStep (the byte at 0xBB8). Code note: read by its place in the record, so the rebuilt
       program reads it back as the original does; the game plays the same. */
    a->act[1] = *(u8 *)((s32)a + 0xBB8);
    Zombie_SetWait(a);
    Enemy_SetEventCode(a, 0);
}

/* The same as Zombie_ChooseIdleOrPatrol (a second, identical copy in the original): a locked door ahead sends it to
   it (step 18), else idle (step 0) or patrol (step 10) at random.
   Held in row 8 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseStepByProbe(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    off.y = 110.0f;
    off.x = 0.0f;
    off.z = 120.0f;
    if (Coll_DoorLockAhead(a, &off, a->rot[1], &hit, &normal) == 1) {
        Enemy_EnterAction(a, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0xA;
    }
    a->act[0] = ZOMBIE_ACT_MOVE;
    /* The new step is nextStep (the byte at 0xBB8). Code note: read by its place in the record, so the rebuilt
       program reads it back as the original does; the game plays the same. */
    a->act[1] = *(u8 *)((s32)a + 0xBB8);
    Zombie_SetWait(a);
    Enemy_SetEventCode(a, 0);
}

/* Picks the next idle step: action 1 step 18 (Zombie_ApproachObstacle) when the door ahead (probed 120 game units out
   at height 110) is locked (Coll_DoorLockAhead answer 1); otherwise step 0 or 1 at random, or 0 or 32 when
   byte 0xBB2 is set.
   Held in row 10 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseIdleStep(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;

    off.y = 110.0f;
    off.x = 0.0f;
    off.z = 120.0f;
    if (Coll_DoorLockAhead(a, &off, a->rot[1], &hit, &normal) == 1) {
        Enemy_EnterAction(a, 1, 0x12);
        return;
    }
    if (a->unkBB2 != 0) {
        if (random_number(1) & 1) {
            ((ActorAltF2 *)a)->unkBB8 = 0;
        } else {
            ((ActorAltF2 *)a)->unkBB8 = 0x20;
        }
    } else if (random_number(1) & 1) {
        ((ActorAltF2 *)a)->unkBB8 = 1;
    } else {
        ((ActorAltF2 *)a)->unkBB8 = 0;
    }
    a->act[0] = ZOMBIE_ACT_MOVE;
    /* The new step is nextStep (unkBB8 here). Code note: read through this view so the rebuilt program matches the
       original (another view adds four instructions); the game plays the same. */
    a->act[1] = *(u8 *)&a->unkBB8;
    Zombie_SetWait(a);
    Enemy_SetEventCode(a, 0);
}

/* Picks the next action toward the target. While the enemy is hardly aware of it (below 4000 in its interest table
   (0xC00))
   that is action 1 step 25 (Zombie_LieWait); otherwise, unless f2_func_00687AD0 takes over, step 28 within 150 game
   units and 27 beyond.
   Held in row 9 of gZombieChoosersAfterAction and gZombieChoosersOnWander, which Enemy_EndAction and Zombie_StartWander
   runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseReachStep(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        /* Its interest in its target (its interest table at 0xC00: a row of 10 two-byte numbers for players or
           partners, by targetIsNpc, then the target's number) is under 4000: lie and wait (step 25, 0x19).
           Code note: the place is worked out as a sum of whole numbers through IdS32, in the original's order. */
        if (*(s16 *)(a->targetIndex * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA0) {
            Enemy_EnterAction(a, 1, 0x19);
            return;
        }
        if (f2_func_00687AD0(a) == 0) {
            if (Enemy_IsPointWithinRange(target->pos, a->pos, 150.0f) != 0) {
                a->act[0] = ZOMBIE_ACT_MOVE;
                a->act[1] = 0x1C;
            } else {
                a->act[0] = ZOMBIE_ACT_MOVE;
                a->act[1] = 0x1B;
            }
            Zombie_SetWait(a);
            Enemy_SetEventCode(a, 0);
        }
    }
}

/* Picks the zombie's flinch: a random motion from one of two lists (D_249E00 or D_249E08, by the side it was hit from,
   hitWhere, the byte at 0xB37), turned into a number 0 to 3 (from the motions 0x12D, 0x12E, 0x136, 0x137; which flinch
   each is has not been checked), and starts the hurt action's step 0 with it. You see it reel from the blow.
   Called by Zombie_EnterHitReactionByKind.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PickFlinchMotion(ActorF2 *a) {
    IdList first;
    IdList second;
    s32 dir;

    if (a->unkB37 == 0) {
        first = D_249E00;
        dir = pick_random_available_motion(a, &first);
    } else {
        second = D_249E08;
        dir = pick_random_available_motion(a, &second);
    }
    switch (dir) {
    case 0x12D:
        dir = 0;
        break;
    case 0x137:
        dir = 3;
        break;
    case 0x12E:
        dir = 1;
        break;
    case 0x136:
        dir = 2;
        break;
    }
    a->act[1] = 0;
    a->act[3] = dir;
}
