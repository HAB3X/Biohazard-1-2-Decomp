/* FILE 2 ONLY | game > player > motion events > motion_events_3_f2.c */
/* File 2's two motion-event pickers (for other kinds of characters, and for the scenario's own events) and two small
   helpers.

   Words: the lists here follow motion_events.c's file top (an animation is a "motion"; an event fires on the game
   frame the animation passes its animation frame; the comment over each case counts what fires). Animations 1 to 0x32
   have twins 0x32 higher (0x33 to 0x64) with the same events.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "motionm.h"
#include "object.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "motion_events_3_f2_decls.h"
#include "enums/scenario.h"

void func_00576B10(void);
void MotionEvents_005764C0(MotionActor *t, f32 speed);
void MotionEvents_00576BA0(MotionActor *t, f32 speed);
void MotionEvents_00576FC0(MotionActor *t, f32 speed);
void MotionEvents_005775B0(MotionActor *t, f32 speed);
void MotionEvents_005777D0(MotionActor *t, f32 speed);
void MotionEvents_00577C20(MotionActor *t, f32 speed);
void MotionEvents_00578280(MotionActor *t, f32 speed);
void MotionEvents_005783B0(MotionActor *t, f32 speed);
void MotionEvents_00578530(MotionActor *t, f32 speed);
 void dispatch_five_paired_motion_node15(MotionActor *t, f32 speed);
 void dispatch_four_paired_motion_node14(MotionActor *t, f32 speed);
 void dispatch_six_paired_motion_node_audio(MotionActor *t, f32 speed);
 void dispatch_three_paired_motion_node(MotionActor *t, f32 speed);
 void func_00576470(MotionActor *t);
 void func_00576B20(MotionActor *t, f32 speed);
 void func_00576F70(MotionActor *t);
 void func_005772D0(MotionActor *t);
 void func_005774F0(MotionActor *t, f32 x);
 void func_00577AE0(MotionActor *t);
 void func_00578840(MotionActor *t, f32 x);
 void func_00578900(MotionActor *t, f32 x);

void motion_event_callback_5a0920_no_op(MotionActor *t, f32 speed);
void scenario_one_motion640_position_audio34(MotionActor *t, f32 speed);
void motion_event_callback_5a0990_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09a0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09b0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09c0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09d0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09e0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09f0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a00_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a10_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a20_no_op(MotionActor *t, f32 speed);
void Char_PlayMotion64A64BFootsteps(MotionActor *t, f32 speed);
void motion_event_callback_5a0b30_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b40_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b50_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b60_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b70_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b80_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b90_no_op(MotionActor *t, f32 speed);

/* File 2's motion events of a character that uses another kind of character's animations (motionSource 0xFF): the kind
   (motionSourceArg, byte 0xCE9) picks the list, 0 to 0x40. Kinds with no events are left out.
   When the game runs it: once a frame, from MotionEvents_Dispatch (motion_events.c).
   In: t, the character; speed, animation frames this frame. Out: nothing. File 1's copy is in motion_events.c.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_RunMotionEvents(MotionActor *t, f32 speed) {
    switch (t->unkCE9) {
    case 0:
        func_00576470(t);
        break;
    case 1:
        MotionEvents_005764C0(t, speed);
        break;
    case 2:
        dispatch_three_paired_motion_node(t, speed);
        break;
    case 5:
        func_00576B10();
        break;
    case 0xC:
        func_00576B20(t, speed);
        break;
    case 0x10:
        MotionEvents_00576BA0(t, speed);
        break;
    case 0x12:
        dispatch_five_paired_motion_node15(t, speed);
        break;
    case 0x14:
        func_00576F70(t);
        break;
    case 0x16:
        MotionEvents_00576FC0(t, speed);
        break;
    case 0x1A:
        func_005772D0(t);
        break;
    case 0x1B:
        dispatch_six_paired_motion_node_audio(t, speed);
        break;
    case 0x1D:
        func_005774F0(t, speed);
        break;
    case 0x20:
        MotionEvents_005775B0(t, speed);
        break;
    case 0x21:
        MotionEvents_005777D0(t, speed);
        break;
    case 0x23:
        func_00577AE0(t);
        break;
    case 0x24:
        dispatch_four_paired_motion_node14(t, speed);
        break;
    case 0x29:
        MotionEvents_00577C20(t, speed);
        break;
    case 0x2B:
        MotionEvents_00578280(t, speed);
        break;
    case 0x2C:
        MotionEvents_005783B0(t, speed);
        break;
    case 0x2D:
        MotionEvents_00578530(t, speed);
        break;
    case 0x3F:
        func_00578840(t, speed);
        break;
    case 0x40:
        func_00578900(t, speed);
        break;
    }
}

/* A motion event: when the layer-1 animation passes frame, plays sound base of bank 13, or one of the n sounds from
   base at random. In: frame, the animation frame; o, the character; n; base; speed. Out: nothing.
   When it runs: from File 2's motion events of animation sets 0 and 1 (motion_set_events_f2.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_RandomSoundAtFrame(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        if (n != 0) {
            request_class1_actor_sound_bank13(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class1_actor_sound_bank13(o, (u16)base);
        }
    }
}

/* Does nothing: the motion events of other-character kind 5 (Char_RunMotionEvents; that kind has no events).
   When it runs: once a frame for such a character (Char_RunMotionEvents).

   Games: File 2 only.
   Versions: Japanese. */
