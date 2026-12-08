#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* The short message record at D_0071A000: its four action bytes at 4 and two halfwords at 8. */
typedef struct {
    u8 pad0[4];
    u8 act[4]; /* 0x04 */
    s16 half[2]; /* 0x08 */
    s16 more[4]; /* 0x0C */
} ShortMsg;

/* The short message record read with two action bytes at 4 and two halfwords at 6. */
typedef struct {
    u8 pad00[4];
    u8 act[2]; /* 0x04 */
    s16 half[2]; /* 0x06 */
} ShortMsgPair;

/* The tail of the short message record from 0xE, read as four bytes or as four halfwords. */
typedef struct {
    u8 pad00[0xE];
    u8 b[4]; /* 0x0E */
} MsgTailBytes;

typedef struct {
    u8 pad00[0xE];
    s16 h[4]; /* 0x0E */
} MsgTailHalves;

/* A message carrying a position as three halfwords, a heading and two action bytes. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[2];
    s16 yaw; /* 0x08 */
    s16 extra; /* 0x0A */
    u8 act0; /* 0x0C */
    u8 act1; /* 0x0D */
    u8 rest[1]; /* 0x0E */
} MsgPos;

/* A message that starts a player-bound actor: a position, a heading, a block of compact words from 0xA and the action bytes from 0x12. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[2];
    s16 yaw; /* 0x08 */
    u8 words[8]; /* 0x0A */
    u8 act0; /* 0x12 */
    u8 act1; /* 0x13 */
    u8 unk14; /* 0x14 */
    u8 player; /* 0x15 */
} MsgBound;

/* A message that starts a thrown or fired actor: a position, a heading, a counter and the actor's bytes. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[4];
    s16 yaw; /* 0x0A */
    s16 counter; /* 0x0C */
    s16 unk0E; /* 0x0E */
    u8 act1; /* 0x10 */
    u8 pad11;
    u8 b12; /* 0x12 */
    u8 b13; /* 0x13 */
    u8 b14; /* 0x14 */
    u8 b15; /* 0x15 */
    u8 b16; /* 0x16 */
    u8 b17; /* 0x17 */
    u8 b18; /* 0x18 */
    u8 flag; /* 0x19 */
} MsgShot;

/* A short message as it arrives: four action bytes and four halfwords at 4; the packed values follow from 8. */
typedef struct {
    u8 act[4]; /* 0x00 */
    s16 half[4]; /* 0x04 */
} ShortMsgIn;

/* A message as it arrives: four action bytes, two halfwords at 4, four at 8 and two bytes at 0x10. */
typedef struct {
    u8 act[4]; /* 0x00 */
    s16 pair[2]; /* 0x04 */
    s16 more[4]; /* 0x08 */
    u8 unk10; /* 0x10 */
    u8 unk11; /* 0x11 */
} MsgIn;

/* The halfwords of an actor from 0xC read as an array. */
typedef struct {
    u8 pad0[0xC];
    s16 pair[4]; /* 0x0C */
} ActorPair;

