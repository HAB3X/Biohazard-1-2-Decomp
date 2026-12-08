// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* File 2 versions of shared functions whose File 2 code differs from File 1 in shape: motion event callbacks, the scene
   record dispatch, the floor height update, the 61c3e0 idle variant, the bank track setup and the health adjustment. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;          /* 0x4 */
} ThingMotion6;

typedef struct {
    u8 unk0;
    u8 nlayers;         /* 0x1 */
} MotionSet;

extern ThingMotion6 *D_006F4B70[];
extern u8 D_0048C026[];
extern s32 D_00387650[];
extern u8 D_003065CD[];
extern s8 D_00717E38[][2];

void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void func_0056AD50(s32 a, DrawObjFull *o, s32 c, s32 d);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void dispatch_current_resource_use_by_actor_class_locality_and_eligibility_candidate(DrawObjFull *o);
s32 func_00545410(void *room, void *mark, u8 a, s32 b);
s32 func_0070AD40(void *room, void *mark, u8 a, s32 b);
s32 func_0070ADD0(void *room, void *mark, u8 a, s32 b);
s32 func_005454A0(void *room, void *mark, u8 a, s32 b);
s32 func_006F2740(void *room, void *mark, u8 a, s32 b);
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color);
void Char_FindFloor(DrawObjFull *o, f32 *pos, s32 mask);
u16 func_001ADEF0(s32 n);
void func_005FCB30(Thing *t);
void configure_actor_animation_track_candidate(Thing *t, MotionSet *ms, s32 frame, u16 layer, f32 start, f32 blend);

/* Motion 0x65B: uses the held resource at frame 174. */
void motion_event_callback_5a09d0_no_op(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65B:
        if (animation_event_crosses_frame_candidate_00543460(o, 1, 174.0f, speed) != 0) {
            dispatch_current_resource_use_by_actor_class_locality_and_eligibility_candidate(o);
        }
        break;
    case 0:
        break;
    }
}

/* Motion 0x660: plays sound 0x1A at its first frame for a player character, another effect for the rest. */
void motion_event_callback_5a0a20_no_op(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0:
        break;
    case 0x660:
        if (o->type == 0) {
            MotEvent_Sound(0x1A, o, 2, 0xA, speed);
        } else {
            func_0056AD50(0x1A, o, 0, 3);
        }
        break;
    }
}

/* Runs the scene's own record operation for the five scenes (6, 10, 15, 26 and 40) that have one. */
s32 dispatch_scene_record_operation_by_seven_numeric_scenarios(void *room, void *mark, u8 a, s32 b) {
    s32 result = 0;

    switch (D_00306590.unk1A) {
    case 6:
        result = func_00545410(room, mark, a, b);
        break;
    case 0xA:
        result = func_0070AD40(room, mark, a, b);
        break;
    case 0xF:
        result = func_0070ADD0(room, mark, a, b);
        break;
    case 0x1A:
        result = func_005454A0(room, mark, a, b);
        break;
    case 0x28:
        result = func_006F2740(room, mark, a, b);
        break;
    }
    return result;
}

/* Draws the confirmation cursor rectangle once, on the left or right choice, with a width taken from the room's table. */
void func_00575030(void) {
    u8 *e = (u8 *)D_00387650[1];

    if (e != NULL && D_00387650[0] != 0) {
        if (FIELD(e, s16, 0xC) == 0) {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x188, 0x198, D_00717E38[D_003065CD[0]][0], 1, 0xC0C00000);
        } else {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x1D0, 0x198, D_00717E38[D_003065CD[0]][1], 1, 0xC0C00000);
        }
        D_00387650[0] = 0;
    }
}

/* Finds the floor under the character (50 above its feet) and keeps the character's floor height on it. match: py keeps the address of p.y in a register. */
void Char_UpdateFloor(DrawObjFull *o) {
    Vec3 probe;
    f32 *probeY = &probe.y;

    probe = *(Vec3 *)o->unk38;
    *probeY += 50.0f;
    Char_FindFloor(o, &probe.x, 0xFF);
    switch (o->unk174) {
    case 3:
        o->unk174 = 3;
        o->unk553 = 0;
        if (o->unk188 != 0) {
            o->unk170 = o->unk184;
        } else {
            o->unk170 = 160.0f + o->unk38[1];
        }
        break;
    case 0:
    case 1:
        o->unk188 = 0;
    default:
        if (o->unk170 == *probeY) {
            o->unk170 = o->unk38[1];
        }
        break;
    }
}

/* Starts the idle step of action 1 and, when it was the plain idle, picks one of three variants at random; then reseeds the timers. */
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        switch (func_001ADEF0(1) & 7) {
        case 0:
        case 1:
        case 2:
            t->act[1] = 1;
            break;
        case 3:
            t->act[1] = 2;
            break;
        case 4:
        case 5:
            t->act[1] = 3;
            break;
        default:
            t->act[1] = 0;
            break;
        }
    } else {
        t->act[1] = 0;
    }
    if (t->unk520 == 4 || t->unk520 == 5) {
        t->act[2] = 10;
    }
    func_005FCB30(t);
    t->unkC36 = 7;
}

/* Sets up every animation layer that has no mark yet from the enemy type's motion record. */
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion, s32 blend, f32 start) {
    s16 i;
    s16 *frame;

    frame = &D_006F4B70[t->kind][motion].frame;
    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            configure_actor_animation_track_candidate(t, (MotionSet *)t->anims, *frame, i, start, blend);
            t->layers[i].frame = *frame;
        }
    }
}

/* Changes a character's health by delta: mode 0 hurts (returns 1 when it reaches 0), mode 1 heals up to the maximum.
   A status bit scales the change to three quarters. match: scale keeps the scale in its own float register. */
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    f32 scale = 0.75f;

    switch ((s8)mode) {
    case 0:
        if (o->unkBA0 & 0x10000000) {
            return 0;
        }
        if ((D_0048C026[0] & 8) && (s16)delta < 0) {
            delta = (s16)((f32)delta * scale);
        }
        o->unk544 = o->unk544 - delta;
        if (o->unk544 <= 0) {
            o->unk544 = 0;
            return 1;
        }
        if (o->unk546 < o->unk544) {
            o->unk544 = o->unk546;
        }
        return 0;
    case 1:
        if (D_0048C026[0] & 8) {
            delta = (s16)((f32)delta * scale);
        }
        o->unk544 = o->unk544 + delta;
        if (o->unk546 < o->unk544) {
            o->unk544 = o->unk546;
        }
        return 0;
    }
    return 0;
}
