/* BOTH GAMES | game > player > motion events > motion_events.c */
/* Motion events: the footsteps, sounds, hits and effects that go with each animation a character plays. Every frame,
   before a character's animations move on, Actor_RunMotionEvents (not_sorted_yet.c) calls MotionEvents_Dispatch here.
   It picks the list for the character's motion set (motionSourceArg; a motion set is one group of animations) and that
   list checks the animation now playing on each layer and, for each event, the frame it happens at.

   How to read the lists. An animation is a "motion", numbered (0xA0, 0x65 ...). A character plays up to two at once on
   two layers (motionTracks[0] and [1]). An event fires on the one game frame its animation passes a set animation
   frame (Motion_PassesFrame). The comment over each case counts
   what fires: a footstep (MotEvent_Footstep: a step sound, then sound 12 or 13 at random), a sound (MotEvent_Sound and
   its cousins), an effect (MotEvent_Effect, by kind), an attack event (MotEvent_Attack: the moment a blow or a shot
   lands), a weapon animation-set change. "Same events as motion X" marks a case whose calls equal an earlier one's.
   The numbers are animation ids, animation frames and sound ids from the game's own data; no table of them is known,
   so they stay numbers. speed is how many animation frames the animation moves on this game frame.

   Frames: animation frames (the game itself runs at 30 frames a second).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "zonerec.h"
#include "relation.h"
#include "actor_step.h"
#include "door_slot_tasks.h"
#include "game_not_sorted_yet_decls.h"
#include "motion_events_decls.h"
#include "enums/character.h"
#include "enums/actor_type.h"

/* (weapon flags, gWeapons: 0x20 ...) */

void Char_PlayMotionSet0Events(DrawObjFull *o, f32 speed);
void Char_PlayMotionSet1Events(DrawObjFull *o, f32 speed);
void MotionEvents_00570310(DrawObjFull *o, f32 speed);
void Char_RunMotionEvents(DrawObjFull *o, f32 speed);

void MotEvent_SetHeldWeaponEffectTimer(s32 frame, DrawObjFull *o, s32 unused, f32 speed);
void MotEvent_SelectWeaponMotionSet(s32 frame, DrawObjFull *o, s32 a, s32 unused, f32 speed);
void MotEvent_RunSecondTrackMotions(DrawObjFull *o, f32 speed);
void start_effect_for_motion_3_or_0x35(DrawObjFull *o);
void MotEvent_RunEighteenPairedMotions(DrawObjFull *o, f32 speed);
void dispatch_five_paired_motion_node15(DrawObjFull *o, f32 speed);
void dispatch_four_paired_motion_kind2_audio(DrawObjFull *o, f32 speed);
void dispatch_four_paired_motion_node14(DrawObjFull *o, f32 speed);
void MotEvent_RunLongPairedMotions(DrawObjFull *o, f32 speed);
void dispatch_six_paired_motion_node_audio(DrawObjFull *o, f32 speed);
void dispatch_three_paired_motion_node(DrawObjFull *o, f32 speed);
void MotEvent_Effect14AtFrame12(DrawObjFull *o);
void motion1_2_kind2_audio_at_variant_frame(DrawObjFull *o, f32 speed);
void motion1_2_paired_kind2_audio(DrawObjFull *o, f32 speed);
void motion1_4_node_effect_profile1_schedules(DrawObjFull *o, f32 speed);
void MotEvent_Effect14AtFrame1A(DrawObjFull *o);
void motion_event_callback_59fca0_no_op(void);
void motion_event_callback_5a04e0_no_op(void);

/* The position of bone 15 of o's model. */
#define BONE_15_POS(o) (((Mat44 **)((u8 *)(o)->model + 0x820))[15]->m[3])

/* Picks the motion-event list for a character's animations and runs it, once a frame.

   When the game runs it: every frame for each player character and computer character (Actor_RunMotionEvents).
   In: o, the character; speed, the animation frames its animations move this frame. Out: nothing. A character playing
   another one's animations (its motion source, motionSource, is 0xFF: an enemy's, while held or hit by it) goes to
   Char_RunMotionEvents. Otherwise its motion set number (motionSourceArg) picks the list: 0 and 1
   (Char_PlayMotionSet0Events, Char_PlayMotionSet1Events), 2 to 9 (MotionEvents_Set2 to MotionEvents_Set9), 10
   (MotionEvents_00570310, the scenario's own).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void MotionEvents_Dispatch(DrawObjFull *o, f32 speed) {
    switch (o->motionSource) {
    case 0:
        break;
    case 0xFF:
        Char_RunMotionEvents(o, speed);
        return;
    }
    switch (o->motionSourceArg) {
    case 0:
        Char_PlayMotionSet0Events(o, speed);
        break;
    case 1:
        Char_PlayMotionSet1Events(o, speed);
        break;
    case 2:
        MotionEvents_Set2(o, speed);
        break;
    case 3:
        MotionEvents_Set3(o, speed);
        break;
    case 4:
        MotionEvents_Set4(o, speed);
        break;
    case 5:
        MotionEvents_Set5(o, speed);
        break;
    case 6:
        MotionEvents_Set6(o, speed);
        break;
    case 7:
        MotionEvents_Set7(o, speed);
        break;
    case 8:
        MotionEvents_Set8(o, speed);
        break;
    case 9:
        MotionEvents_Set9(o, speed);
        break;
    case 10:
        MotionEvents_00570310(o, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* File 1's motion events of a character that plays another one's animations (its motion source is 0xFF): a
   character paired with an enemy (held by it, for example) or hit by one plays animations from that enemy's set. The
   other one's kind number (0 to 0x2B, kept in the character) picks that kind's list; for an enemy it is its enemy
   type (include/enums/enemy_type.h): 0 a Licker, 1 a zombie, 2 a dog (Cerberus), 5 a crow, 0x14 a Regis Licker, 0x16
   an Alpha Hunter, 0x1A a Neptune (the shark), 0x1B a Leech Man, 0x1D a G mutant, 0x24 a Scissor Tail, 0x2B a
   Thanatos; 0xC, 0x10, 0x12 and 0x23 are enemy types not identified yet. Kinds with no events are left out. The
   lists still named by an address (motion_event_callback_..._no_op) do nothing.

   When the game runs it: once a frame, from MotionEvents_Dispatch.
   In: o, the character; speed, animation frames this frame. Out: nothing. File 2's copy is in motion_events_3_f2.c.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_RunMotionEvents(DrawObjFull *o, f32 speed) {
    switch (o->motionSourceArg) {
    case 0:
        MotEvent_Effect14AtFrame1A(o);
        break;
    case 1:
        MotEvent_RunEighteenPairedMotions(o, speed);
        break;
    case 2:
        dispatch_three_paired_motion_node(o, speed);
        break;
    case 5:
        motion_event_callback_59fca0_no_op();
        break;
    case 0xC:
        MotEvent_Effect14AtFrame12(o);
        break;
    case 0x10:
        motion1_4_node_effect_profile1_schedules(o, speed);
        break;
    case 0x12:
        dispatch_five_paired_motion_node15(o, speed);
        break;
    case 0x14:
        start_effect_for_motion_3_or_0x35(o);
        break;
    case 0x16:
        MotEvent_RunLongPairedMotions(o, speed);
        break;
    case 0x1A:
        motion1_2_kind2_audio_at_variant_frame(o, speed);
        break;
    case 0x1B:
        dispatch_six_paired_motion_node_audio(o, speed);
        break;
    case 0x1D:
        motion1_2_paired_kind2_audio(o, speed);
        break;
    case 0x23:
        motion_event_callback_5a04e0_no_op();
        break;
    case 0x24:
        dispatch_four_paired_motion_node14(o, speed);
        break;
    case 0x2B:
        dispatch_four_paired_motion_kind2_audio(o, speed);
        break;
    }
}
#endif

/* A motion event for Jim only: when his layer-1 animation passes the given frame, it starts a task (a small job the
   game then runs once a frame on its own) that moves an item along a set path (Task_MoveItemAlongKeyCurves). The
   player sees the item move in Jim's hands during that animation. Other characters: nothing.
   When the game runs it: from MotionEvents_Set4, for one of its animations.
   In: frame, the animation frame; o, the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list; an old name: the test is for Jim, not a
   class).

   Games: Both games.
   Versions: Japanese. */
void create_class_two_actor_callback(s32 frame, DrawObjFull *o, f32 speed) {
    if (o->character == CHARACTER_JIM) {
        if (Motion_PassesFrame(o, 1, (f32)frame, speed)) {
            create_callback_task(o, Task_MoveItemAlongKeyCurves);
        }
    }
}

#ifdef VERSION_F2

