/* GAME.BIN: script counters, a spawner tick and the inventory owner */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern s32 D_0048BF38[];
extern u16 D_0048AFBA[][6];
extern u8 D_0048BF7D[];

typedef struct {
    u8 pad0[5];
    u8 owner;
    u8 pad6[0xE];
    u8 ids[4];
} InvOwner;

typedef struct {
    u8 pad0[0xC];
    s16 count;
    s16 reload;
    u8 pad10[0x1F0 - 0x10];
    s32 on;
    u8 pad1F4[0x23E - 0x1F4];
    s16 effect;
} DelayedEffectView;

extern InvOwner *D_0023BFBC;

void instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, s32 on, f32 *pos, s16 *rot);

s32 script_op_add_counter_four(u32 *args) {
    u32 i = args[0];
    s32 v = args[1];

    if (i > VER(3, 7)) {
        return 0;
    }
    D_0048BF38[i] += v;
    return 0;
}

s32 script_op_subtract_counter_four(u32 *args) {
    u32 i = args[0];
    s32 v = args[1];

    if (i > VER(3, 7)) {
        return 0;
    }
    D_0048BF38[i] -= v;
    return 0;
}

s32 script_op_clear_strided_halfword_bank_plus_a(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];

    D_0048AFBA[row][0] &= ~(1 << bit);
    return 0;
}

void retain_selected_inventory_player_or_fallback_to_local_candidate(void) {
    u8 sel;
    s32 i;
    u8 *owner;
    InvOwner *p;

    p = D_0023BFBC;
    sel = D_0048BF7D[0];
    if (p->owner != sel) {
        owner = &p->owner;
        for (i = 0; i < 4; i++) {
            if (p->ids[i] == *owner) {
                return;
            }
        }
        *owner = sel;
    }
}

void tick_delayed_effect_spawner_using_predecrement_countdown(Thing *t) {
    DelayedEffectView *v = (DelayedEffectView *)t;
    s16 n = v->count;

    v->count = n - 1;
    if (n < 0) {
        instantiate_table_driven_render_effect_or_delayed_effect_spawner(v->effect, v->on, (f32 *)((u8 *)t + 0x38), (s16 *)((u8 *)t + 0x90));
        v->count = v->reload;
    }
}
