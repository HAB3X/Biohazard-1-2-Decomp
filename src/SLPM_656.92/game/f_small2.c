#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

extern u8 D_0071A000[];
extern u8 D_0071A004[];
extern s16 D_0071A008[];
extern u8 D_00760610[];
extern u8 D_003614F7[];
extern u8 D_0074FEE0[];
extern u8 D_0074FEEC[];
extern s32 D_0076A70C[];
extern void *D_24B244;

void func_005B1210(void *a, s32 b, s32 c, f32 d);
u8 *encode_float_xyz_as_three18bit_integer_fields_candidate(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, u8 *flag);
s8 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
s32 f2_func_00687AD0(ActorF2 *a);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
void func_006B5960(s32 a, s32 b, s32 c, s32 d, s32 e);
void *memset(void *dst, s32 c, u32 n);

/* Starts the effect of the 0x10-byte entry of D_0074FEE0 chosen by the actor's byte 4, then runs func_005436F0 on the actor. */
void func_006FDD90(ActorF2 *a) {
    s32 off = a->unk4 * 0x10;

    func_005B1210(D_0074FEE0 + off, *(s16 *)(D_0074FEEC + off), 0x27, 2.0f);
    func_005436F0(a);
}

/* Copies the actor's four action bytes and its 0x92 value into the bytes at D_0071A004 and D_0071A008, and encodes its position into D_00760610. */
void func_006EBDD0(ActorF2 *a) {
    u16 i;
    s8 end;

    for (i = 0; i < 4; i++) {
        D_0071A000[i + 4] = a->act[i];
    }
    D_0071A008[0] = a->rot[1];
    end = 0;
    encode_float_xyz_as_three18bit_integer_fields_candidate(a->pos, D_00760610, 0, &end);
}

/* Copies the actor's position as integers into a network record and encodes the position into D_0071A004. */
void func_006ED740(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    end = 0;
    encode_float_xyz_as_three18bit_integer_fields_candidate(a->pos, D_0071A004, 0, &end);
}

/* Decodes a network record's position from the stream and copies bytes 7 and 8 of the stream to the record. */
s32 func_006EF900(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src, 0, &flag);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    ((u8 *)rec)[0x2A] = src[7];
    rec->unk40 = src[8];
    return 0;
}

/* Decodes a network record's position from the stream and copies stream bytes 7 to 0xA (the 0x40, 0x1C and 0x45 members) to the record. */
s32 func_006EF880(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src, 0, &flag);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk1C = *(s16 *)(src + 8);
    rec->unk45 = src[0xA];
    rec->unk40 = src[7];
    return 0;
}

/* Ticks the actor's animation and, unless f2_func_00687AD0 says otherwise, turns it toward the point at 0xC60 and routes it to its handler once it is within 50 units of that point. */
void func_00677100(ActorF2 *a) {
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (f2_func_00687AD0(a) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
        if (func_00615C30(a->unkC60, a->pos, 50.0f) != 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        }
    }
}

/* Clears bit 0 of byte 0 of the actor's D_003614F7 record and, unless bit 0x8000000 of its flags is set, resets its action bytes and hides it. */
void func_00713380(ActorF2 *a) {
    u8 *row = D_003614F7 + a->unkFD1 * 0x78;

    *row &= 0xFE;
    if (!(a->unkBB8 & 0x08000000)) {
        if (a->unkFD3 != 0) {
            a->act[0] = 0;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->unkFD4 = 0;
        }
        a->unkFD3 = 0;
        a->visible = 1;
    }
    a->visible = 0;
}

/* Clears the 0x594-byte block whose address is in D_0076A70C, remembers it in D_24B244 and starts func_006B5960 on the 64-aligned end of the block. */
void func_006B53D0(void) {
    s32 base = D_0076A70C[0];

    D_24B244 = (void *)base;
    memset(D_24B244, 0, 0x594);
    func_006B5960(0, (base + 0x5D3) / 64 * 64, 0x20, *(u16 *)0x313806 + 0x400, 0);
}
