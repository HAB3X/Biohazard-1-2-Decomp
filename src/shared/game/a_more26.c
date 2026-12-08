/* GAME.BIN: actor states for pause recovery and forced terminal states. */

#include "common.h"
#include "ver.h"
#include "object.h"

u16 func_001ADEF0(s32 n);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(DrawObjFull *o, s32 motion, f32 start);
void activate_actor_animation_track_banks(DrawObjFull *o);
void func_006050D0(DrawObjFull *o);
void refresh_actor_control_and_snapshot_current_substate_candidate(DrawObjFull *o);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(DrawObjFull *o, s32 state, s32 step);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 is_idle(void);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void func_0034B7D0(s32 id, s32 a, s32 b);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(DrawObjFull *o, s32 kind);

extern u8 D_0023BF7C;
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_0048C007[];

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[VER(0xC94, 0xCB0) - 0x14];
    u32 unkC94;
} RecoveryView;

/* Recovery state after a pause: a looping motion that waits a random 30 to 59 frames, or 60 to 180 after the motion has run through, until the state's own timer ends. */
void tick_pause_recovery(DrawObjFull *o) {
    RecoveryView *v = (RecoveryView *)o;

    v->unkC94 |= 0x201;
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x20, 0.0f);
        activate_actor_animation_track_banks(o);
        func_006050D0(o);
        refresh_actor_control_and_snapshot_current_substate_candidate(o);
        v->unk12 = (func_001ADEF0(1) % 30 + 30) / D_0023BF7C;
        break;
    case 1:
        if (--o->unkE < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 3);
        } else if (--v->unk12 < 0) {
            o->act[2] = 2;
        }
        tick_actor_animation_tracks_candidate(o, 0.0f);
        break;
    case 2:
        if (--o->unkE < 0) {
            save_actor_primary_state_replace_it_and_initialize_new_state_timer(o, 4, 3);
        } else if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 1;
            v->unk12 = (func_001ADEF0(1) % 120 + 60) / D_0023BF7C;
        }
        break;
    case 5:
        o->act[2] = 1;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(o, 0x20, 0.0f);
        activate_actor_animation_track_banks(o);
        v->unk12 = (func_001ADEF0(1) % 30 + 30) / D_0023BF7C;
        break;
    }
}

/* The half-word (0xD92) the terminal state sends and clears. */
typedef struct {
    u8 pad0[VER(0xD92, 0xDAA)];
    u16 unkD92;
} TerminalView;

/* Forces the selected player into its terminal state (health 0, flag bits set, held items dropped, action 4/7) and announces it online; with restore 1 the health, status flags and action are put back afterwards. */
void force_player_terminal_state(s32 restore) {
    DrawObjFull *p;
    TerminalView *v;
    s32 status;
    s16 health;
    u8 unk54F;
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;

    if (is_idle() == 1) {
        p = D_00476DD0;
    } else {
        p = &D_00476DD0[D_0048BF7D[0]];
    }
    v = (TerminalView *)p;
    D_0048C007[0] = 1;
    clear_gameplay_ui_owner_gate_and_close_candidate();
    func_0034B7D0(0x26, 0, 0);
    if (restore == 1) {
        health = p->unk544;
        status = p->unkBA0;
        act0 = p->act[0];
        act1 = p->act[1];
        act2 = p->act[2];
        act3 = p->act[3];
        unk54F = p->unk54F;
    }
    p->unkBA0 |= 0x40000000;
    p->unk544 = 0;
    p->unkBA0 |= 0x120;
    v->unkD92 = 0;
    Char_DropHeldItems(p, 0);
    p->unk54F = 0xA0;
    p->act[0] = 4;
    p->act[1] = 7;
    p->act[2] = 0;
    p->act[3] = 0;
    Char_SaveStart(p);
    p->unkBA0 |= 0x1000;
    send_local_player_actor_full_or_auxiliary_state_event_candidate(p, 1);
    if (v->unkD92 != 0) {
        send_local_player_actor_full_or_auxiliary_state_event_candidate(p, 7);
        v->unkD92 = 0;
    }
    if (restore == 1) {
        p->unk544 = health;
        p->unkBA0 = status;
        p->act[0] = act0;
        p->act[1] = act1;
        p->act[2] = act2;
        p->act[3] = act3;
        p->unk54F = unk54F;
    }
}
