#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[VER(0xB98, 0xBB0)];
    u8 slot;
} SlotView;
extern u8 D_0071A075[];
extern void (*jtbl_00721290[])(Thing *);
extern s32 D_24B17C;
void func_006683D0(Thing *t);

void func_006683D0(Thing *t) {
    SlotView *v = (SlotView *)t;

    FIELD(t, u8, 0x115) |= 1;
    D_0071A075[v->slot * 0x60] |= 0x10;
    D_24B17C = FIELD(t, s32, 0x11C);
    jtbl_00721290[t->act[1]](t);
}
