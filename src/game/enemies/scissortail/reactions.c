/* BOTH GAMES | game > enemies > scissortail > reactions.c */
/* Knockback, wall-launch, and falling death reactions shared by both games for the scissortail (type 36).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "scissortail.h"

/* Written this way so it rebuilds the original exactly; the game plays the same. match: loads 20 and 7.0f in the
   original register order before dividing by frame rate. */
#pragma opt_propagation off
/* Launches off its wall normal in motion 0x22, tilts downward into motion 0x23, and falls vertically onto floorY
   before entering action 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_LaunchOffWall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 0x22);
        {
            s32 frames = 20;
            f32 k = 7.0f;

            t->timer0 = frames / gFrameStep;
            Vec3_Scale(t->forward, scis->surfaceNormal, k * (u32)gFrameStep);
        }
        t->accel[1] = 1.0f;
        t->forward[1] = 0.0f;
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, t->forward);
        if (--t->timer0 > 0) {
            scis->surfaceNormal[1] -= D_00239D7C;
            flvecNormalize(scis->surfaceNormal);
            Quat_AlignToAxis(scis->alignment, scis->surfaceNormal, 1);
        } else if (t->timer0 == 0) {
            t->forward[2] = 0.0f;
            t->forward[0] = 0.0f;
            scis->surfaceNormal[1] = -2.0f;
            flvecNormalize(scis->surfaceNormal);
            Quat_AlignToAxis(scis->alignment, scis->surfaceNormal, 1);
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 1; /* it is not put on the floor */
            Scissortail_StartMotion(t, 0x23);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            t->unkC40 = t->pos[1] - scis->floorY;
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            t->posture = 0;
            Char_BounceHeadingOffWall(&t->actor, scis->surfaceNormal);
            Scissortail_StartJumpOrFall(
                t, t->unkC40, t->forward[1]);
        }
        break;
    case 2:
        t->noFloor = 1; /* it is not put on the floor */
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (--t->timer1 < 0) {
            t->pos[1] = scis->floorY;
            Scissortail_SetAction(t, 4, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
#pragma opt_propagation reset

/* Knocked away from t->partner in motion 0x24: steps horizontally at 10 game units per frame for 9 frames, then drops
   straight to floorY and enters action 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_KnockbackAndFall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    Thing *src = t->partner;
    Vec3 dir;
    f32 len;

    if (src == NULL) {
        return;
    }
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)src->kind);
        PointToPoint(&dir.x, t->pos, src->pos);
        dir.y = 0.0f;
        len = flvecCalcLength(&dir.x);
        if (len != 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, 10.0f / len);
        } else {
            dir.z = 0.0f;
            dir.x = 0.0f;
        }
        *(Vec3 *)t->forward = dir;
        t->timer0 = 10;
        t->unkC40 = t->pos[1] - scis->floorY;
        if (t->unkC40 <= 0.0f) {
            t->unkC40 = D_00239E14;
        }
        Scissortail_StartJumpOrFall(t, t->unkC40, 0.0f);
        Scissortail_StartMotion(t, 0x24);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        if (--t->timer0 > 0) {
            Vec3_Add(t->pos, t->pos, t->forward);
        } else {
            t->pos[1] += t->forward[1];
        }
        if (--t->timer1 < 0) {
            t->pos[1] = scis->floorY;
            Scissortail_SetAction(t, 4, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Offsets the scissortail from t->partner along D_006DE710, travels 150 game units away over its fall duration in
   motion
   0x24, and enters action 4 on landing.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_StepBackAndFall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    Vec3 dir;
    Vec3 ofs = D_006DE710;
    Thing *src = t->partner;
    f32 len;

    if (src == NULL) {
        return;
    }
    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)src->kind);
#ifdef VERSION_F2
        flvecRotY(&ofs.x, D_00239D30 * (s32)(u16)t->rot[1] / 65536.0f);
#else
        flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
#endif
        Vec3_Add(t->pos, t->pos, &ofs.x);
        PointToPoint(&dir.x, t->pos, src->pos);
        t->unkC40 = t->pos[1] - scis->floorY;
        if (t->unkC40 <= 0.0f) {
            t->unkC40 = D_00239E14;
        }
        Scissortail_StartJumpOrFall(t, t->unkC40, 0.0f);
        dir.y = 0.0f;
        len = flvecCalcLength(&dir.x);
        if (len != 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, (150.0f / t->timer1) / len);
            t->forward[0] = dir.x;
            t->forward[2] = dir.z;
        } else {
            t->forward[2] = 0.0f;
            t->forward[0] = 0.0f;
        }
        Scissortail_StartMotion(t, 0x24);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        Vec3_Add(t->pos, t->pos, t->forward);
        if (--t->timer1 < 0) {
            t->pos[1] = scis->floorY;
            Scissortail_SetAction(t, 4, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Plays surface-turn or flip motions and restores the queued step and alignment quaternion.
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (surface alignment turn)
void Scissortail_StepSurfaceTurn(Thing *t) {
    ScissortailWork *sw = (ScissortailWork *)t;

    t->noFloor = 1; /* it is not put on the floor */
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xA);
        break;
    case 1:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xB);
        break;
    case 2:
        t->act[2] = 5;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xA);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            Scissortail_StartMotion8Or9(t, (s8)t->act[1]);
            Quat_AlignToAxis(
                sw->alignment, sw->surfaceNormal, (s8)t->posture);
            memset(t->rootMove, 0, sizeof(t->rootMove));
            snap_actor_to_support((DrawObjFull *)t);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->skipRootMotion = 1; /* its animation does not move it this frame */
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            Scissortail_StartMotion8Or9(t, (s8)t->act[1]);
            Quat_AlignToAxis(
                sw->alignment, sw->surfaceNormal, (s8)t->posture);
            memset(t->rootMove, 0, sizeof(t->rootMove));
            t->tellOthers = 7;
        }
        break;
    case 0xA:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xD);
        break;
    case 0xB:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xF);
        break;
    case 0xC:
        t->act[2] = 5;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xD);
        break;
    case 0x14:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xC);
        break;
    case 0x15:
        t->act[2] = 4;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xE);
        break;
    case 0x16:
        t->act[2] = 5;
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Scissortail_StartMotion(t, 0xC);
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}
