/* FILE 1 ONLY | game > other characters > commands > commands_approach_and_relocate_f1.c */
/* File 1: walk steps of the scenes of NPC models 0xCE (rooms 1 and 2) and 0xCB (Decisions, Decisions room 0x50). Places
   are given as (across, height, along) in game units. Words used here (state, way, request, held) are explained in
   ../command_steps/command_steps.c.
   Games: File 1 only.
   Versions: Japanese. */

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
    u8 pad[CHR(0xBA0)];
    u32 flags;
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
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

/* Phase 1 of the room 1 scene (NPC model 0xCE), every frame: the character walks (way 1) to a set exit (5327, -3700,
   9195). Within 50 game units of it, or at once when our player is at a door (status bit 0x10000), it is hidden, put in
   room 2 at (4695, -3600, 8844) facing -0x4000 (a quarter turn; 0x10000 is a full turn), the scene moves on and its
   place is saved to its record.
   @bug: it calls save_actor_6d6de0_transform without handing over the character; the save works only because the
   character is still in the processor's first argument place from the call before.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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
    if (!(FIELD(t, s32, CHR(0xBA0)) & 0x80000)) {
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
        FIELD(t, s32, CHR(0x1150)) = 0;
        /* @bug: called without the actor it takes. */
        save_actor_6d6de0_transform();
    }
}

/* Phase 0 of the room 2 scene (NPC model 0xCE), every frame: the character appears at the room's entry (4695, -3600,
   8844) facing -0x4000 and walks (way 1) to its waiting place (4432, -3600, 8749); within 50 game units it stands (way
   0) and goes to phase 1. When event flag 0x2A is already set, it goes straight to phase 2. Its place is saved to its
   record either way. "Held" (status bit 0x80000) keeps its way unchanged while a scripted action runs.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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

/* Phase 2 of the Decisions, Decisions room 0x50 scene (NPC model 0xCB): the character turns to face 0x4000 (a quarter
   turn; 0x10000 is a full turn; way 3) and marks that a scripted move is under way (byte 0xFCC set to 1, the way sets
   it back to 0 when it is done). When the turn ends it is hidden and put at a set place (4200, -1200, 9241) facing
   -0x4370 (about 95 degrees the other way), and its saved record moves it to room 0x4C (room 76), phase 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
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
