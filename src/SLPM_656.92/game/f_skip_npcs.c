#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    u8 pad[0xFFC];
    f32 dst[3];
} WalkView;
#define WALK_DST(n) (((WalkView *)(n))->dst)
typedef struct {
    u8 pad[0x103E];
    u8 sel;
} SelView;
#define SELV(n) (((SelView *)(n))->sel)
/* File 2 tests flag 0x8000000 where File 1 tests 0x80000. */
#define NPC_MODE2(n, m)                     \
    if (!((n)->unkBA0 & 0x8000000)) {       \
        if ((n)->unkFB7 != (m)) {           \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->unkFB8[0] = 0;             \
        }                                   \
        (n)->unkFB7 = (m);                  \
        (n)->visible = 1;                   \
    }
s32 test_registry_entity_owned_by_current_local_actor(s32 a, s32 slot);
f32 Char_GetDistance(Npc *n, f32 *pos);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p);
void func_005F3C90(Npc *n);
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind);
void Npc_WalkTo(Npc *n, f32 *to);
s32 refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(Npc *n);
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p);

/* Walks an NPC toward a point, going around blocked ground, until it arrives. */
void Npc_WalkTo(Npc *n, f32 *to) {
    s32 hit;

    switch ((u8)n->unkFD0[3]) {
    case 0:
        *(Vec3 *)((f32 *)((s32)n + 0xFFC)) = *(Vec3 *)to;
        if (Coll_IsBlockedOnGrid0(n->unk38, to, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->unkFD0[3] = 1;
        Nav_NextPoint(WALK_DST(n), to, n->unk38);
    case 1:
        if (Coll_IsBlockedOnGrid0(n->unk38, WALK_DST(n), 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->unkFD0[3] = 0;
        }
        if (Char_GetDistance(n, WALK_DST(n)) < 50.0f) {
            n->unkFD0[3] = 0;
        }
        break;
    }
}

/* Refreshes the NPC's script target; after each change it waits eight ticks before the next one. */
s32 refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(Npc *n) {
    s32 p;

    if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
        if (n->unkFCA == 0) {
            n->unkFCD = 4;
            func_005F3C90(n);
            if (n->unk1024 == NULL) {
                p = 0;
                NPC_MODE2(n, 0);
            } else {
                p = n->unk1024->kind + 1;
            }
            if (p != (*(u8 *)((s32)n + 0x103E))) {
                SELV(n) = p;
                queue_actor_control_publication_mode_candidate(n, 3);
                n->unkFCA = 8;
            }
            if (p == 0) {
                return 0;
            }
        } else {
            n->unkFCA--;
            return 0;
        }
    } else if (SELV(n) == 0) {
        NPC_MODE2(n, 0);
        return 0;
    }
    return 1;
}

/* Classifies an actor's command target from its active state and its saved link. */
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->unkBA0 & 0x8000000) {
            return 1;
        }
        return (p->unkBA0 & 0x1E0) ? 2 : 0;
    }
    return 2;
}
