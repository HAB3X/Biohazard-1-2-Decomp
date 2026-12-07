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
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
extern u8 D_0030659C[];
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
extern f32 D_006E78FC[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);

/* Runs the actor's timed fade-out action: it starts the motion, counts down, then starts the colour fade. */
void func_0063FC40(DrawObjFull *o) {
    FIELD(o, u16, 0x546) |= 0x1F;
    o->unkBA4 |= 0x10000;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u8, 0x54F) = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1A;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        if (FIELD(o, u8, 0xABA) != 0 && o->type == 0) {
            request_room_owner_by_session_mode_candidate(o->kind);
        }
        o->unkBA0 |= 0x2000000;
    case 1:
        o->act[2]++;
        o->unkC = D_006E78FC[FIELD(o, u8, 0xAB9) * 4];
        o->unkC = o->unkC / (s16)(D_0030659C[0] ? 2 : 1);
        or_primary_animation_track_flags_82(o);
        if (o->act[1] == 0x44) {
            if (o->unk520 != 0x205D) {
                Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
            }
        } else if (o->unk520 != 0x205E) {
            Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        if (o->unkC != 0) {
            if (--o->unkC == 0) {
                if (o->type == 0) {
                    set_actor_flag_10000_and_local_status_byte_on_authority_candidate(o);
                }
                o->act[2]++;
                Char_StartColorFade(o, 0xFF, D_0030659C[0] ? 0xF : 0x1E);
            }
        }
        break;
    case 3:
        if (o->type == 1) {
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else if (FIELD(o, u32, 0xCF8) == 0) {
            execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
        }
        break;
    }
}
