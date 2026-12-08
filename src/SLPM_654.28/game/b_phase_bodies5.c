/* GAME.BIN (File 1 only): the first phase bodies of the phase dispatchers (fifth pass) */

#include "common.h"
#include "thing.h"

extern u8 D_0030659C[];

void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);

typedef struct {
    u8 pad[0xBAC];
    u8 count;
} CountView;

/* Shows the actor and waits a number of frames for it to come back to life, then restores its health and puts it
   in action 1. */
void func_006A5840(Thing *t) {
    CountView *v = (CountView *)t;


    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->hp = 0;
        if ((s32)v->count > 0) {
            t->act[2] = 1;
            t->unkE = v->count * (D_0030659C[0] ? 0x1E : 0x3C);
        } else {
            t->act[2] = 2;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            t->hp = t->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        if (t->hp > 0) {
            t->act[0] = 1;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
        }
        break;
    }
}
