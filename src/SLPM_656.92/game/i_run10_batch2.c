#include "common.h"
#include "ver.h"
#include "thing.h"
#include "uiscreen.h"

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[4];
    s16 unk16;
} PlaceView;

/* One of the player records (0x1100 bytes each); its first byte is the player's mode. */
typedef struct {
    u8 mode; /* 0x00 */
    u8 pad01[0x1100 - 1];
} PlayerRecord;

extern PlayerRecord D_47C27B[];
extern u8 D_0048BF7D[];
extern u8 *D_00720B84[];
extern u8 D_00740B10[];
extern u8 D_00740B78[];
extern u8 D_00740BE0[];
void flSetRenderState(s32 state, void *value);
void emit_full_viewport_colored_primitive_packet_candidate(s32 a, s32 b);
void func_00348A60(void);
void func_00345740(void);
void func_006C6850(u8 *out, u8 *src, s32 flag, s32 c);
void func_00345770(u8 *p);
u16 func_001ADEF0(s32 n);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, s8 *seq);
s8 sample_first_route_point_with_unrestricted_following_node_candidate(f32 *pos, s32 to, s8 from);
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s32 to, u8 *next);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s32 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s32 to, s8 a, s8 b, s32 c);
void seed_record_route_work_timer_from_ten_times_parameter_candidate(u8 *rec, void *place);
void send_type3a_record_state_auxiliary_position_event_candidate(void *e, s32 to, s32 edge, s16 r);
void write_record40_and_optionally_send_type39_event_candidate(u8 *rec, u8 value);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s32 mode, s32 sound, f32 speed);

/* Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping
   empty entries) after the selected one, or -1 when there is none. */
s32 func_006B3200(u16 buttons) {
    u8 *selp;
    s32 me;
    UiScreen *s;
    s32 k;
    s32 n;

    s = D_0023BFBC;
    selp = &s->sel;
    for (me = 0; me < 4; me++) {
        if (s->players[me] == *selp) {
            break;
        }
    }
    k = me;
    if (buttons & 8) {
        for (n = 0; n < 4; n++) {
            k = (k + 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            k = (k - 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    }
    return -1;
}

/* Steps a record's route to the next node for the target, samples the next route point into the place (first and
   then jittered endpoint), restarts its work timer and publishes the type 3A and 39 state events; returns 0 when no
   neighbour exists. */
s32 advance_record_route_segment_and_publish_state_candidate(u8 *rec, PlaceView *place, s32 to, s8 *seq) {
    u8 edge;
    f32 pos[3];
    s8 from;
    s8 a;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec[0x22], to, &edge) < 0) {
        return 0;
    }
    advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(rec, seq);
    a = seq[rec[0x40] + 1];
    from = rec[0x22];
    if (a < 0) {
        a = seq[0];
    }
    place->unk16 = sample_first_route_point_with_unrestricted_following_node_candidate(pos, to, from);
    if (place->unk16 >= 0) {
        place->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, to, a, from);
        place->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, to, a, from, (s8)place->unk10);
    }
    seed_record_route_work_timer_from_ten_times_parameter_candidate(rec, place);
    send_type3a_record_state_auxiliary_position_event_candidate(rec, (u8)to, edge, func_001ADEF0(1) & 7);
    write_record40_and_optionally_send_type39_event_candidate(rec, rec[0x40]);
    return 1;
}

/* For motions 0x64-0x66, 0x6F/0x72 and 0x70/0x73 requests the frame-crossing sounds and collision events with the
   given playback speed. */
void dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate(Thing *t, f32 speed) {
    switch (FIELD(t, u16, 0x1F2)) {
    case 0x64:
    case 0x65:
    case 0x66:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7A, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB6, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD2, t, 0x32, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(4, t, 0, 0x5E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(2, t, 2, 0, speed);
        break;
    case 0x6F:
    case 0x72:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 4, 0, speed);
        break;
    case 0x70:
    case 0x73:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x30, 2, speed);
        break;
    }
}

/* When the menu state is at byte 0 = 0: picks the record at 0x1CA0 of the menu state (or D_00720B84 when the local player's mode is not 9), and if its first byte is set draws it with the shared render states and packet helpers. */
void func_006B6F00(void) {
    u8 buf[0x250];
    UiScreen *ui = D_0023BFBC;
    u8 *sel;

    if (ui->unk0[0] == 0) {
        if (D_47C27B[D_0048BF7D[0]].mode == 9) {
            sel = (u8 *)ui + 0x1CA0;
        } else {
            sel = D_00720B84[0];
        }
        if (sel[0] != 0) {
            flSetRenderState(0x6C, (void *)1);
            emit_full_viewport_colored_primitive_packet_candidate(0, 0);
            func_00348A60();
            flSetRenderState(0x63, 0);
            flSetRenderState(0x67, (void *)-1);
            flSetRenderState(0xE, (void *)-1);
            flSetRenderState(0x5A, D_00740B10);
            flSetRenderState(0x5B, D_00740B78);
            flSetRenderState(0x5C, D_00740BE0);
            func_006C6850(buf, sel, sel[0x4D] != 0, 0);
            func_00345770(buf);
            func_00345740();
        }
    }
}
