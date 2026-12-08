#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* An entry of the item list: its in-use byte, the flag at 0x4D and the pointer at 0x94 to the icon record. */
typedef struct {
    u8 used; /* 0x00 */
    u8 pad01[0x4C];
    u8 alternate; /* 0x4D */
    u8 pad4E[0x94 - 0x4E];
    u8 *icon; /* 0x94 */
} IconEntry;

/* The item screen's current and previous sub-page. */
typedef struct {
    u8 pad[0x33BE];
    u8 cur;
    u8 prev;
    s8 unk33C0;
} SubpageView;

extern SubpageView D_00720BE0;
extern u8 D_00723FA0[];
extern u8 D_0023BF7C;
extern s32 D_0048FFFC[];
void append_consecutive_item_icon_uploads_and_sprites_candidate(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void func_006B42E0(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void advance_actor_6d6de0_scenario_sequence_clear_substates(ActorF2 *a, s32 flags);
void reset_ui_state_for_previous_subpage(void);
void request_bank_zero_sound_event_two_candidate(void);
f32 func_00341860(f32 x);

/* Hides the actor and presets its counter at 0x546 and its byte at 0x32. */
void func_006BF790(ActorF2 *a) {
    a->visible = 0;
    a->unk546 = 0xF;
    a->unk32 = 0xFF;
}

/* Returns whether bit 0x40 of the actor's byte at 0x143 is set. */
s32 func_006C4DA0(ActorF2 *a) {
    return (a->unk143 & 0x40) != 0;
}

/* Reads the actor's third action byte when it has a target. */
static void func_006CCC60(ActorF2 *a) {
    if (a->target != NULL) {
        (void)*(volatile u8 *)&a->act[2];
    }
}

/* Sets the wait time of the state being entered from the actor's delay, then polls the target. */
void func_006CCC80(ActorF2 *a) {
    s32 delay;
    u8 action;

    a->unkE = 0;
    a->unkC = 0;
    action = a->act[0];
    switch (action) {
    case 1:
        switch (a->act[1]) {
        case 0:
            delay = a->unkBC4;
            if (delay != 0) {
                a->unkE = (u8)delay * 10;
            } else {
                a->unkE = 240 / D_0023BF7C;
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    func_006CCC60(a);
}

/* For an entry in use whose record names an icon (its byte 1 is not 0xFF): draws that icon with
   append_consecutive_item_icon_uploads_and_sprites_candidate, or with func_006B42E0 when the entry's byte 0x4D is set. */
void func_006B4400(s32 unused, s32 x, s32 y, IconEntry *e, s32 unused2, s32 mode) {
    u8 *d;
    s32 id;
    s32 b;
    s32 n;

    if (e->used != 0) {
        d = e->icon;
        if (d != NULL) {
            id = d[1];
            if (id != 0xFF) {
                b = d[0];
                n = d[2];
                if (e->alternate == 0) {
                    append_consecutive_item_icon_uploads_and_sprites_candidate(id, b, n + 1, x, y, mode);
                } else {
                    func_006B42E0(id, b, n + 1, x, y, mode);
                }
            }
        }
    }
}

/* Phase 0 clears the actor's held action bytes (when held) and makes it visible, then both phases wait for bit 25
   of the scenario flag word and advance the scenario sequence. */
void tick_actor_6d6de0_scenario16_wait_for_flag_candidate(ActorF2 *a) {
    s32 flags;

    switch (a->unkFEE) {
    case 0:
        ActorF2_EnterState(a, 0);
        a->unkFEE++;
    case 1:
        flags = D_0048FFFC[0];
        if (flags & 0x02000000) {
            advance_actor_6d6de0_scenario_sequence_clear_substates(a, flags);
        }
        return;
    }
}

/* Stores the launch speed and the gravity step and sets the frame count of the arc: (v + sqrt(v*v + 2*g*h)) / g, at least 1. */
void derive_actor_6d_ballistic_timer_from_height_and_velocity_candidate_006A15A0(ActorF2 *a, f32 h, f32 v) {
    f32 g;

    g = (f32)(u32)D_0023BF7C;
    a->unkAC = v;
    a->unkD0 = g;
    a->unkE = (v + func_00341860(v * v + 2.0f * g * h)) / g;
    if (a->unkE == 0) {
        a->unkE = 1;
    }
}

/* Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2. */
void cycle_ui_subpage_candidate(void) {
    SubpageView *v = &D_00720BE0;

    switch (D_00723FA0[0]) {
    case 0:
        break;
    case 1:
        v->prev = v->cur;
        if (v->cur == 2) {
            v->cur = 0;
        } else {
            v->cur++;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two_candidate();
        break;
    case 2:
        v->prev = v->cur;
        if (v->cur == 0) {
            v->cur = 2;
        } else {
            v->cur--;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two_candidate();
        break;
    }
    v->unk33C0 = 0;
}
