/* GAME.BIN: effect binding, record dispatchers and resource pair ticks */

#include "common.h"
#include "ver.h"
#include "thing.h"

s16 find_resource_id(s32 id);

/* Binds an effect resource id to the actor and finds its model index in the catalogue. */
void bind_effect_resource_id_model_index(Thing *t, s16 id, s16 variant) {
    u8 *catalogue = (u8 *)(*(s32 *)VER(0x3065DC, 0x3137FC) + 0x301100);

    FIELD(t, s16, 0x204) = id;
    FIELD(t, s16, 0x23A) = find_resource_id(id);
    FIELD(t, s16, 0x206) = variant + catalogue[(u16)id];
}
