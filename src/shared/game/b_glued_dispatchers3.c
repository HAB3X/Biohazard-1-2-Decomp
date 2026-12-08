/* GAME.BIN: glued dispatchers with a leading mark (the slot flag, the 11C copy) and their first phase bodies */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[VER(0xB98, 0xBB0)];
    u8 slot;
} SlotView;

extern u8 D_0071A075[];
extern void (*D_006FC180[])(Thing *);

void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);

extern void (*jtbl_006E4AF0[])(Thing *);
extern void (*jtbl_006FB8C0[])(Thing *);
extern void (*jtbl_006FC1B0[])(Thing *);
extern void (*D_0023B070[2])(Thing *);
extern void (*D_0023B250[2])(Thing *);
extern void (*jtbl_00707B20[])(Thing *);
extern void (*jtbl_00709270[])(Thing *);
extern s32 D_0023BF88;
extern s32 D_0023BFF0;
extern s32 D_0023C024;

typedef struct {
    u8 padBA0[VER(0xBA0, 0xBB8)];
    u8 mode;
    u8 padBA3[0x2];
    u8 last;
    u8 padC36[VER(0x92, 0x98)];
    s8 event;
} InitModeView;

u16 func_001ADEF0(s32 n);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);

typedef struct {
    u8 padB98[VER(0xB98, 0xBB0)];
    u8 slot;
    u8 padC24[VER(0x8B, 0x90)];
    u8 target;
} ReactView;

void func_00678E60(Thing *t, s32 motion, s8 mode);
void bind_cached_target(Thing *t, u8 target);
void route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(Thing *t);

typedef struct {
    u8 pad115[0x115];
    u8 bits;
    u8 padB98[VER(0xA82, 0xA9A)];
    u8 slot;
} LeaveView;

void func_006BBF30(Thing *t, s32 motion);
void func_006BBB60(Thing *t, s32 a, s32 b);

#ifdef VERSION_F2
extern void (*jtbl_006FC180[])(Thing *);
#endif
/* Marks the actor's record and runs the handler for its current phase. */
void mark_actor_6c_record_reaction_bit(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
#ifdef VERSION_F2
    jtbl_006FC180[t->act[1]](t);
#else
    D_006FC180[t->act[1]](t);
#endif
}

/* Plays motions 0x12 and 0x13 one after the other, then moves the actor on. */
void func_00695D10(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x12, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 3, 6);
        }
        break;
    }
}

/* Flags the actor's slot and runs the handler for its current substate. */
void mark_roster_reaction_flag(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    jtbl_006E4AF0[t->act[1]](t);
}

/* Flags the actor's slot, remembers its value at 0x11C and runs the handler for its current substate. */
void func_0068D7F0(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    D_0023BF88 = FIELD(t, s32, 0x11C);
    jtbl_006FB8C0[t->act[1]](t);
}

/* Sets the actor's flags, clears its target and runs the handler for its current substate. */
void dispatch_actor_6c_fade_secondary(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= VER(1, 0x201);
    jtbl_006FC1B0[t->act[1]](t);
}

/* Saves the actor's action and substate, resets the rest and runs the handler for its variant. */
void save_actor_6c_state(Thing *t) {
    FIELD(t, u8, VER(0xBE8, 0xBFC)) = t->act[0];
    FIELD(t, u8, VER(0xBE9, 0xBFD)) = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    D_0023B070[t->unk4](t);
}

/* Flags the actor's slot and runs the handler for its current substate. */
void func_006BB970(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    D_0023B250[t->act[1]](t);
}

/* Flags the actor's slot, remembers its value at 0x11C and runs the handler for its current substate. */
void func_006C3BD0(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    D_0023BFF0 = FIELD(t, s32, 0x11C);
    jtbl_00707B20[t->act[1]](t);
}

/* Flags the actor's slot, remembers its value at 0x11C and runs the handler for its current substate. */
void func_006D3320(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    D_0023C024 = FIELD(t, s32, 0x11C);
    jtbl_00709270[t->act[1]](t);
}

/* Picks the actor's next mode (at random unless it came from certain states), puts it in action 1 and sets its
   timers. */
void func_00697430(Thing *t) {
    InitModeView *v = (InitModeView *)t;

    if (v->last == 1 || v->last == 2) {
        v->mode = 0;
    } else if (func_001ADEF0(1) & 1) {
        v->mode = 0;
    } else if (func_001ADEF0(1) & 3) {
        v->mode = 1;
    } else {
        v->mode = 8;
    }
    t->act[0] = 1;
    t->act[1] = v->mode;
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    v->event = 1;
}

/* Binds the actor's cached target and plays the motion its parameter names, then routes the actor on when the
   animation ends. */
void func_0066D890(Thing *t) {
    ReactView *v = (ReactView *)t;

    if (t->act[3] & 0x10) {
        D_0071A075[v->slot * 0x60] &= 0xEF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        bind_cached_target(t, v->target);
        func_00678E60(t, (t->act[3] & 0xF) + VER(0x13, 7), t->act[3] >> 4);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(t);
        }
        break;
    }
}

/* Starts motion 0xA and a flag, then moves the actor to action 4 or action 1 by a flag in its record when the
   animation ends. */
void func_006BB9C0(Thing *t) {
    LeaveView *v = (LeaveView *)t;

    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006BBF30(t, 0xA);
        v->bits |= 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (D_0071A075[v->slot * 0x60] & 1) {
                func_006BBB60(t, 4, 0);
            } else {
                func_006BBB60(t, 1, 1);
            }
        }
        break;
    }
}
