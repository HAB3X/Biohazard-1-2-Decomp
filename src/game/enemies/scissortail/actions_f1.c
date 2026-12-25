/* FILE 1 ONLY | game > enemies > scissortail > actions_f1.c */
/* Route patrol, turn-away, probe-point approach, and ceiling drop-in actions for the File 1 scissortail (type 36).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "scissortail.h"
#include "enums/act_scissortail.h"

/* Plays motion 6, then turns away from its target in motion 0x10 or 0x11 until its timer ends or it faces within 0x1000
   of the opposite direction, before entering action 1 step 10 (retreat_with_motion8_opposite_target) or 11.
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), step 9.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_TurnAway(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 6);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            if (t->act[3] != 0) {
                Scissortail_StartMotion(t, 0x11);
            } else {
                Scissortail_StartMotion(t, 0x10);
            }
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            t->spin[1] = gFrameStep * 0xB6;
        }
        break;
    case 2:
        if (--t->timer1 < 0 || t->targetAngle > 0x7000 || t->targetAngle < -0x7000) {
            if ((random_number(1) & 0xF) < 6) {
                Scissortail_SetAction(t, 1, 0xA);
            } else {
                Scissortail_SetAction(t, 1, 0xB);
            }
        } else {
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: casting to u16
               before S16_ClampAbs keeps the 16-bit mask after adding 0x8000. */
            t->rot[1] += S16_ClampAbs((u16)(t->targetAngle + 0x8000), t->spin[1]);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* Walks in motion 8 toward the probe point in D_006DE6C0 selected by its step and probeIndex, then picks its target
   response once within 100 game units.
   Runs every frame it is in action 1 (Scissortail_RunMoveAction), steps 17 and 18.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_GoToProbePoint(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    u8 idx;
    f32 dx;
    f32 dz;

    if (t->act[1] == 0x12) {
        t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
        t->noHitTimer = 0xFF; /* nothing can hit it */
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 8);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        idx = ((t->act[1] - 0x11) + (scis->probeIndex << 1)) & 3;
        t->goalPosVec = D_006DE6C0[idx];
        break;
    case 1:
        idx = ((t->act[1] - 0x11) + (scis->probeIndex << 1)) & 3;
        t->rot[1] += S16_ClampAbs(
                heading_to_target_aligned((HeadingView *)t, &D_006DE6C0[idx].x) - t->rot[1], t->turnSpeed);
        dx = D_006DE6C0[idx].x - t->pos[0];
        dz = D_006DE6C0[idx].z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
            Scissortail_ReactToTarget(t);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* Waits hidden until this machine owns the room and selects a target, then drops to the floor in motion 0x2C, plays
   landing motion 0x15, and chooses its next action.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_DropInOnTarget(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;

    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (Scissortail_FindTarget(t) != 0) {
            t->act[2]++; /* on to the next piece */
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Scissortail_StartMotion(t, 0x2C);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->unkC40 = t->pos[1] - (64.0f + scis->floorY);
        if (t->unkC40 == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        Scissortail_StartJumpOrFall(t, t->unkC40, 0.0f);
        t->unkC2B = 0;
        gEnemySets[t->set].hiddenStep = 0;
        Enemy_SendChangedMessage(t, 0x32);
        break;
    case 2:
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = scis->floorY;
            Scissortail_StartMotion(t, 0x15);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA)) {
                Scissortail_ReactToTarget(t);
            } else {
                Scissortail_StartIdle(t);
            }
        }
        break;
    }
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: loads 21.875f into $f1 before
   the u32-to-f32 conversion. */
