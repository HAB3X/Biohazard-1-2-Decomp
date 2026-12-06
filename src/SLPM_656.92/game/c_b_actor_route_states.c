#include "common.h"
#include "ver.h"
#include "thing.h"

extern void (*D_006E0500[])(Thing *);
extern u8 D_006E0710[][6];
typedef struct {
    u8 pad[0xD3B];
    u8 pattern;
    u8 cursor;
} PatternView;
s32 Thing_PickTarget(Thing *t, s32 range);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
u16 func_001ADEF0(s32 n);
void func_00656330(Thing *t);
void resolve_state_one_pattern_sentinel_and_update_literal_cursor(Thing *t);

void func_00656330(Thing *t) {
    s32 r;

    FIELD(t, u8, 0x115) |= 1;
    r = Thing_PickTarget(t, 0xFA);
    if (r != 0) {
        ((PatternView *)t)->pattern = 0;
        ((PatternView *)t)->cursor = 6;
        select_actor_state_five_pattern_and_random_route_hold(t);
    } else {
        D_006E0500[t->act[1]](t);
    }
}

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
