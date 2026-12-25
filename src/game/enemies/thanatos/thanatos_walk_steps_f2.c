// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_walk_steps_f2.c */
/* Thanatos in File 2: how he walks about, goes back to his spot and goes after his target. */

#include "common.h"
#include "thanatos_walk_steps_f2.h"

/* Walks from nav point to nav point until his time is up, then chooses anew.
   Runs as entries 2 and 3 of the table that func_006CF640 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_StepWalkAbout(ActorF2 *o) {
    u8 started;

    if (o->unkD81 == 0) {
        Enemy_PickTarget((Thing *)o, 250);
    }
    switch (o->act[2]) {
    case 0xFF:
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
        if (o->unkCB7 == 0xFF) {
            Thanatos_ChooseNext(o);
            return;
        }
        if (o->unk1F2 != 0x6E) {
            Thanatos_SetMotion((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        }
        if (Enemy_IsInView(o, o->unkC60, 0x7FF8) == 0) {
            o->act[0] = 1;
            o->act[1] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        } else {
            o->act[2] = 1;
            o->act[3] = 0;
        }
        o->timer1 = D_0023B2F8[random_number(1) & 3];
        o->timer1 /= gFrameStep;
        o->unkC54 = 0x3B;
        return;
    case 0:
        o->act[2]++;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->unk1F2 != 0x6E) {
            or_primary_motion_track_flags_82(o);
            Thanatos_SetMotion((Thing *)o, 4, 0, 0.0f, 10.0f);
            o->contactFlags = 0;
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        }
        break;
    case 1:
        started = 0;
        if (o->unk1F2 != o->unk212 && !(((TrackBlend *)o)->blend < ((TrackBlend *)o)->full)) {
            or_primary_motion_track_flags_82(o);
            Thanatos_SetMotion((Thing *)o, 4, 0, o->motionTracks, 10.0f);
            o->contactFlags = 0;
            started = 1;
        }
        if (o->targetDist <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
            o->unkC54 = 0x44;
            if (Enemy_IsInView(o, o->unkC60, 0x71C) == 0) {
                return;
            }
            o->act[2] = 1;
            o->timer1 = D_0023B2F8[random_number(1) & 3];
            o->timer1 /= gFrameStep;
        }
        if (o->unkC9F != 0) {
            o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8, 0xE38, 0);
        } else {
            o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
        }
        if (started == 0) {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            Thanatos_ChooseNext(o);
        }
        return;
    }
    if (Enemy_IsRunHere(o) != 0) {
        if (--o->timer1 <= 0) {
            Thanatos_ChooseNext(o);
        }
    }
}

/* Goes to the spot he keeps; a player within 170 units on the way becomes his target.
   Runs as entry 4 of the table that func_006CF640 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_StepGoToSpot(ActorF2 *o) {
    s32 hit;
    u8 started;

    o->contactFlags |= 1;
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 1;
        o->act[3] = 0;
        o->timer1 = D_0023B2F8[random_number(1) & 3];
        o->timer1 /= gFrameStep;
        o->timer1 *= 2;
        if (!Coll_IsBlockedOnGrid0(o->pos, &((ThanatosWork *)o)->spot.x, 0x20FFFF, 0, &hit)) {
            *(Vec3 *)o->unkC60 = ((ThanatosWork *)o)->spot;
        } else {
            o->unkCB7 = Nav_NextPoint(o->unkC60, &((ThanatosWork *)o)->spot.x, o->pos);
            if (o->unkCB7 == 0xFF) {
                Thanatos_ChooseNext(o);
                return;
            }
        }
        o->unkC54 = 0x3B;
        if (Enemy_IsInView(o, o->unkC60, 0x6388) == 0) {
            o->act[2] = 2;
            Thanatos_SetMotion((Thing *)o, 7, 0, 0.0f, 10.0f);
            return;
        }
        if (D_0074CC2C[0] != o->unk1F2) {
            Thanatos_SetMotion((Thing *)o, 4, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        }
        break;
    case 0:
        o->act[2]++;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->unk1F2 != 0x6E) {
            Thanatos_SetMotion((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        }
        break;
    case 1:
        started = 0;
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (o->targetIndex != gSharedLoopCounter) {
                if (Enemy_NoticesIfRunHere((Thing *)o, &gPlayers[gSharedLoopCounter], 0x4718, 20, 170.0f)) {
                    gThanatosTarget = (ActorF2 *)&gPlayers[gSharedLoopCounter];
                    o->target = gThanatosTarget;
                    o->targetIndex = gSharedLoopCounter;
                    o->act[0] = 6;
                    o->act[1] = 1;
                    o->act[2] = 5;
                    o->act[3] = 0;
                    return;
                }
            }
        }
        gThanatosDx = o->unkC60[0] - o->pos[0];
        gThanatosDz = o->unkC60[2] - o->pos[2];
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (gThanatosDistance <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            if (Actor_IsAtSavedPoint(o)) {
                if (gThanatosDistance <= 30.0f) {
                    Thanatos_StartGoHome(o);
                    return;
                }
                o->act[2] = 4;
                Thanatos_SetMotion((Thing *)o, 5, 0, 0.0f, 5.0f);
                Actor_ClearTrackRestartMarks(o);
            } else {
                o->unkCB7 = Nav_NextPoint(o->unkC60, &((ThanatosWork *)o)->spot.x, o->pos);
                if (o->unkCB7 == 0xFF) {
                    Thanatos_ChooseNext(o);
                    return;
                }
                o->act[2] = 1;
                o->timer1 = D_0023B2F8[random_number(1) & 3];
                o->timer1 /= gFrameStep;
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer0 = 2 / gFrameStep;
        }
        return;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 1;
            o->rot[1] ^= -0x8000;
            Thanatos_SetMotion((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (Thanatos_SlideToSpot((Thing *)o, (Vec3 *)o->unkC60, o->unkD64, 20) != 0) {
            Thanatos_StartGoHome(o);
            return;
        }
        gThanatosDx = o->unkC60[0] - o->pos[0];
        gThanatosDz = o->unkC60[2] - o->pos[2];
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (gThanatosDistance <= 30.0f) {
            Thanatos_StartGoHome(o);
        }
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8 * 2, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    }
    if (started == 0) {
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
    }
    if (Enemy_IsRunHere(o) != 0) {
        if (--o->timer1 <= 0) {
            Thanatos_ChooseNext(o);
        }
    }
}

/* Goes after his target, along the nav points while something is between them, and attacks in reach. He may begin to
   run.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_StepGoAfterTarget(ActorF2 *o) {
    f32 d;

    o->contactFlags |= 1;
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 0x40;
    case 0:
        o->act[2] = 1;
        o->unkD84 = 0;
        if (Enemy_IsInView(o, o->unkC60, 0x7FF8) == 0) {
            o->act[2] = 2;
            Thanatos_SetMotion((Thing *)o, 7, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(o);
            return;
        }
        if (D_00707EA6[0] != o->unk1F2) {
            Thanatos_SetMotion((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (Enemy_IsRunHere(o) != 0) {
            d = (u32)func_006C21E0(o);
            if (d) {
                o->act[1] = 1;
                o->act[2] = 0xFF;
                or_primary_motion_track_flags_82(o);
                Thanatos_SetMotion((Thing *)o, 4, 0, d, 10.0f);
                o->act[3] = D_24A2D8[random_number(1) & 7];
                o->contactFlags = 0;
                return;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (o->unkC00[o->targetIndex] < 250) {
            Thanatos_ChooseNext(o);
            return;
        }
        if (Enemy_NoticesIfRunHere((Thing *)o, gThanatosTarget, 0x4718, 20, 170.0f)) {
            Thanatos_PickAttack(o);
            return;
        }
        if (Thanatos_PickRoomNode(o) != 0) {
            o->act[0] = 1;
            o->act[1] = 4;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer0 = 4 / gFrameStep;
            Thanatos_SetMotion((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 1;
            o->rot[1] ^= -0x8000;
        }
        return;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (Thanatos_CanKeepTarget(o)) {
            o->act[2] = 0;
        }
        return;
    }
    if (Enemy_IsTargetBlocked(o, gThanatosTarget->kind) != 0) {
        gThanatosDx = o->unkC60[0] - o->pos[0];
        gThanatosDz = o->unkC60[2] - o->pos[2];
        gThanatosDistance = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (o->unkD84 != 0) {
            if (--o->timer1 <= 0 || ((ThanatosWork *)o)->stuck >= 30) {
                gThanatosDistance = 0.0f;
            }
        } else {
            gThanatosDistance = 0.0f;
        }
        if (gThanatosDistance <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPointInSight(o, o->targetIndex, o->unkC60, gThanatosTarget->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD84 = 1;
    } else {
        o->unkD84 = 0;
        gThanatosDx = o->unkC60[0] - o->pos[0];
        gThanatosDz = o->unkC60[2] - o->pos[2];
        d = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (d <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPointInSight(o, o->targetIndex, o->unkC60, gThanatosTarget->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkC60[0] = gThanatosTarget->pos[0];
        o->unkC60[2] = gThanatosTarget->pos[2];
    }
    if (func_006D2460(o) != 0 && o->targetDist < 170.0f && Enemy_IsInView(o, gThanatosTarget->pos, 0x5550) != 0) {
        o->act[2] = 4;
        Thanatos_SetMotion((Thing *)o, 2, 0, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    }
}

/* Runs after his target, or whoever comes near; he stops, or leaps, when his target is as far as his random number
   asks.
   Runs through a table of functions; no code calls it by name.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_StepRunAfterTarget(ActorF2 *o) {
    ThanatosWork *w = (ThanatosWork *)o;
    f32 d;
    u16 frame;

    switch (o->act[2]) {
    case 0xFF:
        o->act[3] = D_24A2D8[random_number(1) & 7];
        o->unkC54 = 0x40;
    case 0:
        o->act[2] = 1;
        o->unkD84 = 0;
        if (Enemy_IsInView(o, o->unkC60, 0x7FF8) == 0) {
            o->act[2] = 3;
            o->contactFlags |= 1;
            Thanatos_SetMotion((Thing *)o, 7, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(o);
            return;
        }
        if (D_0074CC2C[0] != o->unk1F2) {
            or_primary_motion_track_flags_82(o);
            Thanatos_SetMotion((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        o->contactFlags = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (o->targetIndex != gSharedLoopCounter) {
                if (Enemy_NoticesIfRunHere((Thing *)o, &gPlayers[gSharedLoopCounter], 0x4718, 20, 170.0f)) {
                    gThanatosTarget = (ActorF2 *)&gPlayers[gSharedLoopCounter];
                    o->target = gThanatosTarget;
                    o->targetIndex = gSharedLoopCounter;
                    o->act[2] = 5;
                    return;
                }
            }
        }
        if (Thanatos_PickRoomNode(o) != 0) {
            o->act[0] = 1;
            o->act[1] = 4;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        switch ((u8)filter_kind_by_distance(o, o->act[3])) {
        case 1:
        case 2:
            o->act[2] = 2;
            Thanatos_SetMotion((Thing *)o, 5, 0, 0.0f, 5.0f);
            Actor_ClearTrackRestartMarks(o);
            o->contactFlags |= 1;
            return;
        case 3:
            o->act[2] = 5;
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
        return;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer0 = 4 / gFrameStep;
            Thanatos_SetMotion((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 1;
            o->rot[1] ^= -0x8000;
            o->contactFlags = 0;
        }
        return;
    case 5:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        frame = (u16)o->motionTracks & 0x7FFE;
        if (frame == 14 || frame == 30 || frame == 44) {
            o->act[2]++;
            o->contactFlags |= 1;
            w->leap.z = 6.0f;
            w->pull.z = -0.3f;
            request_spatial_actor_sound_bank12(o, 0x33, 0);
            Thanatos_SetMotion((Thing *)o, 6, 0, 16.0f, 10.0f);
            Actor_ClearTrackRestartMarks(o);
            return;
        }
        break;
    case 6:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (o->unk1F1 & 0x40) {
            Thanatos_ChooseNext(o);
            return;
        }
        if (!(o->motionTracks < 36.0f) && !(w->leap.z <= 0.0f)) {
            w->bodyY += w->leap.z;
            w->leap.z = w->leap.z + w->pull.z;
        }
        return;
    case 7:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        if (Thanatos_CanKeepTarget(o)) {
            Thanatos_ChooseNext(o);
        }
        return;
    }
    if (Enemy_IsTargetBlocked(o, gThanatosTarget->kind) != 0) {
        gThanatosDx = o->unkC60[0] - o->pos[0];
        gThanatosDz = o->unkC60[2] - o->pos[2];
        d = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (o->unkD84 != 0) {
            if (--o->timer1 <= 0 || w->stuck >= 30) {
                d = 0.0f;
            }
        } else {
            d = 0.0f;
        }
        if (d <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPointInSight(o, o->targetIndex, o->unkC60, gThanatosTarget->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD84 = 1;
    } else {
        o->unkD84 = 0;
        gThanatosDx = o->unkC60[0] - o->pos[0];
        gThanatosDz = o->unkC60[2] - o->pos[2];
        d = Math_SafeSqrt(gThanatosDx * gThanatosDx + gThanatosDz * gThanatosDz);
        if (d <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPointInSight(o, o->targetIndex, o->unkC60, gThanatosTarget->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkC60[0] = gThanatosTarget->pos[0];
        o->unkC60[2] = gThanatosTarget->pos[2];
    }
    if (func_006D2460(o) != 0 && o->targetDist < 170.0f && Enemy_IsInView(o, gThanatosTarget->pos, 0x5550) != 0) {
        o->act[2] = 7;
        Thanatos_SetMotion((Thing *)o, 2, 0, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, 1);
    }
}
