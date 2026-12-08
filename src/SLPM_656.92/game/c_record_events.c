// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): the record writers that store a character record's new position and state and, in a networked
   session, send the same change to the other players as a type 0x35, 0x4D, 0x4E or 0x4F event. */

#include "common.h"

typedef struct {
    u8 kind;            /* 0x00 */
    u8 unk1;
    u8 unk2;
    u8 pad3[0xD];
    s32 pos[3];         /* 0x10 */
    s16 yaw;            /* 0x1C */
    u8 pad1E[0xC];
    u8 unk2A;           /* 0x2A */
    u8 unk2B;           /* 0x2B: 1 (a record this machine does not own) is left unchanged */
    u8 pad2C[0xD];
    u8 unk39;           /* 0x39 */
    u8 pad3A[6];
    u8 unk40;           /* 0x40 */
    u8 pad41[4];
    u8 unk45;           /* 0x45 */
    u8 unk46;           /* 0x46 */
} EventRec;

extern u8 D_0071A000[];
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
u8 *encode_float_xyz_as_three18bit_integer_fields_candidate(f32 *v, u8 *p, s8 bit, s8 *end);

/* Moves the record to pos and clears its 0x39 flag, sending the move to the other players first. */
void write_record_xyz_and_optionally_send_type35_event_candidate(EventRec *rec, f32 *pos) {
    s8 bit;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x35;
        D_0071A000[1] = 0xC;
        D_0071A000[3] = rec->kind;
        bit = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, &D_0071A000[4], 0, &bit);
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = (s32)pos[0];
    rec->pos[1] = (s32)pos[1];
    rec->pos[2] = (s32)pos[2];
    rec->unk39 = 0;
}

/* Moves the record to pos with a new yaw, flags and state, and sends the same change to the other players. */
void write_record_pose_fields_with_optional_type4e_event_candidate(EventRec *rec, f32 *pos, s16 yaw, u8 flags, u8 state) {
    s8 bit;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x4E;
        D_0071A000[1] = 0x10;
        D_0071A000[3] = rec->kind;
        bit = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, &D_0071A000[4], 0, &bit);
        *(s16 *)&D_0071A000[0xC] = yaw;
        D_0071A000[0xE] = flags;
        D_0071A000[0xB] = state;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = (s32)pos[0];
    rec->pos[1] = (s32)pos[1];
    rec->pos[2] = (s32)pos[2];
    rec->yaw = yaw;
    rec->unk45 = flags;
    rec->unk40 = state;
}

/* Moves the record to pos and sets its 0x2A and 0x40 bytes, sending the change to the other players first. */
void write_record_xyz2a40_with_optional_type4f_event_candidate(EventRec *rec, f32 *pos, u8 a, u8 b) {
    s8 bit;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x4F;
        D_0071A000[1] = 0xE;
        D_0071A000[3] = rec->kind;
        bit = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, &D_0071A000[4], 0, &bit);
        D_0071A000[0xB] = a;
        D_0071A000[0xC] = b;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = (s32)pos[0];
    rec->pos[1] = (s32)pos[1];
    rec->pos[2] = (s32)pos[2];
    rec->unk2A = a;
    rec->unk40 = b;
}

/* Does what the type 0x4E writer does, then clears the record's 0x39 flag when its bytes 2 and 0x46 are both 1. */
void write_record_pose_fields_and_conditionally_dirty_type4d_event_candidate(EventRec *rec, f32 *pos, s16 yaw, u8 flags, u8 state) {
    s8 bit;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->unk2B == 1) {
            return;
        }
        D_0071A000[0] = 0x4D;
        D_0071A000[1] = 0x10;
        D_0071A000[3] = rec->kind;
        bit = 0;
        encode_float_xyz_as_three18bit_integer_fields_candidate(pos, &D_0071A000[4], 0, &bit);
        *(s16 *)&D_0071A000[0xC] = yaw;
        D_0071A000[0xE] = flags;
        D_0071A000[0xB] = state;
        func_001AF000(8, D_0071A000, 0, 4);
    }
    rec->pos[0] = (s32)pos[0];
    rec->pos[1] = (s32)pos[1];
    rec->pos[2] = (s32)pos[2];
    rec->yaw = yaw;
    rec->unk45 = flags;
    rec->unk40 = state;
    if (rec->unk2 == 1 && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
}
