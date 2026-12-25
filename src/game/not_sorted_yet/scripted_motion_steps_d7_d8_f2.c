/* FILE 2 ONLY | game > not sorted yet > scripted_motion_steps_d7_d8_f2.c */
/* File 2's character steps 0xD7 and 0xD8 of action 1: each plays one scripted motion (others see state 0x25). Step
   0xD9 is in effect_starters_and_model_slot_raise_f2.c.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_type30.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "vu0.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "collapse_and_room_sound_steps_f2_decls.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

/* File 2: a character plays one set motion a room's scene asks for (the motion D_00717390 names; what it looks like is
   not known yet), blended in over 10 frames (a third of a second), frozen in place with no shadow, and keeps it
   playing; other machines see it doing motion kind 0x25. It is step 0xD7 of action 1 (row 215 of the character step
   table jtbl_006DED10), run every frame while the character is in that step. wait_for_player_action_d7_d8_then_link
   waits for a player in this step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StepScriptedMotionD7(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25; /* what others see it doing: number 0x25 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* Clear three bytes from 0x4E4 (their use is not known yet). */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_00717390);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* File 2: as step 0xD7 (Char_StepScriptedMotionD7), but plays the next set motion of the scene (the motion D_00717398
   names). It is step 0xD8 of action 1 (row 216 of jtbl_006DED10), run every frame while the character is in that step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StepScriptedMotionD8(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25; /* what others see it doing: number 0x25 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        /* Clear three bytes from 0x4E4 (their use is not known yet). */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_00717398);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
