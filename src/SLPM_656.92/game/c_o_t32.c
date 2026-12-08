#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void *create_callback_task(void *owner, void *fn);
s32 resolve_resource_byte_id_table32(u8 id);
void func_006E5310(void);
void Job_Clear(Thing *t);
extern u8 D_003AEF84[];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern void (*D_007173F0[])(Thing *);

/* Starts a callback task and clears a job's slot, then frees the job. */
void func_006E5030(Thing *t) {
    u8 *task;
    u32 k;
    s32 v;

    switch (FIELD(t, s8, 4)) {
    case 0:
        if ((task = create_callback_task(t, func_006E5310)) != NULL) {
            task[6] = resolve_resource_byte_id_table32(3);
        }
        v = *(s32 *)((u8 *)t + 0x68);
        k = (*(u8 *)0x3B31D5);
        if (k == v) {
            (*(u16 *)0x3B31D6) = 0;
            D_003AEF84[k * 408] = 0;
        }
        Job_Clear(t);
        break;
    }
}

/* Sets the actor's flags by its health, runs the handler for its action and publishes the change. */
void func_00550E10(Thing *t) {
    t->unk54A = 0x17;
    t->unkBA5 = 1;
    FIELD(t, u8, 0xC54) = 0;
    if (t->unk4 == 0) {
        FIELD(t, u32, 0xCB0) &= ~0x100;
        if (t->hp <= 0) {
            (*(u32 *)((s32)t + 0xCB0)) |= 0x201;
        } else {
            (*(u32 *)((s32)t + 0xCB0)) &= ~0x201;
        }
    }
    D_007173F0[t->act[0]](t);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, (*(s8 *)((s32)t + 0xC54)));
}
