/* GAME.BIN: effect binding, record dispatchers and resource pair ticks */

#include "common.h"
#include "ver.h"
#include "thing.h"

s16 find_resource_id_in_loaded_effect_resource_halfword_catalogue(s32 id);

void bind_effect_resource_id_model_index_and_selected_variant(Thing *t, s16 id, s16 variant) {
    u8 *catalogue = (u8 *)(*(s32 *)VER(0x3065DC, 0x3137FC) + 0x301100);

    FIELD(t, s16, 0x204) = id;
    FIELD(t, s16, 0x23A) = find_resource_id_in_loaded_effect_resource_halfword_catalogue(id);
    FIELD(t, s16, 0x206) = variant + catalogue[(u16)id];
}
