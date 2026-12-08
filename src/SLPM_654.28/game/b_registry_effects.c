/* GAME.BIN (File 1 only): a registry member notice, the member bit mask and effect render work. */

#include "common.h"

extern u8 D_0048BF7D[];
extern u8 D_0048C02B[];

void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
s16 find_resource_id(s32 id);
void *func_00620280(void *at, u8 list, s8 where);
void initialize_render_work_resource_and_unit_parameters(void *p, s16 kind);

/* Sends a type-1 member state notice for the selected player. */
void route_registry_member_state_type_one_notice(void) {
    u8 m[8];

    m[0] = 1;
    m[1] = 8;
    m[2] = D_0048BF7D[0];
    m[3] = 0;
    m[4] = D_0048BF7D[0];
    func_001AF000(6, m, 0, 4);
}

/* Sets one member's bit in the session mask. */
void mark_member_bit(u8 *p) {
    u16 bit = 1 << p[4];

    D_0048C02B[0] &= ~bit;
    D_0048C02B[0] |= bit;
}

/* Creates a render work item for an effect resource id and returns it, or NULL when the resource is not found. */
void *allocate_render_work(s16 id) {
    void *r;
    s16 k = find_resource_id(id);

    if (k != -1) {
        if ((r = func_00620280(NULL, 0, 1)) != NULL) {
            initialize_render_work_resource_and_unit_parameters(r, k);
        }
        return r;
    }
    return NULL;
}
