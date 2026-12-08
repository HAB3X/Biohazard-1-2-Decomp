/* GAME.BIN: admission tests of the resource deploy and replace commands. */

#include "common.h"
#include "object.h"

s32 count_active_type3200_instances(void);
void ItemSlot_SetItem(void *slot, s32 id);
void route_resource_operation_message_with_xyz_candidate(u16 a, u8 b, s32 c, f32 *pos);
void convert_item_3201_to_3200(DrawObjFull *o, u8 slot, f32 *pos);

/* match: `> 0xA` instead of `>= 0xB` puts the compare in $at, as the original does */
s32 test_type3201_deployment_count_admission_candidate(u8 *rec) {
    s32 r;

    if (*(u16 *)(rec + 6) == 0x3201) {
        if ((s8)count_active_type3200_instances() > 0xA) {
            r = 0;
        } else {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

/* match: the result variable is returned from the early exit as well (the original keeps 0 in v0 across the type test) */
s32 replace_target_content(u8 *rec, void *slot, s32 item) {
    s32 r = 0;

    if (*(u16 *)(rec + 6) != 0x195) {
        return r;
    }
    if ((s16)item >= 0) {
        ItemSlot_SetItem(slot, item);
        r = 1;
    }
    return r;
}

/* Deploys a type 0x3201 item when fewer than 11 type 0x3200 items are live; returns 4, or 0 when it did not. */
s32 deploy_owned_type3201_when_live_type3200_count_below_eleven_candidate(u8 *rec, DrawObjFull *o) {
    if (*(u16 *)(rec + 6) == 0x3201) {
        if ((s8)count_active_type3200_instances() > 0xA) {
            return 0;
        }
        route_resource_operation_message_with_xyz_candidate(rec[2], FIELD(o, u8, 3), 3, o->unk38);
        convert_item_3201_to_3200(o, rec[2], o->unk38);
        return 4;
    }
    return 0;
}
