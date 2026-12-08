/* GAME.BIN: character action-state handlers (standing, tilting and door-alignment states). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "thing.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_CheckConditionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Idles in the standing pose: starts the stand motion, then plays it out and its follow-up. */
void Char_StepStand(DrawObjFull *o) {
    o->unkBA4 |= 0x100;
    o->unk548 &= ~1;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (Char_CheckConditionChange(o)) {
        return;
    }
    switch (o->act[2]) {
    default:
        return;
    case 0:
        o->act[2]++;
        o->unk54F = 0;
        o->unkD10[0] = 0;
        Char_ClearStart(o);
        o->unkC0[0] = 0;
        o->unkC0[1] = 0;
        o->unkC0[2] = 0;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        return;
    case 1:
        o->act[2] = 0xA;
        o->unk54F = 0;
        o->unkD10[0] = 0;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
    case 0xA:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
            if (o->unk520 != 0x2001) {
                Char_StartMotion(o, 0x2051, 0.0f, 8.0f);
                activate_actor_animation_track_banks(o);
                return;
            }
        }
        break;
    case 0xB:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }

}

extern u8 D_006DC480[];
extern u8 D_006DC488[];
extern u8 D_006DC490[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

/* Tilts the character to the ground over the length of a motion, holds the pose, then tilts it back up. */
void Char_StepTilt(DrawObjFull *o) {
    o->unkBA4 &= ~0x100;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC480, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        o->unkB94 = 1.0f / (D_00306590.unkC ? 16.0f : 32.0f);
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 32.0f, 1.0f)) {
            spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->unkB90 = 0.0f;
            o->unkB94 = 1.0f / (D_00306590.unkC ? 16.0f : 32.0f);
        }
        break;
    case 3:
        o->act[2]++;
        o->unkBA0 |= 0x20000000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC488, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->unkBA0 |= 0x20000000;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        o->unkBA0 |= 0x20000000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC490, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        o->unkB94 = -1.0f * (1.0f / (D_00306590.unkC ? 20.0f : 40.0f));
        break;
    case 5:
        o->unkBA0 |= 0x20000000;
        o->unk31[1] = 0;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unkBA0 |= 0x20000000;
        o->unk31[1] = 0;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

extern u8 D_006DC4E0[];
extern u8 D_006DC4E8[];
extern u8 D_006DC4F0[];

typedef struct {
    u8 pad00[0x1E8];
    f32 motionLength; /* 0x1E8: frames of the current motion */
} MotionLengthView;

/* Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion. */
void Char_StepTiltTurn(DrawObjFull *o) {
    MotionLengthView *v = (MotionLengthView *)o;

    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC4E0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        o->unkB94 = 1.0f / (D_00306590.unkC ? v->motionLength / 2.0f : v->motionLength);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < v->motionLength / 2.0f)) {
            o->unk31[1] = 0xFF;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC4E8, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unk31[1] = 0xFF;
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->unk31[1] = 0xFF;
        break;
    case 0xFF:
        o->act[2] = 5;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC4F0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->unk31[1] = D_00306590.unkC ? 0xF : 0x1E;
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        o->unkB94 = -1.0f * (1.0f / (D_00306590.unkC ? v->motionLength / 2.0f : v->motionLength));
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void interpolate_xyz_with_actor_alignment_curve_candidate(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

typedef struct {
    u8 pad00[0x12];
    s16 alignFrames; /* 0x12: frames left of the alignment */
} AlignFramesView;

/* Walks to the door spot, then eases the character onto it, facing it, before going on to the next state. */
void Char_StepDoorAlign(DrawObjFull *o) {
    AlignFramesView *v = (AlignFramesView *)o;
    f32 n;
    s32 frames;

    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        switch (o->act[1]) {
        case 0x33:
            o->act[2] = 1;
            break;
        default:
            Char_StepToDoorSpot(o, 0);
        }
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[1]) {
        case 0x33:
            Char_StartMotion(o, 0x205B, 0.0f, 6.0f);
            *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
            *(s16 *)o->unkC4E = o->unk92;
            v->alignFrames = D_00306590.unkC ? 0xA : 0x14;
            break;
        case 0x5D:
            o->unk92 += -0x8000;
            Char_StartMotion(o, 0x205C, 0.0f, 0.0f);
            break;
        case 0x64:
            Char_StartMotion(o, 0x205C, 0.0f, 0.0f);
            o->unk92 += -0x8000;
            break;
        }
        break;
    case 2:
        switch (o->act[1]) {
        case 0x33:
            if (v->alignFrames != 0) {
                frames = D_00306590.unkC ? 0xA : 0x14;
                n = frames;
                v->alignFrames--;
                interpolate_xyz_with_actor_alignment_curve_candidate(o->unk38, o->unkC40, o->unkC34, n - v->alignFrames, n);
                Angle_Ease(&o->unk92, (s16 *)o->unkC4E, &o->unkC4C, n - v->alignFrames, n);
                o->unk4E4[0] = 0;
                o->unk4E4[1] = 0;
                o->unk4E4[2] = 0;
                if (v->alignFrames == 0) {
                    *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
                    o->unk92 = o->unkC4C;
                }
            }
            if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
                o->act[2]++;
            }
            break;
        default:
            if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
                o->act[2]++;
            }
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

#ifdef NON_MATCHING /* 1 word: the original loads the 0.0f start of the two motion calls once before the compare */
extern u8 D_006DC188[];
s16 Char_GetTurnSpeed(DrawObjFull *o);
/* Steers the character left or right while it plays the turn-in-place motion. */
void steer_states75_76_and_hold_descriptor2de_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x75:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x76:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (o->unk520 != 0x2DE) {
            switch (o->act[1]) {
            case 0x75:
                Char_StartMotionRef(o, D_006DC188, 0.0f, 20.0f);
                break;
            case 0x76:
                Char_StartMotionRef(o, D_006DC188, 0.0f, 20.0f);
                break;
            }
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
#endif

#ifdef NON_MATCHING /* scheduling: the original loads the motion call constants after the descriptor row */
extern u8 D_006DC270[];
/* Walks to the door spot, then plays the motion for the alignment and starts the next state. */
void align_states8e_8f_and_play_visual33_entry_descriptor_candidate(DrawObjFull *o) {
    u16 base;
    u16 extra;
    u16 row;
    s32 next;

    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x33;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        Char_StepToDoorSpot(o, 1);
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        base = o->act[1] == 0x8E ? 0 : 5;
        extra = o->unkB9B == 2 ? 3 : 0;
        row = base + extra;
        Char_StartMotionRef(o, D_006DC270 + row * 8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        next = 0x91;
        if (o->act[1] == 0x8E) {
            next = 0x90;
        }
        o->act[1] = next;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
#endif

#ifdef NON_MATCHING /* delay slots: the original leaves the compare chains unfilled */
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
void Char_StartWalkMotion(DrawObjFull *o, u8 n);
void Char_StepWalkLayer(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
/* Turns the character while it walks forward, with the walk motion running at its own speed. */
void actor_action_one_states_09_0a_0b_motion2004_candidate(DrawObjFull *o) {
    f32 probe[3];
    u8 floorAhead;

    o->unkBA4 |= 0x100;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[1] == 0xB || o->act[1] == 0xA || o->act[1] == 9) {
        o->unkBA4 |= 0x100;
    }
    switch (o->act[1]) {
    case 9:
        break;
    case 0xA:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    case 0xB:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    }
    floorAhead = Char_IsFloorKind1Ahead(o, probe);
    Char_StartWalkMotion(o, 1);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        if (o->unk520 != 0x2004) {
            Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
        }
        o->unk54F = 2;
        o->unkD10[0] = 1;
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 2;
        o->unkD10[0] = 1;
        switch (o->act[1]) {
        case 9:
        case 0xA:
        case 0xB:
            Char_ClearStart(o);
        }
        o->unkBA8 = 1.0f;
        if (floorAhead != 1) {
            if (o->unk520 != 0x2009 && o->unk520 != 0x2004) {
                Char_StartMotion(o, 0x2004, 0.0f, 10.0f);
            }
        }
        o->unkBA8 *= o->unkBC0;
        activate_actor_animation_track_banks(o);
    case 2:
        Char_StepWalkLayer(o);
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    default:
    case 0xFF:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}
#endif
