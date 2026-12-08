// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* More File 2 versions of shared functions: the idle timer seed of an actor and the owned resource action that calls the remote voice. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

typedef struct {
    u32 v[8];
} Tbl8;

extern u8 D_0023BF7C;
extern Tbl8 D_007198F0;
extern u8 D_0048BF7D[];
void func_00588650(s32 slot);
s32 is_idle(void);
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 a);
s32 func_1B98F0(DrawObjFull *who, s32 a, s32 b);
void ItemSlot_RemoveObj(u8 i);

/* Seeds the idle countdown of an actor from its action: a random span (in frames, scaled by the frame rate) that depends on the step, then sets its facing phase. */
void func_005B7E40(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 4:
            t->unkE = (func_001ADEF0(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        case 2:
        case 6:
            t->unkE = (func_001ADEF0(1) % 0x3C + 0x1E) / D_0023BF7C;
            break;
        case 3:
            t->unkE = (func_001ADEF0(1) % 0x3C + 0x3C) / D_0023BF7C;
            break;
        case 5:
            t->unkE = (func_001ADEF0(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->unkE = func_001ADEF0(1) % 0x64 + 0x64;
        }
        break;
    case 5:
        if (t->act[1] == 0) {
            t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, FIELD(t, u8, 0xC47));
        }
        break;
    }
    initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(t);
}

/* Runs the owner's resource action: starts it at the owner's location, makes the owner's remote actor speak a voice line chosen by its set, and removes the model when the action ends. */
void start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate(DrawObjFull *o) {
    DrawObjFull *p = FIELD(o, DrawObjFull *, 0x28);
    Tbl8 voices = D_007198F0;
    s32 model;

    if (p->act[0] != 1 || p->act[1] != 0x24) {
        o->act[0] = 0xFF;
    }
    if (p->unkBA4 & 0x2000000) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        FIELD(o, u8, 0x80) = FIELD(p, u8, 0xC8F);
        func_00588650(FIELD(o, u8, 0x80));
        if (is_idle() == 1) {
            if (p->kind != 0) {
                request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0);
                model = p->unkBB4;
                if (model == 0 || (u16)model == 0x5B) {
                    func_1B98F0(p, 1, voices.v[p->unkB98]);
                } else {
                    func_1B98F0(p, 1, 0xBD);
                }
            }
        } else if (p->kind != D_0048BF7D[0]) {
            request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0);
            model = p->unkBB4;
            if (model == 0 || (u16)model == 0x5B) {
                func_1B98F0(p, 1, voices.v[p->unkB98]);
            } else {
                func_1B98F0(p, 1, 0xBD);
            }
        }
        break;
    case 1:
        break;
    default:
        if (FIELD(o, u8, 0x80) != 0) {
            ItemSlot_RemoveObj(FIELD(o, u8, 0x80));
        }
        func_005436F0(o);
        break;
    }
}
