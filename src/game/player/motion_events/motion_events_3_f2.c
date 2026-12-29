/* FILE 2 ONLY | game > player > motion events > motion_events_3_f2.c */
/* File 2's two motion-event pickers (for other kinds of characters, and for the scenario's own events) and two small
   helpers.

   Words: the lists here follow motion_events.c's file top (an animation is a "motion"; an event fires on the game
   frame the animation passes its animation frame; the comment over each case counts what fires). Animations 1 to 0x32
   have twins 0x32 higher (0x33 to 0x64) with the same events. */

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

void MotionEvents_Crow(void);
void MotionEvents_Zombie(MotionActor *t, f32 speed);
void MotionEvents_Kind10(MotionActor *t, f32 speed);
void MotionEvents_AlphaHunter(MotionActor *t, f32 speed);
void MotionEvents_Kind20(MotionActor *t, f32 speed);
void MotionEvents_Kind21(MotionActor *t, f32 speed);
void MotionEvents_Kind29(MotionActor *t, f32 speed);
void MotionEvents_Thanatos(MotionActor *t, f32 speed);
void MotionEvents_Kind2C(MotionActor *t, f32 speed);
void MotionEvents_Kind2D(MotionActor *t, f32 speed);
 void dispatch_five_paired_motion_node15(MotionActor *t, f32 speed);
 void dispatch_four_paired_motion_node14(MotionActor *t, f32 speed);
 void dispatch_six_paired_motion_node_audio(MotionActor *t, f32 speed);
 void dispatch_three_paired_motion_node(MotionActor *t, f32 speed);
 void MotionEvents_Licker(MotionActor *t, f32 speed);
 void MotionEvents_Kind0C(MotionActor *t, f32 speed);
 void MotionEvents_RegisLicker(MotionActor *t, f32 speed);
 void MotionEvents_Neptune(MotionActor *t, f32 speed);
 void MotionEvents_GMutant(MotionActor *t, f32 x);
 void MotionEvents_Kind23(MotionActor *t, f32 speed);
 void MotionEvents_Kind3F(MotionActor *t, f32 x);
 void MotionEvents_Kind40(MotionActor *t, f32 x);

void MotionEvents_Scenario0(MotionActor *t, f32 speed);
void scenario_one_motion640_position_audio34(MotionActor *t, f32 speed);
void MotionEvents_Scenario2(MotionActor *t, f32 speed);
void MotionEvents_Scenario4(MotionActor *t, f32 speed);
void MotionEvents_Scenario6(MotionActor *t, f32 speed);
void MotionEvents_Scenario10(MotionActor *t, f32 speed);
void MotionEvents_Scenario15(MotionActor *t, f32 speed);
void MotionEvents_Scenario16(MotionActor *t, f32 speed);
void MotionEvents_Scenario18(MotionActor *t, f32 speed);
void MotionEvents_Scenario19(MotionActor *t, f32 speed);
void MotionEvents_Scenario24(MotionActor *t, f32 speed);
void MotionEvents_Scenario26(MotionActor *t, f32 speed);
void Char_PlayMotion64A64BFootsteps(MotionActor *t, f32 speed);
void MotionEvents_Scenario32(MotionActor *t, f32 speed);
void MotionEvents_Scenario34(MotionActor *t, f32 speed);
void MotionEvents_Scenario35(MotionActor *t, f32 speed);
void MotionEvents_Scenario37(MotionActor *t, f32 speed);
void MotionEvents_Scenario39(MotionActor *t, f32 speed);
void MotionEvents_Scenario40(MotionActor *t, f32 speed);
void MotionEvents_Scenario41(MotionActor *t, f32 speed);

/* File 2's motion events of a character that plays another one's animations (motionSource 0xFF): a character paired
   with an enemy (held by it, for example) or hit by one plays animations from that enemy's set. The other one's kind
   number (kept in the character's motionSourceArg) picks the list, 0 to 0x40. For an enemy that number is its enemy
   type (include/enums/enemy_type.h): 0 a Licker, 1 a zombie, 2 a dog (Cerberus), 5 a crow, 0x14 a Regis Licker, 0x16
   an Alpha Hunter, 0x1A a Neptune (the shark), 0x1B a Leech Man, 0x1D a G mutant, 0x24 a Scissor Tail, 0x2B a
   Thanatos; the other numbers are enemy types not identified yet. Kinds with no events are left out. The lists named
   by an address (func_..., MotionEvents_ followed by a number) are in motion_events_9_f2.c,
   motion_events_paired_long_f2.c and motion_events_f2.c.
   When the game runs it: once a frame, from MotionEvents_Dispatch (motion_events.c).
   In: t, the character; speed, animation frames this frame. Out: nothing. File 1's copy is in motion_events.c.
   Name: from a fan's label list. */
