#include "common.h"
#include "ver.h"
#include "thing.h"
#include "actorf2.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern u32 D_0048AD90[];
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, Thing *t);
extern s16 D_0070951C[];
extern Thing *D_0023C028;
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3980(Thing *t);

/* Puts the actor at the fixed position and heading of scenarios 0x51, 0x53, 0x56 and 0x5B (two of them by an event
   flag word) and returns 0 or 1; any other scenario dispatches the interaction update and returns 2. */
s32 func_006C3770(Thing *t, u8 id) {
    switch (t->scenario) {
    case 0x51:
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 9168.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x53:
        if (D_0048AD90[1] & 0x40000000) {
            t->pos[0] = 6945.0f;
            t->pos[1] = 0.0f;
            t->pos[2] = 8954.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 8918.0f;
        t->rot[1] = 0;
        return 1;
    case 0x56:
        t->pos[0] = 8429.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 8156.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x5B:
        if (D_0048AD90[3] & 0x1000) {
            t->pos[0] = 8429.0f;
            t->pos[1] = 400.0f;
            t->pos[2] = 8043.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 8428.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 7985.0f;
        t->rot[1] = 0;
        return 1;
    default:
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(id - 0x10), t);
        return 2;
    }
}

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the current frame and act[1], waits for the
   animation and the view check, then hands over to func_006D3980. */
void func_006D1360(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 2;
        if (D_0070951C[0] != ((ActorF2 *)t)->unk1F2) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            ((ActorF2 *)t)->unk115 |= 1;
        }
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 2;
        if (D_0070951C[0] != ((ActorF2 *)t)->unk1F2) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        ((ActorF2 *)t)->unk115 |= 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (Thing_IsInView(t, D_0023C028->pos, 0x1554)) {
            t->act[2] = 2;
            ((ActorF2 *)t)->unkC = -1;
        }
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
        }
        break;
    }
}
