/* GAME.BIN (File 2 only): the route states of one non-player character kind. They share a clearing helper that
   starts the next transition, kept local to this unit. */

#include "common.h"
#include "actorf2.h"

void func_005F3C90(ActorF2 *a);
f32 Char_GetDistance(void *o, f32 *pos);
void Npc_WalkTo(ActorF2 *a, f32 *to);
void Nav_GetNodePos(f32 *out, u8 node);
s32 test_registry_entity_owned_by_current_local_actor(s32 kind, u8 slot);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorF2 *t, s32 a);

/* A copy of the route's first six values. */
typedef struct {
    f32 v[6];
} RouteCopy;

extern RouteCopy D_00750E90;
extern u8 D_00750EA8[];
extern Vec3 D_00750EB8;

/* Clears the actor's transition bytes and counts one more transition. */
static void func_007131A0(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}

/* Holds the actor in state 0 facing its link, and starts the next transition once the linked actor has settled. */
void func_007131C0(ActorF2 *a) {
    ActorF2_EnterState(a, 0);
    a->unkFF8 = 800.0f;
    a->unkFE9 = 4;
    func_005F3C90(a);
    if (a->unk1040 != NULL && a->unk1040->unkBB4 == 0) {
        func_007131A0(a);
    }
}

/* Walks the actor to the first route point; within 20 units it hides, returns to state 0 and starts the next
   transition. */
void func_00713260(ActorF2 *a) {
    RouteCopy r;

    r = D_00750E90;
    a->unk546 = (u16)a->unk546 | 1;
    a->unk113C[0] = r.v[0];
    a->unk113C[1] = r.v[1];
    a->unk113C[2] = r.v[2];
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(20.0f <= Char_GetDistance(a, a->unk113C))) {
        a->visible = 0;
        ActorF2_EnterState(a, 0);
        func_007131A0(a);
    }
}

/* When the local player owns the actor's registry entry, steers it to the next route node and sends the new
   transition (1 when a node was found, 2 when the route is finished). */
void func_007133F0(ActorF2 *a) {
    s32 node;

    ActorF2_EnterState(a, 0);
    if (test_registry_entity_owned_by_current_local_actor(1, a->unkFD1) != 0) {
        a->unkFF8 = 800.0f;
        a->unkFE9 = 4;
        func_005F3C90(a);
        if (a->unk1040 != NULL && a->unk1040->unkBB4 == 0) {
            node = D_00750EA8[a->unk103E];
            func_007131A0(a);
            if (node != 0) {
                Nav_GetNodePos(a->unk113C, node);
                a->unk1168 = 1;
            } else {
                a->unk1168 = 2;
            }
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        }
    }
}

/* Walks the actor to the current route node; within 40 units it moves on to the next node and sends the transition. */
void func_007134E0(ActorF2 *a) {
    Nav_GetNodePos(a->unk113C, D_00750EA8[a->unk103E]);
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(40.0f <= Char_GetDistance(a, a->unk113C))) {
        a->unk103E++;
        func_007131A0(a);
        a->unk1168 = 0;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}

/* Walks the actor to the fixed point D_00750EB8; within 40 units it starts the next transition and sends it. */
void func_007135B0(ActorF2 *a) {
    *(Vec3 *)a->unk113C = D_00750EB8;
    Npc_WalkTo(a, a->unk113C);
    ActorF2_EnterState(a, 2);
    if (!(40.0f <= Char_GetDistance(a, a->unk113C))) {
        func_007131A0(a);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
    }
}
