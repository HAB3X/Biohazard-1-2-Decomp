#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"

extern Thing D_003FFCA0[50];
s32 activate_first_type1e_primary_five_pool_record_at_position_yaw_countdown_candidate(f32 *pos, s16 yaw, s16 countdown);
s32 test_actor_current_player_target_score_against_class_threshold_candidate(s32 unused, Thing *t);
s32 test_any_type1e_primary_five_record_in_fifty_slot_actor_pool_candidate(void);

s32 activate_first_type1e_primary_five_pool_record_at_position_yaw_countdown_candidate(f32 *pos, s16 yaw, s16 countdown) {
    s32 found = 0;
    s32 i;
    Thing *t = D_003FFCA0;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + 0xDB0)) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            FIELD(t, u8, 0xC48) = 1;
            *(Vec3 *)t->pos = *(Vec3 *)pos;
            t->rot[1] = yaw;
            t->unkE = countdown;
            break;
        }
    }
    return found;
}

s32 test_actor_current_player_target_score_against_class_threshold_candidate(s32 unused, Thing *t) {
    u8 *target = t->target;
    s32 limit;

    if (target == NULL) {
        return 0;
    }
    if (target[2] != 0) {
        return 0;
    }
    if (t->kind == 1) {
        limit = 0xFA0;
    } else {
        limit = 0xFA;
    }
    if (((s16 *)((u8 *)t + 0xC00))[target[3]] < limit) {
        return 0;
    }
    return 1;
}

s32 test_any_type1e_primary_five_record_in_fifty_slot_actor_pool_candidate(void) {
    s32 found = 0;
    s32 i;
    Thing *t = D_003FFCA0;

    for (i = 0; i < 50; i++, t = (Thing *)((u8 *)t + 0xDB0)) {
        if (t->active != 0 && t->kind == 0x1E && t->act[0] == 5) {
            found = 1;
            break;
        }
    }
    return found;
}
