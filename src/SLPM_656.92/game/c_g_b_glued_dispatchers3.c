#include "common.h"
#include "ver.h"
#include "thing.h"
typedef struct {
    u8 pad[VER(0xB98, 0xBB0)];
    u8 slot;
} SlotView;
extern u8 D_0071A075[];
extern void (*jtbl_0073C660[])(Thing *);
extern s32 D_24B1F0;

void func_0069D9D0(Thing *t);

void func_0069D9D0(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    D_24B1F0 = FIELD(t, s32, 0x11C);
    jtbl_0073C660[t->act[1]](t);
}
