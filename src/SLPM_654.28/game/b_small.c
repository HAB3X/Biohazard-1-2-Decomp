/* GAME.BIN (File 1): small functions of the actors and the item message window: a few stores, one test or one
   call. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"

s32 request_actor_voice_stream_when_loaded_and_channel_two_admits_candidate(void *who, s32 a, s32 b);
void func_006B9390(void);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);

extern s16 D_006FD6A0[];
extern s32 D_006FFCE0[];

/* Moves an NPC's script on one phase and clears its sub-phase state. */
void advance_class64_script_phase_and_clear_local_subphase_state_candidate(Npc *n) {
    n->unkFD0[0] = 0;
    n->unk1150++;
    n->unkFD0[2] = 0;
    n->unkFD0[3] = 0;
}

void advance_demo_room_script_phase_and_clear_local_subphase_state_candidate(Npc *n) {
    n->unkFD0[0] = 0;
    n->unk1150++;
    n->unkFD0[2] = 0;
    n->unkFD0[3] = 0;
}

void force_actor_6ce_height_minus_1280_when_ba5_is_99_candidate(u8 *o) {
    if (FIELD(o, u8, 0xBA5) == 0x63) {
        FIELD(o, f32, 0x3C) = -1280.0f;
    }
}

void select_actor_6d_primary_one_secondary_eight(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 8;
    t->act[2] = 0;
    t->act[3] = 0;
}

s32 read_record_type_route_auxiliary_parameter_candidate(u8 *r) {
    return D_006FD6A0[FIELD(r, u8, 0x2)];
}

void initialize_actor_6d75d0_variant_one_resource_pair_candidate(u8 *o) {
    FIELD(o, u8, 0x1) = 0;
    FIELD(o, u8, 0x553) = 0;
    FIELD(o, u8, 0xBB5) = 0x2D;
    FIELD(o, u8, 0xBB0) = 0xFF;
    FIELD(o, u8, 0xBB1) = 0xFF;
}

s32 configure_actor_ui_text_from_type_pointer_table_candidate(u8 *o) {
    return request_actor_voice_stream_when_loaded_and_channel_two_admits_candidate(o, 0, D_006FFCE0[FIELD(o, u8, 0xB98)]);
}

void draw_ui_background_then_fixed_border_candidate(void) {
    func_006B9390();
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
}
