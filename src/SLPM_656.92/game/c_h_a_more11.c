#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"

extern u8 D_004747C0[][0x60];
extern u16 D_003065AC[];
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
extern u16 D_3844F4[][200];
extern u16 D_0048AFB0[][6];
extern u8 D_0071A075[];
extern u8 D_0023BF7C;
extern u8 D_006F76E0[][8];
u16 func_001ADEF0(s32 n);
void actor_interaction_completion_dispatch_candidate(u8 *o);
s16 mark_actor_contact_flag_and_draw_clock_scaled_duration_candidate(u8 *o);
void mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(u8 *e);
u16 read_secondary_relative_bearing_or_actor_override_candidate(u8 *o, s8 k);

void actor_interaction_completion_dispatch_candidate(u8 *o) {
    if (o[0xAB9] != 0x2B && o[0xAB9] != 0x2C && o[0xAB9] != 0x2A) {
        if (D_004747C0[o[0xAD0]][1] != 0) {
            publish_actor_pending_interaction_code_candidate(o, 0x12);
        } else {
            u16 t = D_0048AFB0[D_003065AC[0]][0];

            if ((t & (1 << o[0xAD0])) == 0) {
                publish_actor_pending_interaction_code_candidate(o, 0x27);
            }
        }
    }
}

s16 mark_actor_contact_flag_and_draw_clock_scaled_duration_candidate(u8 *o) {
    s16 a;
    s16 b;

    FIELD(o, u32, 0xCB0) |= 0x20;
    a = D_006F76E0[func_001ADEF0(2) & 3][func_001ADEF0(0) & 7];
    b = 60 / D_0023BF7C;
    return a * b;
}

void mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid(u8 *e) {
    u8 *owner = *(u8 **)(e + 0x24);
    u8 id = owner[0xBB0];
    s32 flags = D_0071A075[id * 0x60] & 8;

    if (e[0x32] == 0 && e[4] != 3) {
        if (flags == 0 || owner == NULL || (s8)owner[0] == 0 || e[0x33] != id) {
            e[0x32] = 1;
            e[9] = 1;
            *(s16 *)(e + 0x12) = 0x1E;
        }
    }
}

u16 read_secondary_relative_bearing_or_actor_override_candidate(u8 *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if ((FIELD(o, u32, 0xCB0) & 0x80) != 0) {
        return FIELD(o, u16, 0xBF4);
    }
    return D_3844F4[k][o[6] * 4] + 0x8000 - FIELD(o, s16, 0x92);
}