extern ShortMsg D_0071A000;
extern u8 D_0071A004[];
extern u8 D_0071A008[];
extern u8 D_00760607[];
extern u8 D_00760609[];
extern u8 D_0076060A[];
extern u8 D_0071A00B[];
extern u8 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_00760610[];
extern u8 D_00760611[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760618[];
extern u8 D_00760619[];
extern u8 D_0076061A[];
extern u8 D_0076061B[];
extern u8 D_0076061C[];
extern u8 D_0076061D[];
extern u8 D_00760614[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760615[];

/* An effect job: the values it was started with are the words from 0x60; 0x68 and 0x100 are read by one handler each. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6]; /* 0x60 */
} EffectJob;

/* A job that removes an item: the flag bit number at 0x60, the item at 0x68 and the player at 0x100. */
typedef struct {
    u8 pad00[0x60];
    u32 flagBit; /* 0x60 */
    u8 pad64[4];
    u16 item; /* 0x68 */
    u8 pad6A[0x100 - 0x6A];
    u8 player; /* 0x100 */
} ItemJob;

/* One 0x1100 byte player record (only its address is used here). */
typedef struct {
    u8 pad[0x1100];
} PlayerRec;

extern Vec3 D_0074E580[];
extern Vec3 D_0074FD70[];
extern Vec3 D_0074E490[];
extern s32 D_0074E4C0[];
extern Vec3 *D_0074E570[];
extern s16 D_24A3D8[4];
extern u8 D_24A3E0[8];
extern Vec3 D_0074E0C0;
extern PlayerRec D_00476DD0[];
extern u32 D_0048AC10[];
u8 *encode_float_xyz_as_three18bit_integer_fields_candidate(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *append_low_order_integer_bits_to_byte_stream_candidate(s32 value, u8 *p, s8 bit, s32 width, s8 *outBit);
void flmatInit(f32 *m);
ActorF2 *func_006EFE00();
void func_006EFF00(ActorF2 *a, s32 b);
void func_0057D4E0(ActorF2 *a, NetRecord *rec);
void Nav_GetNodePos(f32 *out, s32 node);
void func_006F04C0(ActorF2 *a, u8 *out);
void restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(ActorF2 *a, u8 *words, ...);
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, s8 *flag);
u8 *func_006F0310(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count);
u8 *func_006F03B0(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count);
void Job_Clear(void *j);
s16 *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);
void f2_func_005521B0(s32 a, f32 *m, Vec3 *pos, s32 id);
void func_005B14E0(Vec3 *pos, s32 a, s32 b);
void destroy_first_matching_inventory_content_with_class6_secondary_scan_candidate(PlayerRec *rec, s32 id);

/* Copies the actor's vector at 0xC60 as integers and its byte at 0xC48 into a network record, then encodes the vector into D_0071A004. */
void func_006EB630(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->unk10 = (s32)a->unkC60[0];
    rec->unk14 = (s32)a->unkC60[1];
    rec->unk18 = (s32)a->unkC60[2];
    rec->unk2A = a->unkC48;
    D_0071A00B[0] = a->unkC48;
    end = 0;
    encode_float_xyz_as_three18bit_integer_fields_candidate(a->unkC60, D_0071A004, 0, &end);
}

/* Like func_006EB630, and also copies the actor's second action byte to the shared bytes at D_0071A00C. */
void func_006EFCF0(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->unk10 = (s32)a->unkC60[0];
    rec->unk14 = (s32)a->unkC60[1];
    rec->unk18 = (s32)a->unkC60[2];
    rec->unk2A = a->unkC48;
    D_0071A00B[0] = a->unkC48;
    end = 0;
    encode_float_xyz_as_three18bit_integer_fields_candidate(a->unkC60, D_0071A004, 0, &end);
    D_0071A00C[0] = a->act[1];
}

/* Copies the actor's rotation, counter and action bytes into a network record and the shared bytes at D_0071A000, and the record's byte 0x45 to D_00760610. */
void func_006EBC80(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    for (i = 0; i < 4; i++) {
        D_0071A000.act[i] = a->act[i];
    }
    for (i = 0; i < 2; i++) {
        D_0071A000.half[i] = ((ActorPair *)a)->pair[i];
    }
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->unk540;
    D_00760610[0] = rec->unk45;
}

/* Starts effect 7 at two positions, giving each the job's second value, then ends the job. */
void func_006E7510(EffectJob *job) {
    f32 m[16];
    s32 i;
    s16 *e;

    flmatInit(m);
    for (i = 0; i < 2; i++) {
        e = func_005521C0(0, m, &D_0074E580[i], 7);
        if (e != NULL) {
            e[6] = job->w[1];
        }
    }
    Job_Clear(job);
}

/* Starts effect 12 at four positions, giving each the job's first two values, then ends the job. */
void func_006FD260(EffectJob *job) {
    f32 m[16];
    s32 i;
    s16 *e;

    flmatInit(m);
    for (i = 0; i < 4; i++) {
        e = func_005521C0(0, m, &D_0074FD70[i], 12);
        if (e != NULL) {
            e[6] = job->w[0];
            e[7] = job->w[1];
        }
    }
    Job_Clear(job);
}

