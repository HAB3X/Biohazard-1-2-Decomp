// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "model.h"
#include "uiscreen.h"
extern u8 D_00491354[];
extern u8 D_00491355[];
extern u8 D_00389740[];
extern u16 D_00723EA0[];
void func_005C3950(DrawObjFull *o, s32 a);
void DemoCameraRequest(s32 id, s32 bank);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void route_selected_resource_pickup_or_replacement_through_capacity_and_transfer_helpers_candidate(DrawObjFull *o, u8 item);

/* Runs the item pickup prompt: mode 0 waits for the confirm button and reports whether it was pressed, mode 1 takes
   the chosen extra item through the pickup route and clears the pending state. */
s32 func_006AFA90(DrawObjFull *o, s32 mode) {
    s32 item;
    u8 picked;
    s32 flags;

    switch (mode) {
    case 0:
        func_005C3950(o, 0);
        if (D_00491354[0] < 2) {
            flags = o->ctrl.pressed;
            if (!(flags & 0x20)) {
                if (flags & 0x10) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
                    return 1;
                }
                return 0;
            }
        }
        if (D_00723EA0[0] & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            return 1;
        }
        break;
    case 1:
        if (D_00491355[0] == 1) {
            DemoCameraRequest(5, 0);
        } else {
            DemoCameraRequest(8, 0);
        }
        picked = o->unkC84[D_00389740[0]];
        item = picked;
        route_selected_resource_pickup_or_replacement_through_capacity_and_transfer_helpers_candidate(o, picked);
        if (item != 0 && item == o->unkC84[D_00389740[0]]) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, item);
        }
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
        D_00491354[0] = 0;
        return 1;
    }
    return 0;
}
