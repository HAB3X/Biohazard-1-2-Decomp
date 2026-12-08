// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* File 2 motion event schedules: for the motion a character plays (and its second motion), they play the footsteps,
   sounds, attacks and effects at their frames. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void create_class_two_actor_callback_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void func_0056AB70(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void func_0056AC10(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void func_0056B5B0(s32 frame, DrawObjFull *o, s32 a, f32 *pos, s32 b, f32 scale, f32 speed);
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);

/* Plays the footsteps, sounds and effects of the largest group of motions (0x1 to 0x39E), by motion id. */
void MotionEvents_005755B0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0xA9:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        func_0056AB70(98, o, 0, 0, speed);
        func_0056AB70(126, o, 0, 0, speed);
        break;
    case 0xAC:
        func_0056AB70(29, o, 0, 0, speed);
        func_0056AB70(50, o, 0, 0, speed);
        break;
    case 0xAD:
        func_0056AB70(39, o, 0, 0, speed);
        func_0056AB70(72, o, 0, 0, speed);
        func_0056AB70(113, o, 0, 0, speed);
        func_0056AB70(150, o, 0, 0, speed);
        break;
    case 0xAE:
        func_0056AB70(12, o, 0, 0, speed);
        func_0056AB70(70, o, 0, 0, speed);
        func_0056AB70(104, o, 0, 0, speed);
        func_0056AB70(141, o, 0, 0, speed);
        break;
    case 0xB9:
        func_0056AB70(10, o, 0, 0, speed);
        func_0056AB70(42, o, 0, 0, speed);
        break;
    case 0xBC:
        func_0056AB70(44, o, 0, 0, speed);
        break;
    case 0xBD:
        func_0056AB70(6, o, 0, 0, speed);
        func_0056AB70(51, o, 0, 0, speed);
        func_0056AB70(84, o, 0, 0, speed);
        func_0056AB70(134, o, 0, 0, speed);
        break;
    case 0xBE:
        func_0056AB70(55, o, 0, 0, speed);
        func_0056AB70(82, o, 0, 0, speed);
        func_0056AB70(134, o, 0, 0, speed);
        func_0056AB70(163, o, 0, 0, speed);
        break;
    case 0xF2:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    case 0xF3:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(10, o, 0, 122, speed);
        break;
    case 0xD8:
        func_0056AB70(10, o, 0, 0, speed);
        break;
    case 0xD9:
        func_0056AB70(23, o, 0, 0, speed);
        break;
    case 0xF5:
        func_0056AB70(34, o, 0, 0, speed);
        func_0056AB70(66, o, 0, 0, speed);
        break;
    case 0xF6:
        func_0056AB70(36, o, 0, 0, speed);
        func_0056AB70(74, o, 0, 0, speed);
        func_0056AB70(110, o, 0, 0, speed);
        func_0056AB70(162, o, 0, 0, speed);
        MotEvent_Sound(20, o, 0, 21, speed);
        MotEvent_Attack(20, o, 0, 201, speed);
        MotEvent_Sound(42, o, 0, 21, speed);
        MotEvent_Attack(42, o, 0, 202, speed);
        break;
    case 0x160:
        func_0056AB70(22, o, 0, 0, speed);
        func_0056AB70(54, o, 0, 0, speed);
        break;
    case 0x161:
        func_0056AB70(24, o, 0, 0, speed);
        func_0056AB70(46, o, 0, 0, speed);
        func_0056AB70(140, o, 0, 0, speed);
        break;
    case 0x162:
        func_0056AB70(20, o, 0, 0, speed);
        break;
    case 0x164:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(18, o, 0, 0, speed);
        func_0056AB70(33, o, 0, 0, speed);
        break;
    case 0x169:
        func_0056AB70(22, o, 0, 0, speed);
        func_0056AB70(34, o, 0, 0, speed);
        func_0056AB70(54, o, 0, 0, speed);
        func_0056AB70(82, o, 0, 0, speed);
        break;
    case 0x16D:
        func_0056AB70(35, o, 0, 0, speed);
        func_0056AB70(288, o, 0, 0, speed);
        break;
    case 0x16E:
        func_0056AB70(34, o, 0, 0, speed);
        func_0056AB70(230, o, 0, 0, speed);
        break;
    case 0x185:
        func_0056AB70(16, o, 0, 0, speed);
        func_0056AB70(36, o, 0, 0, speed);
        break;
    case 0x186:
        func_0056AB70(24, o, 0, 0, speed);
        func_0056AB70(40, o, 0, 0, speed);
        break;
    case 0x18D:
        MotEvent_Effect(20, o, 8, 0, 0, speed);
        break;
    case 0x1B5:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(23, o, 0, 0, speed);
        break;
    case 0x1B8:
        func_0056AB70(12, o, 0, 0, speed);
        func_0056AB70(32, o, 0, 0, speed);
        break;
    case 0x1BD:
        func_0056AB70(32, o, 0, 0, speed);
        func_0056AB70(46, o, 0, 0, speed);
        break;
    case 0x1BE:
        func_0056AB70(16, o, 0, 0, speed);
        func_0056AB70(36, o, 0, 0, speed);
        break;
    case 0x1F4:
        func_0056AB70(2, o, 2, 0, speed);
        func_0056AB70(34, o, 0, 0, speed);
        func_0056AB70(37, o, 0, 0, speed);
        break;
    case 0x34B:
        func_0056AB70(0, o, 2, 0, speed);
        break;
    case 0x2E6:
        func_0056AB70(22, o, 0, 0, speed);
        func_0056AB70(34, o, 0, 0, speed);
        func_0056AB70(88, o, 2, 0, speed);
        break;
    case 0x2E7:
        func_0056AB70(28, o, 0, 0, speed);
        func_0056AB70(48, o, 0, 0, speed);
        break;
    case 0x2E8:
        func_0056AB70(21, o, 0, 0, speed);
        break;
    case 0x2E9:
        func_0056AB70(218, o, 0, 0, speed);
        MotEvent_Sound(96, o, 0, 6, speed);
        break;
    case 0x2EA:
        func_0056AB70(62, o, 0, 0, speed);
        func_0056AB70(155, o, 0, 0, speed);
        break;
    case 0x2EB:
        func_0056AB70(70, o, 0, 0, speed);
        func_0056AB70(166, o, 0, 0, speed);
        break;
    case 0x2EC:
        func_0056AB70(86, o, 0, 0, speed);
        func_0056AB70(172, o, 0, 0, speed);
        break;
    case 0x2ED:
        func_0056AB70(70, o, 0, 0, speed);
        func_0056AB70(150, o, 0, 0, speed);
        break;
    case 0x2EE:
        func_0056AB70(0, o, 0, 0, speed);
        func_0056AB70(65, o, 0, 0, speed);
        func_0056AB70(140, o, 0, 0, speed);
        break;
    case 0x2EF:
        func_0056AB70(90, o, 0, 0, speed);
        break;
    case 0x2F0:
        func_0056AB70(32, o, 0, 0, speed);
        break;
    case 0x2F1:
        func_0056AB70(10, o, 0, 0, speed);
        break;
    case 0x2F2:
        func_0056AB70(26, o, 0, 0, speed);
        break;
    case 0x2F3:
        func_0056AB70(20, o, 0, 0, speed);
        break;
    case 0x2F5:
        func_0056AB70(78, o, 0, 0, speed);
        func_0056AB70(136, o, 0, 0, speed);
        break;
    case 0x2F6:
        func_0056AB70(18, o, 0, 0, speed);
        break;
    case 0x2F7:
        func_0056AB70(16, o, 0, 0, speed);
        break;
    case 0x2F9:
        func_0056AB70(10, o, 0, 0, speed);
        break;
    case 0x2FA:
        func_0056AB70(10, o, 0, 0, speed);
        break;
    case 0x2F8:
        func_0056AB70(14, o, 0, 0, speed);
        func_0056AB70(20, o, 0, 0, speed);
        func_0056AB70(30, o, 0, 0, speed);
        break;
    case 0x2FE:
        func_0056AB70(54, o, 0, 0, speed);
        func_0056AB70(60, o, 0, 0, speed);
        break;
    case 0x2FF:
        MotEvent_Sound(130, o, 0, 6, speed);
        break;
    case 0x318:
        func_0056AB70(72, o, 0, 0, speed);
        func_0056AB70(96, o, 0, 0, speed);
        func_0056AB70(125, o, 0, 0, speed);
        break;
    case 0x319:
        func_0056AB70(60, o, 0, 0, speed);
        func_0056AB70(63, o, 0, 0, speed);
        break;
    case 0x352:
        emit_position_audio_event_on_frame_crossing_candidate(32, o, 50, speed);
        break;
    case 0x355:
        func_0056AB70(25, o, 0, 0, speed);
        break;
    case 0x357:
        func_0056AB70(25, o, 0, 0, speed);
        break;
    case 0x358:
        func_0056AB70(20, o, 0, 0, speed);
        break;
    case 0x35B:
        func_0056AB70(28, o, 0, 0, speed);
        break;
    case 0x35F:
        func_0056AB70(10, o, 0, 0, speed);
        break;
    case 0x394:
        emit_position_audio_event_on_frame_crossing_candidate(68, o, 63, speed);
        break;
    case 0x395:
        emit_position_audio_event_on_frame_crossing_candidate(0, o, 63, speed);
        break;
    case 0x39E:
        func_0056AB70(6, o, 0, 0, speed);
        break;
    }
}