void func_00576B10(void) {
}

/* File 2's scenario motion events (motion set 10): the scenario now played (gOptions.scenario) picks its own list.
   Most are empty; scenario 1 (Outbreak), 15 (Desperate Times), 26 (Flashback) and 28 (The Hive) have events.
   When the game runs it: once a frame for a character on motion set 10 (MotionEvents_Dispatch).
   In: t, the character; speed. Out: nothing. File 1's copy is in motion_events_one_enemy_f1.c.
   Name: worked out from what it does (the address keeps it apart; the job is the scenario's events).

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_00570310(MotionActor *t, f32 speed) {
    switch (gOptions.scenario) {
    case 0:
        motion_event_callback_5a0920_no_op(t, speed);
        break;
    case SCENARIO_OUTBREAK:
        scenario_one_motion640_position_audio34(t, speed);
        break;
    case SCENARIO_HELLFIRE:
        motion_event_callback_5a0990_no_op(t, speed);
        break;
    case 4:
        motion_event_callback_5a09a0_no_op(t, speed);
        break;
    case SCENARIO_END_OF_THE_ROAD:
        motion_event_callback_5a09b0_no_op(t, speed);
        break;
    case SCENARIO_UNDERBELLY:
        motion_event_callback_5a09c0_no_op(t, speed);
        break;
    case SCENARIO_DESPERATE_TIMES:
        motion_event_callback_5a09d0_no_op(t, speed);
        break;
    case 16:
        motion_event_callback_5a09e0_no_op(t, speed);
        break;
    case 18:
        motion_event_callback_5a09f0_no_op(t, speed);
        break;
    case 19:
        motion_event_callback_5a0a00_no_op(t, speed);
        break;
    case 24:
        motion_event_callback_5a0a10_no_op(t, speed);
        break;
    case SCENARIO_FLASHBACK:
        motion_event_callback_5a0a20_no_op(t, speed);
        break;
    case SCENARIO_THE_HIVE:
        Char_PlayMotion64A64BFootsteps(t, speed);
        break;
    case 32:
        motion_event_callback_5a0b30_no_op(t, speed);
        break;
    case 34:
        motion_event_callback_5a0b40_no_op(t, speed);
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        motion_event_callback_5a0b50_no_op(t, speed);
        break;
    case 37:
        motion_event_callback_5a0b60_no_op(t, speed);
        break;
    case 39:
        motion_event_callback_5a0b70_no_op(t, speed);
        break;
    case SCENARIO_WILD_THINGS:
        motion_event_callback_5a0b80_no_op(t, speed);
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        motion_event_callback_5a0b90_no_op(t, speed);
        break;
    }
}
