#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u16 D_007374B0[][8];
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_005F0DD0(Thing *t);
void flSetRenderState(s32 cmd, u32 arg);
void emit_full_viewport_colored_primitive_packet_candidate(s32 a, s32 b);
void tick_item_message_background_and_enqueue_selected_packet_candidate(u8 *w);
void Loading_Request(void);
void publish_combined_render_mode_from_two_lookup_tables(s32 a, s32 b);
extern u8 *D_24B22C;

s32 accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t) {
    s16 c;

    if (t->kind == 0x2B && FIELD(t, u16, 0xBD2) != 0) {
        FIELD(t, s16, 0xC4C) += 0xC8;
    } else {
        c = FIELD(t, s16, 0xC52);
        if (c > 0) {
            FIELD(t, s16, 0xC4C) = FIELD(t, s16, 0xC4C) + (s16)(c * D_007374B0[(*(u8 *)0x49135A) & 3][FIELD(t, u8, 0xC45)] / 100);
            (*(s16 *)((s32)t + 0xC52)) = 0;
        }
    }
    return 1;
}

void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005F0DD0(t);
    } else {
        if (func_001ADEF0(1) & 3) {
            FIELD(t, u8, 0xBB8) = 1;
        } else {
            FIELD(t, u8, 0xBB8) = 0;
        }
        t->act[0] = 1;
        t->act[1] = (*(u8 *)((s32)t + 0xBB8));
        func_005F0DD0(t);
        FIELD(t, u8, 0xC54) = 1;
    }
}

void func_006B9390(void) {
    flSetRenderState(0x6C, 1);
    emit_full_viewport_colored_primitive_packet_candidate(0, 0);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    tick_item_message_background_and_enqueue_selected_packet_candidate(D_24B22C);
    Loading_Request();
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode_from_two_lookup_tables(4, 5);
}