/* Plays the footsteps and effects of the motions 0x12 to 0x52, by motion id. */
void MotionEvents_005764C0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x4:
    case 0x36:
        MotEvent_Sound(26, o, 2, 3, speed);
        MotEvent_Attack(28, o, 0, 122, speed);
        break;
    case 0x5:
    case 0x37:
        MotEvent_Effect(142, o, 1, 0, 0, speed);
        MotEvent_Attack(144, o, 0, 122, speed);
        break;
    case 0x6:
    case 0x38:
        func_0056AB70(76, o, 2, 0, speed);
        break;
    case 0x7:
    case 0x39:
        MotEvent_Sound(60, o, 2, 3, speed);
        MotEvent_Attack(70, o, 0, 124, speed);
        break;
    case 0x8:
    case 0x3A:
        MotEvent_Effect(100, o, 1, 0, 0, speed);
        MotEvent_Attack(102, o, 0, 124, speed);
        break;
    case 0x9:
    case 0x3B:
        MotEvent_Effect(66, o, 0, 17, 3, speed);
        break;
    case 0xB:
    case 0x3D:
        MotEvent_Sound(38, o, 2, 3, speed);
        MotEvent_Attack(40, o, 0, 123, speed);
        break;
    case 0xC:
    case 0x3E:
        MotEvent_Effect(142, o, 1, 0, 0, speed);
        MotEvent_Attack(144, o, 0, 123, speed);
        break;
    case 0xD:
    case 0x3F:
        func_0056AB70(86, o, 2, 0, speed);
        break;
    case 0x10:
    case 0x42:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    case 0x11:
    case 0x43:
        MotEvent_Sound(70, o, 2, 3, speed);
        break;
    case 0x12:
    case 0x44:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    case 0x13:
    case 0x45:
        MotEvent_Effect(26, o, 0, 16, 1, speed);
        break;
    case 0x14:
    case 0x46:
        MotEvent_Effect(38, o, 0, 12, 2, speed);
        break;
    case 0x15:
    case 0x47:
        MotEvent_Effect(38, o, 0, 16, 2, speed);
        break;
    case 0x1A:
    case 0x4C:
        MotEvent_Effect(21, o, 0, 5, 4, speed);
        MotEvent_Effect(37, o, 0, 5, 4, speed);
        MotEvent_Effect(52, o, 0, 5, 4, speed);
        MotEvent_Effect(69, o, 0, 5, 4, speed);
        break;
    case 0x1E:
    case 0x50:
        MotEvent_Effect(38, o, 0, 12, 2, speed);
        break;
    case 0x20:
    case 0x52:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    }
}

