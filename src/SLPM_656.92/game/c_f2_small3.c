#include "common.h"
#include "thing.h"
#include "object.h"

s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(DrawObjFull *o);
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, u8 *flag);

typedef struct {
    u8 pad0[0x10];
    s32 x;              /* 0x10 */
    s32 y;              /* 0x14 */
    s32 z;              /* 0x18 */
    u8 pad1C[0x2A - 0x1C];
    u8 unk2A;           /* 0x2A */
} PosRec2;

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41. */
void func_0067AE40(Thing *t) {
    if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, 0x41, 0);
    }
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x29 with a four-step cycle. */
void func_00679920(Thing *t) {
    if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x29, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
    }
}

/* Decodes a packed position from a message into a record and copies a byte. */
s32 func_006EB6B0(PosRec2 *r, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(v, src, 0, &flag);
    r->x = v[0];
    r->y = v[1];
    r->z = v[2];
    r->unk2A = src[7];
    return 0;
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41. */
void func_0067BDA0(Thing *t) {
    if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, 0x41, 0);
    }
}

/* When the animation reaches its end, moves to the next phase, turns the actor half a turn and starts motion 0x41. */
void func_0067C260(Thing *t) {
    if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, 0x41, 0);
    }
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x29 with a four-step cycle. */
void func_0067A200(Thing *t) {
    if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x29, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
    }
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x25 with a four-step cycle. */
void func_0067A8F0(Thing *t) {
    if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x25, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
    }
}

/* Decodes a packed position from a message into a record and copies a byte. */
s32 func_006EF770(PosRec2 *r, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(v, src, 0, &flag);
    r->x = v[0];
    r->y = v[1];
    r->z = v[2];
    r->unk2A = src[7];
    return 0;
}

/* Decodes a packed position from a message into a record and copies a byte. */
s32 func_006EFD90(PosRec2 *r, u8 *src) {
    s32 v[3];
    u8 flag = 0;

    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(v, src, 0, &flag);
    r->x = v[0];
    r->y = v[1];
    r->z = v[2];
    r->unk2A = src[7];
    return 0;
}
