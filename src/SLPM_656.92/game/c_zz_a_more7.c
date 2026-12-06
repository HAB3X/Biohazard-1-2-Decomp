#include "common.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"

extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;
void func_00341EB0(DrawObjFull *obj);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void func_005B9E50(void);
void construct_type17_effect_for_each_fixed_actor_candidate(void);

void construct_type17_effect_for_each_fixed_actor_candidate(void) {
    Obj250L *e;
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
        e = func_00620280(NULL, 0, 1);
        if (e != NULL) {
            e->unk0 = 1;
            e->unk1 = 0;
            e->update = func_005B9E50;
            e->draw = func_00341EB0;
            e->kind = 0x17;
            e->unk4 = i;
            e->target = &D_00476DD0[i];
        }
    }
}