void Char_RunMotionEvents(MotionActor *t, f32 speed) {
    switch (t->motionSourceArg) {
    case 0:
        MotionEvents_Licker(t, speed);
        break;
    case 1:
        MotionEvents_Zombie(t, speed);
        break;
    case 2:
        dispatch_three_paired_motion_node(t, speed);
        break;
    case 5:
        MotionEvents_Crow();
        break;
    case 0xC:
        MotionEvents_Kind0C(t, speed);
        break;
    case 0x10:
        MotionEvents_Kind10(t, speed);
        break;
    case 0x12:
        dispatch_five_paired_motion_node15(t, speed);
        break;
    case 0x14:
        MotionEvents_RegisLicker(t, speed);
        break;
    case 0x16:
        MotionEvents_AlphaHunter(t, speed);
        break;
    case 0x1A:
        MotionEvents_Neptune(t, speed);
        break;
    case 0x1B:
        dispatch_six_paired_motion_node_audio(t, speed);
        break;
    case 0x1D:
        MotionEvents_GMutant(t, speed);
        break;
    case 0x20:
        MotionEvents_Kind20(t, speed);
        break;
    case 0x21:
        MotionEvents_Kind21(t, speed);
        break;
    case 0x23:
        MotionEvents_Kind23(t, speed);
        break;
    case 0x24:
        dispatch_four_paired_motion_node14(t, speed);
        break;
    case 0x29:
        MotionEvents_Kind29(t, speed);
        break;
    case 0x2B:
        MotionEvents_Thanatos(t, speed);
        break;
    case 0x2C:
        MotionEvents_Kind2C(t, speed);
        break;
    case 0x2D:
        MotionEvents_Kind2D(t, speed);
        break;
    case 0x3F:
        MotionEvents_Kind3F(t, speed);
        break;
    case 0x40:
        MotionEvents_Kind40(t, speed);
        break;
    }
}

/* A motion event: when the layer-1 animation passes frame, plays sound number base from sound set 13 (the game's
   sounds are kept in numbered sets; set 13 holds the computer-run people's sounds, and it plays only for such a
   person), or one of the n sounds from base at random. In: frame, the animation frame; o, the character; n; base;
   speed, how many animation frames the animation moves this frame. Out: nothing.
   What the player hears: that sound, at the moment the animation reaches the frame.
   When it runs: from File 2's motion events of animation sets 0 and 1 (motion_set_events_f2.c). */
void Actor_RandomSoundAtFrame(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (Motion_PassesFrame(o, 1, frame, speed)) {
        if (n != 0) {
            request_class1_actor_sound_bank13(o, (u16)base + (u16)random_number(1) % (u16)n);
        } else {
            request_class1_actor_sound_bank13(o, (u16)base);
        }
    }
}

/* Does nothing: the motion events of kind 5 (a crow; Char_RunMotionEvents; that kind has no events).
   When it runs: once a frame for such a character (Char_RunMotionEvents). */
void MotionEvents_Crow(void) {
}

/* File 2's scenario motion events (motion set 10): the scenario now played (gOptions.scenario) picks its own list.
   Most are empty; scenario 1 (Outbreak), 15 (Desperate Times), 26 (Flashback) and 28 (The Hive) have events.
   The called lists are named by their File 1 address: a name ending in _no_op is empty in File 1 (File 2's copies for
   15 and 26 have events, in motion_events_f2.c); scenario_one_motion640_position_audio34 is Outbreak's (a sound during
   animation 0x640) and Char_PlayMotion64A64BFootsteps The Hive's (footsteps). Scenario numbers 4, 16, 18, 19, 24, 32,
   34, 37 and 39 are in neither game's list of scenario names; their lists are empty.
   When the game runs it: once a frame for a character on motion set 10 (MotionEvents_Dispatch).
   In: t, the character; speed. Out: nothing. File 1's copy is in motion_events_scenario_f1.c.
   Name: worked out from what it does (the address keeps it apart; the job is the scenario's events). */
void MotionEvents_RunScenario(MotionActor *t, f32 speed) {
    switch (gOptions.scenario) {
    case 0:
        MotionEvents_Scenario0(t, speed);
        break;
    case SCENARIO_OUTBREAK:
        scenario_one_motion640_position_audio34(t, speed);
        break;
    case SCENARIO_HELLFIRE:
        MotionEvents_Scenario2(t, speed);
        break;
    case 4:
        MotionEvents_Scenario4(t, speed);
        break;
    case SCENARIO_END_OF_THE_ROAD:
        MotionEvents_Scenario6(t, speed);
        break;
    case SCENARIO_UNDERBELLY:
        MotionEvents_Scenario10(t, speed);
        break;
    case SCENARIO_DESPERATE_TIMES:
        MotionEvents_Scenario15(t, speed);
        break;
    case 16:
        MotionEvents_Scenario16(t, speed);
        break;
    case 18:
        MotionEvents_Scenario18(t, speed);
        break;
    case 19:
        MotionEvents_Scenario19(t, speed);
        break;
    case 24:
        MotionEvents_Scenario24(t, speed);
        break;
    case SCENARIO_FLASHBACK:
        MotionEvents_Scenario26(t, speed);
        break;
    case SCENARIO_THE_HIVE:
        Char_PlayMotion64A64BFootsteps(t, speed);
        break;
    case 32:
        MotionEvents_Scenario32(t, speed);
        break;
    case 34:
        MotionEvents_Scenario34(t, speed);
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        MotionEvents_Scenario35(t, speed);
        break;
    case 37:
        MotionEvents_Scenario37(t, speed);
        break;
    case 39:
        MotionEvents_Scenario39(t, speed);
        break;
    case SCENARIO_WILD_THINGS:
        MotionEvents_Scenario40(t, speed);
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        MotionEvents_Scenario41(t, speed);
        break;
    }
}
