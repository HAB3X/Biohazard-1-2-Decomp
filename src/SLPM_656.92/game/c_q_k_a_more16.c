#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
extern u8 D_0071E010[];
extern u8 D_0071E088[];
extern s32 D_00389660[];
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void func_0060D7E0(DrawObjFull *o);
void func_0060E340(DrawObjFull *o);

void func_0060D7E0(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x41;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, 0xBE0) = 0;
        if (is_locally_controlled_actor_candidate(o) == 1) {
            D_00389660[0]++;
        }
    case 1:
        o->act[2]++;
        FIELD(o, u8, 0x32) = 0xFF;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E010);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        FIELD(o, u8, 0x32) = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[0] = 2;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 5:
        FIELD(o, u8, 0x32) = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

void func_0060E340(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x41;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, 0xBE0) = 0;
        if (is_locally_controlled_actor_candidate(o) == 1) {
            D_00389660[0]++;
        }
    case 1:
        o->act[2]++;
        FIELD(o, u8, 0x32) = 0xFF;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E088);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        FIELD(o, u8, 0x32) = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[0] = 2;
        o->act[1] = 0x14;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 5:
        FIELD(o, u8, 0x32) = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[0] = 2;
            o->act[1] = 0x13;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}
