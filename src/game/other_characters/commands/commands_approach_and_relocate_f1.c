/* FILE 1 ONLY | game > other characters > commands > commands_approach_and_relocate_f1.c */
/* Command states of computer-run characters. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "other_characters_commands_file_types.h"
#include "game_other_characters_commands_decls.h"
#include "world_state.h"

void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);

typedef struct {
    u8 pad[0xBA0];
    u32 flags;
    u8 padBA4[0xFB7 - 0xBA4];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFD0 - 0xFB9];
    s8 wait;
    u8 padFD1;
    u8 step;
    s8 stepSub;
    u8 padFD4[0x1124 - 0xFD4];
    Vec3 goal;
    u8 pad1130[0x1150 - 0x1130];
    s32 state;
} ExitView;
void Npc_AdvanceScriptPhase(void *t);
void save_actor_6d6de0_transform();

extern NpcRec78 gNpcRecords[];

/* Walks the NPC to a fixed exit and, once it is within 50 units, hides it, moves it away and moves the room script
   on.
   File 1 only. */
void approach_fixed_exit_then_deactivate(Actor *t) {
    ExitView *g = (ExitView *)t;
    Vec3 goal;
    Vec3 dest;

    goal = D_006FBAE8;
    dest = D_006FBAF8;
    g->goal.x = goal.x;
    g->goal.y = goal.y;
    g->goal.z = goal.z;
    Npc_WalkTo(t, &goal.x);
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (g->mode != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 1;
        t->visible = 1; /* drawn */
    }
    if (!(50.0f <= Char_GetDistance(t, &g->goal.x)) || (D_00477970[gGamePlayerNo[0]][0] & 0x10000)) {
        t->visible = 0; /* not drawn */
        t->room = 2;
        *(Vec3 *)t->pos = dest;
        t->rot[1] = -0x4000;
        Npc_AdvanceScriptPhase(t);
        FIELD(t, s32, 0x1150) = 0;
        /* @bug: called without the actor it takes. */
        save_actor_6d6de0_transform();
    }
}

/* Puts the NPC at its entry point and walks it to the wait point, moving the script on to state 1 once it is within 50
   units; global flag 0x400 skips straight to state 2.
   File 1 only. */
void Npc_WalkInToWaitPoint(Actor *t) {
    ExitView *g = (ExitView *)t;
    Vec3 pos;
    Vec3 dest;

    pos = D_006FBB08;
    dest = D_006FBB18;
    if (gWorldState.flagBanks[6][1] & 0x400) {
        g->wait = 0;
        g->state = 2;
        g->step = 0;
        g->stepSub = 0;
        save_actor_6d6de0_transform(t);
        return;
    }
    switch (g->step) {
    case 0:
        if (!(g->flags & 0x80000)) {
            if (g->mode != 1) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                g->sub = 0;
            }
            g->mode = 1;
            t->visible = 1; /* drawn */
        }
        g->step++;
        *(Vec3 *)t->pos = pos;
        t->rot[1] = -0x4000;
    case 1:
        g->goal.x = dest.x;
        g->goal.y = dest.y;
        g->goal.z = dest.z;
        Npc_WalkTo(t, &dest.x);
        if (!(g->flags & 0x80000)) {
            if (g->mode != 1) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                g->sub = 0;
            }
            g->mode = 1;
            t->visible = 1; /* drawn */
        }
        if (!(50.0f <= Char_GetDistance(t, &g->goal.x))) {
            g->wait = 0;
            g->state = 1;
            g->step = 0;
            g->stepSub = 0;
            if (!(g->flags & 0x80000)) {
                if (g->mode != 0) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    g->sub = 0;
                }
                g->mode = 0;
                t->visible = 1; /* drawn */
            }
            save_actor_6d6de0_transform(t);
        }
        break;
    case 2:
        break;
    }
}

/* Scripted relocation: phase 0 holds the actor (action bytes cleared) and starts its turn, phase 1 waits for the
   0xFCC flag to drop and hides it, phase 2 moves it to the fixed position D_006FBB68 with heading -0x4370 and
   mirrors that into its gNpcRecords record (kind 0x4C).
   File 1 only. */
void rotate_then_relocate_actor(Npc *n) {
    Vec3 dest = D_006FBB68;
    NpcRec78 *r = &gNpcRecords[n->slot];

    switch (n->scriptStep[2]) {
    case 0:
        if (!(n->status & 0x80000)) {
            if (n->way != 3) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->wayStep[0] = 0;
            }
            n->way = 3;
            n->visible = 1; /* drawn */
        }
        n->scriptStep[2]++;
        n->unkFCC = 1;
        n->walkHeading = 0x4000;
        return;
    case 1:
        if (n->scriptKind == 0) {
            n->scriptStep[2]++;
            n->visible = 0; /* not drawn */
            return;
        }
        break;
    case 2:
        *(Vec3 *)n->pos = dest;
        n->scriptStep[2]++;
        r->pos = *(Vec3 *)n->pos;
        n->rot[1] = -0x4370;
        r->unk14 = -0x4370;
        r->unk1 = 0x4C;
        r->unk28 = 0;
        break;
    case 3:
        break;
    }
}
