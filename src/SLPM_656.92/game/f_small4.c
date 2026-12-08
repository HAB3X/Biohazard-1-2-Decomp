#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

extern u8 *D_24B22C;
extern u8 D_00476DD0[];
extern u8 D_00720BE4[];
extern u8 D_00720BE0[];
extern u8 D_00723F9E[];
extern void (*D_00750150[])(ActorF2 *);
s32 func_006AC490(void);
s32 func_0069F620(ActorF2 *a);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
ActorF2 *func_006EFE00(u8 *rec);
void start_actor_follow(ActorF2 *a, u8 who);
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, u8 *flag);
s32 test_cached_primary_state_is_one_or_five_candidate(void *o);
s32 func_0066B480(void);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
s32 func_00704D90(ActorF2 *a, s32 x, f32 y);
void func_007086A0(ActorF2 *a);
void func_00708780(ActorF2 *a);

/* Returns the 24-bit value built from bytes 0x3077 and 0x307F of the current map view record when the view check passes, D_00720BE4 is 1, D_00723F9E is 2 and D_00720BE0 is 3; otherwise -1. */
s32 func_006BBD10(void) {
    s32 r = -1;

    if (D_24B22C != NULL && func_006AC490() != 0) {
        if (D_00720BE4[0] == 1) {
            if (D_00723F9E[0] == 2 && D_00720BE0[0] == 3) {
                r = (D_24B22C[0x3077] << 16) | D_24B22C[0x307F];
            }
        }
    }
    return r;
}

/* Looks up the route node nearest the actor when node is positive and the actor allows it, stores it at 0xCB7 and 0xD86, fetches its position into 0xD30 and sets 0xD78 to -0x8000; returns 1 when it found one. */
s32 func_0069F630(ActorF2 *a, s32 node) {
    s32 id;

    if ((s8)node <= 0) {
        return 0;
    }
    if (!(func_0069F620(a) & 0xFF)) {
        return 0;
    }
    id = (s8)flGetHierarchySI(a->pos, 2);
    if (id == -1) {
        return 0;
    }
    a->unkCB7 = id;
    a->unkD86 = id;
    Nav_GetNodePos((u8 *)a + 0xD30, a->unkCB7);
    a->unkD78 = -0x8000;
    return 1;
}

/* Creates the actor for a network record, links it to the player slot named by src[0] and returns it (NULL when none is free). */
ActorF2 *func_006EFB80(u8 *rec, u8 *src) {
    ActorF2 *a;
    u8 who;

    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    rec[0x45] = src[1];
    a->unkC43 = src[0];
    who = a->unkC43;
    a->target = D_00476DD0 + who * 0x1100;
    start_actor_follow(a, who);
    return a;
}

/* Decodes a network record's position from the stream and copies stream bytes 7 to 0xA to it; clears byte 0x39 when the record is type 1 and its byte 0x46 is 1. */
s32 func_006EF7E0(NetRecord *rec, u8 *src) {
    s32 pos[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src, 0, &flag);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk1C = *(s16 *)(src + 8);
    rec->unk45 = src[0xA];
    rec->unk40 = src[7];
    if (rec->type == 1 && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
    return 0;
}

/* When the cached primary state is 1 or 5, measures the distance to the point at 0xCBC, stores the heading difference at 0xCD8 and sets 0xCE2 from the distance (near below 200, far from 500); returns 1 while it is within 500. */
s32 func_0069E210(ActorF2 *a) {
    f32 len;

    if (test_cached_primary_state_is_one_or_five_candidate(a) != 0) {
        func_00340560(a->unkCC8, a->unkCBC, a->pos);
        len = flvecCalcLength(a->unkCC8);
        a->unkCD8 = a->unkCD6 - a->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            a->unkCE2 = 0;
        } else {
            a->unkCE2 = 1;
        }
        return 1;
    }
    return 0;
}

/* Same distance and heading measurement as func_0069E210, gated by func_0066B480. */
s32 func_0066B3E0(ActorF2 *a) {
    f32 len;

    if (func_0066B480() != 0) {
        func_00340560(a->unkCC8, a->unkCBC, a->pos);
        len = flvecCalcLength(a->unkCC8);
        a->unkCD8 = a->unkCD6 - a->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            a->unkCE2 = 0;
        } else {
            a->unkCE2 = 1;
        }
        return 1;
    }
    return 0;
}

/* Runs the handler of the actor's current step; with byte 0xD6B clear and a target within range it switches to one of two other steps instead. */
void func_00704EA0(ActorF2 *a) {
    if (a->unkD6B == 0 && Thing_PickTarget(a, 0xFA) != 0) {
        if (func_00704D90(a, 0x8000, 150.0f) != 0) {
            func_00708780(a);
            return;
        }
        func_007086A0(a);
        return;
    }
    D_00750150[a->act[1]](a);
}