/* File 2's door sound: a sound for what the door does (kind: one of the door's own sounds; the motion lists pass 3
   and the push steps 3) and which door model it is (Door_ChooseSoundCode adds the sound set the scenario gives that
   model's kind), played at the door's bone 15 (one point of the door model). You hear the door.
   When the game runs it: as a character's door animation passes a set frame (door_sound_on_frame_crossing), and when a
   character leaves through a door (play_visual33_exit_descriptors).
   In: o, the character at the door (doorModel, the door); kind. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void Door_PlayDoorSound(DrawObjFull *o, s32 kind) {
    request_bank1_sound_no_owner(BONE_15_POS(o), Door_ChooseSoundCode((u8)o->doorModel, kind));
}
#else
/* File 1's door sound: sound 0xB for kind 0, 0xD for kind 1 (the door's two sounds; which is which action of the
   door is not known yet; the motion lists and the push steps pass 0), eight higher for doors whose model is of the
   second kind (a table gives each door model's kind, 0 or 1), played at the door's bone 15 (one point of the door
   model). You hear the door.
   When the game runs it: as for File 2's copy above. In: o, the character at the door; kind. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Door_PlayDoorSound(DrawObjFull *o, u16 kind) {
    s32 snd = 0;

    switch (kind) {
    case 0:
        snd = 0xB;
        break;
    case 1:
        snd = 0xD;
        break;
    }
    switch (D_00472F10[(u8)o->doorModel]) {
    case 0:
        break;
    case 1:
        snd += 8;
        break;
    }
    if (snd != 0) {
        request_bank1_sound_no_owner(BONE_15_POS(o), snd);
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_set_events_f2.c. */
/* File 1's motion events of motion set 0: first the footsteps of the layer-0 animation, then every event of the
   layer-1 animation, then the list sets 0 and 1 share (MotEvent_RunSecondTrackMotions).

   The game's data names none of the animations; judged by their events, they are the characters' moves on foot, weapon
   swings and shots, door openings and item uses. What the player sees and hears: the footsteps, swing and shot
   sounds, door sounds and small effects, each on its frame of the move.
   When the game runs it: once a frame for a character on motion set 0 (MotionEvents_Dispatch).
   In: o, the character; speed, animation frames this frame. Out: nothing. File 2's copy is in motion_set_events_f2.c.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayMotionSet0Events(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 0 */
    switch (o->motionTracks[0].motion) {
    /* 2 footsteps. */
    case 0xA0:
        MotEvent_Footstep0(0xE, o, 0, speed);
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    /* Same events as motion 0xA0. */
    case 0xA1:
        MotEvent_Footstep0(0xE, o, 0, speed);
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xA2:
        MotEvent_Footstep0(0x18, o, 0, speed);
        MotEvent_Footstep0(0x34, o, 0, speed);
        break;
    /* Same events as motion 0xA2. */
    case 0xA3:
        MotEvent_Footstep0(0x18, o, 0, speed);
        MotEvent_Footstep0(0x34, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xA4:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x32, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xA5:
        MotEvent_Footstep0(0x28, o, 0, speed);
        MotEvent_Footstep0(0x46, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xA6:
        MotEvent_Footstep0(0x1E, o, 0, speed);
        MotEvent_Footstep0(0x3E, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xA7:
        MotEvent_Footstep0(0x24, o, 0, speed);
        MotEvent_Footstep0(0x40, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xAF:
        MotEvent_Footstep0(1, o, 0, speed);
        MotEvent_Footstep0(0x1F, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xB0:
        MotEvent_Footstep0(0x19, o, 0, speed);
        MotEvent_Footstep0(0x41, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x17A:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x24, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x17B:
        MotEvent_Footstep0(4, o, 0, speed);
        MotEvent_Footstep0(0xA, o, 0, speed);
        break;
    }
    {
        /* the events of the animation now on layer 1 */
        switch (o->motionTracks[1].motion) {
        /* 3 footsteps, 3 effects. */
        case 0x65:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x74, o, 0, speed);
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
            MotEvent_Effect(0x74, o, 6, 0x81, 0, speed);
            break;
        /* 4 footsteps, 4 effects. */
        case 0x66:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x72, o, 0, speed);
            MotEvent_Footstep(0xA0, o, 0, speed);
            MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
            MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
            break;
        /* 4 footsteps, 4 effects, and 1 sound picked by who plays it (a player: one of its own; anyone else: one of the
           computer-run people's sounds). */
        case 0x67:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            MotEvent_Footstep(0x82, o, 0, speed);
            if (o->type == ACTOR_TYPE_PLAYER) {
                MotEvent_Sound(0x58, o, 2, 8, speed);
            } else {
                request_bank13_sound_on_frame(0x58, o, 0, 5, speed);
            }
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x3C, o, 6, 0x82, 0, speed);
            MotEvent_Effect(0x60, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x82, o, 6, 0x82, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x68:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            break;
        /* 2 footsteps, 2 effects. */
        case 0x7C:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x56, o, 0, speed);
            MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x56, o, 6, 0x82, 0, speed);
            break;
        /* 2 footsteps, 2 effects. */
        case 0x7D:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x32, o, 6, 0x82, 0, speed);
            break;
        /* 4 footsteps, 4 effects. */
        case 0x7E:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x96, o, 0, speed);
            MotEvent_Effect(0x10, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x3C, o, 6, 0x42, 0, speed);
            MotEvent_Effect(0x66, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x96, o, 6, 0x42, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x7F:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x14, o, 0, speed);
            break;
        /* 1 sound. */
        case 0x83:
            MotEvent_Sound(0x40, o, 2, 0xA, speed);
            break;
        /* 1 sound. */
        case 0x84:
            MotEvent_Sound(0x1C, o, 2, 0xA, speed);
            break;
        /* 1 footstep. */
        case 0x85:
            MotEvent_Footstep(0xA, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x86:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        /* 4 footsteps, 1 sound. */
        case 0x87:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x52, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 3, speed);
            MotEvent_Sound(0x5C, o, 2, 0xA, speed);
            MotEvent_Footstep(0x68, o, 3, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x88:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x2C, o, 3, speed);
            MotEvent_Sound(0x70, o, 2, 0xA, speed);
            break;
        /* 4 footsteps, 1 sound. */
        case 0x89:
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            MotEvent_Footstep(0x6C, o, 0, speed);
            MotEvent_Footstep(0x58, o, 3, speed);
            MotEvent_Sound(0x7E, o, 2, 8, speed);
            break;
        /* 1 footstep, 1 sound. */
        case 0x8A:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Sound(0x32, o, 2, 0xA, speed);
            break;
        /* Same events as motion 0x8A. */
        case 0x8B:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Sound(0x32, o, 2, 0xA, speed);
            break;
        /* 2 footsteps. */
        case 0x92:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x8D:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        /* 1 footstep, 1 sound. */
        case 0x8E:
            MotEvent_Footstep(0x50, o, 3, speed);
            MotEvent_Sound(0x36, o, 2, 0xA, speed);
            break;
        /* 1 footstep, 1 sound. */
        case 0x8F:
            MotEvent_Footstep(8, o, 3, speed);
            MotEvent_Sound(0xA, o, 2, 0xA, speed);
            break;
        /* 2 footsteps. */
        case 0x95:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x99:
            MotEvent_Footstep(0x5C, o, 2, speed);
            MotEvent_Footstep(0xBA, o, 2, speed);
            break;
        /* 3 footsteps, 1 effect. */
        case 0x9A:
            MotEvent_Effect(0x7E, o, 2, 0, 0, speed);
            MotEvent_Footstep(0x30, o, 2, speed);
            MotEvent_Footstep(0x5E, o, 2, speed);
            MotEvent_Footstep(0x7E, o, 0, speed);
            break;
        case 0x9C:
            break;
        case 0x9F:
            break;
        /* 4 footsteps. */
        case 0xA9:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x62, o, 0, speed);
            MotEvent_Footstep(0x7E, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0xAC:
            MotEvent_Footstep(0x1D, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0xAD:
            MotEvent_Footstep(0x27, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            MotEvent_Footstep(0x71, o, 0, speed);
            MotEvent_Footstep(0x96, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0xAE:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x8D, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0xB1:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x7A, o, 0, speed);
            MotEvent_Footstep(0x8C, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0xB9:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0xBC:
            MotEvent_Footstep(0x2C, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0xBD:
            MotEvent_Footstep(6, o, 0, speed);
            MotEvent_Footstep(0x33, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0xBE:
            MotEvent_Footstep(0x37, o, 0, speed);
            MotEvent_Footstep(0x52, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            MotEvent_Footstep(0xA3, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0xBF:
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0xC0:
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0xC1:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x5E, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0xC2:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            break;
        /* Same events as motion 0x86. */
        case 0xD5:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        /* 1 footstep, 1 sound, 1 attack event. */
        case 0xD7:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Attack(0x12, o, 1, 0, speed);
            request_sound_on_frame_crossing(0x12, o, 0, 0, speed);
            break;
        /* 1 sound, 1 attack event. */
        case 0xFC:
            MotEvent_Attack(0x12, o, 1, 0, speed);
            request_sound_on_frame_crossing(0x12, o, 0, 0, speed);
            break;
        /* Same events as motion 0xFC. */
        case 0xFD:
            MotEvent_Attack(0x12, o, 1, 0, speed);
            request_sound_on_frame_crossing(0x12, o, 0, 0, speed);
            break;
        /* Same events as motion 0x86. */
        case 0xE3:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        /* 5 footsteps. */
        case 0xE7:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0x29, o, 0, speed);
            MotEvent_Footstep(0x49, o, 0, speed);
            MotEvent_Footstep(0x74, o, 0, speed);
            MotEvent_Footstep(0xBE, o, 0, speed);
            break;
        /* 6 footsteps. */
        case 0xE8:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x85, o, 0, speed);
            MotEvent_Footstep(0xA5, o, 0, speed);
            MotEvent_Footstep(0xC4, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound, 2 attack events. */
        case 0xE9:
            MotEvent_Sound(0xA, o, 2, 3, speed);
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Attack(0xA, o, 1, 0, speed);
            MotEvent_Attack(0x18, o, 3, 0, speed);
            break;
        /* 3 footsteps. */
        case 0xED:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        /* 1 footstep, 1 sound, 2 attack events. */
        case 0x11E:
            MotEvent_Footstep(0x3A, o, 0, speed);
            MotEvent_Sound(0x12, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 0, 0x7E, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x154:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x7A, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0x155:
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x6A, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0x156:
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x6E, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            MotEvent_Footstep(0xB2, o, 0, speed);
            break;
        /* 6 footsteps. */
        case 0x157:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x5C, o, 0, speed);
            MotEvent_Footstep(0x70, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Footstep(0x9E, o, 0, speed);
            MotEvent_Footstep(0xB8, o, 0, speed);
            break;
        /* 1 door sound. */
        case 0x158:
            door_sound_on_frame_crossing(0x24, o, 0, speed);
            break;
        /* Same events as motion 0x158. */
        case 0x159:
            door_sound_on_frame_crossing(0x24, o, 0, speed);
            break;
        /* 2 attack events, only while what others see it doing is 0x39. */
        case 0x15A:
        case 0x15B:
            if (o->motionKind == 0x39) {
                MotEvent_Attack(1, o, 0, 0xC8, speed);
                MotEvent_Attack(0x64, o, 3, 0, speed);
            }
            break;
        /* Same events as motion 0x158. */
        case 0x15C:
            door_sound_on_frame_crossing(0x24, o, 0, speed);
            break;
        /* Same events as motion 0x158. */
        case 0x15D:
            door_sound_on_frame_crossing(0x24, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x160:
            MotEvent_Footstep(0x12, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x165:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x169:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x172:
            MotEvent_Footstep(8, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x174:
            MotEvent_Footstep(0x10, o, 0, speed);
            break;
        /* Same events as motion 0x172. */
        case 0x17D:
            MotEvent_Footstep(8, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x19A:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        /* 1 sound, 1 effect. */
        case 0x19C:
        case 0x19F:
        case 0x1A1:
            MotEvent_Effect(0x28, o, 4, 0, 0, speed);
            request_sound_on_frame_crossing(0x28, o, 0, 6, speed);
            break;
        /* 2 footsteps. */
        case 0x19D:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1A2:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1A3:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1A4:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1A5:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        /* 1 sound, 1 weapon animation-set change. */
        case 0x1A6:
            MotEvent_SelectWeaponMotionSet(0, o, 2, 0, speed);
            request_sound_on_frame_crossing(0xE, o, 0, 2, speed);
            break;
        /* 1 sound. */
        case 0x1A7:
            request_sound_on_frame_crossing(0x14, o, 0, 6, speed);
            break;
        /* Same events as motion 0x19A. */
        case 0x1A9:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1AC:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x1B1:
            MotEvent_Footstep(0x22, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x1B2:
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1B3:
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1B4:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x44, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1C1:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        /* Same events as motion 0x1AC. */
        case 0x1C4:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1C9:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1CA:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1CB:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1CC:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1D0:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1D2:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1D3:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        /* Same events as motion 0x1D2. */
        case 0x1D5:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        /* Same events as motion 0x1D2. */
        case 0x1D7:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        /* Same events as motion 0x1CA. */
        case 0x1D8:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        /* Same events as motion 0x1CA. */
        case 0x1D9:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        /* 3 sounds, 1 effect, 1 weapon animation-set change. */
        case 0x1DB:
            MotEvent_SelectWeaponMotionSet(0, o, 2, 0, speed);
            MotEvent_Effect(0, o, 5, 0x1D, 0, speed);
            request_sound_on_frame_crossing(0x10, o, 0, 2, speed);
            request_sound_on_frame_crossing(0x38, o, 0, 3, speed);
            request_sound_on_frame_crossing(0x62, o, 0, 0x18, speed);
            break;
        /* Same events as motion 0x1A4. */
        case 0x1DC:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x1DD:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0xEB:
            MotEvent_Footstep(0xD, o, 0, speed);
            MotEvent_Footstep(0x1F, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0xEC:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            break;
        /* 2 sounds, 2 attack events. */
        case 0x108:
            request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        /* Same events as motion 0x108. */
        case 0x109:
            request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        /* Same events as motion 0x108. */
        case 0x10A:
            request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        /* Same events as motion 0x19A. */
        case 0x10C:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        /* Same events as motion 0x86. */
        case 0x10D:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        /* 1 sound. */
        case 0x10E:
            request_sound_on_frame_crossing(0, o, 0, 0x11, speed);
            break;
        /* Same events as motion 0x10E. */
        case 0x10F:
            request_sound_on_frame_crossing(0, o, 0, 0x11, speed);
            break;
        /* Same events as motion 0x10E. */
        case 0x110:
            request_sound_on_frame_crossing(0, o, 0, 0x11, speed);
            break;
        /* 2 sounds, 2 attack events. */
        case 0x115:
            request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x12, o, 3, 0, speed);
            break;
        /* 2 sounds, 2 attack events. */
        case 0x116:
            request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x14, o, 3, 0, speed);
            break;
        /* Same events as motion 0x115. */
        case 0x117:
            request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x12, o, 3, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x119:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x11A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x346:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x348:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x349:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x34E:
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x28, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x350:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        /* Same events as motion 0x349. */
        case 0x351:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x1F9:
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x5A, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x1FB:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x1FF:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0x200:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x38, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0x201:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x54, o, 2, speed);
            MotEvent_Footstep(0x130, o, 0, speed);
            MotEvent_Footstep(0x172, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x205:
            MotEvent_Footstep(4, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x206:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x207:
            MotEvent_Footstep(0x10, o, 1, speed);
            MotEvent_Sound(0x22, o, 2, 8, speed);
            MotEvent_Footstep(0x24, o, 1, speed);
            break;
        /* 2 footsteps. */
        case 0x208:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x209:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x20A:
            MotEvent_Footstep(6, o, 1, speed);
            MotEvent_Sound(0x1A, o, 2, 8, speed);
            MotEvent_Footstep(0x1C, o, 1, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x20B:
            MotEvent_Sound(0xC, o, 2, 0xA, speed);
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x20C:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Sound(0x20, o, 2, 0xA, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x20D:
            MotEvent_Footstep(0xB, o, 1, speed);
            MotEvent_Sound(0x10, o, 2, 8, speed);
            MotEvent_Footstep(0x28, o, 1, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x20E:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Sound(0x14, o, 2, 0xA, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x20F:
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Sound(0x14, o, 2, 0xA, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x210:
            MotEvent_Footstep(0, o, 1, speed);
            MotEvent_Footstep(0xA, o, 1, speed);
            MotEvent_Sound(0xE, o, 2, 8, speed);
            break;
        /* 2 footsteps. */
        case 0x211:
            MotEvent_Footstep(0x2C, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x212:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x213:
            MotEvent_Footstep(0xE, o, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 8, speed);
            MotEvent_Footstep(0x20, o, 1, speed);
            break;
        /* 2 footsteps. */
        case 0x214:
            MotEvent_Footstep(6, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x215:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x216:
            MotEvent_Footstep(6, o, 1, speed);
            MotEvent_Sound(0x18, o, 2, 8, speed);
            MotEvent_Footstep(0x1A, o, 1, speed);
            break;
        /* 2 footsteps. */
        case 0x21A:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x21B:
            MotEvent_Footstep(0x2F, o, 0, speed);
            MotEvent_Footstep(0x6A, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x21C:
            MotEvent_Footstep(7, o, 0, speed);
            MotEvent_Footstep(0x11, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x21D:
            MotEvent_Footstep(0x23, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x21E:
            MotEvent_Footstep(0x71, o, 0, speed);
            MotEvent_Footstep(0x99, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x222:
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Sound(0x36, o, 0, 6, speed);
            break;
        /* 2 footsteps. */
        case 0x223:
            MotEvent_Footstep(0x5E, o, 0, speed);
            MotEvent_Footstep(0x5F, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x229:
            MotEvent_Footstep(0x5C, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x22A:
            MotEvent_Footstep(0xD, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x22E:
            MotEvent_Footstep(0x42, o, 0, speed);
            break;
        /* 2 footsteps, 7 sounds. */
        case 0x234:
            MotEvent_Sound(0x22, o, 2, 8, speed);
            MotEvent_Sound(0x96, o, 0, 6, speed);
            MotEvent_Sound(0x96, o, 2, 0xC, speed);
            MotEvent_Sound(0xE0, o, 2, 0xC, speed);
            MotEvent_Sound(0x11A, o, 2, 0xC, speed);
            MotEvent_Sound(0x1A8, o, 2, 0xC, speed);
            MotEvent_Sound(0x1CC, o, 2, 0xC, speed);
            MotEvent_Footstep(0x1B4, o, 4, speed);
            MotEvent_Footstep(0x1D8, o, 4, speed);
            break;
        /* 3 footsteps. */
        case 0x235:
            MotEvent_Footstep(0x10B, o, 0, speed);
            MotEvent_Footstep(8, o, 4, speed);
            MotEvent_Footstep(0x3A, o, 4, speed);
            break;
        /* 1 footstep. */
        case 0x236:
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        /* 1 footstep, 5 sounds. */
        case 0x237:
            MotEvent_Sound(0x1E, o, 2, 8, speed);
            MotEvent_Sound(0x96, o, 0, 6, speed);
            MotEvent_Sound(0x96, o, 2, 0xC, speed);
            MotEvent_Sound(0xE0, o, 2, 0xC, speed);
            MotEvent_Sound(0x11A, o, 2, 0xC, speed);
            MotEvent_Footstep(0x1A8, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x2E1:
            MotEvent_Footstep(0x18, o, 3, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x246:
            MotEvent_Footstep(0x24, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0x247:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x7C, o, 3, speed);
            MotEvent_Footstep(0xA2, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x248:
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x3E, o, 0, speed);
            break;
        /* 5 footsteps. */
        case 0x249:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            MotEvent_Footstep(0xCA, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x24A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            break;
        /* Same events as motion 0x24A. */
        case 0x24B:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            break;
        /* 1 footstep, 4 sounds. */
        case 0x24D:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Sound(0x72, o, 2, 0xC, speed);
            MotEvent_Sound(0xB2, o, 2, 0xC, speed);
            MotEvent_Sound(0xEA, o, 2, 0xC, speed);
            MotEvent_Sound(0x112, o, 2, 0xC, speed);
            break;
        /* 6 footsteps, 2 sounds. */
        case 0x24E:
            MotEvent_Footstep(2, o, 4, speed);
            MotEvent_Footstep(0x38, o, 4, speed);
            MotEvent_Sound(0x6E, o, 2, 0xC, speed);
            MotEvent_Sound(0x94, o, 2, 0xC, speed);
            MotEvent_Footstep(0xCC, o, 0, speed);
            MotEvent_Footstep(0xF2, o, 0, speed);
            MotEvent_Footstep(0x120, o, 0, speed);
            MotEvent_Footstep(0x13C, o, 0, speed);
            break;
        /* 1 footstep, 2 sounds, 2 attack events. */
        case 0x254:
            MotEvent_Footstep(0x10, o, 0, speed);
            request_sound_on_frame_crossing(0x10, o, 0, 1, speed);
            MotEvent_Sound(0x10, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x1E, o, 3, 0, speed);
            break;
        /* 1 footstep, 2 sounds, 2 attack events. */
        case 0x255:
            MotEvent_Footstep(0x10, o, 0, speed);
            request_sound_on_frame_crossing(0x10, o, 0, 1, speed);
            MotEvent_Sound(0x10, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x1C, o, 3, 0, speed);
            break;
        /* 1 footstep, 2 sounds, 1 effect, 2 attack events. */
        case 0x256:
            MotEvent_Footstep(0x14, o, 0, speed);
            request_sound_on_frame_crossing(0x16, o, 0, 1, speed);
            MotEvent_Sound(0x16, o, 2, 3, speed);
            MotEvent_Effect(0x18, o, 3, 0x12, 0, speed);
            MotEvent_Attack(0x16, o, 2, 0, speed);
            MotEvent_Attack(0x1E, o, 3, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x258:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x12, o, 0, speed);
            break;
        /* Same events as motion 0x1A3. */
        case 0x259:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        /* 1 footstep, 2 sounds, 2 attack events. */
        case 0x25A:
            request_sound_on_frame_crossing(0x1E, o, 0, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 3, speed);
            MotEvent_Attack(0x20, o, 2, 0, speed);
            MotEvent_Attack(0x28, o, 3, 0, speed);
            MotEvent_Footstep(0x65, o, 0, speed);
            break;
        /* 1 footstep, 2 sounds, 2 attack events. */
        case 0x25B:
            request_sound_on_frame_crossing(0x1E, o, 0, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 3, speed);
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Attack(0x26, o, 2, 0, speed);
            MotEvent_Attack(0x2C, o, 3, 0, speed);
            break;
        /* 1 footstep, 2 sounds, 2 attack events. */
        case 0x25C:
            request_sound_on_frame_crossing(0x24, o, 0, 1, speed);
            MotEvent_Sound(0x24, o, 2, 3, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Attack(0x28, o, 2, 0, speed);
            MotEvent_Attack(0x2E, o, 3, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x25D:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x3D, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x25E:
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x69, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x25F:
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x4A, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x263:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        /* Same events as motion 0x263. */
        case 0x266:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x268:
            MotEvent_Footstep(0x1E, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x269:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x3E, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x26B:
            MotEvent_Footstep(0x3A, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x2D5:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x5E, o, 0, speed);
            break;
        /* Same events as motion 0x1B1. */
        case 0x2D6:
            MotEvent_Footstep(0x22, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0x2D7:
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x7B, o, 0, speed);
            break;
        /* 6 footsteps. */
        case 0x2D8:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x5A, o, 4, speed);
            MotEvent_Footstep(0x74, o, 4, speed);
            MotEvent_Footstep(0x8A, o, 4, speed);
            MotEvent_Footstep(0xB4, o, 4, speed);
            break;
        /* 4 footsteps. */
        case 0x2D9:
            MotEvent_Footstep(0x14, o, 4, speed);
            MotEvent_Footstep(0x32, o, 4, speed);
            MotEvent_Footstep(0x54, o, 4, speed);
            MotEvent_Footstep(0x76, o, 4, speed);
            break;
        /* 3 footsteps. */
        case 0x2DD:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0x2DE:
            MotEvent_Footstep(0x22, o, 4, speed);
            MotEvent_Footstep(0x48, o, 4, speed);
            break;
        /* 2 footsteps. */
        case 0x2DF:
            MotEvent_Footstep(0x24, o, 4, speed);
            MotEvent_Footstep(0x4C, o, 4, speed);
            break;
        /* 2 footsteps. */
        case 0x302:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        /* Same events as motion 0x302. */
        case 0x303:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x305:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        /* Same events as motion 0x305. */
        case 0x306:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x307:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        /* Same events as motion 0x307. */
        case 0x308:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        /* 5 footsteps. */
        case 0x309:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            break;
        /* 5 footsteps. */
        case 0x30A:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x88, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            break;
        /* 1 footstep. */
        case 0x30B:
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x30E:
            MotEvent_Footstep(0x14E, o, 0, speed);
            MotEvent_Footstep(0x178, o, 0, speed);
            MotEvent_Sound(0x3E, o, 0, 6, speed);
            break;
        /* 9 footsteps. */
        case 0x364:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x90, o, 0, speed);
            MotEvent_Footstep(0xA2, o, 0, speed);
            MotEvent_Footstep(0xD0, o, 0, speed);
            MotEvent_Footstep(0xE2, o, 0, speed);
            MotEvent_Footstep(0xF4, o, 0, speed);
            MotEvent_Footstep(0x19A, o, 0, speed);
            MotEvent_Footstep(0x1BC, o, 0, speed);
            break;
        /* 7 footsteps. */
        case 0x379:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x6C, o, 0, speed);
            MotEvent_Footstep(0x78, o, 0, speed);
            MotEvent_Footstep(0x9E, o, 0, speed);
            MotEvent_Footstep(0xB0, o, 0, speed);
            break;
        /* 4 footsteps, 1 sound. */
        case 0x37A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Sound(0, o, 2, 3, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            MotEvent_Footstep(0xBC, o, 0, speed);
            break;
        /* 1 sound. */
        case 0x37B:
            MotEvent_Sound(0, o, 2, 3, speed);
            break;
        /* 1 sound. */
        case 0x37F:
            MotEvent_Sound(0, o, 2, 1, speed);
            break;
        /* 2 footsteps, 1 sound. */
        case 0x380:
            MotEvent_Footstep(0x154, o, 0, speed);
            MotEvent_Footstep(0x180, o, 0, speed);
            MotEvent_Sound(0x4A, o, 0, 6, speed);
            break;
        /* 4 footsteps. */
        case 0x381:
            MotEvent_Footstep(0xD7, o, 0, speed);
            MotEvent_Footstep(0xEE, o, 0, speed);
            MotEvent_Footstep(0x129, o, 0, speed);
            MotEvent_Footstep(0x139, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x382:
            MotEvent_Footstep(0xD, o, 0, speed);
            MotEvent_Footstep(0x7F, o, 0, speed);
            MotEvent_Footstep(0x150, o, 0, speed);
            break;
        /* 1 sound. */
        case 0x383:
            MotEvent_Sound(0, o, 0, 5, speed);
            break;
        /* 4 footsteps, 1 sound. */
        case 0x386:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Sound(0x24, o, 2, 3, speed);
            MotEvent_Footstep(0x4A, o, 0, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        /* 3 footsteps. */
        case 0x97:
            MotEvent_Footstep(0x4C, o, 0, speed);
            MotEvent_Footstep(0x80, o, 0, speed);
            MotEvent_Footstep(0x97, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0xAA:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x9C, o, 0, speed);
            MotEvent_Footstep(0xA8, o, 0, speed);
            break;
        /* 4 footsteps. */
        case 0xB2:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x98, o, 0, speed);
            MotEvent_Footstep(0xAA, o, 0, speed);
            break;
        /* 2 footsteps. */
        case 0xBA:
            MotEvent_Footstep(0xC8, o, 0, speed);
            MotEvent_Footstep(0xF8, o, 0, speed);
            break;
        /* 1 sound. */
        case 0x399:
            MotEvent_Sound(0xE, o, 2, 8, speed);
            break;
        /* 2 sounds. */
        case 0x39A:
            MotEvent_Sound(0xA, o, 2, 8, speed);
            MotEvent_Sound(0x26, o, 2, 0xC, speed);
            break;
        /* Same events as motion 0x39A. */
        case 0x39B:
            MotEvent_Sound(0xA, o, 2, 8, speed);
            MotEvent_Sound(0x26, o, 2, 0xC, speed);
            break;
        /* 1 footstep. */
        case 0x39E:
            MotEvent_Footstep(4, o, 0, speed);
            break;
        /* 2 sounds, 1 weapon animation-set change. */
        case 0x18D:
            request_sound_on_frame_crossing(0x1E, o, 0, 4, speed);
            request_sound_on_frame_crossing(0x20, o, 0, 4, speed);
            MotEvent_SelectWeaponMotionSet(0, o, 2, 0, speed);
            break;
        /* 1 sound, 1 weapon animation-set change. */
        case 0x18E:
            request_sound_on_frame_crossing(0xA, o, 0, 2, speed);
            MotEvent_SelectWeaponMotionSet(0, o, 3, 0, speed);
            break;
        case 0x190:
            break;
        /* 1 sound. */
        case 0x191:
            request_sound_on_frame_crossing(0x10, o, 0, 0x19, speed);
            break;
        /* 1 held-weapon effect timer, and 2 sounds only for a weapon with flag 0x20. */
        case 0x192:
            MotEvent_SetHeldWeaponEffectTimer(0, o, 0, speed);
            if (gWeapons[(u16)o->weaponKind].flags & 0x20) {
                request_sound_on_frame_crossing(0xA, o, 0, 7, speed);
                request_sound_on_frame_crossing(0x32, o, 0, 2, speed);
            }
            break;
        /* 1 sound, 1 weapon animation-set change. */
        case 0x193:
            request_sound_on_frame_crossing(0xA, o, 0, 0x18, speed);
            MotEvent_SelectWeaponMotionSet(0x22, o, 5, 0, speed);
            break;
        }
    }
    /* then the list motion sets 0 and 1 share */
    MotEvent_RunSecondTrackMotions(o, speed);
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_set_events_f2.c. */
/* File 1's motion events of motion set 1, as Char_PlayMotionSet0Events for set 0: the layer-0 animation's footsteps,
   the layer-1 animation's events, then the shared list (MotEvent_RunSecondTrackMotions).

   The game's data names none of the animations; judged by their events, they are the characters' moves on foot, weapon
   swings and shots, door openings and item uses. What the player sees and hears: the footsteps, swing and shot
   sounds, door sounds and small effects, each on its frame of the move.
   When the game runs it: once a frame for a character on motion set 1.
   In: o, the character; speed, animation frames this frame. Out: nothing. File 2's copy is in motion_set_events_f2.c.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayMotionSet1Events(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 0 */
    switch (o->motionTracks[0].motion) {
    /* 1 footstep. */
    case 0xA0:
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xA1:
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xA2:
        MotEvent_Footstep0(0x22, o, 0, speed);
        break;
    /* Same events as motion 0xA1. */
    case 0xA3:
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xA4:
        MotEvent_Footstep0(0x16, o, 0, speed);
        MotEvent_Footstep0(0x44, o, 0, speed);
        break;
    /* Same events as motion 0xA2. */
    case 0xA5:
        MotEvent_Footstep0(0x22, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xA6:
        MotEvent_Footstep0(0x1E, o, 0, speed);
        MotEvent_Footstep0(0x42, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xA7:
        MotEvent_Footstep0(0x16, o, 0, speed);
        MotEvent_Footstep0(0x3E, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xAF:
        MotEvent_Footstep0(1, o, 0, speed);
        MotEvent_Footstep0(0x1F, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xB0:
        MotEvent_Footstep0(0x19, o, 0, speed);
        MotEvent_Footstep0(0x43, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xBF:
        MotEvent_Footstep0(0x2C, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xC0:
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x17A:
        MotEvent_Footstep0(0x14, o, 0, speed);
        MotEvent_Footstep0(0x20, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x17B:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    }
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 2 footsteps, 2 effects. */
    case 0x65:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Effect(0x18, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x3A, o, 6, 0x82, 0, speed);
        break;
    /* 2 footsteps, 2 effects. */
    case 0x66:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Effect(0x16, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x42, 0, speed);
        break;
    /* 2 footsteps, 1 sound, 2 effects. */
    case 0x67:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Sound(0x32, o, 2, 8, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, o, 6, 0x82, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    /* 2 footsteps, 2 effects. */
    case 0x7C:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x4C, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, o, 6, 0x82, 0, speed);
        break;
    /* 2 footsteps, 2 effects. */
    case 0x7D:
        MotEvent_Footstep(0x1E, o, 1, speed);
        MotEvent_Footstep(0x36, o, 1, speed);
        MotEvent_Effect(0x1E, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x82, 0, speed);
        break;
    /* 4 footsteps, 4 effects. */
    case 0x7E:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0xA4, o, 0, speed);
        MotEvent_Effect(0x10, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x44, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0xA4, o, 6, 0x82, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x7F:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x83:
        MotEvent_Sound(0x20, o, 2, 0xA, speed);
        break;
    /* 1 sound. */
    case 0x84:
        MotEvent_Sound(0x46, o, 2, 0xA, speed);
        break;
    /* 1 footstep. */
    case 0x85:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x86:
        MotEvent_Footstep(8, o, 0, speed);
        break;
    /* 3 footsteps, 1 sound. */
    case 0x87:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 3, speed);
        MotEvent_Sound(0x2E, o, 2, 0xA, speed);
        MotEvent_Footstep(0x68, o, 3, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x88:
        MotEvent_Sound(0x38, o, 2, 0xA, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x2C, o, 3, speed);
        break;
    /* 4 footsteps, 1 sound. */
    case 0x89:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Sound(0x72, o, 2, 8, speed);
        MotEvent_Footstep(0x5C, o, 3, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x8A:
        MotEvent_Sound(0x16, o, 2, 0xA, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    /* Same events as motion 0x8A. */
    case 0x8B:
        MotEvent_Sound(0x16, o, 2, 0xA, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x8D:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    /* 1 footstep, 1 sound. */
    case 0x8E:
        MotEvent_Footstep(0x4A, o, 3, speed);
        MotEvent_Sound(0x22, o, 2, 0xA, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x8F:
        MotEvent_Footstep(0x12, o, 3, speed);
        MotEvent_Footstep(0x44, o, 3, speed);
        MotEvent_Sound(0x3C, o, 2, 0xA, speed);
        break;
    /* 2 footsteps. */
    case 0x92:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x95:
        MotEvent_Footstep(2, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x99:
        MotEvent_Footstep(0x56, o, 2, speed);
        MotEvent_Footstep(0xB0, o, 2, speed);
        break;
    /* 3 footsteps, 1 effect. */
    case 0x9A:
        MotEvent_Effect(0x5C, o, 2, 0, 0, speed);
        MotEvent_Footstep(0x10, o, 2, speed);
        MotEvent_Footstep(0x4A, o, 2, speed);
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    case 0x9C:
        break;
    case 0x9F:
        break;
    case 0xA8:
        break;
    /* 4 footsteps. */
    case 0xA9:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x76, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xAC:
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xAD:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xAE:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x8D, o, 0, speed);
        break;
    /* 5 footsteps. */
    case 0xB1:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x29, o, 0, speed);
        MotEvent_Footstep(0x45, o, 0, speed);
        MotEvent_Footstep(0x7A, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xB9:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xBC:
        MotEvent_Footstep(0x17, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xBD:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x87, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xBE:
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        MotEvent_Footstep(0x82, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xBF:
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xC0:
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xD5:
        MotEvent_Footstep(0xE, o, 0, speed);
        break;
    /* 1 sound, 1 attack event. */
    case 0xD7:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        request_sound_on_frame_crossing(0x14, o, 0, 0, speed);
        break;
    /* Same events as motion 0xD7. */
    case 0xFC:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        request_sound_on_frame_crossing(0x14, o, 0, 0, speed);
        break;
    /* Same events as motion 0xD7. */
    case 0xFD:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        request_sound_on_frame_crossing(0x14, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0xE3:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    /* 6 footsteps. */
    case 0xE7:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x29, o, 0, speed);
        MotEvent_Footstep(0x49, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        MotEvent_Footstep(0xBE, o, 0, speed);
        break;
    /* 6 footsteps. */
    case 0xE8:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Footstep(0xA5, o, 0, speed);
        MotEvent_Footstep(0xC4, o, 0, speed);
        break;
    /* 3 footsteps, 1 sound, 2 attack events. */
    case 0xE9:
        MotEvent_Sound(0xA, o, 2, 3, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Attack(0xA, o, 1, 0, speed);
        MotEvent_Attack(0x18, o, 3, 0, speed);
        break;
    /* 3 footsteps. */
    case 0xED:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        break;
    /* 1 footstep, 1 sound, 2 attack events. */
    case 0x11E:
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0x10, o, 0, 0x7E, speed);
        MotEvent_Attack(0x16, o, 3, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x154:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        MotEvent_Footstep(0x6A, o, 0, speed);
        break;
    /* 5 footsteps. */
    case 0x155:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        MotEvent_Footstep(0x7E, o, 0, speed);
        MotEvent_Footstep(0x94, o, 0, speed);
        break;
    /* 5 footsteps. */
    case 0x156:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x88, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    /* 6 footsteps. */
    case 0x157:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x62, o, 0, speed);
        MotEvent_Footstep(0x80, o, 0, speed);
        MotEvent_Footstep(0x94, o, 0, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        break;
    /* 1 door sound. */
    case 0x158:
        door_sound_on_frame_crossing(0x24, o, 0, speed);
        break;
    /* Same events as motion 0x158. */
    case 0x159:
        door_sound_on_frame_crossing(0x24, o, 0, speed);
        break;
    /* 2 attack events, only while what others see it doing is 0x39. */
    case 0x15A:
    case 0x15B:
        if (o->motionKind == 0x39) {
            MotEvent_Attack(1, o, 0, 0xC8, speed);
            MotEvent_Attack(0x64, o, 3, 0, speed);
        }
        break;
    /* Same events as motion 0x158. */
    case 0x15C:
        door_sound_on_frame_crossing(0x24, o, 0, speed);
        break;
    /* Same events as motion 0x158. */
    case 0x15D:
        door_sound_on_frame_crossing(0x24, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x160:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x164:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x165:
        MotEvent_Footstep(0x30, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x169:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x36B:
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x36C:
        break;
    /* 1 footstep. */
    case 0x36D:
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x370:
        MotEvent_Footstep(0x25, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x371:
        break;
    /* 2 footsteps. */
    case 0x372:
        MotEvent_Footstep(0x41, o, 0, speed);
        MotEvent_Footstep(0x57, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x375:
        MotEvent_Footstep(0x15, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x376:
        MotEvent_Footstep(0x40, o, 0, speed);
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x377:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x378:
        MotEvent_Footstep(0x41, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x16D:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x106, o, 0, speed);
        MotEvent_Footstep(0x120, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x16E:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x104, o, 0, speed);
        MotEvent_Footstep(0x122, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    /* Same events as motion 0x95. */
    case 0x174:
        MotEvent_Footstep(2, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x19A:
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    /* 1 sound, 1 effect. */
    case 0x19C:
    case 0x19F:
    case 0x1A1:
        MotEvent_Effect(0x28, o, 4, 0, 0, speed);
        request_sound_on_frame_crossing(0x28, o, 0, 6, speed);
        break;
    /* 2 footsteps. */
    case 0x19D:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1A2:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x2D, o, 0, speed);
        break;
    /* Same events as motion 0x1A2. */
    case 0x1A3:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x2D, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x1A4:
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1A5:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    /* 1 sound, 1 weapon animation-set change. */
    case 0x1A6:
        MotEvent_SelectWeaponMotionSet(0, o, 2, 0, speed);
        request_sound_on_frame_crossing(0xE, o, 0, 2, speed);
        break;
    /* 1 sound. */
    case 0x1A7:
        request_sound_on_frame_crossing(0x14, o, 0, 6, speed);
        break;
    /* 2 footsteps. */
    case 0x1AC:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1B1:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1B2:
        MotEvent_Footstep(0x1D, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1B4:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x1B5:
        break;
    case 0x1B8:
        break;
    case 0x1BD:
        break;
    case 0x1BE:
        break;
    /* 2 footsteps. */
    case 0x1D0:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1D2:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1D3:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        break;
    /* Same events as motion 0x1D2. */
    case 0x1D5:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1D7:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1D8:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1D9:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    /* 3 sounds, 1 effect, 1 weapon animation-set change. */
    case 0x1DB:
        MotEvent_SelectWeaponMotionSet(0, o, 2, 0, speed);
        MotEvent_Effect(0, o, 5, 0x19, 0, speed);
        request_sound_on_frame_crossing(0x10, o, 0, 2, speed);
        request_sound_on_frame_crossing(0x48, o, 0, 3, speed);
        request_sound_on_frame_crossing(0x70, o, 0, 0x18, speed);
        break;
    /* Same events as motion 0x1D9. */
    case 0x1DC:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1DD:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x3A3:
        request_bank2_sound_on_frame_crossing(0x6E, o, 0xB7, speed);
        break;
    /* 1 footstep. */
    case 0xEB:
        MotEvent_Footstep(0x16, o, 0, speed);
        break;
    /* Same events as motion 0x85. */
    case 0xEC:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x108:
        request_sound_on_frame_crossing(0x12, o, 0, 1, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x109:
        request_sound_on_frame_crossing(0x10, o, 0, 1, speed);
        MotEvent_Sound(0x10, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x10A:
        request_sound_on_frame_crossing(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    /* 1 footstep. */
    case 0x10C:
        MotEvent_Footstep(0x1A, o, 0, speed);
        break;
    /* Same events as motion 0x10C. */
    case 0x10D:
        MotEvent_Footstep(0x1A, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x10E:
        request_sound_on_frame_crossing(0, o, 0, 0x11, speed);
        break;
    /* Same events as motion 0x10E. */
    case 0x10F:
        request_sound_on_frame_crossing(0, o, 0, 0x11, speed);
        break;
    /* Same events as motion 0x10E. */
    case 0x110:
        request_sound_on_frame_crossing(0, o, 0, 0x11, speed);
        break;
    /* 2 sounds, 2 attack events. */
    case 0x115:
        request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    /* Same events as motion 0x115. */
    case 0x116:
        request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    /* Same events as motion 0x115. */
    case 0x117:
        request_sound_on_frame_crossing(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x119:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x11A:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x346:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x348:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x40, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x349:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x350:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1F9:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x1FB:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x1FF:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x200:
        MotEvent_Footstep(4, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x201:
        MotEvent_Footstep(0x130, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x205:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    /* Same events as motion 0x205. */
    case 0x206:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x207:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x208:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x209:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x20A:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Sound(0x1C, o, 2, 8, speed);
        MotEvent_Footstep(0x1E, o, 0, speed);
        break;
    /* 1 footstep, 1 sound. */
    case 0x20B:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 0xA, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x20C:
        MotEvent_Sound(0x1E, o, 2, 0xA, speed);
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x62, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x20D:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 8, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x20E:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Sound(0x20, o, 2, 0xA, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x20F:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 0xA, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x210:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Sound(0xC, o, 2, 8, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x211:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x212:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x213:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x214:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x215:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x216:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Sound(0x20, o, 2, 8, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x21A:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x21B:
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x78, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x21C:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x21D:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x21E:
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    /* 1 footstep, 1 sound. */
    case 0x222:
        MotEvent_Footstep(0x64, o, 0, speed);
        MotEvent_Sound(0x2C, o, 0, 6, speed);
        break;
    /* 1 footstep. */
    case 0x223:
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x229:
        MotEvent_Footstep(0x64, o, 0, speed);
        break;
    /* Same events as motion 0x85. */
    case 0x22A:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x22E:
        MotEvent_Footstep(0x40, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        break;
    /* 2 footsteps, 8 sounds. */
    case 0x234:
        MotEvent_Sound(0x1A, o, 2, 8, speed);
        MotEvent_Sound(0x94, o, 0, 6, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Sound(0xE8, o, 2, 0xC, speed);
        MotEvent_Sound(0x136, o, 2, 0xC, speed);
        MotEvent_Sound(0x162, o, 2, 0xC, speed);
        MotEvent_Sound(0x1A8, o, 2, 0xC, speed);
        MotEvent_Sound(0x1DA, o, 2, 0xC, speed);
        MotEvent_Footstep(0x1F6, o, 4, speed);
        MotEvent_Footstep(0x23A, o, 4, speed);
        break;
    /* 3 footsteps. */
    case 0x235:
        MotEvent_Footstep(0x12A, o, 0, speed);
        MotEvent_Footstep(0xA, o, 4, speed);
        MotEvent_Footstep(0x3E, o, 4, speed);
        break;
    /* 1 footstep. */
    case 0x236:
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    /* 1 footstep, 5 sounds. */
    case 0x237:
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Sound(0x94, o, 0, 6, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Sound(0xD8, o, 2, 0xC, speed);
        MotEvent_Sound(0x112, o, 2, 0xC, speed);
        MotEvent_Footstep(0x1A6, o, 0, speed);
        break;
    /* Same events as motion 0x119. */
    case 0x246:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x247:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x7C, o, 3, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x248:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    /* 5 footsteps. */
    case 0x249:
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x64, o, 0, speed);
        MotEvent_Footstep(0x84, o, 0, speed);
        MotEvent_Footstep(0xAE, o, 0, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x24A:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    /* Same events as motion 0x24A. */
    case 0x24B:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    /* 1 footstep, 4 sounds. */
    case 0x24D:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Sound(0x72, o, 2, 0xC, speed);
        MotEvent_Sound(0xB2, o, 2, 0xC, speed);
        MotEvent_Sound(0xEA, o, 2, 0xC, speed);
        MotEvent_Sound(0x112, o, 2, 0xC, speed);
        break;
    /* 6 footsteps, 2 sounds. */
    case 0x24E:
        MotEvent_Footstep(2, o, 4, speed);
        MotEvent_Footstep(0x38, o, 4, speed);
        MotEvent_Sound(0x6E, o, 2, 0xC, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        MotEvent_Footstep(0xF2, o, 0, speed);
        MotEvent_Footstep(0x12A, o, 0, speed);
        MotEvent_Footstep(0x146, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x253:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x13, o, 0, speed);
        break;
    /* 1 footstep, 2 sounds, 2 attack events. */
    case 0x254:
        MotEvent_Footstep(0x10, o, 0, speed);
        request_sound_on_frame_crossing(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x22, o, 3, 0, speed);
        break;
    /* 1 footstep, 2 sounds, 2 attack events. */
    case 0x255:
        request_sound_on_frame_crossing(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Attack(0x14, o, 2, 0, speed);
        MotEvent_Attack(0x20, o, 3, 0, speed);
        break;
    /* 2 footsteps, 2 sounds, 1 effect, 2 attack events. */
    case 0x256:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        request_sound_on_frame_crossing(0x18, o, 0, 1, speed);
        MotEvent_Sound(0x18, o, 2, 3, speed);
        MotEvent_Effect(0x1E, o, 3, 0x12, 0, speed);
        MotEvent_Attack(0x1A, o, 2, 0, speed);
        MotEvent_Attack(0x26, o, 3, 0, speed);
        break;
    /* Same events as motion 0xE3. */
    case 0x257:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x258:
        MotEvent_Footstep0(0x10, o, 0, speed);
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x259:
        MotEvent_Footstep0(0x14, o, 0, speed);
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    /* 2 footsteps, 2 sounds, 2 attack events. */
    case 0x25A:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        request_sound_on_frame_crossing(0x22, o, 0, 1, speed);
        MotEvent_Sound(0x22, o, 2, 3, speed);
        MotEvent_Attack(0x24, o, 2, 0, speed);
        MotEvent_Attack(0x2A, o, 3, 0, speed);
        break;
    /* 2 footsteps, 2 sounds, 2 attack events. */
    case 0x25B:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        request_sound_on_frame_crossing(0x24, o, 0, 1, speed);
        MotEvent_Sound(0x24, o, 2, 3, speed);
        MotEvent_Attack(0x26, o, 2, 0, speed);
        MotEvent_Attack(0x2C, o, 3, 0, speed);
        break;
    /* 2 footsteps, 2 sounds, 2 attack events. */
    case 0x25C:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        request_sound_on_frame_crossing(0x22, o, 0, 1, speed);
        MotEvent_Sound(0x22, o, 2, 3, speed);
        MotEvent_Attack(0x24, o, 2, 0, speed);
        MotEvent_Attack(0x2A, o, 3, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x25D:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2C, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x25E:
        MotEvent_Footstep(0x23, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x25F:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x263:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    /* Same events as motion 0x263. */
    case 0x266:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x268:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x269:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x2B, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x26B:
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2D5:
        MotEvent_Footstep(0x23, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    /* Same events as motion 0xBF. */
    case 0x2D6:
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x2D7:
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x66, o, 0, speed);
        MotEvent_Footstep(0x7A, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x2D8:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x8A, o, 3, speed);
        MotEvent_Footstep(0xC4, o, 3, speed);
        break;
    /* 2 footsteps. */
    case 0x2D9:
        MotEvent_Footstep(0x18, o, 3, speed);
        MotEvent_Footstep(0x6E, o, 3, speed);
        break;
    /* 3 footsteps. */
    case 0x2E1:
        MotEvent_Footstep(0x18, o, 3, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2DD:
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x4B, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2DE:
        MotEvent_Footstep(2, o, 4, speed);
        MotEvent_Footstep(0x4C, o, 4, speed);
        break;
    /* 1 footstep. */
    case 0x2DF:
        MotEvent_Footstep(0x18, o, 4, speed);
        break;
    /* 1 footstep. */
    case 0x2E3:
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2F8:
        MotEvent_Footstep(0xF, o, 0, speed);
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x302:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    /* Same events as motion 0x302. */
    case 0x303:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x305:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    /* Same events as motion 0x305. */
    case 0x306:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x307:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    /* Same events as motion 0x307. */
    case 0x308:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    /* 5 footsteps. */
    case 0x309:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x8A, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    /* 5 footsteps. */
    case 0x30A:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x88, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    /* Same events as motion 0x26B. */
    case 0x30B:
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x30E:
        MotEvent_Footstep(0x14E, o, 0, speed);
        MotEvent_Footstep(0x178, o, 0, speed);
        MotEvent_Sound(0x3E, o, 0, 6, speed);
        break;
    /* 3 footsteps. */
    case 0x318:
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        MotEvent_Footstep(0x7D, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x319:
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x3F, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x355:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    /* Same events as motion 0x355. */
    case 0x357:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    /* Same events as motion 0x160. */
    case 0x358:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    /* Same events as motion 0x223. */
    case 0x35A:
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    /* 10 footsteps. */
    case 0x364:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAA, o, 0, speed);
        MotEvent_Footstep(0xD5, o, 0, speed);
        MotEvent_Footstep(0xE4, o, 0, speed);
        MotEvent_Footstep(0xFD, o, 0, speed);
        MotEvent_Footstep(0x195, o, 0, speed);
        MotEvent_Footstep(0x1B5, o, 0, speed);
        break;
    /* 7 footsteps. */
    case 0x379:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x6C, o, 0, speed);
        MotEvent_Footstep(0x78, o, 0, speed);
        MotEvent_Footstep(0x9E, o, 0, speed);
        MotEvent_Footstep(0xB0, o, 0, speed);
        break;
    /* 4 footsteps, 1 sound. */
    case 0x37A:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Footstep(0x86, o, 0, speed);
        MotEvent_Footstep(0xBC, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x37B:
        MotEvent_Sound(0, o, 2, 3, speed);
        break;
    /* 1 sound. */
    case 0x37F:
        MotEvent_Sound(0, o, 2, 1, speed);
        break;
    /* 2 footsteps, 1 sound. */
    case 0x380:
        MotEvent_Footstep(0x154, o, 0, speed);
        MotEvent_Footstep(0x180, o, 0, speed);
        MotEvent_Sound(0x4A, o, 0, 6, speed);
        break;
    /* 4 footsteps. */
    case 0x381:
        MotEvent_Footstep(0xD7, o, 0, speed);
        MotEvent_Footstep(0xEE, o, 0, speed);
        MotEvent_Footstep(0x129, o, 0, speed);
        MotEvent_Footstep(0x139, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x382:
        MotEvent_Footstep(0xD, o, 0, speed);
        MotEvent_Footstep(0x7F, o, 0, speed);
        MotEvent_Footstep(0x150, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x383:
        MotEvent_Sound(0, o, 0, 5, speed);
        break;
    /* 1 footstep. */
    case 0x385:
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    /* 4 footsteps, 1 sound. */
    case 0x386:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Sound(0x24, o, 2, 3, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x4C, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x38E:
        MotEvent_Footstep(0x1C, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x97:
        MotEvent_Footstep(0x4C, o, 0, speed);
        MotEvent_Footstep(0x86, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xAA:
        MotEvent_Footstep(0x19, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xB2:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xBA:
        MotEvent_Footstep(0xBC, o, 0, speed);
        MotEvent_Footstep(0xFC, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x399:
        MotEvent_Sound(0xE, o, 2, 8, speed);
        break;
    /* 2 sounds. */
    case 0x39A:
        MotEvent_Sound(0xA, o, 2, 8, speed);
        MotEvent_Sound(0x26, o, 2, 0xC, speed);
        break;
    /* Same events as motion 0x39A. */
    case 0x39B:
        MotEvent_Sound(0xA, o, 2, 8, speed);
        MotEvent_Sound(0x26, o, 2, 0xC, speed);
        break;
    /* 1 footstep. */
    case 0x39E:
        MotEvent_Footstep(4, o, 0, speed);
        break;
    /* 2 sounds, 1 weapon animation-set change. */
    case 0x18D:
        request_sound_on_frame_crossing(0x1E, o, 0, 4, speed);
        request_sound_on_frame_crossing(0x20, o, 0, 4, speed);
        MotEvent_SelectWeaponMotionSet(0, o, 2, 0, speed);
        break;
    /* 1 sound, 1 weapon animation-set change. */
    case 0x18E:
        request_sound_on_frame_crossing(0xA, o, 0, 2, speed);
        MotEvent_SelectWeaponMotionSet(0, o, 3, 0, speed);
        break;
    case 0x190:
        break;
    /* 1 sound. */
    case 0x191:
        request_sound_on_frame_crossing(0x10, o, 0, 0x19, speed);
        break;
    /* 1 held-weapon effect timer, and 1 sound only for a weapon with flag 0x20. */
    case 0x192:
        MotEvent_SetHeldWeaponEffectTimer(0, o, 0, speed);
        if (gWeapons[(u16)o->weaponKind].flags & 0x20) {
            request_sound_on_frame_crossing(0xA, o, 0, 7, speed);
        }
        break;
    /* 1 sound, 1 weapon animation-set change. */
    case 0x193:
        request_sound_on_frame_crossing(0xA, o, 0, 0x18, speed);
        MotEvent_SelectWeaponMotionSet(0x22, o, 5, 0, speed);
        break;
    }
    /* then the list motion sets 0 and 1 share */
    MotEvent_RunSecondTrackMotions(o, speed);
}

/* File 1's list of layer-1 animations that motion sets 0 and 1 share: their footsteps, sounds, attack events and
   effects.
   The game's data names none of the animations; judged by their events, they are the characters' moves on foot, weapon
   swings and shots, door openings and item uses. What the player sees and hears: the footsteps, swing and shot
   sounds, door sounds and small effects, each on its frame of the move.
   When the game runs it: once a frame, at the end of Char_PlayMotionSet0Events and Char_PlayMotionSet1Events.
   In: o, the character; speed, animation frames this frame. Out: nothing. File 2's copy is MotionEvents_005755B0
   (motion_events_f2.c).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void MotEvent_RunSecondTrackMotions(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 effect. */
    case 0xF2:
        MotEvent_Effect(0x1A, o, 0, 0xC, 1, speed);
        break;
    /* 1 sound, 1 attack event. */
    case 0xF3:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(0xA, o, 0, 0x7A, speed);
        break;
    /* 1 footstep. */
    case 0xD8:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0xD9:
        MotEvent_Footstep(0x17, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xF5:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    /* 4 footsteps, 2 sounds, 2 attack events. */
    case 0xF6:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        MotEvent_Sound(0x14, o, 0, 0x15, speed);
        MotEvent_Attack(0x14, o, 0, 0xC9, speed);
        MotEvent_Sound(0x2A, o, 0, 0x15, speed);
        MotEvent_Attack(0x2A, o, 0, 0xCA, speed);
        break;
    /* 2 footsteps. */
    case 0x160:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x161:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x162:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x164:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x21, o, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x169:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x52, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x16D:
        MotEvent_Footstep(0x23, o, 0, speed);
        MotEvent_Footstep(0x120, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x16E:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0xE6, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x185:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x186:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1B5:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x17, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1B8:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1BD:
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    /* Same events as motion 0x185. */
    case 0x1BE:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x1F4:
        MotEvent_Footstep(2, o, 2, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x25, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x34B:
        MotEvent_Footstep(0, o, 2, speed);
        break;
    /* 3 footsteps. */
    case 0x2E6:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x58, o, 2, speed);
        break;
    /* 2 footsteps. */
    case 0x2E7:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2E8:
        MotEvent_Footstep(0x15, o, 0, speed);
        break;
    /* 1 footstep, 1 sound. */
    case 0x2E9:
        MotEvent_Footstep(0xDA, o, 0, speed);
        MotEvent_Sound(0x60, o, 0, 6, speed);
        break;
    /* 2 footsteps. */
    case 0x2EA:
        MotEvent_Footstep(0x3E, o, 0, speed);
        MotEvent_Footstep(0x9B, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2EB:
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0xA6, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2EC:
        MotEvent_Footstep(0x56, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2ED:
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x2EE:
        MotEvent_Footstep(0, o, 0, speed);
        MotEvent_Footstep(0x41, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2EF:
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2F0:
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    /* Same events as motion 0xD8. */
    case 0x2F1:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2F2:
        MotEvent_Footstep(0x1A, o, 0, speed);
        break;
    /* Same events as motion 0x162. */
    case 0x2F3:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2F5:
        MotEvent_Footstep(0x4E, o, 0, speed);
        MotEvent_Footstep(0x88, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2F6:
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2F7:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    /* Same events as motion 0xD8. */
    case 0x2F9:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    /* Same events as motion 0xD8. */
    case 0x2FA:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2F8:
        MotEvent_Footstep(0xF, o, 0, speed);
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2FE:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x2FF:
        MotEvent_Sound(0x82, o, 0, 6, speed);
        break;
    /* 3 footsteps. */
    case 0x318:
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        MotEvent_Footstep(0x7D, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x319:
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x3F, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x352:
        request_bank2_sound_on_frame_crossing(0x20, o, 0x41, speed);
        break;
    /* 1 footstep. */
    case 0x355:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    /* Same events as motion 0x355. */
    case 0x357:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    /* Same events as motion 0x162. */
    case 0x358:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    /* 1 footstep. */
    case 0x35B:
        MotEvent_Footstep(0x1C, o, 0, speed);
        break;
    /* Same events as motion 0xD8. */
    case 0x35F:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    /* 1 sound. */
    case 0x395:
        request_bank2_sound_on_frame_crossing(0, o, 0x3D, speed);
        break;
    /* 1 footstep. */
    case 0x39E:
        MotEvent_Footstep(6, o, 0, speed);
        break;
    }
}

/* The motion events of kind 2 (a dog, Cerberus; see Char_RunMotionEvents): attacks, effects and sounds of animations 2,
   5 and 8. Each animation has a twin 0x32 higher (0x34, 0x37, 0x3A) with the same events.
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void dispatch_three_paired_motion_node(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 sound, 1 attack event. */
    case 2:
    case 0x34:
        MotEvent_Sound(0x32, o, 2, 3, speed);
        MotEvent_Attack(0x32, o, 0, 0x7A, speed);
        break;
    /* 1 effect, 1 attack event. */
    case 5:
    case 0x37:
        MotEvent_Effect(0x4E, o, 1, 0, 0, speed);
        MotEvent_Attack(0x4E, o, 0, 0x7A, speed);
        break;
    /* 2 sounds, 2 effects. */
    case 8:
    case 0x3A:
        MotEvent_Effect(0x4E, o, 0, 0xF, 1, speed);
        MotEvent_Effect(0x78, o, 0, 0xF, 1, speed);
        MotEvent_Sound(0x4E, o, 2, 1, speed);
        MotEvent_Sound(0x78, o, 2, 1, speed);
        break;
    }
}

/* Does nothing: the motion events of kind 5 (a crow; Char_RunMotionEvents calls it; that kind has no events).
   Name: an address name from a fan's label list (a plain name is still to come).

   Games: File 1 only.
   Versions: Japanese. */
void motion_event_callback_59fca0_no_op(void) {
}

/* The motion events of kind 0x10 (an enemy type not identified yet; see Char_RunMotionEvents) in File 1: an effect
   during animations 1 and 4 (and their twins 0x33 and 0x36).
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing. File 2's copy is MotionEvents_00576BA0.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void motion1_4_node_effect_profile1_schedules(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 effect. */
    case 1:
    case 0x33:
        MotEvent_Effect(0x4C, o, 0, 0xA, 1, speed);
        break;
    /* 1 effect. */
    case 4:
    case 0x36:
        MotEvent_Effect(0x80, o, 0, 0xA, 1, speed);
        break;
    }
}

/* The motion events of kind 0x12 (an enemy type not identified yet; see Char_RunMotionEvents): effects during
   animations 1, 4, 0xC, 0xF and 0x16 (and their twins 0x32 higher).
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void dispatch_five_paired_motion_node15(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 effect. */
    case 1:
    case 0x33:
        MotEvent_Effect(0x38, o, 0, 0x15, 1, speed);
        break;
    /* 1 effect. */
    case 4:
    case 0x36:
        MotEvent_Effect(0x60, o, 1, 0, 0, speed);
        break;
    /* 1 effect. */
    case 0xC:
    case 0x3E:
        MotEvent_Effect(0x2E, o, 0, 0x15, 1, speed);
        break;
    /* 1 effect. */
    case 0xF:
    case 0x41:
        MotEvent_Effect(0x50, o, 1, 0, 0, speed);
        break;
    /* 2 effects. */
    case 0x16:
    case 0x48:
        MotEvent_Effect(0x20, o, 0, 0x15, 1, speed);
        MotEvent_Effect(0x88, o, 0, 0x15, 1, speed);
        break;
    }
}

/* The motion events of kind 0x16 (an Alpha Hunter; see Char_RunMotionEvents) in File 1: footsteps and effects of
   animations 1 and 2 (and their twins 0x33 and 0x34).
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing. File 2's copy is MotionEvents_00576FC0.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void MotEvent_RunLongPairedMotions(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 5 footsteps, 8 effects. */
    case 1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0xA, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0x14, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x28, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0x3C, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x50, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x64, o, 0, 0xB, 1, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        MotEvent_Footstep(0xD8, o, 2, speed);
        MotEvent_Footstep(0x104, o, 2, speed);
        MotEvent_SpawnEffect41(0xD8, o, 0, speed);
        break;
    /* 5 footsteps, 8 effects. */
    case 2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0xA, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0x14, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x28, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0x3C, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x50, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x64, o, 0, 0xB, 1, speed);
        MotEvent_Footstep(0x2C, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x58, o, 0, speed);
        MotEvent_Footstep(0xD4, o, 2, speed);
        MotEvent_Footstep(0xFE, o, 2, speed);
        MotEvent_SpawnEffect41(0xD4, o, 0, speed);
        break;
    }
}

/* The motion events of kind 0x1A (a Neptune, the shark; see Char_RunMotionEvents) in File 1: a footstep in animations 1
   and 2 (and their twins 0x33 and 0x34).
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing. File 2's copy is func_005772D0.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void motion1_2_kind2_audio_at_variant_frame(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 footstep. */
    case 1:
    case 0x33:
        MotEvent_Footstep(0x24, o, 2, speed);
        break;
    /* 1 footstep. */
    case 2:
    case 0x34:
        MotEvent_Footstep(0x28, o, 2, speed);
        break;
    }
}

/* The motion events of kind 0x1B (a Leech Man; see Char_RunMotionEvents): sounds, attacks and effects of animations 2,
   3, 4, 6, 7 and 8 (and their twins 0x32 higher).
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void dispatch_six_paired_motion_node_audio(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 sound, 1 attack event. */
    case 4:
    case 0x36:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(0xA, o, 0, 0x7A, speed);
        break;
    /* 1 sound, 1 attack event. */
    case 8:
    case 0x3A:
        MotEvent_Sound(0x2E, o, 2, 3, speed);
        MotEvent_Attack(0x28, o, 0, 0x7B, speed);
        break;
    /* 1 effect. */
    case 2:
    case 0x34:
        MotEvent_Effect(0x1A, o, 0, 0x10, 1, speed);
        break;
    /* 1 effect. */
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0xC, 1, speed);
        break;
    /* 1 effect. */
    case 6:
    case 0x38:
        MotEvent_Effect(0x26, o, 0, 0xC, 2, speed);
        break;
    /* 1 effect. */
    case 7:
    case 0x39:
        MotEvent_Effect(0x26, o, 0, 0x10, 2, speed);
        break;
    }
}

/* The motion events of kind 0x1D (a G mutant; see Char_RunMotionEvents) in File 1: a footstep and an effect in
   animations 1 and 2 (and their twins 0x33 and 0x34).
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing. File 2's copy is func_005774F0.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void motion1_2_paired_kind2_audio(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 footstep, 1 effect. */
    case 1:
    case 2:
        MotEvent_Footstep(0x16, o, 2, speed);
        MotEvent_SpawnEffect41(0x16, o, 0, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x33:
    case 0x34:
        MotEvent_Footstep(0x18, o, 2, speed);
        MotEvent_SpawnEffect41(0x18, o, 0, speed);
        break;
    }
}

/* Does nothing: the motion events of kind 0x23 (an enemy type not identified yet; Char_RunMotionEvents calls it; that
   kind has no events).
   Name: an address name from a fan's label list (a plain name is still to come).

   Games: File 1 only.
   Versions: Japanese. */
void motion_event_callback_5a04e0_no_op(void) {
}

/* The motion events of kind 0x24 (a Scissor Tail; see Char_RunMotionEvents): effects or a sound in animations 1, 2, 3
   and 6 (and their twins 0x32 higher).
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void dispatch_four_paired_motion_node14(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 effect. */
    case 1:
    case 0x33:
        MotEvent_Effect(0xA, o, 0, 0x14, 1, speed);
        break;
    /* 1 sound. */
    case 2:
    case 0x34:
        MotEvent_Sound(0x3C, o, 2, 3, speed);
        break;
    /* 1 effect. */
    case 6:
    case 0x38:
        MotEvent_Effect(0x64, o, 1, 0, 0, speed);
        break;
    /* 1 effect. */
    case 3:
    case 0x35:
        MotEvent_Effect(0x42, o, 0, 0x14, 3, speed);
        break;
    }
}

/* The motion events of kind 0x2B (a Thanatos; see Char_RunMotionEvents) in File 1: footsteps in animations 1 to 4 (and
   their twins 0x33 to 0x36).
   When the game runs it: once a frame for a character playing that kind's animations. In: o, the character; speed. Out:
   nothing. File 2's copy is MotionEvents_00578280.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void dispatch_four_paired_motion_kind2_audio(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 2 footsteps. */
    case 1:
    case 0x33:
        MotEvent_Footstep(0x106, o, 2, speed);
        MotEvent_Footstep(0x13E, o, 2, speed);
        break;
    /* 2 footsteps. */
    case 2:
    case 0x34:
        MotEvent_Footstep(0xF2, o, 2, speed);
        MotEvent_Footstep(0x154, o, 2, speed);
        break;
    /* 1 footstep. */
    case 3:
    case 0x35:
        MotEvent_Footstep(0x16, o, 2, speed);
        break;
    /* Same events as motion 3. */
    case 4:
    case 0x36:
        MotEvent_Footstep(0x16, o, 2, speed);
        break;
    }
}

/* Does nothing: the scenario motion events of scenario 0 (no scenario) (MotionEvents_00570310 calls it there; that
   scenario has no events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0920_no_op(void) {
}

/* The scenario motion events of scenario 1 (Outbreak): while a character plays animation 0x640, a sound plays at its
   position as the animation passes frame 60 (sound 0x34 in File 1, 0x103 in File 2).
   When the game runs it: once a frame for a character on motion set 10 in that scenario (MotionEvents_00570310).
   In: o, the character; speed. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the sound number (0x34, 0x103).

   Games: Both games.
   Versions: Japanese. */
void scenario_one_motion640_position_audio34(DrawObjFull *o, f32 speed) {
    /* match: (kept this way to rebuild the original exactly) a switch with one case, where an if would come out as
       other machine code; the game plays the same. */
    switch (o->motionTracks[1].motion) {
    /* 1 sound, as the animation passes frame 60. */
    case 0x640:
        if (Motion_PassesFrame(o, 1, 60.0f, speed)) {
            request_bank2_sound_remapped(o->pos, VER(0x34, 0x103));
        }
        break;
    }
}

/* Does nothing: the scenario motion events of scenario 2, Hellfire (MotionEvents_00570310 calls it there; that
   scenario has no events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0990_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 4 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a09a0_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 6, End Of The Road (MotionEvents_00570310 calls it there; that
   scenario has no events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a09b0_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 10, Underbelly (MotionEvents_00570310 calls it there; that
   scenario has no events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a09c0_no_op(void) {
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_events_f2.c. */
/* Does nothing: the scenario motion events of scenario 15, Desperate Times (MotionEvents_00570310 calls it there; that
   scenario has no events of its own). File 2's own copy is in motion_events_f2.c.
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: File 1 only.
   Versions: Japanese. */
void motion_event_callback_5a09d0_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 16 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a09e0_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 18 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a09f0_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 19 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0a00_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 24 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0a10_no_op(void) {
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_events_f2.c. */
/* Does nothing: the scenario motion events of scenario 26, Flashback (MotionEvents_00570310 calls it there; that
   scenario has no events of its own). File 2's own copy is in motion_events_f2.c.
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: File 1 only.
   Versions: Japanese. */
void motion_event_callback_5a0a20_no_op(void) {
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/scenario_footsteps_f2.c. */
/* The scenario motion events of scenario 28 (The Hive) in File 1: footsteps during animations 0x64A and 0x64B, two
   walking animations only that scenario uses (which scenes play them has not been checked).
   When the game runs it: once a frame for a character on motion set 10 in that scenario (MotionEvents_00570310).
   In: o, the character; speed. Out: nothing. File 2's copy is in scenario_footsteps_f2.c.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayMotion64A64BFootsteps(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    case 0:
        break;
    /* 3 footsteps. */
    case 0x64A:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x27, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    /* 5 footsteps. */
    case 0x64B:
        MotEvent_Footstep(0x5D, o, 0, speed);
        MotEvent_Footstep(0x7F, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        MotEvent_Footstep(0xC5, o, 0, speed);
        MotEvent_Footstep(0xDC, o, 0, speed);
        break;
    }
}

/* Does nothing: the scenario motion events of scenario 32 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0b30_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 34 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0b40_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 35, Below Freezing Point (MotionEvents_00570310 calls it there;
   that scenario has no events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0b50_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 37 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0b60_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 39 (MotionEvents_00570310 calls it there; that scenario has no
   events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0b70_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 40, Wild Things (MotionEvents_00570310 calls it there; that
   scenario has no events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0b80_no_op(void) {
}

/* Does nothing: the scenario motion events of scenario 41, Decisions Decisions (MotionEvents_00570310 calls it there;
   that scenario has no events of its own).
   Name: from a fan's label list; the number in it is where File 1 keeps the function, so it says nothing of what
   it does.

   Games: Both games.
   Versions: Japanese. */
void motion_event_callback_5a0b90_no_op(void) {
}
