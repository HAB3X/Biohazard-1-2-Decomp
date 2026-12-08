#include "common.h"
#include "thing.h"
#include "object.h"

s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 a);
extern u8 D_0071A05A[];
void func_005F1950(Thing *t, s32 flag);
void func_00615D30(Thing *t, s32 flag);

/* Resets the actor's state byte and publishes its next action, using the nearest navigation node when the flag is
   set. */
void func_005F1950(Thing *t, s32 flag) {
    FIELD(t, u8, 0xC48) = 0;
    D_0071A05A[t->set * 0x60] = 0;
    if (flag == 0) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
        Nav_GetNodePos((u8 *)t + 0xC60, flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}

/* Resets the actor's state byte and publishes its next action, using the nearest navigation node when the flag is
   set. */
void func_00615D30(Thing *t, s32 flag) {
    FIELD(t, u8, 0xC48) = 0;
    D_0071A05A[t->set * 0x60] = 0;
    if (flag == 0) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
        Nav_GetNodePos((u8 *)t + 0xC60, flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}
