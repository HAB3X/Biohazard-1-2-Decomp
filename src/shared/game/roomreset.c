/* Small resets and hooks of the room setup. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"

extern u8 D_00386650[0x100];
extern u8 D_00386610[0x40];
extern DrawObjFull D_00476DD0[];

void *memset(void *p, s32 c, u32 n);
void func_00550220(u8 a);
void func_005508A0(s32 b, DrawObjFull *player);
void func_00550CF0(s32 b, DrawObjFull *player);
void func_005510C0(u8 a);
void resolve_last_kind_one_fixed_interaction_pose_for_actor_category_candidate(u8 a);

void clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate(void) {
    D_0023BD94 = 0;
    memset(D_00386650, 0, sizeof(D_00386650));
}

void clear_auxiliary_collision_boundary_work_40_bytes_candidate_006BE5A0(void) {
    memset(D_00386610, 0, sizeof(D_00386610));
}

#ifdef VERSION_F2
void clear_auxiliary_collision_boundary_work_40_bytes_candidate_006CE410(void);
#endif
void clear_contact_registry_and_auxiliary_collision_boundary_candidate(void) {
    clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate();
#ifdef VERSION_F2
    clear_auxiliary_collision_boundary_work_40_bytes_candidate_006CE410();
#else
    clear_auxiliary_collision_boundary_work_40_bytes_candidate_006BE5A0();
#endif
}

/* The room reset request a (1 and 5 func_00550220, 2 func_005508A0, 4 func_00550CF0). */
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, DrawObjFull *player) {
    switch (a) {
    case 0:
    case 3:
        break;
    case 1:
    case 5:
        func_00550220(a);
        break;
    case 2:
        func_005508A0(b, player);
        break;
    case 4:
        func_00550CF0(b, player);
        break;
    }
}

/* Room reset step a: 0-0xF func_005510C0, from 0x10 resolve_last_kind_one_fixed_interaction_pose_for_actor_category_candidate. */
void resolve_interaction_pose_through_two_id_banks_candidate(u8 a) {
    if (a >= 0x10) {
        resolve_last_kind_one_fixed_interaction_pose_for_actor_category_candidate(a - 0x10);
    } else {
        func_005510C0(a);
    }
}

void apply_pending_actor_bound_scene_transition_control_candidate(void) {
    DrawObjFull *p;

    if (D_0048BF60.unk2B != 0 && D_0048BF60.state != 4) {
        p = &D_00476DD0[D_0048BF60.unk1D];
        if (D_0048BF60.unk64 != 0) {
            D_0048BF60.unk35 = 0;
            D_0048BF60.unk37 = 1;
        }
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(D_0048BF60.unk37, D_0048BF60.unk35, p);
        D_0048BF60.unk37 = 0;
    }
}

/* Where v is in the 16 bytes that the room script's pointer at 0x8000 gives; 0xFF when it is
   not there. */
u8 find_first_byte_id_in_sixteen_entry_current_resource_lookup(u8 v) {
    u32 i;
    u8 *list = FIELD(D_00306590.script, u8 *, 0x8000);

    for (i = 0; i < 0x10; i++) {
        if (v == list[i]) {
            return i;
        }
    }
    return 0xFF;
}
