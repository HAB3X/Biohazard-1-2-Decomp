/* FILE 1 ONLY | game > enemies > crow > actions_f1.c */
/* Perching, landing, recoil, and delayed release actions for the File 1 crow (type 5).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "crow.h"
#include "crow_actions.h"
#include "enums/act_crow.h"
#include "enums/actor_type.h"

/* Written this way so it rebuilds the original exactly; the game plays the same. match: testing the event flag
   through an inline helper keeps the word load and bit mask in the original order. File 1 only.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

/* Applies incoming hit damage, spawns feathers, and routes the crow to hurt, knockdown, or death.
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (damage intake and reaction routing)
s32 Crow_TakeHit(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    Thing *src;
    s32 resp;
    u8 killed;

    src = Enemy_FindAttacker(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (src != NULL && (src->type == ACTOR_TYPE_PLAYER || src->type == ACTOR_TYPE_NPC)) {
            src->grabAnswer = 6;
        }
    }
    *(s32 *)&cw->glideYaw = Enemy_BearingFromTarget(t, src);
    gHitEffects[t->hitKind](t, 5);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)src);
    }
    resp = (u8)Enemy_ApplyHitDamage(t, src, 100);
    if (resp == 2) {
        resp = 0;
    }
    killed = resp;
    if (killed == 1) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 7, 0);
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023AC68[0];
    t->rot[2] = 0;
    t->rot[0] = 0;
    spawn_actor_effect_c6_with_random_mode_count_candidate(t, 0);
    if (t->act[0] == CROW_ACT_ATTACK) {
        if (t->found != NULL) {
            ((Thing *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (resp != 0) {
            func_005B45C0(t);
        } else {
            Crow_StartHurt(t, t->hitStrength);
        }
    } else if (t->act[0] == CROW_ACT_RUN_HURT_ACTION) {
        if (resp != 0) {
            if (t->act[1] == 6 || t->act[1] == 7) {
                Knockback_StartRandomPair(D_0023A928, (Knock *)t->unkCD8);
            } else {
                func_005B45C0(t);
            }
        } else {
            Knockback_StartRandomPair(D_0023A928, (Knock *)t->unkCD8);
        }
    } else if (t->act[0] == CROW_ACT_DOWN) {
        Knockback_StartRandomPair(D_0023A928, (Knock *)t->unkCD8);
    } else if (resp != 0) {
        func_005B45C0(t);
    } else {
        Crow_StartHurt(t, t->hitStrength);
    }
    if (killed == 1) {
        Enemy_StartReactionTimerAtStep(t, gEnemySets[t->set].respawn == 1);
        gEnemySets[t->set].dead = 1;
    }
    return 1;
}

/* Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14
   and 9), releases with grabAnswer 0x63 in motion 15, and flies back to action 1, step 8.
   Name: from a community label, not checked against the game.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_PeckGrabbedPlayer(Thing *t) {
    Thing *target = t->target;
    f32 bonePos[4];
    f32 ofs[4];

    if (target == NULL) {
        return;
    }
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 4) {
        Crow_StartAction(t, 1, 8);
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer2 = 60 / gFrameStep;
        break;
    case 1:
        if (target->motionKind == 0xB0) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 3;
            Char_GetBonePos((DrawObjFull *)target, 0x15, bonePos);
            ofs[0] = 32.0f * Angle_Sin16(t->rot[1]);
            ofs[2] = 32.0f * Angle_Cos16(t->rot[1]);
            ofs[1] = -12.0f;
            Vec3_Sub(t->pos, bonePos, ofs);
            t->rot[0] = 0;
            t->timer1 = 2;
            Crow_SetMotion(t, 14, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            spawn_actor_effect_c6_with_random_mode_count_candidate(t, 1);
        } else if (--t->timer2 <= 0) {
            Crow_StartAction(t, 1, 8);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1 && --t->timer1 <= 0) {
            t->timer0--;
            if (t->timer0 <= 0 || (t->timer0 < 2 && t->grabAnswer == 4)) {
                t->act[2] += 2;
                target->grabAnswer = 0x63;
                Crow_SetMotion(t, 15, 0.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else {
                t->act[2]++; /* on to the next piece */
                Crow_SetMotion(t, 9, 0.0f);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
                spawn_actor_effect_c6_with_random_mode_count_candidate(t, 1);
            }
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 2;
            t->timer1 = 2;
            Crow_SetMotion(t, 14, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            Crow_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* Where the drop ends (0xD14). */
typedef struct {
    u8 pad0[0xD14];
    f32 dropY;
} CrowDropView;

/* Step 7 of the hurt action: plays motion 0x13, and from its frame 16 falls (speed 8 down, gravity kMinusOnePointEight)
   to the floor straight below, or 2000 below its ground when nothing is there (timer1 says which). It lands with
   motions 0x14 and 0x17 and goes to action 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_DropToFloorAfterHit(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    CrowDropView *dv = (CrowDropView *)t;
    f32 to[3];
    f32 y;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Crow_SetMotion(t, 0x13, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++; /* on to the next piece */
            SetVector((Vec3 *)&cw->speedX, 0.0f, kMinusOnePointEight, 0.0f);
            SetVector((Vec3 *)t->accel, 0.0f, -8.0f, 0.0f);
            to[1] = -2000.0f;
            to[0] = 0.0f;
            to[2] = 0.0f;
            Vec3_Add(to, to, t->pos);
            if (Coll_IsLineBlocked(t->pos, to, 0xFF, 0x81) == 1) {
                dv->dropY = cw->groundY;
                t->timer1 = 1;
            } else {
                dv->dropY = cw->groundY - 2000.0f;
                t->timer1 = 0;
            }
        }
        break;
    case 2:
        Vec3_Add(t->pos, t->pos, t->accel);
        Vec3_Add(t->accel, t->accel, &cw->speedX);
        if (!(dv->dropY + 17.0f < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            Crow_SetMotion(t, 0x14, 0.0f);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 3:
        Vec3_Add(t->pos, t->pos, t->accel);
        Vec3_Add(t->accel, t->accel, &cw->speedX);
        y = dv->dropY;
        if (y > t->pos[1]) {
            t->pos[1] = y;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            t->pos[1] = y;
            Crow_SetMotion(t, 0x17, 0.0f);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Crow_StartAction(t, 4, 0);
        }
        break;
    }
}