/* Plays the footsteps, sounds and effects of the motions 0 to 6 and their 0x30 variants, with the second motion layer handled in the second switch. */
void MotionEvents_00576BA0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        break;
    case 0x2:
    case 0x34:
        func_0056AB70(10, o, 0, 0, speed);
        MotEvent_Effect(10, o, 7, 0, 0, speed);
        func_0056AB70(40, o, 0, 0, speed);
        func_0056AB70(70, o, 0, 0, speed);
        MotEvent_Effect(70, o, 7, 0, 0, speed);
        func_0056AB70(100, o, 0, 0, speed);
        func_0056AB70(140, o, 0, 0, speed);
        MotEvent_Sound(32, o, 2, 1, speed);
        break;
    case 0x3:
    case 0x35:
        func_0056AB70(30, o, 0, 0, speed);
        MotEvent_Effect(30, o, 7, 0, 0, speed);
        break;
    case 0x4:
    case 0x36:
        MotEvent_Effect(21, o, 0, 5, 4, speed);
        MotEvent_Effect(37, o, 0, 5, 4, speed);
        MotEvent_Effect(52, o, 0, 5, 4, speed);
        MotEvent_Effect(69, o, 0, 5, 4, speed);
        break;
    case 0x5:
    case 0x37:
        MotEvent_Sound(0, o, 2, 1, speed);
        break;
    case 0x6:
    case 0x38:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    }
}

/* Plays the footsteps and effects of one motion group (first of three motion groups with the same schedule shape. */
void MotionEvents_00576FC0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        func_0056AB70(40, o, 0, 0, speed);
        func_0056AB70(60, o, 0, 0, speed);
        func_0056AB70(80, o, 0, 0, speed);
        func_0056AB70(216, o, 2, 0, speed);
        func_0056AB70(260, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(216, o, 0, speed);
        break;
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        func_0056AB70(44, o, 0, 0, speed);
        func_0056AB70(68, o, 0, 0, speed);
        func_0056AB70(88, o, 0, 0, speed);
        func_0056AB70(212, o, 2, 0, speed);
        func_0056AB70(254, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(212, o, 0, speed);
        break;
    }
}

