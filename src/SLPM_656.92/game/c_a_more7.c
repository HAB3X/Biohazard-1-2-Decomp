#include "common.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"

s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void activate_actor_animation_track_banks(DrawObjFull *o);
typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern ThingSpeed D_006F4DC0[];
extern s8 *D_0023BE58;
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(void *t, s16 motion, u32 blend, f32 start);
s32 is_idle(void);
extern u16 D_385494[][200];
u8 sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(DrawObjFull *o);
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o);
void func_0055EE70(DrawObjFull *o);
u16 read_relative_target_bearing_or_actor_override_candidate(DrawObjFull *o, s8 k);

u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o) {
    u8 n = 0;
    u32 f;

    if (FIELD(o, u8, 2) == 0 && is_idle() == 1 && FIELD(o, u8, 0xBB4) != 0) {
        return sample_actor_category_cdd_reduction_at_global_byte_cadence_candidate(o);
    }
    f = FIELD(o, u32, 0xF88);
    if (f & 0xF) {
        n += 2;
    }
    if (f & 0x230) {
        n++;
    }
    return n;
}

void func_0055EE70(DrawObjFull *o) {
    if (D_0023BE58[1] == 0) {
        o->act[0] = 5;
        FIELD(o, s8, 1) = 0;
    } else {
        /* match: a switch with a default gives the original's beq / b layout for the step test */
        switch (o->act[1]) {
        case 0:
            o->act[1]++;
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 2, 0, 0.0f);
            activate_actor_animation_track_banks(o);
            break;
        default:
            tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBB9)].speed);
            break;
        }
    }
}

u16 read_relative_target_bearing_or_actor_override_candidate(DrawObjFull *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if (FIELD(o, u32, 0xCB0) & 0x80) {
        return FIELD(o, u16, 0xBF4);
    }
    return D_385494[k & 3][FIELD(o, u8, 6) * 4] + 0x7FFF + 1 - o->unk92;
}
