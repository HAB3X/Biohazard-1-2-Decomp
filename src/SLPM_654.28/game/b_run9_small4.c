/* GAME.BIN (File 1 only): actor steps from 0x6578A0 to 0x657DC0, run 9 */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

extern s16 D_0023BF30;
extern DrawObjFull *D_0023BF24;
extern s8 D_0023BF2C;
extern u8 D_0023ACE8[8];
extern u8 D_0023ACF0[8];
DrawObjFull *Thing_GetHeldObject(Thing *t);
void func_00659BF0(Thing *t);
void func_00658760(Thing *t, s32 motion, s8 mode, f32 a, f32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00658520(Thing *t);
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60S D_0071A04C[];
void Player_CountHit(DrawObjFull *o);
void set_flag28_only_for_scenario23_and_room20_candidate(s32 on);
extern Thing *D_0023BF28;
extern void (*D_006E0570[])(Thing *t);
s32 Thing_IsPlayerHidden(Thing *t, s8 kind);
typedef struct {
    u8 pad0[0xD2B];
    u8 seen;
} SeenView;
u8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);

/* Held-object step (act[2] 0xFF, 0, 1 and others): picks up the held object, clears the per-bone flags and plays
   the motion chosen by byte +0xD27, then counts down and plays motion 0x15/0x16; later it runs the animation and
   calls func_00658520. */
void func_006578A0(Thing *t) {
    s32 mot;

    switch (t->act[2]) {
    case 0xFF:
        FIELD(t, u8, 0xD27)++;
        FIELD(t, u8, 0xD27) &= 7;
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = Thing_GetHeldObject(t);
        FIELD(t, DrawObjFull *, 0x11C) = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < FIELD(t->anims, u8, 1); D_0023BF30++) {
            FIELD((u8 *)t + (D_0023BF30 << 5), u8, 0x1FF) = 0;
        }
        if (FIELD(t, u8, 0xD1A) == 1) {
            mot = D_0023ACE8[FIELD(t, u8, 0xD27)];
        } else {
            mot = D_0023ACF0[FIELD(t, u8, 0xD27)];
        }
        func_00658760(t, mot, 0, 0.0f, 0.0f);
        break;
    case 1:
        D_0023BF2C = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0x10) <= 0) {
            t->act[2]++;
            mot = 0x16;
            if (FIELD(t, u8, 0xD1A) == 1) {
                mot = 0x15;
            }
            func_00658760(t, mot, 0, 0.0f, 7.0f);
        }
        break;
    default:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_00658520(t);
        }
        break;
    }
}

/* Death step (act[2] 0xFF/0, then others): on entry it counts the hit, sets hp to -1, clears the per-bone flags and
   plays motion 0x13; afterwards it only runs the animation. */
void func_00657CD0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x46;
    case 0:
        func_00659BF0(t);
        Player_CountHit(D_0023BF24);
        set_flag28_only_for_scenario23_and_room20_candidate(1);
        t->act[2] = 1;
        t->unkC39 = 0;
        t->hp = -1;
        D_0071A04C[t->set].v = -1;
        for (D_0023BF30 = 0; D_0023BF30 < FIELD(t->anims, u8, 1); D_0023BF30++) {
            FIELD((u8 *)t + (D_0023BF30 << 5), u8, 0x1FF) = 0;
        }
        func_00658760(t, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Follows the player through route nodes while the player is hidden (re-plans every 600 frames or when within 40
   units), else tracks the player's position; then runs the per-state handler from D_006E0570. */
void func_00657DC0(Thing *t) {
    SeenView *sv = (SeenView *)t;

    if (t->target != NULL) {
        if (Thing_IsPlayerHidden(t, D_0023BF28->kind)) {
            if (sv->seen != 0) {
                if (--FIELD(t, s16, 0x10) <= 0) {
                    t->unkBD4 = 0.0f;
                }
            } else {
                t->unkBD4 = 0.0f;
            }
            if (t->unkBD4 <= 40.0f) {
                t->unkC9A = t->unkC9B;
                t->unkC9B = Nav_NextPoint((f32 *)&FIELD(t, f32, 0xC44), D_0023BF28->pos, t->pos);
                FIELD(t, s16, 0x10) = 0x258;
            }
            sv->seen = 1;
            D_006E0570[t->act[1]](t);
            return;
        }
        sv->seen = 0;
        FIELD(t, f32, 0xC44) = D_0023BF28->pos[0];
        FIELD(t, f32, 0xC4C) = D_0023BF28->pos[2];
    }
    D_006E0570[t->act[1]](t);
}
