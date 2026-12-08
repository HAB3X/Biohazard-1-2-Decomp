/* GAME.BIN (File 1 only): actor 6d75d0: response state dispatch, variant intervals and the terminal admission. */

#include "common.h"
#include "thing.h"

extern void (*D_006FE370[])(Thing *);
extern void (*D_006FE390[])(Thing *);
extern void (*D_006FE3A0[])(Thing *);
extern u32 D_006E5940[][17];
extern u8 D_0048C01A[];

void enqueue_work_pointer_with_tags2_7(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);

/* Runs the actor's response handler for its action and queues it for drawing unless it has no target or no health
   left. */
void update_actor_6d75d0_response_state(Thing *t) {
    t->unk54A = 0x13;
    t->unkBA5 = 1;
    D_006FE370[t->act[0]](t);
    if (t->unk1A8 == NULL) {
        t->unk54A |= 4;
    }
    if (t->hp <= 0) {
        t->unk54A |= 4;
    }
    enqueue_work_pointer_with_tags2_7(t);
}

/* Shows the actor and sets its timer from the player count. */
void initialize_actor_6d75d0_variant_zero(Thing *t) {
    t->visible = 1;
    t->shadow = 0;
    switch (D_0048C01A[0]) {
    case 0:
        t->unkBAC[0] = 0x3C;
        break;
    case 1:
        t->unkBAC[0] = 0x3C;
        break;
    case 2:
        t->unkBAC[0] = 0x5A;
        break;
    case 3:
        t->unkBAC[0] = 0x78;
        break;
    }
}

/* Runs the actor's active handler for its variant and, when its health is gone, switches it to action 2. */
void tick_actor_6d75d0_active_variant(Thing *t) {
    t->unk32 = 0;
    D_006FE390[t->unk4](t);
    if (t->parts[75] != 0) {
        D_006FE3A0[t->unk4](t);
    }
    if (t->hp <= 0) {
        t->act[0] = 2;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    }
}

/* Kills the actor and publishes the change when its part flags say it is out of bounds. */
void admit_actor_6d75d0_resource_flag10(Thing *t) {
    u8 k;

    if (FIELD(t, s32, 0x138) > 0) {
        k = t->parts[78];
        if (k < 0x3F && (D_006E5940[k][0] & 0x10)) {
            t->hp = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
    }
}
