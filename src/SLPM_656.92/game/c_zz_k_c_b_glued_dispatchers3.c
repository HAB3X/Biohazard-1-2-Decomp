#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[VER(0xB98, 0xBB0)];
    u8 slot;
} SlotView;
extern u8 D_0071A075[];
extern void (*jtbl_24A3E4[2])(Thing *);
void func_006F18C0(Thing *t);

/* Flags the actor's slot and runs the handler for its current substate. */
void func_006F18C0(Thing *t) {
    SlotView *v = (SlotView *)t;

    D_0071A075[v->slot * 0x60] |= 0x10;
    jtbl_24A3E4[t->act[1]](t);
}
