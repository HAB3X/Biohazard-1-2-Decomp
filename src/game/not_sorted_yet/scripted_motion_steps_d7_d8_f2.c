/* FILE 2 ONLY | game > not sorted yet > scripted_motion_steps_d7_d8_f2.c */
/* File 2's scripted motion steps 0xD7 and 0xD8 of action 1: each plays one scripted motion of the character (motion
   class 0x25). Step 0xD9 is in effect_starters_and_model_slot_raise_f2.c. */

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

void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);

/* Step 0xD7 of action 1: plays one scripted motion of the character (motion class 0x25), frozen in place without a
   shadow, and keeps the animation going.
   File 2 only. */
void Char_StepScriptedMotionD7(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_00717390, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}

/* Step 0xD8 of action 1: plays the next scripted motion of the character (motion class 0x25) and keeps the
   animation going.
   File 2 only. */
void Char_StepScriptedMotionD8(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, D_00717398, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
