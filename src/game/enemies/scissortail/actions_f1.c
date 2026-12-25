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

/* Action 1 (moving about), step 9: the scissortail turns its back on its target. You see it get ready (motion 6), then
   turn on the spot (motion 0x11 when act[3], the variant, is set, else 0x10), at most 0xB6 a 60th of a second (0x10000
   is a full turn: about 1 degree), times gFrameStep, until its time runs out or the target is more than 0x7000 (about
   158 degrees) to either side. Then it backs away: 6 times in 16 step 10 (walking away,
   retreat_with_motion8_opposite_target), else step 11 (running away).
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
            /* Turn so the target ends up behind it (0x8000: half a turn). Code note: the sum is cut to a two-byte
               number first, as the original does (match: casting to u16 before S16_ClampAbs keeps the 16-bit mask
               after adding 0x8000). */
            t->rot[1] += S16_ClampAbs((u16)(t->targetAngle + 0x8000), t->spin[1]);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* Action 1 (moving about), steps 17 and 18, in the Outbreak scenario's room 0x12: the scissortail crawls (its walking
   motion, 8) to one of the room's four set points (D_006DE6C0: probe points, places by the room's gates that
   Scissortail_CheckRoom12Gate watches); which one comes from the step and the gate it found (probeIndex), as
   (step - 17 + 2 x probeIndex), kept to 0 to 3. Within 100 game units of the point it reacts to its target. In step
   18 walls do not stop it, nothing can hit it and players' aim and partners skip it.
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

/* Action 5 (coming back), step 4: the scissortail waits unseen until it finds a target (Scissortail_FindTarget; only
   the console that runs the room picks one). Then you see it drop (motion 0x2C) to 64 game units above the floor and
   land (motion 0x15); it is no longer hidden. Then it reacts to someone with at least 250 interest, or idles.
   Online, message 7 (its actions, timers, place and wall) and message 0x32 (its hidden step) tell the others.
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
        /* The height to fall (unkC40): to 64 game units above the floor; never 0 (then the tiny constant
           D_00239E14). */
        t->unkC40 = t->pos[1] - (64.0f + scis->floorY);
        if (t->unkC40 == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        Scissortail_StartJumpOrFall(t, t->unkC40, 0.0f);
        /* No longer hidden: hidden step 0 in its own byte (unkC2B) and its set; online, message 0x32. */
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

/* Code note: one compiler setting is switched off for the next function so the rebuilt code is the same (match: loads
   21.875f into $f1 before the u32-to-f32 conversion). */
#pragma opt_propagation off
/* Action 5 (coming back), step 7: a scissortail that died leaps back in at its respawn point. You see it leap forward
   (motion 0x14) at 21.875 game units a 60th of a second, times gFrameStep, with full health, then land on the floor
   (motion 0x15). When the landing ends it reacts to its target and is no longer hidden: its hidden step goes to 0 in
   its own byte (unkC2B) and its enemy set, and online message 0x32 tells the others.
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

/* In action 5 step 0 (Scissortail_WaitToPounce), looks straight ahead (as far as D_006DE7A0 reaches, times its size)
   for a wall it may climb (the surface's marks 1 and 0x100000). When there is one, you see it grab onto the wall: it
   turns its back to the wall, is put 101 game units (times its size) out from it, in posture 2, lined up with the
   wall (its tilt, made from the wall's out direction), and keeps the point and out direction it met. Returns 1 when
   it found a wall, 0 when not.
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

/* Answers whether yes/no mark number `bit` (0 to 31) of a number holding 32 of them (word) is set.
   Scissortail_CheckRoom12Gate uses it on the story's event flags. Code note: the helper reads the number and the mark
   in the original's order, so the rebuilt code is the same (match: inline bit helper preserves word load and bit mask
   evaluation order).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 Scissortail_BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* In the Outbreak scenario (1), room 0x12: watches whether the scissortail has reached one of the room's two gate
   zones. Scissortail_RunMoveAction runs it every frame it moves about. Standing no higher than 50 game units, it looks
   a little ahead of itself (D_006DE7D0) for a trigger zone of kind 0 or 1 (Zone_FindContainingPoint). None found, or
   it is already past the gate's x place (within 100 game units of probe point 1 or 3, D_006DE6C0): its probe mark
   (probeActive) goes off. Else it keeps that zone's number (probeIndex), and the mark comes on, and stays on, once the
   zone's story event flag (its number held in the zone) is set; then Scissortail_StartIdle sends it to the probe
   point.
   Name: worked out from what it does (first given by a fan's label list).
   The "// src: BEHAVIOUR" line below is the tag our naming check reads.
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

/* Tilts the scissortail nose up or nose down (its pitch, rot[0]) to match the slope of the floor just ahead, so it
   crawls flat on stairs and ramps. Scissortail_Update runs it every frame. Not while hidden (unkC37 1) or not put on
   the floor; off the floor (on a wall) it stays level. It looks a little ahead (D_006DE790) and finds the floor there;
   a step of more than 2 and less than 99 game units tilts it by the slope's angle, else it stays level.
   Name: worked out from what it does (the "// src: BEHAVIOUR" line below is the tag our naming check reads).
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

/* Picks the scissortail's attack or approach, by where it is and where its target is. Its response choice
   (Scissortail_ChooseActionFromResponse) calls it.
   - A target that cannot be attacked (target status mark 0x02000000; what state that is is not known yet): hold
     facing it (step 5) within its chase range, else step 4.
   - Its chase range becomes 180 game units plus the reach of its body (its distance to bone 25 of its model).
   - On the floor: within the chase range, slash (attack step 0); within 700 game units, a straight attack (attack
     step 1) when the target is within 0x800 (about 11 degrees) of ahead and less than 20 game units higher or lower,
     else chase walking (step 6); farther, chase running (step 7).
   - On a wall: when a point a little ahead of it (D_006DE720) is within 0x2000 (45 degrees) of its heading, the
     target is 200 to 500 game units away and it is 200 to 500 above the floor, it leaps down at the target (attack
     step 2); else chase walking (step 6) or hold (step 4), at random.
   - Any other posture: step 4.
   Name: worked out from what it does (first given by a fan's label list; the "// src: BEHAVIOUR" line below is the tag
   our naming check reads).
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

