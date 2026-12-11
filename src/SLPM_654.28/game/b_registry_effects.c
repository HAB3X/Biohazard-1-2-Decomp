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

typedef struct { u16 v; u8 pad[0x10DE]; } SlotId;
typedef struct { u8 v; u8 pad[0x10DF]; } SlotFlag;
typedef struct { u16 v; u8 pad[0x10DE]; } SlotTimer;
typedef struct { s32 v; u8 pad[0x10DC]; } SlotValue;
extern SlotId D_00476FB2[];
extern SlotFlag D_00477DC0[];
extern SlotTimer D_00477E5A[];
extern SlotValue D_00477E5C[];
s32 is_session_submode_1_or_2(void);
s32 is_idle(void);
void func_006ACE70(u16 a, u8 b, u8 c);

/* Sends a resource notice for the selected actor to peers and caches it for the matching slot, or applies it locally. */
void route_or_apply_selected_actor_resource_notification_and_peer_cache(s32 actor, s32 other, s32 id, s32 value, s32 extra) {
    u8 m[8];

    if (is_session_submode_1_or_2() == 0) {
        func_006ACE70(id, actor, extra);
        return;
    }
    if (actor == D_0048BF7D[0]) {
        m[0] = 0xD;
        m[1] = 8;
        *(s16 *)&m[4] = id;
        m[6] = extra;
        m[2] = 0;
        m[3] = other;
        func_001AF000(actor + 1, m, 0, 4);
        if (is_idle() == 1) {
            if (D_00477DC0[other].v != 0 && D_00476FB2[actor].v == D_00476FB2[other].v) {
                D_00477E5A[other].v = 0x96;
                D_00477E5C[other].v = value;
            }
        }
    }
}
