#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[VER(0xB98, 0xBB0)];
    u8 slot;
} SlotView;
extern u8 D_0071A075[];
extern void (*jtbl_006FC180[])(Thing *);
extern void (*jtbl_24A048[2])(Thing *);
extern void (*jtbl_24A250[2])(Thing *);
void func_006BB970(Thing *t);
void mark_actor_6c_record_reaction_bit_and_dispatch_secondary_sequence_candidate(Thing *t);
void save_actor_6c_state_and_dispatch_variant_default_action_candidate(Thing *t);

void func_006BB970(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    jtbl_24A250[t->act[1]](t);
}

void mark_actor_6c_record_reaction_bit_and_dispatch_secondary_sequence_candidate(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    jtbl_006FC180[t->act[1]](t);
}

void save_actor_6c_state_and_dispatch_variant_default_action_candidate(Thing *t) {
    FIELD(t, u8, VER(0xBE8, 0xBFC)) = t->act[0];
    FIELD(t, u8, VER(0xBE9, 0xBFD)) = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    jtbl_24A048[t->unk4](t);
}
