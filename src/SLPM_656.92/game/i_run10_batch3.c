#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u8 state;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 timer;
    u8 pad14[2];
    s16 unk16;
} PlaceView;

extern u8 D_0048AEB0[];
s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(u8 *rec);
s8 find_signed_byte_in_negative_terminated_route_sequence_candidate(s8 room, s8 *list);
void build_previous_current_next_route_node_triplet_candidate(u8 *o, s8 *ring, s8 at, s8 *out);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 n);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void write_record_pose_dirty(u8 *rec, f32 *pos, s16 yaw, u8 flags, u8 c);

/* Finds the record's node in its route sequence, takes the relocation descriptor for its room as the place
   position, picks the nearest route point and a jittered endpoint into the place, sets the wait counter (0x3C * 30)
   and writes the pose. */
void initialize_record_route_from_selected_scene_placement_candidate(u8 *rec, PlaceView *place) {
    s8 node[3];
    f32 pos[3];
    s8 *seq;
    s8 at;
    s8 *p2;
    s8 *p1;
    RelocRecord *r;

    if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) != NULL) {
        at = find_signed_byte_in_negative_terminated_route_sequence_candidate(rec[0x22], seq);
        if (at >= 0) {
            build_previous_current_next_route_node_triplet_candidate(rec, seq, at, node);
            r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(rec[0x22], D_0048AEB0[rec[0x22]], rec[0x38]);
            if (r != NULL) {
                p2 = &node[2];
                p1 = &node[1];
                pos[0] = r->pos[0];
                pos[1] = r->pos[1];
                pos[2] = r->pos[2];
                place->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, *p1, *p2, node[0]);
                place->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, *p1, *p2, node[0], (s8)place->unk10);
                place->timer = *(s16 *)(rec + 0x3C) * 30;
                rec[0x45] &= 0xFC;
                write_record_pose_dirty(rec, pos, *(s16 *)(rec + 0x1E), rec[0x45], (u8)at);
            }
        }
    }
}