/* Starts effect 5 at each position of the list chosen by the job's first value, then ends the job. */
void func_006E7250(EffectJob *job) {
    f32 m[16];
    Vec3 *list;
    s32 i;

    list = D_0074E570[job->w[0]];
    flmatInit(m);
    for (i = 0; i < D_24A3E0[job->w[0]]; i++) {
        func_005521C0(0, m, &list[i], 5);
    }
    Job_Clear(job);
}

/* Starts an effect for each of the job's four values from the second that is not 0xFF, then ends the job. */
void func_006E7130(EffectJob *job) {
    s32 i;
    s32 id;

    for (i = 1; i < 5; i++) {
        id = job->w[i];
        if (id != 0xFF) {
            func_005B14E0(&D_0074E490[id], D_24A3D8[id], D_0074E4C0[id]);
        }
    }
    Job_Clear(job);
}

/* Starts effect 3 at the position chosen by the job's first value, then ends the job. */
void func_006E4480(EffectJob *job) {
    f32 m[16];
    Vec3 pos[1];

    pos[0] = D_0074E0C0;
    flmatInit(m);
    f2_func_005521B0(0, m, &pos[job->w[0]], 3); /* match: the original indexes the one-entry local copy by the job's value */
    Job_Clear(job);
}

/* Removes the item the job names from its player's inventory, sets the job's first value as a bit of the flag table, then ends the job. */
void func_006E71D0(ItemJob *job) {
    u32 id;

    destroy_first_matching_inventory_content_with_class6_secondary_scan_candidate(&D_00476DD0[job->player], job->item);
    id = job->flagBit;
    D_0048AC10[id >> 5] |= 1 << (id & 0x1F);
    Job_Clear(job);
}

/* Copies the actor's position and heading into a network record, resets the actor's counter at 0x540 and the record's counter at 0x1C to -1, marks the record's byte 0x45 and copies the actor's step and its bytes at 0xB37, 0x13E, 0x140, 0x141 and 0x148 to 0x14B into the shared message bytes. */
void func_006EF170(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    a->unk540 = -1;
    rec->unk1C = -1;
    rec->unk45 = 1;
    D_0071A004[0] = a->act[1];
    D_0071A00B[0] = a->unkB37;
    D_0071A005[0] = a->unk140;
    *(u8 *)D_0071A006 = a->unk148;
    D_00760607[0] = a->unk149;
    D_0071A008[0] = a->unk14A;
    D_00760609[0] = a->unk14B;
    D_0076060A[0] = a->unk141;
    D_0071A00C[0] = a->unk13E;
}

/* Takes a free actor for a network record, unless it is already in action 4, and starts it in action 4 with the step and the bytes from the message. Returns the actor or NULL. */
ActorF2 *func_006EFC20(NetRecord *rec, u8 *src) {
    ActorF2 *a = func_006EFE00();

    if (a == NULL) {
        return NULL;
    }
    if (a->act[0] == 4) {
        return a;
    }
    rec->unk1C = -1;
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->act[0] = 4;
    a->act[1] = src[0];
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkB37 = src[7];
    a->unk140 = src[1];
    a->unk148 = src[2];
    a->unk149 = src[3];
    a->unk14A = src[4];
    a->unk14B = src[5];
    a->unk141 = src[6];
    a->unk13E = src[8];
    a->unk540 = -1;
    return a;
}

/* Copies the actor's action bytes and two halfword groups into the shared message record, then its flag byte (with bit 0x80 when byte 0xC42 is 1) into that record and the network record. */
void func_006EB050(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;

    for (i = 0; i < 4; i++) {
        D_0071A000.act[i] = a->act[i];
        D_0071A000.more[i] = a->unkC00[i];
    }
    for (j = 0; j < 2; j++) {
        D_0071A000.half[j] = ((ActorPair *)a)->pair[j];
    }
    D_00760615[0] = rec->unk45;
    D_00760614[0] = a->unkC43;
    if (a->unkC42 == 1) {
        D_00760614[0] |= 0x80;
    }
    rec->unk7 = D_00760614[0];
}

