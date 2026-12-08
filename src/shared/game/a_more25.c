/* GAME.BIN: writers of an actor's network record (position and state bytes, sent online as events) and its route cursor. */

#include "common.h"
#include "ver.h"

/* The part of an actor's network record these functions use. */
typedef struct NetRecord {
    u8 id;              /* 0x00 */
    u8 unk1;
    u8 unk2;            /* 0x02 */
    u8 unk3[0xD];
    s32 pos[3];         /* 0x10 */
    s16 unk1C;          /* 0x1C */
    u8 unk1E[4];
    u8 node;            /* 0x22: the route node it is on */
    u8 unk23;
    u8 unk24;           /* 0x24 */
    u8 unk25[5];
    u8 unk2A;           /* 0x2A */
    u8 remote;          /* 0x2B: 1 when the record is another machine's */
    u8 unk2C[0xD];
    u8 unk39;           /* 0x39 */
    u8 unk3A[2];
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    u8 unk40;           /* 0x40 */
    u8 unk41[4];
    u8 unk45;           /* 0x45 */
    u8 unk46;           /* 0x46 */
    u8 unk47[0x60 - 0x47];
} NetRecord;

/* Where an actor is going along a route. */
typedef struct RouteCursor {
    u8 unk0[0x10];
    s16 unk10;          /* 0x10: the route point nearest to its position */
    s16 unk12;          /* 0x12: frames to wait */
    u8 unk14[2];
    s16 unk16;          /* 0x16 */
    u8 unk18;           /* 0x18 */
} RouteCursor;

s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
u8 *encode_float_xyz_as_three18bit_integer_fields_candidate(f32 *v, u8 *p, s8 bit, s8 *end);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void write_record2a_and_optionally_send_type32_event_candidate(NetRecord *rec, u8 value);

void apply_record_state_to_entity_when_record_room_matches_candidate(void *entity, NetRecord *rec);
extern u8 D_003FFCA0[][0xD90];
extern u8 D_0071A005[];
extern u8 D_0071A006[];
extern s8 D_006D71B0[];
extern s8 D_006D71C0[];
extern u8 D_0071A000[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0071A00B[];
extern u16 D_0071A00C[];
extern u8 D_0071A00E[];

/* Stores the position in the record and, in an online session, sends it to the others with event 0x35 (not for a record that came from another machine). */
void write_record_position(NetRecord *rec, f32 *pos) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->remote == 1) {
            return;
        }
        D_0071A000[0] = 0x35;
        D_0071A001[0] = 0xC;
        D_0071A003[0] = rec->id;
        end = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, D_0071A004, 0, &end);
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk39 = 0;
}

/* Stores the position and a flag byte (0x2A) in the record and sends them with event 0x4C. */
void write_record_position_flag(NetRecord *rec, f32 *pos, u8 value) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->remote == 1) {
            return;
        }
        D_0071A000[0] = 0x4C;
        D_0071A001[0] = 0xC;
        D_0071A003[0] = rec->id;
        end = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, D_0071A004, 0, &end);
        D_0071A00B[0] = value;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk2A = value;
}

/* Stores the position and three more fields in the record and sends them with event 0x4E. */
void write_record_pose(NetRecord *rec, f32 *pos, s16 a, u8 b, u8 c) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->remote == 1) {
            return;
        }
        D_0071A000[0] = 0x4E;
        D_0071A001[0] = 0x10;
        D_0071A003[0] = rec->id;
        end = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, D_0071A004, 0, &end);
        D_0071A00C[0] = a;
        D_0071A00E[0] = b;
        D_0071A00B[0] = c;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk1C = a;
    rec->unk45 = b;
    rec->unk40 = c;
}

/* Stores the position and the bytes 0x2A and 0x40 in the record and sends them with event 0x4F. */
void write_record_position_flags(NetRecord *rec, f32 *pos, u8 a, u8 b) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->remote == 1) {
            return;
        }
        D_0071A000[0] = 0x4F;
        D_0071A001[0] = 0xE;
        D_0071A003[0] = rec->id;
        end = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, D_0071A004, 0, &end);
        D_0071A00B[0] = a;
        *(u8 *)D_0071A00C = b;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk2A = a;
    rec->unk40 = b;
}

/* Sets a record's route cursor: the nearest route point of its node to its position, an end point sampled near it, and the wait time; the position is then written (and sent) or, when publish is 0, only the 0x2A byte. */
void prepare_route_cursor(NetRecord *rec, RouteCursor *w, s32 publish) {
    f32 pos[3];
    s8 count;
    s8 from;

    count = D_006D71B0[rec->node];
    if (count > 0) {
        from = D_006D71C0[rec->node];
        if (from <= 0) {
            from = rec->node;
        }
        pos[0] = rec->pos[0];
        pos[1] = rec->pos[1];
        pos[2] = rec->pos[2];
        w->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, rec->node, count, from);
        w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, rec->node, count, from, (s8)w->unk10);
        w->unk12 = rec->unk3C * 30;
        if (publish) {
            write_record_position_flag(rec, pos, 0);
        } else {
            write_record2a_and_optionally_send_type32_event_candidate(rec, 0);
        }
    }
    w->unk18 = 0;
}

/* Does what the type 0x4E writer does with event 0x4D, and clears the record's 0x39 flag when its bytes 2 and 0x46 are both 1. */
void write_record_pose_dirty(NetRecord *rec, f32 *pos, s16 a, u8 b, u8 c) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->remote == 1) {
            return;
        }
        D_0071A000[0] = 0x4D;
        D_0071A001[0] = 0x10;
        D_0071A003[0] = rec->id;
        end = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, D_0071A004, 0, &end);
        D_0071A00C[0] = a;
        D_0071A00E[0] = b;
        D_0071A00B[0] = c;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk1C = a;
    rec->unk45 = b;
    rec->unk40 = c;
    if (rec->unk2 == 1 && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
}

/* Stores the explicit position, node and a value in the record and sends them with event 0x33 (not for a record that came from another machine); then refreshes the room thing the record belongs to. */
void send_explicit_xyz_record_event(NetRecord *rec, s32 node, f32 *pos, s32 value) {
    s8 end;

    if (is_session_submode_1_or_2() != 0 && rec->remote != 1) {
        D_0071A000[0] = 0x33;
        D_0071A001[0] = 0xE;
        D_0071A003[0] = rec->id;
        end = 0;
        D_0071A004[0] = node;
        D_0071A005[0] = value;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, D_0071A006, 0, &end);
        func_001AF000(8, D_0071A000, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->node = node;
        rec->unk24 = value;
        rec->unk39 = 0;
        if (rec->unk1 != 0xFF) {
            apply_record_state_to_entity_when_record_room_matches_candidate(D_003FFCA0[rec->unk1], rec);
        }
    }
}
