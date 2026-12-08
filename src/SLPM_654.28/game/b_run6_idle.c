/* GAME.BIN (File 1 only): room entity unregister, idle actor waits and a slot allocator */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern s8 D_0023BF40;
extern u8 D_003873D0[][0x14];

void *memset(void *, int, unsigned int);

typedef struct {
    u8 pad0[1];
    s8 mode;
    u8 pad2[6];
    s8 action;
    s8 step;
    s8 sub;
    s8 flag;
    u8 padC[2];
    s16 timer;
    u8 pad10[0xBA0 - 0x10];
    s32 bits;
    u8 padBA4[0xFB7 - 0xBA4];
    u8 pending;
    s8 pendingB;
    u8 padFB9[0xFD2 - 0xFB9];
    u8 phase;
} IdleView;

void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(void *o);
void save_actor_6d6de0_transform(void);

/* Takes the next of 32 small records, clears it, stores an id in it and returns it, or NULL when all are used. */
s8 *func_00663240(s8 id) {
    s8 *e;

    if (D_0023BF40 >= 0x20) {
        return NULL;
    }
    memset(D_003873D0[D_0023BF40], 0, 0x14);
    e = (s8 *)D_003873D0[D_0023BF40];
    *e = id;
    D_0023BF40++;
    return e;
}

/* Waits for a global flag and then moves the room script on; resets the actor while its flag is clear. */
void wait_global400_then_advance(Thing *t) {
    IdleView *v = (IdleView *)t;

    if (*(s32 *)0x48AD94 & 0x400) {
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
        save_actor_6d6de0_transform();
        return;
    }
    if (!(v->bits & 0x80000)) {
        if (v->pending != 0) {
            v->action = 0;
            v->step = 0;
            v->sub = 0;
            v->flag = 0;
            v->pendingB = 0;
        }
        v->pending = 0;
        v->mode = 1;
    }
}
