/* GAME.BIN (File 1 only): glued dispatchers with a leading mark (the slot flag, the 11C copy) and their first phase bodies */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[VER(0xB98, 0xBB0)];
    u8 slot;
} SlotView;

extern u8 D_0071A075[];
extern void (*jtbl_006E0530[])(Thing *);
extern void (*D_0023B0A0[2])(Thing *);
extern void (*jtbl_006FC4E0[])(Thing *);
extern void (*jtbl_006FD120[])(Thing *);
extern s32 D_0023BF24;
extern Thing *D_0023BFAC;

void func_00656F00(Thing *t) {
    SlotView *v = (SlotView *)t;

    FIELD(t, u8, 0x115) |= 1;
    D_0071A075[v->slot * 0x60] |= 0x10;
    D_0023BF24 = FIELD(t, s32, 0x11C);
    jtbl_006E0530[t->act[1]](t);
}

void func_0069B3E0(Thing *t) {
    *(Vec3 *)&FIELD(t, f32, 0xC44) = *(Vec3 *)D_0023BFAC->pos;
    D_0023B0A0[t->act[1]](t);
}

void func_0069B6D0(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    jtbl_006FC4E0[t->act[1]](t);
}

void dispatch_actor_6d_primary_three_and_descriptor_thirteen_response_candidate(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    jtbl_006FD120[t->act[1]](t);
}
