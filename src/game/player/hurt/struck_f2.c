// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > hurt > struck_f2.c */
/* File 2's step of a character that is hit. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "game_player_decls.h"
#include "game_player_hurt_decls.h"
#include "hurt_blown_away.h"
#include "struck_f2.h"
#include "enums/condition.h"

#define TWO_PI 6.2831855f

/* A character is hit: it turns to or from the hit and staggers, or for a hard hit (strength 2) falls and slides. When
   there is no room behind it, it crawls, or slides down the wall if it is one it can lean on (blocked is 2) and goes
   on to action 1, step 0x81. In deep water it has its own motions. Its push is kept within 10 a frame.
   File 2 only. */
void Char_StepStruckF2(DrawObjFull *o) {
    Vec3 dir = gStruckDirection;
    u8 kind;
    u8 ground;
    DrawObjFull *by;
    FlightDef *d;
    f32 frames;
    f32 floor;
    s32 blocked;
    s32 back;
    u8 condition;
    s16 motion;
    s16 way;
    s32 hit;
    f32 zero[3];

    o->moveFlags |= 8; /* for this frame: its animation moves it unscaled */
    if (o->hitStrength) {
        o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    if (o->hitFlags & 1) {
        o->noHitTimer = 0;
    }
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x90; /* what others see it doing: "being shoved or knocked over" */
        o->unk_D10 = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        if (o->hitStrength == 0) {
            o->noHitTimer = gOptions.halfRate ? 5 : 10;
        }
        if (o->hitFlags & 1) {
            request_class0_actor_sound(o, random_number(1) % 2 + 8);
        } else {
            request_random_actor_sound_variant(o); /* one of two sounds, at random */
            /* the hit effect on a random part of the body */
            emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(o);
        }
        if (o->unk13D == 0xC) {
            o->act[3] = random_number(1) & 1;
            blocked = 0;
        } else {
            switch (o->hitterType) {
            case 9:
                if (o->unk13D == 0x55) {
                    by = NULL;
                } else {
                    switch (o->hitterOwnerType) {
                    case 0:
                    case 1:
                        by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                        break;
                    default:
                        by = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                        break;
                    }
                }
                break;
            default:
                by = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
                break;
            }
            if (by == NULL || by->active == 0) {
                dir = *(Vec3 *)o->hitDir;
                /* match: y as the vector's second number, or its address is kept */
                if (!(flAbs(((f32 *)&dir)[1]) < 1.0f) || o->unk13D == 0xC) {
                    if (o->hitStrength == 0) {
                        dir.x = o->forward[0] * (random_number(1) ? -1.0f : 1.0f);
                        dir.y = o->forward[1] * (random_number(1) ? -1.0f : 1.0f);
                        dir.z = o->forward[2] * (random_number(1) ? -1.0f : 1.0f);
                    } else {
                        dir.x = -1.0f * o->forward[0];
                        dir.y = -1.0f * o->forward[1];
                        dir.z = -1.0f * o->forward[2];
                    }
                } else {
                    dir.x *= -1.0f;
                    dir.y *= -1.0f;
                    dir.z *= -1.0f;
                }
            } else if (o->unk14C == 0) {
                dir.x = o->pos[0] - by->pos[0];
                dir.y = o->pos[1] - by->pos[1];
                dir.z = o->pos[2] - by->pos[2];
                flvecNormalize(&dir.x);
            } else {
                flvecRotY(&dir.x, TWO_PI * (s32)(u16)(by->rot[1] + ((s16)o->unk14C << 8)) / 65536.0f);
            }
            o->act[3] = (flvecInnerProduct(o->forward, &dir.x) < 0.0f) ^ 1;
            if (dir.x == 0.0f) {
                dir.x = 0.0001f;
            }
            o->rot[1] = flConvertRtoS(flArcTan2(dir.x, dir.z));
            if (o->act[3] == 0) {
                o->rot[1] += 0x8000;
            }
            hit = Char_ProbeAhead(o, 0x1FFFF, 0, o->act[3] ? 60.0f : -60.0f);
            blocked = hit != 0;
            if (blocked) {
                blocked = Char_LookUpMotionVariantEntry(o, 0x1FF) != 0;
            }
            if ((hit & 0x9000) && (((hit & 0xFFFF0000) >> 16) & 0x800)) {
                blocked = 2;
            }
        }
        if (o->inWater) {
            ground = 0;
            Coll_GetFloorHeight(o->pos, &ground, 0xFF);
            if (ground == 3) {
                if (o->act[3]) {
                    o->rot[1] += 0x8000;
                }
                o->act[3] = 0;
                switch (o->hitStrength) {
                case 0:
                    Char_StartMotion(o, 0x1045, 0.0f, 10.0f);
                    break;
                case 1:
                case 2:
                default:
                    Char_StartMotion(o, 0x1046, 0.0f, 10.0f);
                    break;
                }
                break;
            }
        }
        if (blocked != 2) {
            if (blocked) {
                Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
            } else {
                if (o->act[1] == 0x4A) {
                    o->act[3] = random_number(1) & 1;
                }
                o->unk_C32 = select_hit_response_motion(o, o->act[3] != 0);
                motion = o->unk_C32;
                if (o->act[1] != 0x40 && o->hitStrength == 0) {
                    condition = o->condition;
                    o->condition = CONDITION_FINE;
                    Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
                    o->condition = condition;
                }
                Char_StartMotion(o, motion, 0.0f, 10.0f);
                if (o->hitStrength == 2) {
                    o->act[2] = 3;
                    Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
                }
            }
        } else {
            o->act[2] = 10;
            o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
            zero[0] = 0.0f;
            zero[1] = 0.0f;
            zero[2] = 0.0f;
            way = Geom_HeadingTo(zero, o->probeNormal);
            o->rot[1] = o->startHeading;
            o->pos[0] = o->probeHit[0] + 50.0f * Angle_Sin16(way);
            o->pos[2] = o->probeHit[2] + 50.0f * Angle_Cos16(way);
            o->act[3] = o->rot[1] - way >= 0x8000;
            o->rot[1] = way;
            Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (o->motionTracks[1].event & 0x40) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f); /* the standing animation, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        o->act[2]++; /* on to the next piece */
        d = &gFlightDefs[o->act[3]];
        frames = o->motionTracks[0].unk8;
        if (frames == 0.0f) {
            frames = o->motionTracks[0].endFrame;
        }
        frames = FRAMES(frames);
        o->vel[0] = 0.0f;
        o->vel[2] = d->distance / frames;
        o->vel[1] = 0.0f;
        o->accel[2] = d->brake / FRAME_STEPS;
    case 4:
        d = &gFlightDefs[o->act[3]];
        o->moveFlags |= 0xA; /* for this frame: it keeps its floor, its animation moves it unscaled */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (!(o->motionTracks[0].frame < 4.0f)) {
            *(Vec3 *)o->pushLocal = *(Vec3 *)o->vel;
            o->pushLocal[2] *= o->act[3] ? 1.0f : -1.0f;
            o->vel[1] -= d->gravity / FRAME_STEPS;
            o->vel[2] -= o->accel[2];
            if (o->vel[2] < 0.0f) {
                o->vel[2] = 0.0f;
                o->accel[2] = 0.0f;
            }
        }
        floor = Coll_GetFloorHeight(o->pos, &kind, 0xFF) - 0.1f;
        if (o->status & 0x1000000) {
            floor = D_00397214[0] + func_0068B270(o->unkCB0);
        }
        if (o->pos[1] + o->vel[1] < floor) {
            o->moveFlags &= ~2;
            if (!(o->motionTracks[0].frame < o->motionTracks[0].unk8)) {
                o->act[2]++; /* on to the next piece */
                break;
            }
        }
        back = (o->act[3] != 0) ^ 1;
        if (o->motionTracks[0].frame <= (back ? 16.0f : 14.0f)) {
            hit = Char_ProbeAhead(o, 0x1FFFF, 0, back ? -60.0f : 60.0f);
            blocked = hit != 0;
            if (blocked) {
                blocked = Char_LookUpMotionVariantEntry(o, 0x1FF) != 0;
            }
            if ((hit & 0x9000) && (((hit & 0xFFFF0000) >> 16) & 0x800)) {
                blocked = 2;
            }
            switch (blocked) {
            case 0:
                break;
            case 1:
                o->act[2] = 1;
                Char_StartMotion(o, o->act[3] ? (s16)0x1022 : (s16)0x1021, 0.0f, 10.0f);
                break;
            case 2:
                o->act[2] = 10;
                o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
                /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
                or_primary_motion_track_flags_82(o);
                Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)&D_006D57D0[(o->act[3] ? 12 : 11) * 8]);
                break;
            }
        }
        break;
    case 5:
        o->act[2]++; /* on to the next piece */
        d = &gFlightDefs[o->act[3]];
        Char_StartMotion(o, o->act[3] ? 0x1040 : 0x1042, 0.0f, 10.0f);
        o->timer0 = FRAMES(d->slideFrames);
        o->accel[2] = o->vel[2] / o->timer0;
        o->vel[2] -= o->accel[2];
        o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        o->timer0--;
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / FRAMES(o->motionTracks[0].endFrame);
        Effect_Spawn41AtActor(o);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        if (o->timer0 != 0) {
            o->vel[2] -= --o->timer0 != 0 ? o->accel[2] : o->vel[2];
            o->pushLocal[2] = o->vel[2] * (o->act[3] ? 1.0f : -1.0f);
        }
        break;
    case 10:
        o->act[2]++; /* on to the next piece */
        o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        /* set two options on the first animation layer (bits 2 and 0x80; not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, (MotRef *)&D_006D57D0[(o->act[3] == 0 ? 11 : 12) * 8]);
        break;
    case 11:
        o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 12:
        o->moveFlags |= 7; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it */
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
        break;
    case 0xFF:
        func_0063C500(o, 0);
        break;
    }
    if (o->pushLocal[2] > 10.0f) {
        o->pushLocal[2] = 10.0f;
    }
    if (o->pushLocal[2] < -10.0f) {
        o->pushLocal[2] = -10.0f;
        /* match: an early return keeps the slots after the branches above empty. */
        return;
    }
}
