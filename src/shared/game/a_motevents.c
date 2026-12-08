/* GAME.BIN: the motion events of the characters' frames: which footstep, sound, attack and effect plays at which
   frame of which motion (the motion number is the halfword at 0x212). Each takes the character and the playback
   speed (f12) and hands both on. */

#include "common.h"
#include "object.h"

void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);

/* For four pairs of motions, plays the footstep sounds that go with each. */
void dispatch_four_paired_motion_kind2_audio(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Footstep(0x106, o, 2, speed);
        MotEvent_Footstep(0x13E, o, 2, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Footstep(0xF2, o, 2, speed);
        MotEvent_Footstep(0x154, o, 2, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Footstep(0x16, o, 2, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Footstep(0x16, o, 2, speed);
        break;
    }
}

/* For motions 1 and 2 (and their paired motions), plays a footstep sound. */
void motion1_2_kind2_audio_at_variant_frame(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Footstep(0x24, o, 2, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Footstep(0x28, o, 2, speed);
        break;
    }
}

/* For motions 1 and 4 (and their paired motions), schedules an effect on a node. */
void motion1_4_node_effect_profile1_schedules(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Effect(0x4C, o, 0, 0xA, 1, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Effect(0x80, o, 0, 0xA, 1, speed);
        break;
    }
}

/* For motions 1 and 2 and their paired motions, plays a footstep sound and starts a node effect. */
void motion1_2_paired_kind2_audio(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 2:
        MotEvent_Footstep(0x16, o, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        MotEvent_Footstep(0x18, o, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, o, 0, speed);
        break;
    }
}

/* For four pairs of motions, starts the effect or sound that goes with each on node 0x14. */
void dispatch_four_paired_motion_node14(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Effect(0xA, o, 0, 0x14, 1, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Sound(0x3C, o, 2, 3, speed);
        break;
    case 6:
    case 0x38:
        MotEvent_Effect(0x64, o, 1, 0, 0, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Effect(0x42, o, 0, 0x14, 3, speed);
        break;
    }
}

/* In scenario 0x1C, plays the footstep sounds of motions 0x64A and 0x64B. */
void scenario1c_motion64a64b_kind0_audio(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0:
        break;
    case 0x64A:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x27, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x64B:
        MotEvent_Footstep(0x5D, o, 0, speed);
        MotEvent_Footstep(0x7F, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        MotEvent_Footstep(0xC5, o, 0, speed);
        MotEvent_Footstep(0xDC, o, 0, speed);
        break;
    }
}

/* For three pairs of motions, plays the attack, effect and sound events that go with each. */
void dispatch_three_paired_motion_node(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 2:
    case 0x34:
        MotEvent_Sound(0x32, o, 2, 3, speed);
        MotEvent_Attack(0x32, o, 0, 0x7A, speed);
        break;
    case 5:
    case 0x37:
        MotEvent_Effect(0x4E, o, 1, 0, 0, speed);
        MotEvent_Attack(0x4E, o, 0, 0x7A, speed);
        break;
    case 8:
    case 0x3A:
        MotEvent_Effect(0x4E, o, 0, 0xF, 1, speed);
        MotEvent_Effect(0x78, o, 0, 0xF, 1, speed);
        MotEvent_Sound(0x4E, o, 2, 1, speed);
        MotEvent_Sound(0x78, o, 2, 1, speed);
        break;
    }
}

/* For five pairs of motions, starts the effects that go with each on node 0x15. */
void dispatch_five_paired_motion_node15(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Effect(0x38, o, 0, 0x15, 1, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Effect(0x60, o, 1, 0, 0, speed);
        break;
    case 0xC:
    case 0x3E:
        MotEvent_Effect(0x2E, o, 0, 0x15, 1, speed);
        break;
    case 0xF:
    case 0x41:
        MotEvent_Effect(0x50, o, 1, 0, 0, speed);
        break;
    case 0x16:
    case 0x48:
        MotEvent_Effect(0x20, o, 0, 0x15, 1, speed);
        MotEvent_Effect(0x88, o, 0, 0x15, 1, speed);
        break;
    }
}

/* For six pairs of motions, plays the sound, attack and effect events that go with each. */
void dispatch_six_paired_motion_node_audio(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 4:
    case 0x36:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(0xA, o, 0, 0x7A, speed);
        break;
    case 8:
    case 0x3A:
        MotEvent_Sound(0x2E, o, 2, 3, speed);
        MotEvent_Attack(0x28, o, 0, 0x7B, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Effect(0x1A, o, 0, 0x10, 1, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0xC, 1, speed);
        break;
    case 6:
    case 0x38:
        MotEvent_Effect(0x26, o, 0, 0xC, 2, speed);
        break;
    case 7:
    case 0x39:
        MotEvent_Effect(0x26, o, 0, 0x10, 2, speed);
        break;
    }
}
