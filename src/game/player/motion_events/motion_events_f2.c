// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > motion_events_f2.c */
/* File 2's own motion-event lists: the list motion sets 0 and 1 share, eleven lists of other-character kinds
   (Char_RunMotionEvents, motion_events_3_f2.c), and two scenarios' own events.

   Words: the lists here follow motion_events.c's file top (an animation is a "motion"; an event fires on the game
   frame the animation passes its animation frame; the comment over each case counts what fires). Animations 1 to 0x32
   have twins 0x32 higher (0x33 to 0x64) with the same events.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "motion_events_f2_decls.h"
#include "enums/actor_type.h"

void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void func_0056B5B0(s32 frame, DrawObjFull *o, s32 a, f32 *pos, s32 b, f32 scale, f32 speed);
void update_held_item(DrawObjFull *o);

/* File 2's list of layer-1 animations that motion sets 0 and 1 share (0xA9 to 0x39E): their footsteps, sounds, attack
   events and effects. File 1's copy is MotEvent_RunSecondTrackMotions.
   What the animations show is not in the game's data; judged by their events they are nearly all moves on foot
   (111 footsteps), with a few sounds, two effects and three attack events among them. The player hears the steps.
   When the game runs it: once a frame, at the end of File 2's Char_PlayMotionSet0Events and Char_PlayMotionSet1Events.
   In: o, the character; speed, animation frames this frame. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_005755B0(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 4 footsteps. */
    case 0xA9:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(98, o, 0, 0, speed);
        Actor_SoundAtFrame(126, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xAC:
        Actor_SoundAtFrame(29, o, 0, 0, speed);
        Actor_SoundAtFrame(50, o, 0, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xAD:
        Actor_SoundAtFrame(39, o, 0, 0, speed);
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(113, o, 0, 0, speed);
        Actor_SoundAtFrame(150, o, 0, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xAE:
        Actor_SoundAtFrame(12, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(104, o, 0, 0, speed);
        Actor_SoundAtFrame(141, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xB9:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        Actor_SoundAtFrame(42, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0xBC:
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xBD:
        Actor_SoundAtFrame(6, o, 0, 0, speed);
        Actor_SoundAtFrame(51, o, 0, 0, speed);
        Actor_SoundAtFrame(84, o, 0, 0, speed);
        Actor_SoundAtFrame(134, o, 0, 0, speed);
        break;
    /* 4 footsteps. */
    case 0xBE:
        Actor_SoundAtFrame(55, o, 0, 0, speed);
        Actor_SoundAtFrame(82, o, 0, 0, speed);
        Actor_SoundAtFrame(134, o, 0, 0, speed);
        Actor_SoundAtFrame(163, o, 0, 0, speed);
        break;
    /* 1 effect. */
    case 0xF2:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    /* 1 sound, 1 attack event. */
    case 0xF3:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(10, o, 0, 122, speed);
        break;
    /* 1 footstep. */
    case 0xD8:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0xD9:
        Actor_SoundAtFrame(23, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0xF5:
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(66, o, 0, 0, speed);
        break;
    /* 4 footsteps, 2 sounds, 2 attack events. */
    case 0xF6:
        Actor_SoundAtFrame(36, o, 0, 0, speed);
        Actor_SoundAtFrame(74, o, 0, 0, speed);
        Actor_SoundAtFrame(110, o, 0, 0, speed);
        Actor_SoundAtFrame(162, o, 0, 0, speed);
        MotEvent_Sound(20, o, 0, 21, speed);
        MotEvent_Attack(20, o, 0, 201, speed);
        MotEvent_Sound(42, o, 0, 21, speed);
        MotEvent_Attack(42, o, 0, 202, speed);
        break;
    /* 2 footsteps. */
    case 0x160:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(54, o, 0, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x161:
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        Actor_SoundAtFrame(140, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x162:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x164:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(18, o, 0, 0, speed);
        Actor_SoundAtFrame(33, o, 0, 0, speed);
        break;
    /* 4 footsteps. */
    case 0x169:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(54, o, 0, 0, speed);
        Actor_SoundAtFrame(82, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x16D:
        Actor_SoundAtFrame(35, o, 0, 0, speed);
        Actor_SoundAtFrame(288, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x16E:
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(230, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x185:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        Actor_SoundAtFrame(36, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x186:
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        break;
    /* 1 effect. */
    case 0x18D:
        MotEvent_Effect(20, o, 8, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1B5:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(23, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1B8:
        Actor_SoundAtFrame(12, o, 0, 0, speed);
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x1BD:
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        break;
    /* Same events as motion 0x185. */
    case 0x1BE:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        Actor_SoundAtFrame(36, o, 0, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x1F4:
        Actor_SoundAtFrame(2, o, 2, 0, speed);
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(37, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x34B:
        Actor_SoundAtFrame(0, o, 2, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x2E6:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(88, o, 2, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2E7:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        Actor_SoundAtFrame(48, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2E8:
        Actor_SoundAtFrame(21, o, 0, 0, speed);
        break;
    /* 1 footstep, 1 sound. */
    case 0x2E9:
        Actor_SoundAtFrame(218, o, 0, 0, speed);
        MotEvent_Sound(96, o, 0, 6, speed);
        break;
    /* 2 footsteps. */
    case 0x2EA:
        Actor_SoundAtFrame(62, o, 0, 0, speed);
        Actor_SoundAtFrame(155, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2EB:
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(166, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2EC:
        Actor_SoundAtFrame(86, o, 0, 0, speed);
        Actor_SoundAtFrame(172, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2ED:
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(150, o, 0, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x2EE:
        Actor_SoundAtFrame(0, o, 0, 0, speed);
        Actor_SoundAtFrame(65, o, 0, 0, speed);
        Actor_SoundAtFrame(140, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2EF:
        Actor_SoundAtFrame(90, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2F0:
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        break;
    /* Same events as motion 0xD8. */
    case 0x2F1:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2F2:
        Actor_SoundAtFrame(26, o, 0, 0, speed);
        break;
    /* Same events as motion 0x162. */
    case 0x2F3:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2F5:
        Actor_SoundAtFrame(78, o, 0, 0, speed);
        Actor_SoundAtFrame(136, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2F6:
        Actor_SoundAtFrame(18, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x2F7:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        break;
    /* Same events as motion 0xD8. */
    case 0x2F9:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    /* Same events as motion 0xD8. */
    case 0x2FA:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    /* 3 footsteps. */
    case 0x2F8:
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2FE:
        Actor_SoundAtFrame(54, o, 0, 0, speed);
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        break;
    /* 1 sound. */
    case 0x2FF:
        MotEvent_Sound(130, o, 0, 6, speed);
        break;
    /* 3 footsteps. */
    case 0x318:
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(96, o, 0, 0, speed);
        Actor_SoundAtFrame(125, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x319:
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        Actor_SoundAtFrame(63, o, 0, 0, speed);
        break;
    /* 1 sound. */
    case 0x352:
        request_bank2_sound_on_frame_crossing(32, o, 50, speed);
        break;
    /* 1 footstep. */
    case 0x355:
        Actor_SoundAtFrame(25, o, 0, 0, speed);
        break;
    /* Same events as motion 0x355. */
    case 0x357:
        Actor_SoundAtFrame(25, o, 0, 0, speed);
        break;
    /* Same events as motion 0x162. */
    case 0x358:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    /* 1 footstep. */
    case 0x35B:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        break;
    /* Same events as motion 0xD8. */
    case 0x35F:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    /* 1 sound. */
    case 0x394:
        request_bank2_sound_on_frame_crossing(68, o, 63, speed);
        break;
    /* 1 sound. */
    case 0x395:
        request_bank2_sound_on_frame_crossing(0, o, 63, speed);
        break;
    /* 1 footstep. */
    case 0x39E:
        Actor_SoundAtFrame(6, o, 0, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 1 (a zombie; see Char_RunMotionEvents): footsteps, sounds, attack events and
   effects of animations 4 to 0x20 (and twins).
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing. File 1's copy is MotEvent_RunEighteenPairedMotions (motion_events_f1.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_005764C0(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 sound, 1 attack event. */
    case 0x4:
    case 0x36:
        MotEvent_Sound(26, o, 2, 3, speed);
        MotEvent_Attack(28, o, 0, 122, speed);
        break;
    /* 1 effect, 1 attack event. */
    case 0x5:
    case 0x37:
        MotEvent_Effect(142, o, 1, 0, 0, speed);
        MotEvent_Attack(144, o, 0, 122, speed);
        break;
    /* 1 footstep. */
    case 0x6:
    case 0x38:
        Actor_SoundAtFrame(76, o, 2, 0, speed);
        break;
    /* 1 sound, 1 attack event. */
    case 0x7:
    case 0x39:
        MotEvent_Sound(60, o, 2, 3, speed);
        MotEvent_Attack(70, o, 0, 124, speed);
        break;
    /* 1 effect, 1 attack event. */
    case 0x8:
    case 0x3A:
        MotEvent_Effect(100, o, 1, 0, 0, speed);
        MotEvent_Attack(102, o, 0, 124, speed);
        break;
    /* 1 effect. */
    case 0x9:
    case 0x3B:
        MotEvent_Effect(66, o, 0, 17, 3, speed);
        break;
    /* 1 sound, 1 attack event. */
    case 0xB:
    case 0x3D:
        MotEvent_Sound(38, o, 2, 3, speed);
        MotEvent_Attack(40, o, 0, 123, speed);
        break;
    /* 1 effect, 1 attack event. */
    case 0xC:
    case 0x3E:
        MotEvent_Effect(142, o, 1, 0, 0, speed);
        MotEvent_Attack(144, o, 0, 123, speed);
        break;
    /* 1 footstep. */
    case 0xD:
    case 0x3F:
        Actor_SoundAtFrame(86, o, 2, 0, speed);
        break;
    /* 1 sound. */
    case 0x10:
    case 0x42:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    /* 1 sound. */
    case 0x11:
    case 0x43:
        MotEvent_Sound(70, o, 2, 3, speed);
        break;
    /* 1 effect. */
    case 0x12:
    case 0x44:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    /* 1 effect. */
    case 0x13:
    case 0x45:
        MotEvent_Effect(26, o, 0, 16, 1, speed);
        break;
    /* 1 effect. */
    case 0x14:
    case 0x46:
        MotEvent_Effect(38, o, 0, 12, 2, speed);
        break;
    /* 1 effect. */
    case 0x15:
    case 0x47:
        MotEvent_Effect(38, o, 0, 16, 2, speed);
        break;
    /* 4 effects. */
    case 0x1A:
    case 0x4C:
        MotEvent_Effect(21, o, 0, 5, 4, speed);
        MotEvent_Effect(37, o, 0, 5, 4, speed);
        MotEvent_Effect(52, o, 0, 5, 4, speed);
        MotEvent_Effect(69, o, 0, 5, 4, speed);
        break;
    /* Same events as motion 0x14. */
    case 0x1E:
    case 0x50:
        MotEvent_Effect(38, o, 0, 12, 2, speed);
        break;
    /* Same events as motion 0x12. */
    case 0x20:
    case 0x52:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    }
}

/* File 2's motion events of kind 0x10 (an enemy type not identified yet; see Char_RunMotionEvents): footsteps, sounds
   and effects of animations 1 to 6 (and twins).
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing. File 1's kind 0x10 is motion1_4_node_effect_profile1_schedules.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_00576BA0(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    case 0x1:
    case 0x33:
        break;
    /* 5 footsteps, 1 sound, 2 effects. */
    case 0x2:
    case 0x34:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        MotEvent_Effect(10, o, 7, 0, 0, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        MotEvent_Effect(70, o, 7, 0, 0, speed);
        Actor_SoundAtFrame(100, o, 0, 0, speed);
        Actor_SoundAtFrame(140, o, 0, 0, speed);
        MotEvent_Sound(32, o, 2, 1, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x3:
    case 0x35:
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        MotEvent_Effect(30, o, 7, 0, 0, speed);
        break;
    /* 4 effects. */
    case 0x4:
    case 0x36:
        MotEvent_Effect(21, o, 0, 5, 4, speed);
        MotEvent_Effect(37, o, 0, 5, 4, speed);
        MotEvent_Effect(52, o, 0, 5, 4, speed);
        MotEvent_Effect(69, o, 0, 5, 4, speed);
        break;
    /* 1 sound. */
    case 0x5:
    case 0x37:
        MotEvent_Sound(0, o, 2, 1, speed);
        break;
    /* 1 sound. */
    case 0x6:
    case 0x38:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    }
}

/* File 2's motion events of kind 0x16 (an Alpha Hunter; see Char_RunMotionEvents): footsteps and effects of animations
   1 and 2 (and twins); kinds 0x21 and 0x2D have the same list.
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing. File 1's copy is MotEvent_RunLongPairedMotions.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_00576FC0(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 5 footsteps, 8 effects. */
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        Actor_SoundAtFrame(80, o, 0, 0, speed);
        Actor_SoundAtFrame(216, o, 2, 0, speed);
        Actor_SoundAtFrame(260, o, 2, 0, speed);
        MotEvent_SpawnEffect41(216, o, 0, speed);
        break;
    /* 5 footsteps, 8 effects. */
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        Actor_SoundAtFrame(68, o, 0, 0, speed);
        Actor_SoundAtFrame(88, o, 0, 0, speed);
        Actor_SoundAtFrame(212, o, 2, 0, speed);
        Actor_SoundAtFrame(254, o, 2, 0, speed);
        MotEvent_SpawnEffect41(212, o, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x20 (an enemy type not identified yet; see Char_RunMotionEvents): footsteps, sounds
   and effects of animations 1 to 6 (and twins); animation 3 also makes an effect at the character's position.
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_005775B0(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 footstep, 1 effect. */
    case 0x1:
    case 0x33:
        Actor_SoundAtFrame(6, o, 2, 0, speed);
        MotEvent_SpawnEffect41(6, o, 0, speed);
        break;
    /* Same events as motion 0x1. */
    case 0x2:
    case 0x34:
        Actor_SoundAtFrame(6, o, 2, 0, speed);
        MotEvent_SpawnEffect41(6, o, 0, speed);
        break;
    /* 1 footstep, 1 sound, 4 effects. */
    case 0x3:
    case 0x35:
        Actor_SoundAtFrame(158, o, 2, 0, speed);
        func_0056B5B0(152, o, 146, o->pos, 0, 1.0f, speed);
        MotEvent_Sound(40, o, 0, 5, speed);
        MotEvent_Effect(154, o, 0, 21, 0, speed);
        MotEvent_Effect(156, o, 0, 24, 0, speed);
        MotEvent_Effect(158, o, 0, 26, 0, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x5:
    case 0x6:
        Actor_SoundAtFrame(22, o, 2, 0, speed);
        MotEvent_SpawnEffect41(22, o, 0, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x37:
    case 0x38:
        Actor_SoundAtFrame(24, o, 2, 0, speed);
        MotEvent_SpawnEffect41(24, o, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x21 (an enemy type not identified yet; see Char_RunMotionEvents): the same footsteps
   and effects as kind 0x16 (MotionEvents_00576FC0).
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_005777D0(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 5 footsteps, 8 effects. */
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        Actor_SoundAtFrame(80, o, 0, 0, speed);
        Actor_SoundAtFrame(216, o, 2, 0, speed);
        Actor_SoundAtFrame(260, o, 2, 0, speed);
        MotEvent_SpawnEffect41(216, o, 0, speed);
        break;
    /* 5 footsteps, 8 effects. */
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        Actor_SoundAtFrame(68, o, 0, 0, speed);
        Actor_SoundAtFrame(88, o, 0, 0, speed);
        Actor_SoundAtFrame(212, o, 2, 0, speed);
        Actor_SoundAtFrame(254, o, 2, 0, speed);
        MotEvent_SpawnEffect41(212, o, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x29 (an enemy type not identified yet; see Char_RunMotionEvents): footsteps and
   effects of animations 1 to 3 (and twins).
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_00577C20(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 6 footsteps, 18 effects. */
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
        Actor_SoundAtFrame(50, o, 0, 0, speed);
        Actor_SoundAtFrame(94, o, 0, 0, speed);
        Actor_SoundAtFrame(158, o, 0, 0, speed);
        Actor_SoundAtFrame(202, o, 0, 0, speed);
        Actor_SoundAtFrame(326, o, 2, 0, speed);
        Actor_SoundAtFrame(360, o, 2, 0, speed);
        MotEvent_SpawnEffect41(326, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2:
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        Actor_SoundAtFrame(38, o, 0, 0, speed);
        break;
    /* Same events as motion 0x2. */
    case 0x3:
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        Actor_SoundAtFrame(38, o, 0, 0, speed);
        break;
    /* 7 footsteps, 18 effects. */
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
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        Actor_SoundAtFrame(122, o, 0, 0, speed);
        Actor_SoundAtFrame(212, o, 0, 0, speed);
        Actor_SoundAtFrame(262, o, 0, 0, speed);
        Actor_SoundAtFrame(278, o, 0, 0, speed);
        Actor_SoundAtFrame(336, o, 2, 0, speed);
        Actor_SoundAtFrame(354, o, 2, 0, speed);
        MotEvent_SpawnEffect41(336, o, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x34:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x35:
        Actor_SoundAtFrame(18, o, 0, 0, speed);
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x2B (a Thanatos; see Char_RunMotionEvents): footsteps of animations 1 to 4 (and
   twins).
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing. File 1's copy is dispatch_four_paired_motion_kind2_audio.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_00578280(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 2 footsteps. */
    case 0x1:
    case 0x33:
        Actor_SoundAtFrame(262, o, 2, 0, speed);
        Actor_SoundAtFrame(318, o, 2, 0, speed);
        break;
    /* 2 footsteps. */
    case 0x2:
    case 0x34:
        Actor_SoundAtFrame(242, o, 2, 0, speed);
        Actor_SoundAtFrame(340, o, 2, 0, speed);
        break;
    /* 1 footstep. */
    case 0x3:
    case 0x35:
        Actor_SoundAtFrame(22, o, 2, 0, speed);
        break;
    /* Same events as motion 0x3. */
    case 0x4:
    case 0x36:
        Actor_SoundAtFrame(22, o, 2, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x2C (an enemy type not identified yet; see Char_RunMotionEvents): footsteps, sounds
   and effects of animations 1, 5, 6, 7, 9 and 0xA (and twins).
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_005783B0(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 1 footstep, 1 sound, 1 effect. */
    case 0x1:
    case 0x33:
        MotEvent_Sound(0, o, 2, 1, speed);
        Actor_SoundAtFrame(6, o, 2, 0, speed);
        MotEvent_SpawnEffect41(6, o, 0, speed);
        break;
    case 0x5:
    case 0x37:
    case 0x6:
    case 0x38:
        break;
    /* 1 sound. */
    case 0x7:
    case 0x39:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x9:
    case 0xA:
        Actor_SoundAtFrame(22, o, 2, 0, speed);
        MotEvent_SpawnEffect41(22, o, 0, speed);
        break;
    /* 1 footstep, 1 effect. */
    case 0x3B:
    case 0x3C:
        Actor_SoundAtFrame(24, o, 2, 0, speed);
        MotEvent_SpawnEffect41(24, o, 0, speed);
        break;
    }
}

/* File 2's motion events of kind 0x2D (an enemy type not identified yet; see Char_RunMotionEvents): the same footsteps
   and effects as kind 0x16 (MotionEvents_00576FC0).
   When the game runs it: once a frame for such a character. In: the character; speed, animation frames this frame.
   Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void MotionEvents_00578530(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    /* 5 footsteps, 8 effects. */
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        Actor_SoundAtFrame(80, o, 0, 0, speed);
        Actor_SoundAtFrame(216, o, 2, 0, speed);
        Actor_SoundAtFrame(260, o, 2, 0, speed);
        MotEvent_SpawnEffect41(216, o, 0, speed);
        break;
    /* 5 footsteps, 8 effects. */
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        Actor_SoundAtFrame(68, o, 0, 0, speed);
        Actor_SoundAtFrame(88, o, 0, 0, speed);
        Actor_SoundAtFrame(212, o, 2, 0, speed);
        Actor_SoundAtFrame(254, o, 2, 0, speed);
        MotEvent_SpawnEffect41(212, o, 0, speed);
        break;
    }
}

/* File 2's scenario motion events of scenario 15 (Desperate Times): during animation 0x65B, at its frame 174, the
   character uses the item it asked to use (update_held_item), so the item's use happens at that moment of the
   animation. The name is old, from File 1's address, where the copy is empty (motion_events.c); in File 2 it is not.
   When the game runs it: once a frame for a character on motion set 10 in that scenario (MotionEvents_00570310).
   In: o, the character; speed. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void motion_event_callback_5a09d0_no_op(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    case 0x65B:
        if (Motion_PassesFrame(o, 1, 174.0f, speed) != 0) {
            update_held_item(o);
        }
        break;
    case 0:
        break;
    }
}

/* File 2's scenario motion events of scenario 26 (Flashback): during animation 0x660, at its frame 0x1A, a player
   character plays its own sound 0xA or 0xB at random and any other character sound 3 of the computer-run people's
   sound set. The name is old, from File 1's address, where the copy is empty; in File 2 it is not.
   When the game runs it: once a frame for a character on motion set 10 in that scenario (MotionEvents_00570310).
   In: o, the character; speed. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void motion_event_callback_5a0a20_no_op(DrawObjFull *o, f32 speed) {
    /* the events of the animation now on layer 1 */
    switch (o->motionTracks[1].motion) {
    case 0:
        break;
    /* 1 sound, picked by who plays it. */
    case 0x660:
        if (o->type == ACTOR_TYPE_PLAYER) {
            MotEvent_Sound(0x1A, o, 2, 0xA, speed);
        } else {
            Actor_RandomSoundAtFrame(0x1A, o, 0, 3, speed);
        }
        break;
    }
}
