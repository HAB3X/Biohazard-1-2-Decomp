#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 v[0x60];
} Rec60;
extern Rec60 D_0071A030[];
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(Thing *t, void *b, s32 c, s16 d);
u16 func_001ADEF0(s32 n);
void func_006D35A0(Thing *t, s8 a, void *b);
void func_00707740(Thing *t, s8 a, void *b);

/* Moves the actor's record along its route to the next point and updates its position. */
void func_006D35A0(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[t->set], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, a, FIELD(t, s8, 0x1E2));
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(t, b, 0x23, (s16)(func_001ADEF0(1) & 7));
}

/* Moves the actor's record along its route to the next point and updates its position. */
void func_00707740(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[t->set], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, a, FIELD(t, s8, 0x1E2));
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(t, b, 0x23, (s16)(func_001ADEF0(1) & 7));
}
