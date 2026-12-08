/* GAME.BIN: actor route states: pattern pick, hold and the per-state dispatch tables. */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern void (*D_006E0500[])(Thing *);
extern void (*D_006E0550[])(Thing *);
extern u8 D_006E0710[][6];
extern s32 D_0023BF24;

/* The route pattern bytes of an actor (0xD23: which pattern, 0xD24: its cursor). */
#ifdef VERSION_F2
typedef struct {
    u8 pad[0xD3B];
    u8 pattern;
    u8 cursor;
} PatternView;
#else
#ifdef VERSION_F2
typedef struct {
    u8 pad[0xD3B];
    u8 pattern;
    u8 cursor;
} PatternView;
#else
typedef struct {
    u8 pad[0xD23];
    u8 pattern;
    u8 cursor;
} PatternView;
#endif
#endif

s32 Thing_PickTarget(Thing *t, s32 range);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
s32 pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate(Thing *t);
u16 func_001ADEF0(s32 n);

/* Looks for a target and starts the pattern for it, otherwise runs the handler for the actor's current phase. */
void func_00656330(Thing *t) {
    s32 r;

    t->parts[33] |= 1;
    r = Thing_PickTarget(t, 0xFA);
    if (r != 0) {
        ((PatternView *)t)->pattern = 0;
        ((PatternView *)t)->cursor = 6;
        select_actor_state_five_pattern_and_random_route_hold(t);
    } else {
        D_006E0500[t->act[1]](t);
    }
}

/* Sets the actor's flags, runs the handler for its current phase and flags its record at the end of a timer. */
void func_00657A40(Thing *t) {
    t->unk32 = 0xFF;
    t->parts[33] |= 1;
    t->unkC94 |= 0x201;
    D_0023BF24 = FIELD(t, s32, 0x11C);
    D_006E0550[t->act[1]](t);
    if (pulse_and_reset_actor_c39_counter_after_clock_scaled_threshold_candidate(t) != 0) {
        FIELD(t, u8, VER(0xC36, 0xC54)) = 0x59;
    }
}

/* Steps the pattern cursor; the original clears it while it is below 5 (kept as it is). */
void resolve_state_one_pattern_sentinel_and_update_literal_cursor(Thing *t) {
    PatternView *v = (PatternView *)t;

    if (t->act[1] == 0xFF) {
        v->pattern = func_001ADEF0(1) & 3;
        v->cursor = 0;
        t->act[1] = D_006E0710[v->pattern][0];
    }
    v->cursor++;
    if (v->cursor < 5) {
        v->cursor = 0;
    }
}