/* Copies the actor's action bytes and two halfwords into the shared message record, then packs two groups of its values after it. */
void func_006EB1F0(ActorF2 *a) {
    u16 i;
    u16 j;
    u8 *next;
    s8 end;

    for (i = 0; i < 4; i++) {
        D_0071A000.act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        D_0071A000.half[j] = ((ActorPair *)a)->pair[j];
    }
    end = 0;
    next = func_006F0310(a, D_0071A00C, 0, &end, 0, 4);
    func_006F0310(a, next, end, &end, 1, 6);
}

/* Takes a free actor for a network record and fills its action bytes and halfwords from the message, then starts it from the message's byte 0x10. Returns the actor or NULL. */
ActorF2 *func_006EB120(NetRecord *rec, MsgIn *src) {
    ActorF2 *a;
    u16 i;
    u16 j;

    if ((a = func_006EFE00()) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src->act[i];
        a->unkC00[i] = src->more[i];
    }
    for (j = 0; j < 2; j++) {
        ((ActorPair *)a)->pair[j] = src->pair[j];
    }
    rec->unk7 = src->unk10;
    rec->unk45 = src->unk11;
    func_006EFF00(a, src->unk10);
    return a;
}

/* Takes a free actor and fills its action bytes and halfwords from the message, then unpacks two groups of values that follow it. Returns the actor or NULL. */
ActorF2 *func_006EB2C0(NetRecord *rec, ShortMsgIn *src) {
    ActorF2 *a;
    u16 i;
    u16 j;
    u8 *next;
    s8 end;

    if ((a = func_006EFE00()) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src->act[i];
    }
    for (j = 0; j < 4; j++) {
        ((ActorPair *)a)->pair[j] = src->half[j];
    }
    end = 0;
    next = func_006F03B0(a, (u8 *)src + 8, 0, &end, 0, 4);
    func_006F03B0(a, next, end, &end, 1, 6);
    return a;
}

/* Copies the actor's position as integers into a network record and the shared halfwords at D_0071A004, its heading and counter likewise, and its four action bytes into the message tail. */
void func_006EEB60(ActorF2 *a, NetRecord *rec) {
    s16 i;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    for (i = 0; i < 4; i++) {
        ((MsgTailBytes *)&D_0071A000)->b[i] = a->act[i];
    }
}

/* Copies the actor's position as integers into a network record and the shared halfwords at D_0071A004, its heading likewise, its four halfwords at 0xC00 into the message tail and its step and byte 0xC43 into two shared bytes. */
void func_006EAD50(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    for (i = 0; i < 4; i++) {
        ((MsgTailHalves *)&D_0071A000)->h[i] = a->unkC00[i];
    }
    D_00760616[0] = a->act[1];
    D_00760617[0] = a->unkC43;
}

/* Reads a position from the message into a network record, keeps the message's two bytes as the record's bytes 0x22 and 0x24, takes a free actor, puts it at that position as scenario src[0] and starts it. Returns the actor or NULL. */
ActorF2 *func_006ED5F0(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src + 2, 0, &end);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk39 = 0;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->unk1E2 = src[0];
    func_0057D4E0(a, rec);
    return a;
}

/* Like func_006ED5F0 for a message that carries a halfword at 2 (kept in the record's halfword at 0x3E) and the position from byte 4. */
ActorF2 *func_006ED9F0(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src + 4, 0, &end);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk3E = *(s16 *)(src + 2);
    rec->unk39 = 0;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->unk1E2 = src[0];
    func_0057D4E0(a, rec);
    return a;
}

/* Takes a free actor for a network record and fills its action bytes, heading and position from the message; for a record of type 1 it also keeps the position as its home at 0xD60. Returns the actor or NULL. */
ActorF2 *func_006EBE40(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;
    u16 i;

    end = 0;
    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src + 6, 0, &end);
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src[i];
    }
    a->rot[1] = *(s16 *)(src + 4);
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    switch (rec->type) {
    case 1:
        *(Vec3 *)&a->unkD60 = *(Vec3 *)a->pos;
        break;
    }
    return a;
}

