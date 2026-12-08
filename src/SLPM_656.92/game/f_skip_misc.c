#include "common.h"
#include "ver.h"
#include "object.h"

typedef struct {
    u8 pad[0x1100];
} PlayerSlot;
extern PlayerSlot D_00476DD0[];

/* Marks the notification flag on the actor when it is the selected player's actor. */
void mark_selected_actor_context_notification_bit80_candidate(DrawObjFull *o) {
    if ((u8 *)o == (u8 *)&D_00476DD0[*(u8 *)0x4912BD]) {
        FIELD(o, u16, 0xD96) |= 0x80;
        *(u8 *)0x491340 = 1;
    }
}

typedef struct {
    u8 pad[0x40];
} RoomSlot;
extern RoomSlot D_00395720[];
void func_00688950(RoomSlot *slot);

/* Publishes the centre of the room grid object in the given slot (0 to 31). */
void publish_room_grid_object_center_for_masked_slot_adapter_candidate(u8 slot) {
    func_00688950(&D_00395720[slot & 0x1F]);
}
