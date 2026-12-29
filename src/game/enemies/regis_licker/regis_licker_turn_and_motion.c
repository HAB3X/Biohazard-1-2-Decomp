/* BOTH GAMES | game > enemies > regis licker > regis_licker_turn_and_motion.c */
/* The Regis Licker (enemy type 20): turning to face its target, playing an animation on two layers, and (File 1's copy)
   catching a target right under it. */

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

/* Idle, step 1: the Regis Licker turns to face its target.

   What the player sees: it turns on the spot, left or right, until the character is nearly straight ahead.
   When the game runs it: once a frame while it is in action 1, step 1.
   In: t, the licker. Out: nothing; once the target is within about 11 degrees of straight ahead it chooses its next
   action. */
void RegisLicker_TurnToFaceTargetStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: the turning animation for that side (1 or 2), and a turn of about 1.5 degrees a 60th of a second,
           times gFrameStep: about 3 degrees a frame in normal play (30 a second). */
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

/* Plays one frame of an animation that runs on two layers at once and mixes them, so you see a slash between two of
   its stored slashes. Its aimed slash step (RegisLicker_PitchedAttackStep) runs it every frame of a mixed slash.

   In: o, the licker; speed, how fast the animation plays. Out: what the first layer reports (for example that the
   animation has ended). A layer is one animation playing on the model; two can play at once. Both layers move on, the
   animation's events (sounds and the like) are run, the two layers are mixed by the first layer's "blend position"
   (how much of each shows: 0 to 1; the first layer's data at unk1E4), and the distance the animation moves the body
   (its root movement) is taken out for the caller to use. */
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
