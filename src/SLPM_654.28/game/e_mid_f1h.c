/* GAME.BIN (File 1): animation clip sound and collision schedules. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The member of an actor that object.h does not name yet: its primary clip id at 0x1F2. */
typedef struct {
    u8 pad0[0x1F2];
    u16 clip;
} ClipView;

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 sound, s32 range, f32 speed);

/* Requests the sounds that go with the frames of the current clip of an actor of the 0x60F710 family, for the clips that have any. */
void request_60f710_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 0, speed);
        break;
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 2, 0, speed);
        break;
    case 0x6B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 0, speed);
        break;
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, o, 0, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, o, 0, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, o, 0, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x131:
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        break;
    case 0x12F:
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, o, 0, 0, speed);
        break;
    case 0x136:
    case 0x137:
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, o, 0, 0, speed);
        break;
    case 0x139:
    case 0x13A:
    case 0x13B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, o, 0, 0, speed);
        break;
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 0, 0, speed);
        break;
    case 0x142:
    case 0x143:
    case 0x144:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        break;
    case 0x14A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, o, 4, 0, speed);
        break;
    }
}

/* Requests the sounds that go with the frames of the current clip of an actor of the 0x6509A0 family, for the clips that have any. */
void request_6509a0_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8E, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB6, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD0, o, 0, 0, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, o, 12, 0, speed);
        break;
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, o, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x56, o, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x72, o, 9, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x76, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, o, 2, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x56, o, 2, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 1, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, o, 0, 0, speed);
        break;
    case 0xCC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 0, speed);
        break;
    case 0xCD:
    case 0xD2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 0, 0, speed);
        break;
    case 0xCF:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 1, 0, speed);
        break;
    case 0xD5:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 0, speed);
        break;
    case 0xD6:
    case 0xD7:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, o, 1, 0, speed);
        break;
    case 0xD9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, o, 0, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 8, 0, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, o, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 16, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, o, 16, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, o, 16, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 16, 0, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 0, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, o, 1, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, o, 15, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, o, 15, 0, speed);
        break;
    case 0x193:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 4, 0, speed);
        break;
    case 0x194:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        break;
    case 0x195:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 4, 0, speed);
        break;
    case 0x197:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, o, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 4, 0, speed);
        break;
    case 0x19A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, o, 4, 0, speed);
        break;
    case 0x19D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, o, 4, 0, speed);
        break;
    case 0x19E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, o, 4, 0, speed);
        break;
    case 0x19F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x68, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, o, 4, 0, speed);
        break;
    case 0x1A0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, o, 0, 0, speed);
        break;
    case 0xD0:
    case 0xD3:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, o, 1, 0, speed);
        break;
    }
}

/* Requests the sounds that go with the frames of the current clip of an actor of the 0x651350 family, for the clips that have any, two of them only in some states of the actor. */
void request_651350_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x64:
    case 0x65:
        if (o->unk520 == 0 || o->unk520 == 1) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 8, 2, speed);
        }
        break;
    case 0x67:
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, o, 8, 2, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, o, 0, 2, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, o, 0, 2, speed);
        break;
    case 0x98:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, o, 0, 2, speed);
        break;
    case 0x99:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, o, 0, 2, speed);
        break;
    case 0x9A:
    case 0x9B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, o, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, o, 0, 2, speed);
        break;
    case 0x9E:
    case 0x9F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, o, 0, 2, speed);
        break;
    case 0xA0:
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, o, 0, 2, speed);
        break;
    case 0xCA:
        if (o->unk520 == 0x14) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, o, 2, 0, speed);
        }
        break;
    case 0xFA:
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, o, 10, 0, speed);
        break;
    case 0xFC:
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, o, 12, 0, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, o, 4, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC6, o, 4, 0, speed);
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 4, 0, speed);
        break;
    case 0x13A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, o, 4, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, o, 13, 0, speed);
        break;
    }
}

s32 is_session_submode_1_or_2(void);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);

/* Takes the server's answer to a pending pickup request: an accepted one moves the action to step 4, a refused or expired one returns the actor to its first action. Returns 1 when the action changed. */
s32 consume_sequenced_action_latch_or_expire_to_primary_idle_candidate(DrawObjFull *o);
#ifdef NON_MATCHING   /* 12 of 82 words differ: the original keeps the final return 0 as its own block after return 1 (an extra jump and a nop in the branch delay slot); the compile fills the delay slot and drops the block, so it is 2 words shorter */
s32 consume_sequenced_action_latch_or_expire_to_primary_idle_candidate(DrawObjFull *o) {
    s16 left;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    switch (o->unkB34) {
    case 1:
        o->act[3] = 1;
        break;
    case 2:
        o->act[3] = 2;
        break;
    }
    o->unkB34 = 0;
    if (o->unkB35 != o->unkDA7) {
        o->act[3] = 0;
    }
    if (o->act[2] != 3 && o->act[2] != 2) {
        return 0;
    }
    if (o->act[3] == 1) {
        o->act[2] = 4;
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    left = o->unkC - 1;
    o->unkC = left;
    if (left == 0 || o->act[3] == 2) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    } else {
        return 0;
    }
}
#endif
typedef struct {
    u16 s[16];
} WalkStepSet;
extern WalkStepSet D_006DD930[];
s32 return_one_actor_action_admission_stub(void);
void Char_SaveStart(DrawObjFull *o);

/* Ends a walking state: while the held buttons do not include bit 1, picks a step set by the actor's kind and, when button 8 or 4 is held, switches to that set's step; with neither held it leaves the phase (0xFF). Returns 1 when it acted. */
s32 leave_walk_state(DrawObjFull *o) {
    u8 row;

    if (!(o->ctrl.cur & 2)) {
        if (!return_one_actor_action_admission_stub()) {
            return 0;
        }
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
        case 4:
            row = 0;
            break;
        case 0x2E:
        case 0x2F:
            row = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            row = 1;
            break;
        default:
            row = 0;
            break;
        }
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[row].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[row].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}
