/* GAME.BIN: small actor steps: enter a state and publish, the task digit compare, the player status bit script op and the per-state dispatch. */

#include "common.h"
#include "object.h"
#include "thing.h"

extern void (*D_00709230[])(Thing *);

void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 a);
s32 func_00346C50(const f32 *a, const f32 *b);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern u8 D_0023BF7C;

/* Sends the actor's one-time event for the scenario and runs the handler for its current substate. */
void func_006D0360(Thing *t) {
    send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    D_00709230[t->act[1]](t);
}

/* Turns the actor towards its route point: picks the left or right turn motion, then spins until the point is in view. */
void func_006D0A80(Thing *t);
#ifdef NON_MATCHING   /* 1 word more in the original (a nop after the view-check branch) and the turn difference is computed in another register (subu result and the 0x8001 compare use other registers) */
void func_006D0A80(Thing *t) {
    u16 rot;
    u32 diff;

    t->parts[33] |= 1;
    switch (t->act[2]) {
    case 0:
    case 0xFF:
        t->act[2] = 1;
        diff = func_00346C50(t->pos, (f32 *)t->unkC44) & 0xFFFF;
        rot = t->rot[1];
        if (diff < rot) {
            diff += 0x10000;
        }
        if (diff - rot >= 0x8001) {
            t->unk9A = -(D_0023BF7C * 0xB6);
            func_006D36F0(t, 7, 0, 0.0f, 10.0f);
        } else {
            t->unk9A = D_0023BF7C * 0xB6;
            func_006D36F0(t, 8, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->rot[1] += t->unk9A;
        if (Thing_IsInView(t, (f32 *)t->unkC44, 0x71C)) {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 1;
            t->act[3] = 0;
            if ((u16)t->layers[0].frame != 0xC8) {
                func_006D36F0(t, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}
#endif
