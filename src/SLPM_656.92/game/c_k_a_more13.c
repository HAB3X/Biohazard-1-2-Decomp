#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"

extern ItemSlot D_003967D0[];
extern ItemSlot D_003967D0[];
extern u8 D_0030659C[];
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
void Char_SaveStart(DrawObjFull *o);
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
s32 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, DrawObjFull *p);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, s32 slot);
void Char_TidyItems(DrawObjFull *o);
s32 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, DrawObjFull *p);

s32 admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate(DrawObjFull *o, DrawObjFull *p, s32 slot) {
    u16 ang[4];
    s8 r;

    if (D_003967D0[(u8)slot].active == 0) {
        return 1;
    }
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 9) != 0) {
        return 1;
    }
    FIELD(o, u8, 0x54B) = 0x12;
    o->act[0] = 1;
    o->act[1] = 0x21;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    func_00346DE0(o, p, (s16 *)ang);
    o->unkC = D_0030659C[0] ? 5 : 10;
    FIELD(o, s16, 0xC5E) = (s16)(ang[1] - FIELD(o, u16, 0x92)) / o->unkC;
    r = apply_owned_resource_effect_by_exact_template_mask_candidate(slot, p);
    switch (r) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, slot);
        Char_TidyItems(o);
        break;
    case 3:
        break;
    }
    return 0;
}
