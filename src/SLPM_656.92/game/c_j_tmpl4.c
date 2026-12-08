#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
void EvFlag_PutAsOurs(s32 id, s32 on);
void Nav_GetNodePos(u8 *route, u8 node);
void activate_actor_animation_track_banks(Thing *o);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void f2_func_0057A480(Thing *t, s32 act, s32 step);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void func_0057A6E0(Thing *o, s32 motion);
void func_005D9860(Thing *t, s32 a, s32 b);
void func_005D9DB0(Thing *o, s32 motion, f32 start);
void func_005E90D0(Thing *t, s32 act, s32 step);
void func_005E94F0(Thing *t, s32 a, s32 b);
s32 func_00605BB0(Thing *t, u8 a);
void func_006590A0(Thing *t, s32 a, s32 b);
void func_00659EA0(Thing *t, s32 motion, f32 start);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_006F7030(Thing *t, s32 act, s32 step);
void bind_cached_target(Thing *t, u8 target);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(Thing *o, s32 motion);
s8 tick_actor_animation_tracks_candidate(Thing *o, f32 speed);
s32 func_0057E600(Thing *t);
void func_00688410(Thing *t);
void func_00688440(Thing *t, s32 a);
void func_005E8D90(Thing *t);
void func_005E8EF0(Thing *t);
void func_00615C90(Thing *t);
void func_006F7500(Thing *t, s32 motion, f32 start);
extern s16 D_0071CFD0[];
extern u8 D_0071A071[];
extern u8 D_24B1D0;

/* Shows the actor, sets a wait from its data and starts its motion, then moves it on when the wait ends. */
void func_006F6C00(Thing *t) {
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkE = FIELD(t, u8, 0xBCC) * 10;
        FIELD(t, u8, 0xD3F) = 0;
        func_006F7500(t, 7, 20.0f);
        activate_actor_animation_track_banks(t);
        func_00615C90(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            func_006F7030(t, 1, 8);
        }
        break;
    }
}

/* Shows the actor, starts its motion at a node's position and a 40-frame wait, then moves it on when the wait
   ends. */
void func_005E8BC0(Thing *t) {
    FIELD(t, s16, 0x546) = 5;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkE = 0x28;
        func_005E94F0(t, 1, 0);
        activate_actor_animation_track_banks(t);
        FIELD(t, u8, 0xC48) = 0;
        Nav_GetNodePos((u8 *)t + 0xC60, (u8)flGetHierarchySI((f32 *)((u8 *)t + 0x38), -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        func_00615C90(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            func_005E8D90(t);
        }
        break;
    }
}

/* Plays the actor's motion and toggles its mode on a button, running two steps when it turns off. */
void func_006829C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        t->unkE = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((*(u32 *)0x3135F0) & 0x100) {
            if ((t->unkE ^= 1) == 0) {
                func_00688410(t);
                func_00679370(t, 2, 0);
                func_00679370(t, 0, 0);
            }
        }
        if (t->unkE != 0) {
            func_00688440(t, 1);
        }
        break;
    }
}

/* Starts a motion with a contact descriptor, then moves the actor to its next state, or to a flagged one when its
   flag is set. */
void func_00579C50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0057A6E0(t, 0x15E);
        t->unkB1E = 0;
        t->parts[33] &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xF, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            f2_func_0057A480(t, 1, 0);
        } else if (t->unkB1E == 1) {
            if (func_0057E600(t)) {
                FIELD(t, u32, 0xCB0) |= 0x2000;
                f2_func_0057A480(t, 2, 1);
            }
        }
        break;
    }
}

/* Turns the actor by its previous state, starts motion 0x11, then moves it to action 4, substate 1 or 2 by its
   health when the animation ends. */
void func_006577B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0xE) {
            t->rot[1] += 0x71C7;
        } else if (t->unk520 == 0xF) {
            t->rot[1] += -0x8000;
        }
        func_00659EA0(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_006590A0(t, 4, 1);
            } else {
                func_006590A0(t, 4, 2);
            }
        }
        break;
    }
}

/* Starts motion 0x16 with a timer and, in scenario 0x1B, sets event flag 0x3C when the timer ends. */
void func_005D7B00(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC2E = 0;
        func_005D9DB0(t, 0x16, 0.0f);
        t->unkE = 0x3C / D_24B1D0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005D9860(t, 4, 0);
        }
        if (t->scenario == 0x1B) {
            if (--t->unkE == 0) {
                if (!((*(u32 *)0x48FFF4) & 0x10000000)) {
                    EvFlag_PutAsOurs(0x3C, 1);
                }
            }
        }
        break;
    }
}

/* Shows the actor, starts motion 1 with a wait taken from a table, then chooses its idle or roam state when the
   wait ends. */
void func_005EFCD0(Thing *t) {
    FIELD(t, s16, 0x546) = 0xD;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkE = D_0071CFD0[D_0071A071[t->set * 0x60] & 7];
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(t, 1);
        activate_actor_animation_track_banks(t);
        func_00615C90(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
        }
        break;
    }
}

/* Shows the actor and binds its cached target, plays one of two motions, then routes the actor by its health when
   the animation ends. */
void func_005E6790(Thing *t) {
    t->visible = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        bind_cached_target(t, t->unkC24);
        if (FIELD(t, u8, 0xB37) == 0) {
            func_005E94F0(t, 0xB, 0);
        } else {
            func_005E94F0(t, 0xC, 0);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                func_005E90D0(t, 4, 0);
            } else if (func_00605BB0(t, 0x1B)) {
                func_005E8EF0(t);
            } else {
                func_005E8D90(t);
            }
        }
        break;
    }
}
