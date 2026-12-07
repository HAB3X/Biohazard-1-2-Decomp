#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"

extern void *D_006F74F0[];
void clear_class_zero_actor_d2c_word_candidate(void *o);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 a, s32 b);
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(void *p, s32 a);
s32 func_00543FD0(u8 a, u8 b);
extern void *D_24B17C;
extern void (*D_00718320[])(Thing *);
typedef struct {
    s16 max;
    u8 pad[0x16];
} ItemMaxView;
extern ItemMaxView D_0075D108[];
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
void func_00589150(DrawObjFull *o, u16 slot);

void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t) {
    is_idle();
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x1F);
}

void func_00659BF0(Thing *t) {
    ((void (*)(Thing *, u8))D_006F74F0[FIELD(t, u8, 0x141)])(t, 0x1D);
    clear_class_zero_actor_d2c_word_candidate(D_24B17C);
}

s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t) {
    Thing *p = (Thing *)t->target;

    if (t == NULL || p == NULL) {
        return 0;
    }
    if (FIELD(t, u16, 0x176) & 1) {
        return 0;
    }
    if (FIELD(p, u16, 0x176) & 1) {
        return 0;
    }
    return !(FIELD(p, u32, 0xBB8) & 0x2000);
}

void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, s32 kind) {
    request_bank_one_sound_with_optional_position_and_zero_owner_candidate((u8 *)*(void **)((u8 *)o->model + 0x85C) + 0x30, func_00543FD0(FIELD(o, u8, 0xABB), kind));
}

void dispatch_twenty_three_active_entity_category_callbacks_candidate(Thing *t, f32 speed) {
    void (*f)(Thing *);

    if (t->visible != 0) {
        f = D_00718320[t->kind];
        if (f != NULL) {
            f(t);
        }
    }
}

s16 ItemSlot_GetFullCount(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return D_0075D108[e->type].max;
}

void destroy_first_matching_inventory_content_with_class6_secondary_scan_candidate(DrawObjFull *o, u16 item) {
    u8 slot;

    if (o != NULL) {
        slot = Char_FindItemSlot(o, item);
        if (slot != 0) {
            route_resource_operation_state_message_candidate(slot, ((u8 *)o)[3], 2);
            func_00589150(o, slot);
        }
    }
}
