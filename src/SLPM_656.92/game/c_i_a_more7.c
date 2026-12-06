#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
s32 is_session_submode_1_or_2(void);
extern u16 D_003065AC[];
extern u8 D_0048BF7D[];
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode);
s32 test_first_room_owner_by_session_mode_candidate(u8 player);
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode);
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);

s8 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    s8 r;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF7D[0]) {
            return 0;
        }
        break;
    case 1:
        if (is_session_submode_1_or_2() == 1 && test_first_room_owner_by_session_mode_candidate(D_0048BF7D[0]) == 0) {
            return 0;
        }
        break;
    }
    r = adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(o, delta, mode);
    if (FIELD(o, u16, 0x1E2) != D_003065AC[0]) {
        if (r == 1) {
            o->unkBA0 |= 0x8;
        }
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    }
    return r;
}
