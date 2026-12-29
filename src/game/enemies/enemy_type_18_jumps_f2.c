// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_18_jumps_f2.c */
/* File 2's enemy type 18: how it jumps. */

#include "common.h"
#include "enemy_type_18_jumps_f2.h"

/* Jumps ahead: its step is as long as its motion needs to cover `timer1` units, then it lands and picks its next
   action.
   Runs as entry 2 of the table that Enemy_Update reads. */
void Enemy18_StepJump(ActorF2 *o) {
    Vec3 step;
    f32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotion(o, 6, 0.0f);
        Actor_SetTrackRestartMarks(o);
        ClearBytes(&step, 12);
        if (o->unk5 == 0) {
            o->unkC5C = 1.0f;
            frames = o->motionLoopFrame;
        } else {
            o->unkC5C = 0.82f;
            frames = o->motionLoopFrame / 0.82f;
        }
        if (frames > 0.0f) {
            step.z = gFrameStep * (o->timer1 / frames);
            flvecRotY(&step, D_0024928C * (f32)(s32)(u16)(o->rot[1] + (o->act[3] << 14)) / 65536.0f);
        }
        *(Vec3 *)o->fallVel = step;
        break;
    case 1:
        o->noFloor = 1;
        Vec3_Add(o->pos, o->pos, o->fallVel);
        Actor_AdvanceMotionTracks((ActorF2 *)o, o->unkC5C);
        if ((s8)Enemy18_FallAndLand(o) != 0 && o->motionFrame >= o->motionLoopFrame) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        o->prevPos[1] = o->pos[1] = o->floorY;
        if (o->unk5 == 0) {
            Actor_ChangeMotion(o, 8, 0.0f);
        } else {
            Actor_ChangeMotion(o, 9, 0.0f);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f) > 0) {
            Enemy_PickNextAction(o);
        }
        break;
    }
}

/* Enemy18_StepJump at a character: with a sound, and it grabs whom it touches on the way.
   Runs as entry 0 of the table that Enemy18_RunAttackAction reads. */
void Enemy18_StepJumpAtTarget(ActorF2 *o) {
    Vec3 step;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotion(o, 6, 0.0f);
        Actor_SetTrackRestartMarks(o);
        ClearBytes(&step, 12);
        o->unkC5C = 1.0f;
        step.z = gFrameStep * (o->timer1 / o->motionLoopFrame);
        flvecRotY(&step, D_0024928C * (f32)(s32)(u16)(o->rot[1] + (o->act[3] << 14)) / 65536.0f);
        *(Vec3 *)o->fallVel = step;
        o->contactFlags &= 0xFE;
        Attack_StartFromList(o, 0xA, 1);
        break;
    case 1:
        o->noFloor = 1;
        Vec3_Add(o->pos, o->pos, o->fallVel);
        Actor_AdvanceMotionTracks((ActorF2 *)o, o->unkC5C);
        if ((s8)Enemy18_FallAndLand(o) != 0 && o->motionFrame >= o->motionLoopFrame) {
            o->act[2]++;
        } else if ((s8)Enemy_HasTouchedCharacter(o) != 0 && (s8)Enemy18_ClaimTargetSide(o) != 0) {
            o->contactFlags |= 1;
            Enemy_ChangeAction(o, 2, 1);
        }
        break;
    case 2:
        o->act[2]++;
        o->prevPos[1] = o->pos[1] = o->floorY;
        Actor_ChangeMotion(o, 8, 0.0f);
        o->contactFlags |= 1;
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f) > 0) {
            hand_actor_over_to_target(o);
        }
        break;
    }
}

/* Knocked out of the air: falls to the floor below, away from who hit it, and goes on to action 4, step 0 there.
   Runs as entries 1 and 5 of the table that Enemy18_RunHurtAction reads. */
