/* BOTH GAMES | game > enemies > regis licker > regis_licker_turn_and_motion.c */
/* Regis Licker (type 20): turning to face its target and playing a frame of its two-layer motion. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "regis_licker.h"
#include "player_movement.h"
#include "game_enemies_shared_types.h"
#include "game_enemies_licker_decls.h"
#include "game_enemies_regis_licker_decls.h"
#include "enums/act_regis_licker.h"




s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void consume_model_root_translation_delta(DrawObjFull *o, ModelMotion *a);
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
s8 Actor_AdvanceTrackAndEvaluate(DrawObjFull *o, u16 layer, f32 speed, s32 which);

/* Action 1, step 1. Turns toward its target (motion 1 or 2, by the side) until it nearly faces it, then picks what
   to do next.
   Both games. */
void RegisLicker_TurnToFaceTargetStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->targetAngle < 0) {
            RegisLicker_StartMotion(t, 1, 0.0f);
        } else {
            RegisLicker_StartMotion(t, 2, 0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->turnStep = gFrameStep * 273;
        break;
    case 1:
        if (t->targetAngle < 0x800 && t->targetAngle > -0x800) {
            RegisLicker_ChooseNextAction(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnStep);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Plays one frame of the Regis Licker's motion with two layers: both advance, layer 0 is mixed in by its blend
   position, and the model's root movement is used up. Returns layer 0's result.
   Both games. */
u8 RegisLicker_TickBlendedMotion(DrawObjFull *o, f32 speed) {
    u8 r;

    Actor_RunMotionEvents(o, speed);
    Actor_AdvanceTrackAndEvaluate(o, 0, speed, 1);
    advance_track_and_extract_motion(o, 1, speed);
    r = Actor_AdvanceTrackAndEvaluate(o, 0, speed, 0);
    Actor_BlendTracks(o, 0, ((RegisTrack *)&o->unk1E4)->blendPos,
                                                         1.0f - ((RegisTrack *)&o->unk1E4)->blendPos);
    consume_model_root_translation_delta(o, *(ModelMotion **)o->model);
    return r;
}

#ifdef VERSION_F1
/* Checks whether a target below the Regis Licker is within 100 units and starts the tongue snare (action 2, step 1).
   File 1 only. */
s32 RegisLicker_TryCloseSnare(Thing *t) {
    DrawObjFull *target = t->target;
    s32 i;

    if (t->hp <= 0) {
        return 0;
    }
    if (target == NULL) {
        return 0;
    }
    if (t->pos[1] < target->unk38[1]) {
        return 0;
    }
    if (t->act[0] == REGIS_LICKER_ACT_RUN_IDLE_ACTION && t->act[1] == 2) {
        return 0;
    }
    if (t->act[0] == REGIS_LICKER_ACT_RUN_IDLE_ACTION || t->act[0] == REGIS_LICKER_ACT_RUN_HURT_ACTION ||
        (t->act[0] == REGIS_LICKER_ACT_RUN_ATTACK_ACTION && t->act[1] == 0)) {
        f32 tongueY = ((RegisBones *)t->model)->headBone->world[3][1];

        for (i = 0; i < 4; i++) {
            if (!(gPlayers[t->unkBB6[i]].unk38[1] <= tongueY)) {
                t->unkBB6[i] = 0;
            }
        }
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xE);
        Enemy_PickTarget(t, 250);
        if (Npc_MayInteractWith(t, target, 0x10000, 0xE, 100.0f) != 0) {
            RegisLicker_SetAction(t, 2, 1);
            t->contactFlags |= 1;
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
            return 1;
        }
    }
    return 0;
}
#endif