/* Takes a free actor for a message that carries a position as halfwords: copies the position and heading to the record and the actor, starts the actor from the message's two action bytes and, for kind 0x2B, keeps the message's extra halfword at 0xD6E. Returns the actor or NULL. */
ActorF2 *func_006EDF40(NetRecord *rec, MsgPos *src) {
    ActorF2 *a;

    rec->unk10 = src->x;
    rec->unk14 = src->y;
    rec->unk18 = src->z;
    rec->unkC = src->yaw;
    if ((a = func_006EFE00()) == NULL) {
        return NULL;
    }
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(a, src->rest);
    if (a->kind == 0x2B) {
        ((ActorAltF2 *)a)->unkD6E = src->extra;
    }
    return a;
}

/* Like func_006ED9F0 for a message that also carries a byte at 0xB (kept in the record's byte 0x40). */
ActorF2 *func_006EBF20(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src + 4, 0, &end);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk3E = *(s16 *)(src + 2);
    rec->unk40 = src[0xB];
    rec->unk39 = 0;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->unk1E2 = src[0];
    func_0057D4E0(a, rec);
    return a;
}

/* Takes a free actor for a message that carries a position as halfwords and a route node at 0xE: copies the position and heading, takes the node's position as the actor's goal at 0xC60, and starts the actor from the message's two action bytes; for kind 0x2B it also keeps the byte at 0xF. Returns the actor or NULL. */
ActorF2 *func_006EE980(NetRecord *rec, MsgPos *src) {
    ActorF2 *a;

    rec->unk10 = src->x;
    rec->unk14 = src->y;
    rec->unk18 = src->z;
    rec->unkC = src->yaw;
    if ((a = func_006EFE00()) == NULL) {
        return NULL;
    }
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->unk12 = src->extra;
    a->unkCB7 = src->rest[0];
    Nav_GetNodePos(a->unkC60, a->unkCB7);
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->kind == 0x2B) {
        a->unkD39 = src->rest[1];
    }
    return a;
}

/* Copies the actor's position and heading into a network record and the shared halfwords, with its counter at 0x12, its two action bytes and the route node byte at 0xCB7 into the shared bytes, and for kind 0x2B the byte at 0xD3A. */
void func_006EE890(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->unk12;
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
    D_00760612[0] = a->unkCB7;
    if (a->kind == 0x2B) {
        D_00760613[0] = a->unkD3A;
    }
}

/* Copies the actor's position and heading into a network record and the shared halfwords, its two action bytes into the shared bytes, packs the rest with func_006F04C0 and, for kind 0x2B, keeps the halfword at 0xD6E. */
void func_006EDE40(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
    func_006F04C0(a, D_00760612);
    if (a->kind == 0x2B) {
        D_0071A00E[0] = ((ActorAltF2 *)a)->unkD6E;
    }
}

/* Takes a free actor for a message that starts a player-bound actor: copies the position and heading to the record and the actor, starts it from the message's action bytes, binds it to the player the message names and restores its score rows from the message. Returns the actor or NULL. */
ActorF2 *func_006EFA50(NetRecord *rec, MsgBound *src) {
    ActorF2 *a;
    u8 player;

    if ((a = func_006EFE00()) == NULL) {
        return NULL;
    }
    rec->unk10 = src->x;
    rec->unk14 = src->y;
    rec->unk18 = src->z;
    rec->unkC = src->yaw;
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->unkD8B = src->unk14;
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkC42 = 0;
    a->unkC43 = src->player;
    player = a->unkC43;
    a->target = &D_00476DD0[player];
    restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(a, src->words, player);
    return a;
}

