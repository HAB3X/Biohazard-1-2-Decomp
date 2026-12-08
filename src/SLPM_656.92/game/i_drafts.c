#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* Parked drafts: each behaves like the original function but does not rebuild its bytes yet. */
#ifdef NON_MATCHING

/* One 0x1100 byte player record (only its address is used here). */
typedef struct {
    u8 pad[0x1100];
} PlayerRec;

/* The header of the scene sound table: its entries start at the offset stored at 8. */
typedef struct {
    u8 pad0[8];
    s32 entries; /* 0x08 */
} SoundTable;

/* The short message record at D_0071A000: its four action bytes at 4 and two halfwords at 8. */
typedef struct {
    u8 pad00[4];
    u8 act[4]; /* 0x04 */
    s16 half[2]; /* 0x08 */
} ShortMsgD;

/* The halfwords of an actor from 0xC read as an array. */
typedef struct {
    u8 pad00[0xC];
    s16 pair[4]; /* 0x0C */
} ActorPairD;

extern PlayerRec D_00476DD0[];
extern ShortMsgD D_0071A000;
extern u8 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_00760610[];
extern u8 D_00760618[];
extern void *volatile D_24B264;
extern void (*D_24A288[1])(ActorF2 *a);
extern u16 D_003137BA[];
extern s32 D_0076A6C0[];
extern SoundTable *D_0076A700[];
extern u8 D_003137BC[];
extern u8 D_003137DD[];
extern u8 D_004912BD[];

void func_006C4410(void);
u8 *encode_float_xyz_as_three18bit_integer_fields_candidate(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *append_low_order_integer_bits_to_byte_stream_candidate(s32 value, u8 *p, s8 bit, s32 width, s8 *outBit);
s8 func_0070F9B0(void);
s8 func_0070EFD0(ActorF2 *a);
void func_0070DE90(ActorF2 *a);
s32 get_first_room_owner_with_local_room_fallback_candidate(u16 id);
u16 func_001ADEF0(s32 n);
void func_7EA9E0(ActorF2 *a, s32 b);
void func_7DA650(ActorF2 *a, s32 b);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void decode_ff_xor_message_string_to_destination_candidate(u8 *src, u8 *dst);

/* Follows the actor's target: copies the target's position to the actor's vector at 0xC60 while the byte at 0xD84 is clear, runs the handler for the current step, and sets player flag 0x50 outside scenarios 0x15 to 0x17.
   2 words off: the original's second compare uses $at where this one uses v1 (the global is volatile only to force the second read); 9 attempts. */
void func_006D1620(ActorF2 *a) {
    void *target = a->target;

    D_24B264 = target;
    if (target == NULL) {
        func_006C4410();
        return;
    }
    if (a->unkD84 == 0) {
        *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorF2 *)D_24B264)->pos;
    }
    D_24A288[a->act[1]](a);
    if (D_003137BA[0] < 0x15 || D_003137BA[0] >= 0x18) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* Counts the frames the actor stays on the same 8-unit grid cell in x and z; any move to another cell restarts the count.
   Not matching: the original keeps the returned halfword in a register shifted left (dsll32 at every return) and loads all four positions before the first compare; 8 attempts. */
s16 func_006BED10(ActorF2 *a) {
    ActorAltF2 *alt = (ActorAltF2 *)a;

    if (a->unk16C == 0) {
        alt->unkD6C = 0;
        return 0;
    }
    if (((s32)a->pos[0] & ~7) != ((s32)a->prevPos[0] & ~7)) {
        alt->unkD6C = 0;
        return 0;
    }
    if (((s32)a->pos[2] & ~7) != ((s32)a->prevPos[2] & ~7)) {
        alt->unkD6C = 0;
        return 0;
    }
    alt->unkD6C++;
    return alt->unkD6C & 0x7FFF;
}

/* When the player record named by the first value is in use and its byte 0xBB4 is set, clears its fields at 0x10C4 and 0x10C8 and runs two reset calls. Returns 0.
   Not matching (7 words): the original has two separate return-0 blocks before the body; 6 attempts. */
s32 func_006D9760(s32 *id) {
    ActorF2 *a = (ActorF2 *)&D_00476DD0[*id];

    if (a->active != 0 && a->unkBB4 != 0) {
        a->unk10C8 = 0;
        a->unk10C4 = -1;
        func_7EA9E0(a, 0);
        func_7DA650(a, 0);
    }
    return 0;
}

/* Copies the name of the scene sound entry whose key matches D_003137BC (the second form when D_003137DD is set) into the buffer; an empty name when the table is not loaded or nothing matches.
   Not matching: the original's loop puts the increment and the 0x7F test before the body and keeps the key in a0; 7 attempts. */
void func_006BB4C0(u8 *out) {
    s32 i;
    u8 *entry;
    u8 key;

    if (D_0076A6C0[0] == 0) {
        out[0] = 0;
        return;
    }
    entry = (u8 *)D_0076A700[0] + D_0076A700[0]->entries;
    key = D_003137BC[0];
    for (i = 0; i < 0x7F; i++, entry += 0x58) {
        if (entry[1] == key) {
            if (D_003137DD[0] == 0) {
                decode_ff_xor_message_string_to_destination_candidate(entry + 8, out);
            } else {
                decode_ff_xor_message_string_to_destination_candidate(entry + 0x28, out);
            }
            return;
        }
    }
}

/* Unless func_0070F9B0 reports the actor busy, remembers the actor's action and step, then (when it belongs to another room owner, is hurt or cannot continue) restarts it in action 1 with a random step.
   Not matching (2 words): the original picks the new step with a movn where this builds it with sltu; 6 attempts. */
void func_0070D990(ActorF2 *a) {
    u8 local;

    if (func_0070F9B0() == 0) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        local = D_004912BD[0];
        if (local != get_first_room_owner_with_local_room_fallback_candidate(a->unk1E2) || ((ActorAltF2 *)a)->unkD24 > 0 || func_0070EFD0(a) == 0) {
            a->act[0] = 1;
            a->act[1] = (func_001ADEF0(1) & 7) ? 1 : 0;
            a->act[2] = 0;
            a->act[3] = 0;
            func_0070DE90(a);
            a->unkC54 = 1;
        }
    }
}

/* Copies the actor's position, heading, byte 0xBBB and counter into a network record, its action bytes and halfwords into the message and its heading and counter into the shared halfwords, then encodes its position into D_00760610 with byte 0xBBB after it.
   Not matching (register allocation, 30 words): the original keeps the actor in s0 from the start and counts in a3; 5 attempts. */
void func_006EA3E0(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorAltF2 *alt = (ActorAltF2 *)a;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk20 = alt->unkBBB;
    rec->unk1C = a->unk540;
    for (i = 0; i < 4; i++) {
        D_0071A000.act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        D_0071A000.half[j] = ((ActorPairD *)a)->pair[j];
    }
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->unk540;
    D_00760618[0] = rec->unk45;
    end = 0;
    next = encode_float_xyz_as_three18bit_integer_fields_candidate(a->pos, D_00760610, 0, &end);
    append_low_order_integer_bits_to_byte_stream_candidate(alt->unkBBB, next, end, 4, &end);
}

#endif
