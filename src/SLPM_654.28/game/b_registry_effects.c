/* GAME.BIN (File 1 only): a registry member notice, the member bit mask and effect render work. */

#include "common.h"

extern u8 D_0048BF7D[];
extern u8 D_0048C02B[];

void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
s16 find_resource_id_in_loaded_effect_resource_halfword_catalogue(s32 id);
void *func_00620280(void *at, u8 list, s8 where);
void initialize_render_work_resource_and_unit_parameters(void *p, s16 kind);

void route_registry_member_state_type_one_notice(void) {
    u8 m[8];

    m[0] = 1;
    m[1] = 8;
    m[2] = D_0048BF7D[0];
    m[3] = 0;
    m[4] = D_0048BF7D[0];
    func_001AF000(6, m, 0, 4);
}

void mark_member_bit_in_registry_related_session_mask(u8 *p) {
    u16 bit = 1 << p[4];

    D_0048C02B[0] &= ~bit;
    D_0048C02B[0] |= bit;
}

void *allocate_render_work_for_known_effect_resource(s16 id) {
    void *r;
    s16 k = find_resource_id_in_loaded_effect_resource_halfword_catalogue(id);

    if (k != -1) {
        if ((r = func_00620280(NULL, 0, 1)) != NULL) {
            initialize_render_work_resource_and_unit_parameters(r, k);
        }
        return r;
    }
    return NULL;
}
