/* GAME.BIN (File 1 only): record route steps, script ops that queue actor controls and a scripted walk (run 10, third batch) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    s8 used;
    u8 pad1[3];
    u16 type;
    u8 pad6[0x1B - 6];
    s8 count;
    u8 pad1C[4];
    s8 base;
    u8 pad21[3];
    s32 flags;
    u8 pad28[0x3C - 0x28];
} GridObjEntry;
typedef struct {
    s8 v;
    u8 pad[7];
} Cap8;
extern GridObjEntry D_00395720[];
extern Cap8 D_00716001[];
extern f32 D_00395EA4[];
s32 is_session_submode_1_or_2(void);
void increment_room_grid_object_capacity_counter_candidate(s32 id);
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
void write_record_pose_fields_and_conditionally_dirty_type4d_event_candidate(u8 *rec, f32 *pos, s16 yaw, u8 flags, u8 c);
typedef struct {
    u8 pad[0x12];
    s16 timer;
} TimerView;
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, u8 *next);
s32 read_record_type_route_auxiliary_parameter_candidate(u8 *rec);
s16 read_record_type_route_wait_parameter_candidate(u8 *rec);
void apply_route_edge_auxiliary_value_and_serialize_type30_candidate(u8 node, u8 edge, s16 value);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);
typedef struct {
    s32 v;
    u8 pad[0x1C];
} Row20W;
typedef struct {
    s16 v;
    u8 pad[0x1E];
} Row20H;
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_0048BF50[];
extern u8 D_0048AE90[];
extern u8 D_0048AE91[];
extern u8 D_0048AE92[];
extern Row20W D_00489C10[];
extern Row20W D_00489C14[];
extern Row20H D_00489C18[];
extern Row20W D_00489C24[];
void restore_actor_saved_transform_and_clear_root_delta_command_work(Thing *t);
typedef struct {
    Vec3 v[3];
} Pos3;
typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
} HeldView;
extern Pos3 D_006FB690;
void Npc_WalkTo(Thing *t, f32 *pos);

/* For an in-use, enabled grid object entry whose count is below its type's capacity it counts the use (unless the
   session is online sub-mode 1 or 2) and returns half the difference between the entry's base height and the
   actor's height above D_00395EA4, in units of 50. */
s8 derive_room_grid_object_entry_half_height_and_conditionally_count_candidate(s32 id, Thing *t) {
    GridObjEntry *e = &D_00395720[(u8)id & 0x1F];
    s8 r = 0;
    s32 d;

    if (e == NULL || e->used == 0) {
        return 0;
    }
    if (e->flags & 2) {
        return 0;
    }
    if (e->count < D_00716001[e->type].v) {
        if (is_session_submode_1_or_2() == 0) {
            increment_room_grid_object_capacity_counter_candidate(id);
        }
        d = e->base - (s8)((s32)(1.0f + (t->pos[1] - D_00395EA4[0])) / 50);
        r = d / 2;
    }
    return r;
}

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
                write_record_pose_fields_and_conditionally_dirty_type4d_event_candidate(rec, pos, *(s16 *)(rec + 0x1E), rec[0x45], (u8)at);
            }
        }
    }
}

/* Checks that the record's route has an edge to the target node in both directions; when the wait counter at +0x12
   runs out it reloads it and publishes the edge's auxiliary value on both ends; returns 1 when neither edge bit is
   set on the target node. */