void Enemy18_StepKnockedFromJump(ActorF2 *o) {
    Vec3 way;
    f32 h;
    f32 len;
    ActorF2 *who = o->partner;

    o->noFloor = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        h = o->pos[1] - (o->floorY + 70.0f * o->scaleY);
        if (h <= 0.001f) {
            h = 0.001f;
        }
        Enemy18_StartJumpTimer((Thing *)o, h, 10.0f);
        o->fallVel[0] = o->fallVel[1] = o->fallVel[2] = 0.0f;
        if (who != NULL && o->unk5 == 0) {
            o->rot[1] = Enemy_GetBearingToPlayer((Thing *)o, (s8)who->kind);
            PointToPoint(&way.x, o->pos, who->pos);
            len = flvecCalcLength(&way);
            if (len > 0.0f) {
                Vec3_Scale(o->fallVel, &way.x, 10.0f / len);
            }
        }
        Actor_ChangeMotion(o, 0xF, 0.0f);
        if (o->timer1 > 0) {
            o->unkC5C = o->motionEndFrame / gFrameStep / o->timer1;
        } else {
            o->unkC5C = 1.0f;
            o->timer1 = o->motionEndFrame / gFrameStep;
        }
        break;
    case 1:
        if (o->pos[1] <= o->floorY) {
            o->prevPos[1] = o->pos[1] = o->floorY;
        } else {
            o->fallVel[1] -= o->accel[1];
            Vec3_Add(o->pos, o->pos, o->fallVel);
        }
        if (--o->timer1 < 0) {
            o->prevPos[1] = o->pos[1] = o->floorY;
            Enemy_ChangeAction(o, 4, 0);
        }
        Actor_AdvanceMotionTracks((ActorF2 *)o, o->unkC5C);
        break;
    }
}

/* Enemy18_StepJump to one of four sides, that turns on the way for a while, then lands and goes on with its target.
   Runs as entry 4 of the table that Enemy_Update reads. */
void Enemy18_StepJumpToSide(ActorF2 *o) {
    Vec3 step;
    Vec3 next;
    f32 frames;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotion(o, o->act[3] + 6, 0.0f);
        Actor_SetTrackRestartMarks(o);
        ClearBytes(&step, 12);
        if (o->unk5 == 0) {
            o->unkC5C = 1.0f;
            frames = o->motionLoopFrame;
        } else {
            o->unkC5C = 0.82f;
            frames = o->motionLoopFrame / 0.82f;
        }
        if (frames > 0.0f) {
            step.z = gFrameStep * (o->timer1 / frames);
            flvecRotY(&step, D_0024928C * (f32)(s32)(u16)(o->rot[1] + (o->act[3] << 14)) / 65536.0f);
        }
        *(Vec3 *)o->fallVel = step;
        o->timer0 = 20 / gFrameStep;
        break;
    case 1:
        o->noFloor = 1;
        Vec3_Add(o->pos, o->pos, o->fallVel);
        Actor_AdvanceMotionTracks((ActorF2 *)o, o->unkC5C);
        if ((s8)Enemy18_FallAndLand(o) != 0 && o->motionFrame >= o->motionLoopFrame) {
            o->act[2]++;
        } else if (--o->timer0 >= 0) {
            ClearBytes(&next, 12);
            o->rot[1] += S16_ClampAbs(o->targetAngle, 0x889);
            if (o->unk5 == 0) {
                frames = o->motionLoopFrame;
            } else {
                frames = o->motionLoopFrame / 0.82f;
            }
            if (frames > 0.0f) {
                next.z = gFrameStep * (o->timer1 / frames);
                flvecRotY(&next, D_0024928C * (f32)(s32)(u16)(o->rot[1] + (o->act[3] << 14)) / 65536.0f);
                *(Vec3 *)o->fallVel = next;
            }
        }
        break;
    case 2:
        o->act[2]++;
        o->prevPos[1] = o->pos[1] = o->floorY;
        if (o->unk5 == 0) {
            Actor_ChangeMotion(o, 8, 0.0f);
        } else {
            Actor_ChangeMotion(o, 9, 0.0f);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f) > 0) {
            hand_actor_over_to_target(o);
        }
        break;
    }
}
