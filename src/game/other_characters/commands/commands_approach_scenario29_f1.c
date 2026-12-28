/* FILE 1 ONLY | game > other characters > commands > commands_approach_scenario29_f1.c */
/* A walk step of the Decisions, Decisions room 0x50 scene (NPC model 0xCB). Decisions, Decisions is scenario 41, 0x29
   in hex: the "29" in the names is that hex number.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game_other_characters_commands_decls.h"
void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);
void Npc_AdvanceScriptPhase(void *o);

typedef struct {
    u8 pad[CHR(0xFB7)];
    u8 mode;
    s8 sub;
    u8 padFB9[0x1124 - 0xFB9];
    Vec3 goal;
} ApproachGoalView;
/* Phase 1 of the Decisions, Decisions room 0x50 scene (NPC model 0xCB), every frame: the character walks (way 1, unless
   it is held: status bit 0x80000, a scripted action running) to a set place (6187, 0, 9355 in game units); within 50
   game units the scene moves on to phase 2.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void approach_scenario29_fixed_position(Thing *t) {
    ApproachGoalView *g = (ApproachGoalView *)t;
    Vec3 v;

    v = D_006FBB58;
    g->goal.x = v.x;
    g->goal.y = v.y;
    g->goal.z = v.z;
    Npc_WalkTo(t, &g->goal.x);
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
    if (50.0f <= Char_GetDistance(t, &g->goal.x)) {
        return;
    }
    Npc_AdvanceScriptPhase(t);
}