s32 poll_record_bidirectional_route_edge_gate_and_publish_auxiliary_candidate(u8 *rec, TimerView *place, s8 to) {
    u8 edgeFwd;
    u8 edgeBack;
    s16 aux;
    u16 node;
    s16 left;
    s32 r = 0;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec[0x22], to, &edgeFwd) < 0) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(to, rec[0x22], &edgeBack) < 0) {
        return 0;
    }
    left = place->timer - 1;
    place->timer = left;
    if (left <= 0) {
        aux = read_record_type_route_auxiliary_parameter_candidate(rec);
        place->timer = read_record_type_route_wait_parameter_candidate(rec);
        apply_route_edge_auxiliary_value_and_serialize_type30_candidate(rec[0x22], edgeBack, aux);
        apply_route_edge_auxiliary_value_and_serialize_type30_candidate(to, edgeFwd, aux);
    }
    node = to;
    if (test_route_edge_bit_in_node_halfword_offset_six_candidate(node, edgeFwd) == 0 && test_route_edge_bit_in_node_halfword_offset_zero_candidate(node, edgeFwd) == 0) {
        r = 1;
    }
    return r;
}

/* Script op: for actor args[0] (4 means the local player) either restores its saved transform (commands 0xF0 and
   0xF1, 0xF0 first copying the position from table D_00489C10 entry args[8]) or queues the (command, parameter)
   pair in D_0048AE90; flags the local player if the actor is theirs. */
s32 script_op_queue_actor_control_or_position_candidate(u8 *args) {
    u8 who;
    u8 a;
    u8 b;
    Thing *t;

    who = args[0];
    a = args[4];
    b = args[8];

    if (who == 4) {
        who = D_0048BF7D[0];
    }
    t = (Thing *)&D_00476DD0[who];
    switch (a) {
    case 0xF0:
        FIELD(t, f32, 0xABC) = D_00489C10[b].v;
        FIELD(t, f32, 0xAC0) = D_00489C24[b].v;
        FIELD(t, f32, 0xAC4) = D_00489C14[b].v;
        FIELD(t, s32, 0xAC8) = D_00489C18[b].v;
    case 0xF1:
        restore_actor_saved_transform_and_clear_root_delta_command_work(t);
        break;
    default:
        D_0048AE90[who * 3] = 0;
        D_0048AE91[who * 3] = a;
        D_0048AE92[who * 3] = b;
        break;
    }
    if (t->kind == D_0048BF7D[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* Same as the previous script op, but also marks the actor with mode byte args[0xC] (0xAD4 set, 0xAD5 = mode). */
s32 script_op_queue_actor_control_with_mode_candidate(u8 *args) {
    s32 who;
    u8 a;
    u8 b;
    u8 mode;
    Thing *t;

    who = args[0];
    a = args[4];
    b = args[8];
    mode = args[0xC];
    if (who == 4) {
        who = D_0048BF7D[0];
    }
    t = (Thing *)&D_00476DD0[who];
    FIELD(t, s8, 0xAD4) = 1;
    FIELD(t, u8, 0xAD5) = mode;
    switch (a) {
    case 0xF0:
        FIELD(t, f32, 0xABC) = D_00489C10[b].v;
        FIELD(t, f32, 0xAC0) = D_00489C24[b].v;
        FIELD(t, f32, 0xAC4) = D_00489C14[b].v;
        FIELD(t, s32, 0xAC8) = D_00489C18[b].v;
    case 0xF1:
        restore_actor_saved_transform_and_clear_root_delta_command_work(t);
        break;
    default:
        D_0048AE90[who * 3] = 0;
        D_0048AE91[who * 3] = a;
        D_0048AE92[who * 3] = b;
        break;
    }
    if (t->kind == D_0048BF7D[0]) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

/* Copies the idx-th of three fixed script positions (D_006FB690) into the actor's goal at 0x1124, walks it there
   and, unless flag 0x80000 is set, makes it visible and holds its action bytes. */
void steer_actor_toward_indexed_fixed_script_position_candidate(Thing *t, s32 idx) {
    Pos3 p = D_006FB690;
    HeldView *v = (HeldView *)t;

    FIELD(t, f32, 0x1124) = p.v[idx].x;
    FIELD(t, f32, 0x1128) = p.v[idx].y;
    FIELD(t, f32, 0x112C) = p.v[idx].z;
    Npc_WalkTo(t, (f32 *)&p.v[idx]);
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (v->held != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->heldB = 0;
        }
        v->held = 1;
        t->visible = 1;
    }
}