/* Plays the timed events of a motion group that also drops a scaled effect at the character's position. */
void MotionEvents_005775B0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        func_0056AB70(6, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(6, o, 0, speed);
        break;
    case 0x2:
    case 0x34:
        func_0056AB70(6, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(6, o, 0, speed);
        break;
    case 0x3:
    case 0x35:
        func_0056AB70(158, o, 2, 0, speed);
        func_0056B5B0(152, o, 146, o->unk38, 0, 1.0f, speed);
        MotEvent_Sound(40, o, 0, 5, speed);
        MotEvent_Effect(154, o, 0, 21, 0, speed);
        MotEvent_Effect(156, o, 0, 24, 0, speed);
        MotEvent_Effect(158, o, 0, 26, 0, speed);
        break;
    case 0x5:
    case 0x6:
        func_0056AB70(22, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(22, o, 0, speed);
        break;
    case 0x37:
    case 0x38:
        func_0056AB70(24, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(24, o, 0, speed);
        break;
    }
}

/* Plays the footsteps and effects of one motion group (second of three motion groups with the same schedule shape. */
void MotionEvents_005777D0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        func_0056AB70(40, o, 0, 0, speed);
        func_0056AB70(60, o, 0, 0, speed);
        func_0056AB70(80, o, 0, 0, speed);
        func_0056AB70(216, o, 2, 0, speed);
        func_0056AB70(260, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(216, o, 0, speed);
        break;
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        func_0056AB70(44, o, 0, 0, speed);
        func_0056AB70(68, o, 0, 0, speed);
        func_0056AB70(88, o, 0, 0, speed);
        func_0056AB70(212, o, 2, 0, speed);
        func_0056AB70(254, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(212, o, 0, speed);
        break;
    }
}

/* Plays the effect schedule of the first motion group of the second bank (effects only, at frames 10, 60, 70 and on). */
void MotionEvents_00577C20(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 10, 1, speed);
        MotEvent_Effect(60, o, 0, 11, 1, speed);
        MotEvent_Effect(70, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        MotEvent_Effect(110, o, 0, 10, 1, speed);
        MotEvent_Effect(170, o, 0, 11, 1, speed);
        MotEvent_Effect(180, o, 0, 10, 1, speed);
        MotEvent_Effect(210, o, 0, 11, 1, speed);
        MotEvent_Effect(220, o, 0, 10, 1, speed);
        MotEvent_Effect(270, o, 0, 11, 1, speed);
        MotEvent_Effect(280, o, 0, 11, 1, speed);
        MotEvent_Effect(290, o, 0, 10, 1, speed);
        MotEvent_Effect(300, o, 0, 11, 1, speed);
        MotEvent_Effect(310, o, 0, 10, 1, speed);
        MotEvent_Effect(320, o, 0, 10, 1, speed);
        MotEvent_Effect(330, o, 0, 11, 1, speed);
        func_0056AB70(50, o, 0, 0, speed);
        func_0056AB70(94, o, 0, 0, speed);
        func_0056AB70(158, o, 0, 0, speed);
        func_0056AB70(202, o, 0, 0, speed);
        func_0056AB70(326, o, 2, 0, speed);
        func_0056AB70(360, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(326, o, 0, speed);
        break;
    case 0x2:
        func_0056AB70(14, o, 0, 0, speed);
        func_0056AB70(38, o, 0, 0, speed);
        break;
    case 0x3:
        func_0056AB70(14, o, 0, 0, speed);
        func_0056AB70(38, o, 0, 0, speed);
        break;
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 10, 1, speed);
        MotEvent_Effect(60, o, 0, 11, 1, speed);
        MotEvent_Effect(70, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        MotEvent_Effect(110, o, 0, 10, 1, speed);
        MotEvent_Effect(170, o, 0, 11, 1, speed);
        MotEvent_Effect(180, o, 0, 10, 1, speed);
        MotEvent_Effect(210, o, 0, 11, 1, speed);
        MotEvent_Effect(220, o, 0, 10, 1, speed);
        MotEvent_Effect(270, o, 0, 11, 1, speed);
        MotEvent_Effect(280, o, 0, 11, 1, speed);
        MotEvent_Effect(290, o, 0, 10, 1, speed);
        MotEvent_Effect(300, o, 0, 11, 1, speed);
        MotEvent_Effect(310, o, 0, 10, 1, speed);
        MotEvent_Effect(320, o, 0, 10, 1, speed);
        MotEvent_Effect(330, o, 0, 11, 1, speed);
        func_0056AB70(44, o, 0, 0, speed);
        func_0056AB70(122, o, 0, 0, speed);
        func_0056AB70(212, o, 0, 0, speed);
        func_0056AB70(262, o, 0, 0, speed);
        func_0056AB70(278, o, 0, 0, speed);
        func_0056AB70(336, o, 2, 0, speed);
        func_0056AB70(354, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(336, o, 0, speed);
        break;
    case 0x34:
        func_0056AB70(20, o, 0, 0, speed);
        func_0056AB70(44, o, 0, 0, speed);
        break;
    case 0x35:
        func_0056AB70(18, o, 0, 0, speed);
        func_0056AB70(32, o, 0, 0, speed);
        break;
    }
}

/* Plays the footstep schedule of the four paired motions 1/0x33, 2/0x34, 3/0x35 and 4/0x36. */
void MotionEvents_00578280(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        func_0056AB70(262, o, 2, 0, speed);
        func_0056AB70(318, o, 2, 0, speed);
        break;
    case 0x2:
    case 0x34:
        func_0056AB70(242, o, 2, 0, speed);
        func_0056AB70(340, o, 2, 0, speed);
        break;
    case 0x3:
    case 0x35:
        func_0056AB70(22, o, 2, 0, speed);
        break;
    case 0x4:
    case 0x36:
        func_0056AB70(22, o, 2, 0, speed);
        break;
    }
}

/* Plays the timed sounds and effects of a small group of motions of the first motion bank. */
void MotionEvents_005783B0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        MotEvent_Sound(0, o, 2, 1, speed);
        func_0056AB70(6, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(6, o, 0, speed);
        break;
    case 0x5:
    case 0x37:
    case 0x6:
    case 0x38:
        break;
    case 0x7:
    case 0x39:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    case 0x9:
    case 0xA:
        func_0056AB70(22, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(22, o, 0, speed);
        break;
    case 0x3B:
    case 0x3C:
        func_0056AB70(24, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(24, o, 0, speed);
        break;
    }
}

/* Plays the footsteps and effects of one motion group (third of three motion groups with the same schedule shape. */
void MotionEvents_00578530(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        func_0056AB70(40, o, 0, 0, speed);
        func_0056AB70(60, o, 0, 0, speed);
        func_0056AB70(80, o, 0, 0, speed);
        func_0056AB70(216, o, 2, 0, speed);
        func_0056AB70(260, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(216, o, 0, speed);
        break;
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        func_0056AB70(44, o, 0, 0, speed);
        func_0056AB70(68, o, 0, 0, speed);
        func_0056AB70(88, o, 0, 0, speed);
        func_0056AB70(212, o, 2, 0, speed);
        func_0056AB70(254, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(212, o, 0, speed);
        break;
    }
}

/* Plays the surface footsteps, sounds and effects of the motions 0x65 to 0x68, 0x12C to 0x135 and 0x172 to 0x17B, by motion id and second motion id. */
void dispatch_ce_three_motion_indexed_surface_audio_and_effect_frame_events_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(34, o, 0, 0, speed);
        func_0056AB70(72, o, 0, 0, speed);
        func_0056AB70(110, o, 0, 0, speed);
        MotEvent_Effect(34, o, 6, 129, 0, speed);
        MotEvent_Effect(72, o, 6, 130, 0, speed);
        MotEvent_Effect(110, o, 6, 129, 0, speed);
        break;
    case 0x66:
        func_0056AB70(28, o, 0, 0, speed);
        func_0056AB70(70, o, 0, 0, speed);
        func_0056AB70(114, o, 0, 0, speed);
        func_0056AB70(160, o, 0, 0, speed);
        MotEvent_Effect(28, o, 6, 65, 0, speed);
        MotEvent_Effect(70, o, 6, 66, 0, speed);
        MotEvent_Effect(114, o, 6, 65, 0, speed);
        MotEvent_Effect(160, o, 6, 66, 0, speed);
        break;
    case 0x67:
        func_0056AB70(28, o, 1, 0, speed);
        func_0056AB70(54, o, 1, 0, speed);
        MotEvent_Sound(58, o, 2, 8, speed);
        MotEvent_Effect(28, o, 6, 129, 0, speed);
        MotEvent_Effect(54, o, 6, 130, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        break;
    case 0x12C:
        MotEvent_Sound(4, o, 2, 8, speed);
        break;
    case 0x130:
        MotEvent_Sound(22, o, 2, 3, speed);
        MotEvent_Attack(30, o, 0, 122, speed);
        func_0056AB70(48, o, 0, 0, speed);
        func_0056AB70(96, o, 0, 0, speed);
        break;
    case 0x133:
        func_0056AB70(38, o, 0, 0, speed);
        func_0056AB70(70, o, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(12, o, 2, 0, speed);
        MotEvent_Attack(20, o, 3, 0, speed);
        break;
    case 0x134:
        func_0056AB70(24, o, 0, 0, speed);
        func_0056AB70(74, o, 0, 0, speed);
        func_0056AB70(102, o, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(18, o, 2, 0, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        break;
    case 0x135:
        func_0056AB70(28, o, 0, 0, speed);
        func_0056AB70(30, o, 0, 0, speed);
        func_0056AB70(82, o, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(30, o, 0, 1, speed);
        MotEvent_Sound(30, o, 2, 3, speed);
        MotEvent_Attack(28, o, 2, 0, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        break;
    case 0x172:
        func_0056AB70(16, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        break;
    case 0x174:
        func_0056AB70(20, o, 0, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x11F:
        func_0056AC10(28, o, 0, 0, speed);
        func_0056AC10(78, o, 0, 0, speed);
        break;
    case 0x120:
        func_0056AC10(28, o, 0, 0, speed);
        func_0056AC10(78, o, 0, 0, speed);
        break;
    case 0x17A:
        func_0056AC10(18, o, 0, 0, speed);
        func_0056AC10(32, o, 0, 0, speed);
        break;
    case 0x17B:
        func_0056AC10(16, o, 0, 0, speed);
        func_0056AC10(22, o, 0, 0, speed);
        break;
    }
}

/* Plays the surface footsteps, sounds and effects of the motions 0x65 to 0x68 and 0x12C to 0x135, by motion id; one sound is picked at random. */
void dispatch_ce_four_motion_indexed_surface_audio_and_effect_frame_events_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(34, o, 0, 0, speed);
        func_0056AB70(76, o, 0, 0, speed);
        MotEvent_Effect(34, o, 6, 129, 0, speed);
        MotEvent_Effect(76, o, 6, 130, 0, speed);
        break;
    case 0x66:
        func_0056AB70(28, o, 0, 0, speed);
        func_0056AB70(70, o, 0, 0, speed);
        func_0056AB70(114, o, 0, 0, speed);
        func_0056AB70(160, o, 0, 0, speed);
        MotEvent_Effect(28, o, 6, 65, 0, speed);
        MotEvent_Effect(70, o, 6, 66, 0, speed);
        MotEvent_Effect(114, o, 6, 65, 0, speed);
        MotEvent_Effect(160, o, 6, 66, 0, speed);
        break;
    case 0x67:
        func_0056AB70(20, o, 1, 0, speed);
        func_0056AB70(42, o, 1, 0, speed);
        MotEvent_Sound(54, o, 2, 8, speed);
        MotEvent_Effect(20, o, 6, 129, 0, speed);
        MotEvent_Effect(42, o, 6, 130, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        break;
    case 0x125:
        create_class_two_actor_callback_on_frame_crossing_candidate(0, o, speed);
        MotEvent_Sound(94, o, 0, 16, speed);
        MotEvent_Sound(182, o, 0, 17, speed);
        break;
    case 0x12C:
        if (func_001ADEF0(1) & 1) {
            MotEvent_Sound(0, o, 0, 18, speed);
        } else {
            MotEvent_Sound(0, o, 0, 19, speed);
        }
        func_0056AB70(32, o, 2, 0, speed);
        break;
    case 0x12D:
        func_0056AB70(40, o, 0, 0, speed);
        break;
    case 0x12E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(30, o, 0, 1, speed);
        MotEvent_Sound(30, o, 2, 3, speed);
        MotEvent_Attack(26, o, 2, 0, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    case 0x12F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(14, o, 0, 1, speed);
        MotEvent_Sound(8, o, 2, 3, speed);
        MotEvent_Attack(12, o, 2, 0, speed);
        MotEvent_Attack(20, o, 3, 0, speed);
        break;
    case 0x130:
        MotEvent_Attack(0, o, 3, 0, speed);
        MotEvent_Sound(14, o, 2, 10, speed);
        MotEvent_Sound(50, o, 2, 10, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    }
}

/* Plays the footsteps, sounds and attacks of its motion group; one attack frame depends on the action step. */
void dispatch_ce_five_motion_events_with_action_byte_selected_effect_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(24, o, 0, 0, speed);
        func_0056AB70(70, o, 0, 0, speed);
        func_0056AB70(116, o, 0, 0, speed);
        MotEvent_Effect(24, o, 6, 129, 0, speed);
        MotEvent_Effect(70, o, 6, 130, 0, speed);
        MotEvent_Effect(116, o, 6, 129, 0, speed);
        break;
    case 0x66:
        func_0056AB70(26, o, 0, 0, speed);
        func_0056AB70(72, o, 0, 0, speed);
        func_0056AB70(118, o, 0, 0, speed);
        func_0056AB70(162, o, 0, 0, speed);
        MotEvent_Effect(26, o, 6, 65, 0, speed);
        MotEvent_Effect(72, o, 6, 66, 0, speed);
        MotEvent_Effect(118, o, 6, 65, 0, speed);
        MotEvent_Effect(162, o, 6, 66, 0, speed);
        break;
    case 0x67:
        func_0056AB70(30, o, 1, 0, speed);
        func_0056AB70(54, o, 1, 0, speed);
        MotEvent_Sound(42, o, 2, 8, speed);
        MotEvent_Effect(30, o, 6, 129, 0, speed);
        MotEvent_Effect(54, o, 6, 130, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        break;
    case 0x12D:
        func_0056AB70(22, o, 0, 0, speed);
        func_0056AB70(68, o, 0, 0, speed);
        MotEvent_Sound(10, o, 2, 3, speed);
        if (o->act[1] == 15) {
            MotEvent_Attack(10, o, 0, 121, speed);
        } else {
            MotEvent_Attack(10, o, 0, 125, speed);
        }
        MotEvent_Attack(22, o, 3, 0, speed);
        break;
    }
}

/* Plays the timed events of the primary and secondary motion of a character, by motion id. */
void dispatch_ce_six_primary_and_secondary_motion_frame_events_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(46, o, 0, 0, speed);
        func_0056AB70(102, o, 0, 0, speed);
        MotEvent_Effect(46, o, 6, 129, 0, speed);
        MotEvent_Effect(102, o, 6, 130, 0, speed);
        break;
    case 0x66:
        func_0056AB70(26, o, 0, 0, speed);
        func_0056AB70(72, o, 0, 0, speed);
        func_0056AB70(118, o, 0, 0, speed);
        func_0056AB70(162, o, 0, 0, speed);
        MotEvent_Effect(26, o, 6, 65, 0, speed);
        MotEvent_Effect(72, o, 6, 66, 0, speed);
        MotEvent_Effect(118, o, 6, 65, 0, speed);
        MotEvent_Effect(162, o, 6, 66, 0, speed);
        break;
    case 0x67:
        func_0056AB70(20, o, 1, 0, speed);
        func_0056AB70(42, o, 1, 0, speed);
        MotEvent_Sound(46, o, 2, 8, speed);
        MotEvent_Effect(20, o, 6, 129, 0, speed);
        MotEvent_Effect(42, o, 6, 130, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        break;
    case 0x172:
        func_0056AB70(20, o, 0, 0, speed);
        break;
    case 0x174:
        func_0056AB70(16, o, 0, 0, speed);
        break;
    case 0x12C:
        func_0056AB70(14, o, 0, 0, speed);
        MotEvent_Sound(16, o, 2, 3, speed);
        break;
    case 0x12D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(14, o, 0, 1, speed);
        MotEvent_Sound(14, o, 2, 3, speed);
        MotEvent_Attack(10, o, 2, 0, speed);
        MotEvent_Attack(18, o, 3, 0, speed);
        break;
    case 0x12E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(18, o, 0, 1, speed);
        MotEvent_Sound(18, o, 2, 3, speed);
        MotEvent_Attack(14, o, 2, 0, speed);
        MotEvent_Attack(22, o, 3, 0, speed);
        break;
    case 0x12F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(10, o, 0, 1, speed);
        MotEvent_Sound(10, o, 2, 3, speed);
        MotEvent_Attack(6, o, 2, 0, speed);
        MotEvent_Attack(14, o, 3, 0, speed);
        break;
    case 0x130:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(30, o, 0, 1, speed);
        MotEvent_Sound(28, o, 2, 3, speed);
        MotEvent_Attack(32, o, 0, 129, speed);
        MotEvent_Attack(38, o, 3, 0, speed);
        MotEvent_Attack(40, o, 0, 129, speed);
        MotEvent_Attack(46, o, 3, 0, speed);
        func_0056AB70(32, o, 0, 0, speed);
        func_0056AB70(104, o, 0, 0, speed);
        func_0056AB70(118, o, 0, 0, speed);
        break;
    case 0x131:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(24, o, 0, 1, speed);
        MotEvent_Sound(22, o, 2, 3, speed);
        MotEvent_Attack(18, o, 2, 0, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    case 0x132:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(18, o, 0, 1, speed);
        MotEvent_Sound(16, o, 2, 3, speed);
        MotEvent_Attack(10, o, 2, 0, speed);
        MotEvent_Attack(28, o, 3, 0, speed);
        func_0056AB70(64, o, 0, 0, speed);
        break;
    case 0x133:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(34, o, 0, 1, speed);
        MotEvent_Sound(24, o, 2, 3, speed);
        MotEvent_Attack(26, o, 0, 130, speed);
        MotEvent_Attack(32, o, 3, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x11F:
        func_0056AC10(28, o, 0, 0, speed);
        func_0056AC10(78, o, 0, 0, speed);
        break;
    case 0x120:
        func_0056AC10(28, o, 0, 0, speed);
        func_0056AC10(78, o, 0, 0, speed);
        break;
    case 0x121:
        func_0056AC10(36, o, 0, 0, speed);
        func_0056AC10(84, o, 0, 0, speed);
        break;
    case 0x122:
        func_0056AC10(48, o, 0, 0, speed);
        func_0056AC10(98, o, 0, 0, speed);
        break;
    case 0x17A:
        func_0056AC10(4, o, 0, 0, speed);
        func_0056AC10(26, o, 0, 0, speed);
        break;
    case 0x17B:
        func_0056AC10(20, o, 0, 0, speed);
        func_0056AC10(36, o, 0, 0, speed);
        break;
    }
}

/* Plays the surface and kind-four event schedule of its motion group, by motion id. */
void dispatch_ce_eight_motion_surface_and_kind_four_event_schedule_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(30, o, 0, 0, speed);
        func_0056AB70(78, o, 0, 0, speed);
        MotEvent_Effect(30, o, 6, 129, 0, speed);
        MotEvent_Effect(78, o, 6, 130, 0, speed);
        break;
    case 0x66:
        func_0056AB70(22, o, 0, 0, speed);
        func_0056AB70(78, o, 0, 0, speed);
        func_0056AB70(132, o, 0, 0, speed);
        func_0056AB70(180, o, 0, 0, speed);
        MotEvent_Effect(22, o, 6, 65, 0, speed);
        MotEvent_Effect(78, o, 6, 66, 0, speed);
        MotEvent_Effect(132, o, 6, 65, 0, speed);
        MotEvent_Effect(180, o, 6, 66, 0, speed);
        break;
    case 0x67:
        func_0056AB70(26, o, 1, 0, speed);
        func_0056AB70(50, o, 1, 0, speed);
        func_0056AB70(74, o, 1, 0, speed);
        MotEvent_Sound(52, o, 2, 8, speed);
        MotEvent_Effect(26, o, 6, 129, 0, speed);
        MotEvent_Effect(50, o, 6, 130, 0, speed);
        MotEvent_Effect(74, o, 6, 129, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x173:
    case 0x177:
    case 0x179:
        break;
    case 0x12C:
        MotEvent_Sound(10, o, 0, 16, speed);
        func_0056AB70(14, o, 0, 0, speed);
        func_0056AB70(16, o, 0, 0, speed);
        func_0056AB70(32, o, 4, 0, speed);
        break;
    case 0x12D:
        func_0056AB70(4, o, 4, 0, speed);
        func_0056AB70(8, o, 4, 0, speed);
        func_0056AB70(22, o, 4, 0, speed);
        func_0056AB70(36, o, 4, 0, speed);
        func_0056AB70(48, o, 4, 0, speed);
        func_0056AB70(62, o, 4, 0, speed);
        break;
    case 0x12E:
        func_0056AB70(12, o, 0, 0, speed);
        func_0056AB70(30, o, 0, 0, speed);
        func_0056AB70(42, o, 0, 0, speed);
        break;
    case 0x12F:
        MotEvent_Sound(6, o, 2, 3, speed);
        func_0056AB70(24, o, 0, 0, speed);
        func_0056AB70(34, o, 0, 0, speed);
        MotEvent_Attack(8, o, 0, 127, speed);
        MotEvent_Attack(16, o, 3, 0, speed);
        break;
    case 0x130:
        MotEvent_Sound(28, o, 2, 3, speed);
        func_0056AB70(46, o, 0, 0, speed);
        func_0056AB70(62, o, 0, 0, speed);
        MotEvent_Attack(28, o, 0, 128, speed);
        MotEvent_Attack(40, o, 3, 0, speed);
        break;
    case 0x131:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(26, o, 0, 0, speed);
        func_0056AB70(46, o, 0, 0, speed);
        break;
    }
}

/* Plays the footsteps, sounds and effects of the motions 0x12B to 0x12E and others of the second set, by motion id. */
void emit_motion212_specific_frame_events_set_b_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(46, o, 0, 0, speed);
        func_0056AB70(86, o, 0, 0, speed);
        func_0056AB70(126, o, 0, 0, speed);
        MotEvent_Effect(46, o, 6, 129, 0, speed);
        MotEvent_Effect(86, o, 6, 130, 0, speed);
        MotEvent_Effect(126, o, 6, 129, 0, speed);
        break;
    case 0x66:
        func_0056AB70(22, o, 0, 0, speed);
        func_0056AB70(78, o, 0, 0, speed);
        func_0056AB70(132, o, 0, 0, speed);
        func_0056AB70(180, o, 0, 0, speed);
        MotEvent_Effect(22, o, 6, 65, 0, speed);
        MotEvent_Effect(78, o, 6, 66, 0, speed);
        MotEvent_Effect(132, o, 6, 65, 0, speed);
        MotEvent_Effect(180, o, 6, 66, 0, speed);
        break;
    case 0x67:
        func_0056AB70(28, o, 1, 0, speed);
        func_0056AB70(52, o, 1, 0, speed);
        MotEvent_Sound(58, o, 2, 8, speed);
        MotEvent_Effect(28, o, 6, 129, 0, speed);
        MotEvent_Effect(52, o, 6, 130, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x12C:
        MotEvent_Sound(14, o, 0, 16, speed);
        func_0056AB70(12, o, 0, 0, speed);
        func_0056AB70(38, o, 0, 0, speed);
        func_0056AB70(48, o, 0, 0, speed);
        break;
    }
}
