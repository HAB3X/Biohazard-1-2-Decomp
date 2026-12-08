#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"

extern void *D_006F74F0[];
void clear_class_zero_actor_d2c_word_candidate(void *o);

extern void *D_24B17C;
extern void (*D_00718320[])(Thing *);
typedef struct {
    s16 max;
    u8 pad[0x16];
} ItemMaxView;

s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
void func_00589150(DrawObjFull *o, u16 slot);

/* Runs the handler for the actor's part type with code 0x1D and clears a value of the player. */
void func_00659BF0(Thing *t) {
    ((void (*)(Thing *, u8))D_006F74F0[t->parts[77]])(t, 0x1D);
    clear_class_zero_actor_d2c_word_candidate(D_24B17C);
}

/* Runs the callback for a visible object's kind, if the kind has one. */
void dispatch_twenty_three_active_entity_category_callbacks_candidate(Thing *t, f32 speed) {
    void (*f)(Thing *);

    if (t->visible != 0) {
        f = D_00718320[t->kind];
        if (f != NULL) {
            f(t);
        }
    }
}

/* Takes the first copy of an item out of an actor's inventory, tells the others and frees its slot. */
void destroy_first_matching_inventory_content(DrawObjFull *o, u16 item) {
    u8 slot;

    if (o != NULL) {
        slot = Char_FindItemSlot(o, item);
        if (slot != 0) {
            route_resource_operation_state_message_candidate(slot, ((u8 *)o)[3], 2);
            func_00589150(o, slot);
        }
    }
}
