#include "common.h"
#include "thing.h"
#include "object.h"

extern Vec3 D_0071C3B0[];
extern s16 D_249AC8[4];
typedef struct {
    Vec3 v;
    f32 pad;
} Vec3Pad;
extern Vec3Pad D_007530B4[];
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 func_001ADEF0(s32 n);

/* Puts the actor in action 1, substate 0xDF, saves its start state and publishes the change. */
void func_0054D6A0(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xDF;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = 0;
    serialize_actor_state_message_candidate((DrawObjFull *)t, 3);
}

/* Puts the actor in action 1, substate 0xDF, saves its start state, sets its variant to 1 and publishes the
   change. */
void func_0054D6F0(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xDF;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = 1;
    serialize_actor_state_message_candidate((DrawObjFull *)t, 3);
}

/* Puts the actor in action 1, substate 0xB9, saves its start state, picks a random variant and publishes the
   change. */
void func_00601C60(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0xB9;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart((DrawObjFull *)t);
    t->act[3] = (u16)func_001ADEF0(1);
    serialize_actor_state_message_candidate((DrawObjFull *)t, 1);
}

/* Puts the actor at one of four fixed positions and facings. */
void func_005DA1D0(Thing *t, s32 i) {
    i &= 3;
    *(Vec3 *)t->pos = D_0071C3B0[i];
    t->rot[1] = D_249AC8[i];
}

/* Copies one of twelve fixed positions into the output; returns 1 when the index is valid. */
s32 func_005DA8D0(f32 *out, u8 i) {
    if (i >= 0 && i < 0xC) {
        *(Vec3 *)out = D_007530B4[i].v;
        return 1;
    }
    return 0;
}