/* Takes a free actor for a message that starts a shot: copies the position, heading and counter to the record and the actor, starts it in action 3 and copies the message's bytes into the actor. Returns the actor or NULL. */
ActorF2 *func_006EE350(NetRecord *rec, MsgShot *src) {
    ActorF2 *a;

    rec->unk10 = src->x;
    rec->unk14 = src->y;
    rec->unk18 = src->z;
    rec->unkC = src->yaw;
    rec->unk1C = src->counter;
    rec->unk45 = src->flag;
    if ((a = func_006EFE00()) == NULL) {
        return NULL;
    }
    a->unk115 |= 1;
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->unk540 = src->counter;
    a->act[0] = 3;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unk148 = src->b12;
    a->unk149 = src->b13;
    a->unk14A = src->b14;
    a->unk14B = src->b15;
    a->unk141 = src->b16;
    a->unk13E = src->b18;
    a->unkB37 = src->b17;
    a->unkC4C = src->unk0E;
    return a;
}

/* Copies the actor's position, heading, counters at 0x540 and 0xC4C, step and the bytes at 0xB37, 0x13E, 0x141 and 0x148 to 0x14B into the shared message bytes and a network record. */
void func_006EE220(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    D_0076061D[0] = rec->unk45;
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    D_0071A00E[0] = a->rot[1];
    D_00760616[0] = a->unk148;
    D_00760617[0] = a->unk149;
    D_00760618[0] = a->unk14A;
    D_00760619[0] = a->unk14B;
    D_0076061A[0] = a->unk141;
    D_0076061C[0] = a->unk13E;
    D_0076061B[0] = a->unkB37;
    D_00760614[0] = a->act[1];
    *(s16 *)D_00760610 = a->unk540;
    *(s16 *)D_00760612 = a->unkC4C;
}

/* Copies the actor's position, heading, goal at 0xC60, counter at 0xE, action bytes, node byte and motion id into a network record and the shared message bytes, and packs the rest with func_006F04C0. */
void func_006EDAE0(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_00760614 = a->rot[1];
    *(s16 *)D_0071A00C = a->unkC60[0];
    D_0071A00E[0] = a->unkC60[1];
    *(s16 *)D_00760610 = a->unkC60[2];
    *(s16 *)D_00760616 = a->unkE;
    D_00760618[0] = a->act[0];
    D_00760619[0] = a->act[1];
    D_0076061A[0] = a->unkCB7;
    D_0076061B[0] = a->unk1F2;
    func_006F04C0(a, D_0076061C);
}

/* Copies the actor's position and heading into a network record and the shared message, its four halfwords at 0xC00 into the message and its counter, step and bytes at 0xD39, 0xCB7, 0xD3B and 0xD3C into the shared bytes. */
void func_006EA670(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    for (i = 0; i < 4; i++) {
        D_0071A000.more[i] = a->unkC00[i];
    }
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_00760614 = a->rot[1];
    *(s16 *)D_00760616 = a->unkE;
    D_00760618[0] = a->act[1];
    D_00760619[0] = a->unkD39;
    D_0076061A[0] = a->unkCB7;
    D_0076061B[0] = a->unkD3B;
    D_0076061C[0] = a->unkD3C;
}

/* Copies the actor's two action bytes and two halfwords into the message, its heading and byte 0xB36 into the shared bytes, encodes its position into D_0071A00C with the byte at 0xB37 after it, and sets the flag byte (with 0x80 when the target is of type 1) in the shared bytes and the network record. */
void func_006ED330(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorF2 *target;

    for (i = 0; i < 2; i++) {
        ((ShortMsgPair *)&D_0071A000)->act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        ((ShortMsgPair *)&D_0071A000)->half[j] = ((ActorPair *)a)->pair[j];
    }
    *(s16 *)D_0076060A = a->rot[1];
    D_00760614[0] = a->unkB36;
    end = 0;
    next = encode_float_xyz_as_three18bit_integer_fields_candidate(a->pos, D_0071A00C, 0, &end);
    append_low_order_integer_bits_to_byte_stream_candidate(a->unkB37, next, end, 2, &end);
    D_00760615[0] = a->unkC43;
    target = (ActorF2 *)a->target;
    if (target != NULL && target->type == 1) {
        D_00760615[0] |= 0x80;
    }
    rec->unk7 = D_00760615[0];
}
