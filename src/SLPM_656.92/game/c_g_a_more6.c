#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
extern u8 D_0071A05E[];
void func_006F7500(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void activate_actor_animation_track_banks(Thing *t);

void func_006F6850(Thing *t);

void func_006F6850(Thing *t) {
    FIELD(t, s16, 0x546) = 5;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xCB0) |= 0x201;
    FIELD(t, u8, 0xBBD) = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A05E[FIELD(t, u8, 0xBB0) * 0x60] != 0) {
            t->act[2]++;
            t->visible = 1;
            func_006F7500(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->rot[1] += (s16)(FIELD(t, s8, 0xBC9) << 8);
        break;
    }
}
