/* GAME.BIN: small functions of the actors, jobs and the text bank (third pass) */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"

extern Options D_00306590;
extern s32 D_0023BF1C;
extern s32 D_0023BF18;
extern u8 D_0070F7B0[];
extern u8 D_0070F770[];
extern s32 D_0070F670[];

void *memset(void *p, s32 c, u32 n);

typedef struct {
    s32 v[7];
} TextBankParams;

void draw_resolved_text_bank_entries_with_per_entry_vertical_spacing_candidate(TextBankParams *p, s32 f);
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);

extern u8 D_007131A0[];
extern s8 D_0023BF64;
extern void (*D_00709250[])(Thing *t);

u16 func_001ADEF0(s32 n);

typedef struct {
    u8 pad[VER(0xD56, 0xD6E)];
    s16 timer;
} TimerView;

void func_0064A670(void) {
    D_0023BF1C = 0;
    D_0023BF18 = 0;
    memset(D_0070F7B0, 0, 0x100);
    memset(D_0070F770, 0, 0x40);
    memset(D_0070F670, 0, 0x100);
    D_0070F670[0] = *(s32 *)&D_00306590.unk70[4] + 0x6000;
}

void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    TextBankParams p;

    p.v[5] = 0x18;
    p.v[2] = c;
    p.v[3] = d;
    p.v[4] = e;
    p.v[6] = 0x16;
    p.v[0] = a;
    p.v[1] = b;
    draw_resolved_text_bank_entries_with_per_entry_vertical_spacing_candidate(&p, f);
    apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(a, b);
}

void randomize_actor_primary_one_substate_d_counter_when_related_and_phase_zero_candidate(Thing *t) {
    if (FIELD(t, s32, 0x24) != 0 && t->act[2] == 0 && t->act[0] == 1) {
        switch (t->act[1]) {
        case 0xD:
            FIELD(t, s16, 0xC) = func_001ADEF0(1) & 7;
            break;
        }
    }
}

u8 *func_00680880(void) {
    s32 i;
    u8 *e;
    u8 *r = NULL;

    if (D_0023BF64 >= 0x40) {
        return r;
    }
    for (i = 0; i < 0x40; i++) {
        e = &D_007131A0[i * 0x38];
        if (*e == 0) {
            r = e;
            *e = 1;
            D_0023BF64++;
            break;
        }
    }
    return r;
}

void func_006D12F0(Thing *t) {
    TimerView *v = (TimerView *)t;
    s16 n;

    D_00709250[t->act[1]](t);
    if (v->timer != 0) {
        n = v->timer - 1;
        v->timer = n;
        if (n > 0) {
            t->unk32 = 0xFF;
            return;
        }
        v->timer = 0;
    }
}