#pragma opt_propagation off
/* Enters at full health in motion 0x14 while advancing forward, snaps to floorY for landing motion 0x15, clears its
   set's respawn byte, and picks a target response.
   Runs every frame it is in action 5 (Scissortail_RunReturnAction), step 7.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_LeapInAndLand(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;

    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Scissortail_StartMotion(t, 0x14);
        {
            Vec3 step = {0.0f, 0.0f, 0.0f};
            f32 k = 21.875f;

            step.z = k * (u32)gFrameStep;
            flvecRotY(&step.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)t->forward = step;
        }
        t->unkC40 = 1.0f;
        t->hp = t->maxHp;
        Enemy_ForgetTargets(t);
        break;
    case 1:
        t->pos[0] += t->forward[0];
        t->pos[2] += t->forward[2];
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->pos[1] = scis->floorY;
        Scissortail_StartMotion(t, 0x15);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_ReactToTarget(t);
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    }
}
#pragma opt_propagation reset

/* In action 5 step 0 (Scissortail_WaitToPounce), probes forward for a climbable wall (flag 0x100001), aligns the
   scissortail's pose and quaternion to that surface, caches the hit point and normal, and returns 1.
   Called by Scissortail_WaitToPounce.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scissortail_ClingToWall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 dir;
    Vec3 base = D_006DE7A0;
    s32 ok = 0;
    Vec3 zero = {0.0f, 0.0f, 0.0f};
    f32 reach;

    if (t->act[0] != SCISSORTAIL_ACT_RUN_RETURN_ACTION || t->act[1] != 0) {
        return 0;
    }
    reach = 101.0f * t->scale[2];
    Vec3_Scale(&dir.x, &base.x, t->scale[2]);
    flvecRotY(&dir.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    Vec3_Add(&end.x, &dir.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind) != 0) {
        if ((kind & 1) && (kind & 0x100000)) {
            t->rot[1] = Geom_HeadingTo(&normal.x, &zero.x);
            t->rot[1] += -0x8000;
            t->pos[0] = hit.x + normal.x * reach;
            t->pos[1] = hit.y + normal.y * reach;
            t->pos[2] = hit.z + normal.z * reach;
            t->posture = 2;
            Quat_AlignToAxis(scis->alignment, &normal.x, 2);
            Scissortail_BuildMatrixAndMove(t);
            *(Vec3 *)scis->surfacePoint = hit;
            *(Vec3 *)scis->surfaceNormal = normal;
            ok = 1;
        }
    }
    return ok;
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: inline bit helper preserves
   word load and bit mask evaluation order. File 1 only.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 Scissortail_BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Probes forward type-C triggers in scenario 1, room 0x12 and latches probeActive from gWorldState.flagBanks[6].
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (scenario 1 room 0x12 gate check)
void Scissortail_CheckRoom12Gate(Thing *t) {
    ScissortailWork *sw = (ScissortailWork *)t;
    s32 *payload;
    u32 i;

    if (gOptionsScenario[0] == 1 && gOptionsRoom[0] == 0x12) {
        Vec3 probe = D_006DE7D0;

        payload = NULL;
        if (t->pos[1] <= 50.0f) {
            flvecRotY(&probe.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            Vec3_Add(&probe.x, &probe.x, t->pos);
            for (i = 0; i < 2; i++) {
                payload = (s32 *)Zone_FindContainingPoint(
                    i, &probe.x);
                if (payload != NULL) {
                    break;
                }
            }
            if (payload == NULL) {
                sw->probeActive = 0;
                return;
            }
            if (i == 0 && t->pos[0] > D_006DE6C0[1].x - 100.0f) {
                sw->probeActive = 0;
                return;
            }
            if (i == 1 && t->pos[0] > D_006DE6C0[3].x - 100.0f) {
                sw->probeActive = 0;
                return;
            }
            sw->probeIndex = i;
            if (sw->probeActive != 0 || Scissortail_BitSet(gWorldState.flagBanks[6][*payload >> 5], *payload & 0x1F)) {
                sw->probeActive = 1;
            } else {
                sw->probeActive = 0;
            }
        }
    }
}

/* Pitches rot[0] to match the floor slope ahead while walking on the ground.
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (ground slope pitch)
void Scissortail_PitchToSlope(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = D_006DE790;
    u8 kind;
    f32 diff;
    f32 horiz;
    f32 hyp;
    f32 angle;

    if (t->unkC37 == 1) {
        return;
    }
    if (t->noFloor == 1) {
        return;
    }
    if (t->posture != 0) {
        t->rot[0] = 0;
        return;
    }
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    Vec3_Add(&ahead.x, &ofs.x, t->pos);
    ahead.y = Coll_GetFloorHeight(&ahead.x, &kind, 0xFF);
    if (kind == 0xFF) {
        return;
    }
    if (ahead.y > t->pos[1]) {
        diff = ahead.y - t->pos[1];
    } else {
        diff = t->pos[1] - ahead.y;
    }
    if (diff > 2.0f && diff < 99.0f) {
        pt = ahead;
        base.x = t->pos[0];
        base.y = t->floorY;
        base.z = t->pos[2];
    } else {
        t->rot[0] = 0;
        return;
    }
    flat.x = pt.x;
    flat.y = base.y;
    flat.z = pt.z;
    horiz = flvecCalcDistance(&base.x, &flat.x);
    hyp = flvecCalcDistance(&base.x, &pt.x);
    if (hyp == 0.0f) {
        hyp = kTinyX;
    }
    angle = flArcCos(horiz / hyp);
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    } else {
        t->rot[0] = (s16)(0.5f + 65536.0f * angle / kTwoPi);
    }
}

/* Chooses floor or wall attack/approach step from target range and bearing.
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (target distance and bearing choice)
void Scissortail_ChooseTargetAction(Thing *t) {
    ScissortailWork *sw = (ScissortailWork *)t;
    Vec3 ofs = D_006DE720;
    Thing *target = t->target;
    s16 yawErr;
    f32 dy;

    if (target == NULL) {
        return;
    }
    if (((ScissortailTargetView *)target)->targetFlags & 0x02000000) {
        t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
        if (t->targetDist <= t->chaseRange) {
            t->act[1] = 5;
        } else {
            t->act[1] = 4;
        }
        return;
    }
    t->chaseRange = 180.0f + flvecCalcDistance(t->pos, ((FlBone **)t->model->blockTable)[25]->world[3]);
    switch (t->posture) {
    case 0:
        if (t->targetDist <= t->chaseRange) {
            t->act[0] = SCISSORTAIL_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 0;
        } else if (t->targetDist <= 700.0f) {
            if (t->targetAngle > -0x800 && t->targetAngle < 0x800 &&
                flAbs(target->pos[1] - t->pos[1]) < 20.0f) {
                t->act[0] = SCISSORTAIL_ACT_RUN_ATTACK_ACTION;
                t->act[1] = 1;
            } else {
                t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
            t->act[1] = 7;
        }
        break;
    case 1:
        Vec3_Add(&ofs.x, &ofs.x, t->pos);
        yawErr = heading_to_target_aligned((HeadingView *)t, &ofs.x) - t->rot[1];
        dy = t->pos[1] - sw->floorY;
        if (yawErr >= -0x2000 && yawErr <= 0x2000 &&
            !(t->targetDist < 200.0f) && t->targetDist <= 500.0f && dy > 200.0f && dy < 500.0f) {
            t->act[0] = SCISSORTAIL_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 2;
            break;
        }
        t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
        if (random_number(1) & 1) {
            t->act[1] = 6;
        } else {
            t->act[1] = 4;
        }
        break;
    default:
        t->act[0] = SCISSORTAIL_ACT_RUN_MOVE_ACTION;
        t->act[1] = 4;
        break;
    }
}

