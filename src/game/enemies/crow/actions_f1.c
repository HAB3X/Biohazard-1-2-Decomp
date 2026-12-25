/* FILE 1 ONLY | game > enemies > crow > actions_f1.c */
/* Perching, landing, recoil, and delayed release actions for the File 1 crow (type 5).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "crow.h"
#include "crow_actions.h"
#include "enums/act_crow.h"
#include "enums/actor_type.h"

/* Answers whether one mark is set in a word of marks (word AND mask; not 0 when it is set). The crow's
   Crow_WaitReleaseTakeOff uses it to test the room's event mark that lets a waiting crow fly out.

   Code note: the test is a separate tiny function because the original was built that way; written in place, the
   rebuilt game would not match byte for byte. The game plays the same.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

/* Answers a hit on the crow: takes the damage, throws out feathers, and puts the crow into its hurt, knocked or death
   action.

   When the game runs it: from the crow's update (Crow_Update), on the frame a hit reaches it; you see feathers fly and
   the crow flinch, flap off or drop dead.
   In: t, the crow. Out: 1 (the update then sets the new step's timers and tells the other players).

   What happens, in order: it notes who hit it; a crow clinging to someone lets go of them; it turns away from the hit;
   the hit's effect plays; it takes the damage (a knock-down limit of 100 points); a killing hit plays its death
   sound; feathers fly; then by what it was doing: attacking, it stops and is hurt or dies; already hurt, it is knocked
   about or dies; down, it is knocked about; otherwise it is hurt or dies. A killed crow's set starts the timer that
   decides when it comes back, and is marked dead.
   Name: worked out from what it does (the "// src: BEHAVIOUR" tag below says the same).

   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (damage intake and reaction routing)
s32 Crow_TakeHit(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    Thing *src;
    s32 resp;
    u8 killed;

    /* Who hit it: kept as its partner. A crow clinging to someone (grab answer 1) lets go, and a player or NPC it held
       is told it is free (answer 6). */
    src = Enemy_FindAttacker(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (src != NULL && (src->type == ACTOR_TYPE_PLAYER || src->type == ACTOR_TYPE_NPC)) {
            src->grabAnswer = 6;
        }
    }
    /* The way to glide off (away from who hit it), the hit's effect, and a counter the hitter keeps set back to 0 (what
       it counts is not known yet). */
    *(s32 *)&cw->glideYaw = Enemy_BearingFromTarget(t, src);
    gHitEffects[t->hitKind](t, 5);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)src);
    }
    /* Take the damage: answer 1 is killed; a knock-down answer (2) counts as a plain hit for the crow. */
    resp = (u8)Enemy_ApplyHitDamage(t, src, 100);
    if (resp == 2) {
        resp = 0;
    }
    killed = resp;
    if (killed == 1) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 7, 0); /* the death cry (sound 7) */
    }
    /* Remember what it was doing, put its shadow back to normal, level it, and throw out feathers. */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023AC68[0];
    t->rot[2] = 0;
    t->rot[0] = 0;
    spawn_actor_effect_c6_with_random_mode_count_candidate(t, 0);
    /* What happens next depends on what it was doing. Attacking: whoever it held is let go (answer 6), the others are
       told of the hit, it stops touching anything, and it dies (func_005B45C0, still machine code) or is hurt.
       Already hurt: in hurt steps 6 and 7, or when it lives, it is knocked about (two pushes picked at random from a
       table); otherwise it dies. Down: knocked about. Anything else: it dies or is hurt. */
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
    /* Killed: the set's timer for coming back starts, and the set is marked dead. */
    if (killed == 1) {
        Enemy_StartReactionTimerAtStep(t, gEnemySets[t->set].respawn == 1);
        gEnemySets[t->set].dead = 1;
    }
    return 1;
}

/* Action 2, step 2: the crow clings to the character it dived on and pecks.

   What the player sees: the crow holds on to the character and pecks up to three times, with feathers flying; then it
   lets go and flies off. If the character shakes it off early it lets go sooner.
   When the game runs it: once a frame after the crow's clinging dive has taken hold (Crow_DiveLatchStep).

   The pieces, in order: 0 wait up to one second for the character to show it is held by an enemy; 1 once held, place
   itself so that bone 21 of the character's skeleton (0x15) is 32 game units in front of it and 12 below it, and start
   the peck animation (14); 2 and 3 peck (animations 14 and 9 in turn) up to three times, letting go early when the
   character struggles free (grab answer 4); then tell the character it is let go (signal 0x63) and play the letting-go
   animation (15); 4 when that ends, back to flying after its target (action 1, step 8). If the character stops being
   held between pieces 2 and 3, the crow flies off at once.
   Name: worked out from what it does (first given by a fan's label list).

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

/* Step 7 of the hurt action: a hit crow drops out of the air. It plays motion 0x13 (its falling start), and from frame
   16 of it falls, starting at 8 game units a frame downward and speeding up by 1.8 a frame, to the floor straight
   below, or to 2000 game units below its ground height when no floor is found below it. It lands with motions 0x14
   and 0x17 and goes to action 4 (down).

   When the game runs it: once a frame while a crow hit in the air is in hurt step 7; you see it fall and lie dead.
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
